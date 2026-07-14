/**
 * @file Application.cpp
 * @author ggraf
 * @date 15.02.2015
 *
 * @brief Main module of mcam
 *
 * Copyright CCD Videometrie GmbH 2015, All rights reserved.
 */

#ifdef _WIN32
#include <Shlwapi.h>
#include <shlobj.h>
#endif

#include <QFileDialog>
#include <QMessageBox>
#include <QScrollBar>
#include <sstream>
#include <QDateTime>
#include <QPixmap>

#include <cmath>
#include <locale.h>

#include "Application.hpp"

#define ABOUT_VERSION "About MCam Version 2.04"

using namespace std;

/*******************
 * ADDITIONAL CODE *
 *******************/

// Picomotor Controller
#pragma region


/*******************
 * ADDITIONAL CODE *
 *******************/
#pragma endregion

Application::Application(QWidget *parent) : QMainWindow(parent), ui(new Ui::Application)
{
    cameraIndex = -1;
    scaleFactor = 0;
    currentExposureValue = 0;
    loadSettingsPending = false;
    propertyDialog = NULL;
    contShotRestartPending = false;

    cameraIndexActiveContShotRestart = -1;
    cameraBufferEnabled = false;
    multiShotEnabled = false;

    setlocale(LC_NUMERIC, "French_Canada.1252");

    ui->setupUi(this);

// signal-slot connections
#pragma region
    connect(this, SIGNAL(updateGui(long)), this, SLOT(updateCameraGUIParamter(long)));

    connect(ui->connectCameraButton, SIGNAL(released()), this, SLOT(connectCameraHandler()));
    connect(ui->connectPicomotorButton, SIGNAL(released()), this, SLOT(connectPicomotorHandler()));
    connect(ui->snapshotButton, SIGNAL(released()), this, SLOT(getSnapshotHandler()));

    //connect(ui->movePicomotorButton, SIGNAL(released()), this, SLOT(movePicomotorHandler()));
    //connect(ui->getImageButton, SIGNAL(released()), this, SLOT(getImageHandler()));
    //connect(ui->testButton, SIGNAL(released()), this, SLOT(testHandler()));
    connect(ui->connectHexapodButton, SIGNAL(released()), this, SLOT(connectHexapodHandler()));
    connect(ui->setExposureButton, SIGNAL(released()), this, SLOT(setExposureHandler()));
    connect(ui->picoIncMoveButton, SIGNAL(released()), this, SLOT(picoIncMoveHandler()));
    //connect(ui->picoDecMoveButton, SIGNAL(released()), this, SLOT(picoDecMoveHandler()));
    connect(ui->picoSetFreqButton, SIGNAL(released()), this, SLOT(picoSetFreqHandler()));
    connect(ui->picoDecButton, SIGNAL(released()), this, SLOT(picoDecHandler()));
    connect(ui->picoIncButton, SIGNAL(released()), this, SLOT(picoIncHandler()));
    connect(ui->picoStopButton, SIGNAL(released()), this, SLOT(picoStopHandler()));

    connect(ui->hexapodInitializeButton, SIGNAL(released()), this, SLOT(hexapodInitializeHandler()));
    connect(ui->hexapodHomeButton, SIGNAL(released()), this, SLOT(hexapodHomeHandler()));
    connect(ui->hexapodZeroButton, SIGNAL(released()), this, SLOT(hexapodZeroHandler()));
    connect(ui->hexapodZeroButton, SIGNAL(released()), this, SLOT(hexapodPosUpdateHandler()));
    connect(ui->hexapodWButton, SIGNAL(released()), this, SLOT(hexapodWHandler()));
    connect(ui->hexapodAButton, SIGNAL(released()), this, SLOT(hexapodAHandler()));
    connect(ui->hexapodSButton, SIGNAL(released()), this, SLOT(hexapodSHandler()));
    connect(ui->hexapodDButton, SIGNAL(released()), this, SLOT(hexapodDHandler()));
    connect(ui->hexapodUpButton, SIGNAL(released()), this, SLOT(hexapodUpHandler()));
    connect(ui->hexapodCCWButton, SIGNAL(released()), this, SLOT(hexapodCCWHandler()));
    connect(ui->hexapodCWButton, SIGNAL(released()), this, SLOT(hexapodCWHandler()));
    connect(ui->autoAcqButton, SIGNAL(released()), this, SLOT(autoAcqHandler()));
    connect(ui->hexapodDownButton, SIGNAL(released()), this, SLOT(hexapodDownHandler()));

    connect(ui->continuousAcquisitionCheckBox, SIGNAL(toggled(bool)), this, SLOT(continuousAcquisitionToggled(bool)));
#pragma endregion

    setBusyLock(true);

    ui->menuFile->setEnabled(true);
    ui->menuDevice->setEnabled(true);
    ui->menuTileAdjustment->setEnabled(true);
    ui->linGainImage->setEnabled(true);
}

Application::~Application()
{
    delete ui;
}

// new functions
#pragma region
void Application::connectCameraHandler()
{
    cout << "camera handler\n";

    ui->connectCameraButton->setStyleSheet("background: yellow;");
    ui->connectCameraButton->setText("Connecting");

    thisCameraIFPtr = new MCamCameraIF(this, propertyPath, logPath); // scan for cameras in here
    thisCameraIFPtr->loadMcamFileProperties();
    thisCameraIFPtr->startSessionAndSupervision();

    thisMCamImagePtr = new MCamImage(this); // image processing and display
    thisMCamTestPtr = new MCamTest(this);   // simple "stress" test

    thisMCamImagePtr->init();
}


void Application::connectPicomotorHandler()
{
    pico.connect();
    
    ui->connectPicomotorButton->setStyleSheet("background: red;");
    ui->connectPicomotorButton->setText("Disconnect");
}

void Application::movePicomotorHandler()
{
    pico.singleStep(1);
}

void Application::connectHexapodHandler()
{
    hexa.Connect();
}

void Application::hexapodInitializeHandler() {
    char* command = "GroupInitialize(HEXAPOD)";

    hexa.SendCommand(command);
}

void Application::hexapodHomeHandler() {
    char* command = "GroupHomeSearch(HEXAPOD)";

    hexa.SendCommand(command);
}


void Application::hexapodZeroHandler() {
    char* command = "HexapodMoveAbsolute(HEXAPOD,Work,0,0,0,0,0,0)";

    hexa.SendCommand(command);
}

void Application::hexapodPosUpdateHandler() {
}

void Application::hexapodWHandler() {
    
    char command[200];
    int out_byte = sprintf(command, 
        "HexapodMoveIncremental(HEXAPOD,Work,-%s,0,0,0,0,0)", 
        ui->hexapodStepSizeLineEdit->text().toUtf8().constData());

    //char* command = "HexapodMoveIncremental(HEXAPOD,Work,-1,0,0,0,0,0)";

    hexa.SendCommand(command);

    
}

void Application::hexapodAHandler() {

    char command[200];
    int out_byte = sprintf(command, 
        "HexapodMoveIncremental(HEXAPOD,Work,0,-%s,0,0,0,0)", 
        ui->hexapodStepSizeLineEdit->text().toUtf8().constData());

    //char* command = "HexapodMoveIncremental(HEXAPOD,Work,0,-1,0,0,0,0)";

    hexa.SendCommand(command);
}

void Application::hexapodSHandler() {

    char command[200];
    int out_byte = sprintf(command, 
        "HexapodMoveIncremental(HEXAPOD,Work,%s,0,0,0,0,0)", 
        ui->hexapodStepSizeLineEdit->text().toUtf8().constData());

    hexa.SendCommand(command);
}

void Application::hexapodDHandler() {
    char command[200];
    int out_byte = sprintf(command, 
        "HexapodMoveIncremental(HEXAPOD,Work,0,%s,0,0,0,0)", 
        ui->hexapodStepSizeLineEdit->text().toUtf8().constData());

    hexa.SendCommand(command);
    
}

void Application::autoAcqHandler() {
    /*int x_step_count = ui->autoAcqXStepCountLineEdit->text().toInt();
    int y_step_count = ui->autoAcqYStepCountLineEdit->text().toInt();
    float step_size = ui->autoAcqStepSizeLineEdit->text().toFloat();*/

    //char* command1 = "HexapodMoveIncremental(HEXAPOD,Work,0,-1,0,0,0,0)";
    //char* command2 = "HexapodMoveIncremental(HEXAPOD,Work,1,9,0,0,0,0)";
    
    char command1[200];
    int out_byte = sprintf(command1, 
        "HexapodMoveIncremental(HEXAPOD,Work,0,%s,0,0,0,0)", 
        ui->autoAcqStepSizeXLineEdit->text().toUtf8().constData());
        
    char command2[200];
    out_byte = sprintf(command2, 
        "HexapodMoveIncremental(HEXAPOD,Work,%s,%s,0,0,0,0)", 
        ui->autoAcqStepSizeYLineEdit->text().toUtf8().constData(),
        ui->autoAcqStepReverseLineEdit->text().toUtf8().constData());

    int step_size1 = ui->autoAcqXStepCountLineEdit->text().toInt(); // 7;
    int step_size2 = ui->autoAcqXStepCountLineEdit->text().toInt(); // 9;

    int pico_step_count = 40;

    int move_dir = 1;

    for (int i = 0; i < step_size1; i++) {
        for (int j = 0; j < step_size2; j++) {
            QString identifier = QDateTime::currentDateTime().toString("ddMMyy_hhmmss");
            QDir().mkdir("export/snapshot/series/auto/" + QDateTime::currentDateTime().toString("ddMMyy_hhmmss"));

            for (int k = 0; k < pico_step_count; k++) 
            {
                pico.move(1,move_dir);

                consecutiveSnapshotAuto(identifier,k);
            }

            move_dir *= -1;
            hexa.SendCommand(command1);
        }
        hexa.SendCommand(command2);
    }
}


void Application::hexapodUpHandler() {
    char command[200];
    int out_byte = sprintf(command, 
        "HexapodMoveIncremental(HEXAPOD,Work,0,0,%s,0,0,0)", 
        ui->hexapodStepSizeLineEdit->text().toUtf8().constData());

    hexa.SendCommand(command);
}


void Application::hexapodCWHandler() {
    char command[200];
    int out_byte = sprintf(command, 
        "HexapodMoveIncremental(HEXAPOD,Work,0,0,0,%s,0,0)", 
        ui->hexapodStepSizeLineEdit->text().toUtf8().constData());

    hexa.SendCommand(command);
}


void Application::hexapodCCWHandler() {
    char command[200];
    int out_byte = sprintf(command, 
        "HexapodMoveIncremental(HEXAPOD,Work,0,0,0,-%s,0,0)", 
        ui->hexapodStepSizeLineEdit->text().toUtf8().constData());

    hexa.SendCommand(command);
}



void Application::hexapodDownHandler() {
    char command[200];
    int out_byte = sprintf(command, 
        "HexapodMoveIncremental(HEXAPOD,Work,0,0,-%s,0,0,0)", 
        ui->hexapodStepSizeLineEdit->text().toUtf8().constData());
        
    hexa.SendCommand(command);
}

void Application::getSnapshotHandler()
{
    const QPixmap* pm = ui->imageLabel->pixmap();

    QFile file("export/snapshot/output_" + QDateTime::currentDateTime().toString("ddMMyy_hhmmss") + ".tiff");
    file.open(QIODevice::WriteOnly);
    pm->save(&file, "TIFF");
}


void Application::consecutiveSnapshotAuto(QString series_identifier, int index)
{
    bool isContinuousAcquisitionChecked = ui->continuousAcquisitionCheckBox->isChecked();

    ui->continuousAcquisitionCheckBox->setChecked(false);

    thisMCamImagePtr->doSingleShot(cameraIndex);

    const QPixmap* pm = ui->imageLabel->pixmap();

    QString save_path = QString("export/snapshot/series/auto/%1/%2.tiff").arg(
        series_identifier, 
        QString::number(index));

    QFile file(save_path);
    file.open(QIODevice::WriteOnly);
    pm->save(&file, "TIFF");

    ui->continuousAcquisitionCheckBox->setChecked(isContinuousAcquisitionChecked);
}

void Application::consecutiveSnapshot(QString series_identifier, int index)
{
    bool isContinuousAcquisitionChecked = ui->continuousAcquisitionCheckBox->isChecked();

    ui->continuousAcquisitionCheckBox->setChecked(false);

    thisMCamImagePtr->doSingleShot(cameraIndex);

    const QPixmap* pm = ui->imageLabel->pixmap();

    QString save_path = QString("export/snapshot/series/%1/%2.tiff").arg(
        series_identifier, 
        QString::number(index));

    QFile file(save_path);
    file.open(QIODevice::WriteOnly);
    pm->save(&file, "TIFF");

    ui->continuousAcquisitionCheckBox->setChecked(isContinuousAcquisitionChecked);
}

void Application::testHandler()
{
}

void Application::doNoCamera()
{

        // TODO: Correct this behavior
        ui->connectCameraButton->setStyleSheet("background: green;");
        ui->connectCameraButton->setText("Connect");
}

void Application::saveImageSequence(int image_count)
{
    
    /*long image_size = thisMCamImagePtr->getImageSize();
    unsigned short** imageSequence = new unsigned short*[20];

    for (int i = 0; i < 20; i++) {
        imageSequence[i] = thisMCamImagePtr->queryImageData(cameraIndex);
        usleep(200);
    }
    
    for (int i = 0; i < 20; i++) {
        std::stringstream ss;
        ss << "export/hologram/" << i << ".txt";

        std::ofstream image_output_file;
        image_output_file.open (ss.str());

        for (int j = 0; j < 2000; j++) {
            image_output_file << imageSequence[i][j] << ",";
        }
        image_output_file.close();
    }*/

    long image_size = thisMCamImagePtr->getImageSize(cameraIndex);
    QImage** imageSequence = new QImage*[image_count];

    for (int i = 0; i < image_count; i++) {
        imageSequence[i] = thisMCamImagePtr->queryQImage(cameraIndex);
        usleep(100);
    }
    
    for (int i = 0; i < image_count; i++) {
        std::stringstream ss;
        ss << "export/hologram/" << i << ".png";

        imageSequence[i]->save(QString::fromStdString(ss.str()));
    }

    delete imageSequence;
}

void Application::getImageHandler()
{
    thisMCamImagePtr->doSingleShot(cameraIndex);

    updateActions();
    updateTrigger();
}

void Application::setExposureHandler()
{
    long exposureTime = 0;
    long result = NOERR;
    long minE,maxE,incE;
    long currentExposureUnit = 1;

    QString exposure_string = ui->exposureLineEdit->text();
    long exp_val = exposure_string.toLong();

    /*if (exp_val < 100) {
        exp_val = 100;
        ui->exposureLabel->setText("100");
    } else if (exp_val > 100000) {
        exp_val = 100000;
        ui->exposureLabel->setText("100000");
    }*/

    currentExposureValue = exp_val;

    McammGetExposureRange(cameraIndex, &minE, &maxE, &incE);
    if (currentExposureValue * currentExposureUnit < minE)
      currentExposureValue = minE;
    if (currentExposureValue * currentExposureUnit > maxE)
      currentExposureValue = maxE / currentExposureUnit;

    ui->exposureLineEdit->setText(QString::number(currentExposureValue));

    McammSetExposure(cameraIndex, currentExposureValue * currentExposureUnit);
    result = McammGetCurrentExposure(cameraIndex, &exposureTime);
}

void Application::continuousAcquisitionToggled(bool enabled)
{
    long increment = 0;

    if (enabled == thisMCamImagePtr->isContShotRunning())
        return;
    
    if (enabled) {
        McammEnableMultiShot(cameraIndex, false, 1);
        thisMCamImagePtr->setMultiShot(0);
    } else {
        // McammEnableMultiShot(cameraIndex, false, 1);
        // thisMCamImagePtr->setMultiShot(0);
    }

    McammGetCurrentImageNumberIncrement(cameraIndex, &increment);

    long result = thisMCamImagePtr->doContinuousShot(cameraIndex, enabled);

    if ((result != NOERR) && enabled) // stop always possible
        return; // start did not work
}

void Application::picoIncMoveHandler() 
{
    int snapshot_count = 2;
    int step_count = ui->picoStepLineEdit->text().toInt();

    int step_interval = ui->stepIntervalLineEdit->text().toInt();

    if (ui->syncedSnapshotCheckBox->isChecked())
    {
        QString identifier = QDateTime::currentDateTime().toString("ddMMyy_hhmmss");
        QDir().mkdir("export/snapshot/series/" + QDateTime::currentDateTime().toString("ddMMyy_hhmmss"));

        for (int i = 0; i < step_count; i++) 
        {
            pico.move(1,1);

            usleep(100000);

            if (i % step_interval == 0) {
                for (int j = 0; j < snapshot_count; j++) {
                    consecutiveSnapshot(identifier, i * snapshot_count + j);
                }
            }
            
        }
    }
    else
    {
        printf("Step count: %d\n", step_count);
        if (step_count > 0) {
            pico.move(step_count,1);
        } else {
            pico.move(-step_count,-1);
        }
    }
    

}

void Application::picoDecMoveHandler()
{
    
    int step_count = ui->picoStepLineEdit->text().toInt();

    if (ui->syncedSnapshotCheckBox->isChecked())
    {
        QString identifier = QDateTime::currentDateTime().toString("ddMMyy_hhmmss");
        QDir().mkdir("export/snapshot/series/" + QDateTime::currentDateTime().toString("ddMMyy_hhmmss"));

        for (int i = 0; i < step_count; i++) 
        {
            pico.move(1,-1);

            consecutiveSnapshot(identifier,i);
        }
    }
    else
    {
        pico.move(step_count,-1);
    }
    

}

void Application::picoSetFreqHandler() {
    int frequency = ui->picoFrequencyLineEdit->text().toInt();

    pico.setFrequency(frequency);
}

void Application::picoDecHandler() {
    pico.moveIndefinitely(1);
}

void Application::picoIncHandler() {
    pico.moveIndefinitely(-1);
}

void Application::picoStopHandler() {
    pico.stop();
}
#pragma endregion




MCamCameraIF *Application::getCameraIF()
{
    return thisCameraIFPtr;
}

Ui::Application *Application::getUi()
{
    return ui;
}

int Application::showMessageBox(QString message)
{
    msgBox.setText(message);
    msgBox.setWindowModality(Qt::WindowModal);
    msgBox.show();
    return 0;
}

int Application::dismissMessageBox()
{
    msgBox.close();
    return 0;
}

// GUI callback
void Application::loadSettings()
{
    doLoadSettings();
}

void Application::doLoadSettings()
{
    loadSettingsPending = true;
    handleResetColorButton();
    thisCameraIFPtr->loadMcamFileProperties();

    cout << "Camera index: " << cameraIndex << endl;

    if (cameraIndex >= 0)
    {

        thisCameraIFPtr->setCameraDefaults(cameraIndex);
        updateCameraGUIParamter(cameraIndex); // values from camera
    }



    // property unit in us
    currentExposureValue = thisCameraIFPtr->getMcamPropertyPtr()->exposureTime / currentExposureUnit;
    loadSettingsPending = false;
}

int Application::selectCamera(long cameraIndex)
{
    MCAM_LOG_INIT("Application::selectCamera")
    long result = NOERR;
    long index = 0;
    long binning = 1;
    bool right = false;
    bool bottom = false;
    RECT rcSize;
    // update UI
    this->cameraIndex = cameraIndex;
    MCAM_LOGF_INFO("selected cameraIndex=%ld", cameraIndex);


    // TODO [0]: Correct this behavior
    ui->connectCameraButton->setStyleSheet("background: red;");
    ui->connectCameraButton->setText("Disconnect");

    result = McammGetCurrentPixelClock(cameraIndex, &index);
    result = McammGetCurrentFrameSize(cameraIndex, &rcSize);
    result = McammGetCurrentBinning(cameraIndex, &binning);
    result = McammCurrentUsedSensorTaps(cameraIndex, &right, &bottom);

    if (result == NOERR)
    {
        int index = 0;
        if (right)
            index = 1;
        if (right && bottom)
            index = 2;
    }
    handleResetColorButton();

    // set default sensor temperature (cooling)
    McammResetSensorTemperature(cameraIndex);

    

    return this->cameraIndex;
}

long Application::getCameraIndex()
{
    return cameraIndex;
}

bool Application::displayImage(unsigned short *imageData,
                               long sizeInPixel,
                               int tindex)
{
    return thisMCamImagePtr->executeDisplayImage(imageData, sizeInPixel, tindex);
}

MCamImage *Application::getMcamImagePtr()
{
    return thisMCamImagePtr;
}

// load and display an image from file system
void Application::open()
{
    MCAM_LOG_INIT("Application::open")
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), QDir::currentPath());

    if (!fileName.isEmpty())
    {
        QImage *image = new QImage(fileName);
        if (image->isNull())
        {
            QMessageBox::information(this, tr("Image Viewer"), tr("Cannot load %1.").arg(fileName));
            return;
        }

        //int r = thisMCamImagePtr->setImage(image);

        ui->imageLabel->setPixmap(QPixmap::fromImage(*image));

        /*if (r)
        {
            scaleFactor = 1.0;
            updateActions();
        }*/
    }
    else
        MCAM_LOGF_ERROR("no file name specified");
}

// store image to file system
void Application::save()
{
    QString filter = "*.png;; *.xpm;; *.jpg;; *.jpeg;; *.bmp;; *.tif";
    QString fileName = QFileDialog::getSaveFileName(NULL, tr("Save file"), "MCamImage.tif", filter);
    if (!fileName.isNull() && !fileName.isEmpty())
    {
        QString suffix = QFileInfo(fileName).suffix();
        if (filter.contains(suffix))
        {
            if (ui->imageLabel->pixmap() != NULL)
            {
                ui->imageLabel->pixmap()->save(fileName);
            }
        }
        else
        {
            QMessageBox::warning(this, tr("Unsupported Format"), tr("<p>Please select a supported format from file selectors list.</p>"));
        }
    }
}

void Application::exit()
{
    MCAM_LOG_INIT("Application::exit")
    MCAM_LOGF_STATUS("mcam exit called");
    if (thisMCamImagePtr->isContShotRunning())
    {
        continuousShotStartStop(false);
    }
    thisMCamImagePtr->deInit();
    thisCameraIFPtr->deInit();
    QApplication::exit();
}

void Application::closeEvent(QCloseEvent *bar)
{
    exit();
}

void Application::doLinGainImage(bool enabled)
{
    thisMCamImagePtr->setHighGain(enabled);
}

void Application::zoomIn()
{
    scaleImage(1.25);
}

void Application::zoomOut()
{
    scaleImage(0.8);
}

void Application::normalSize()
{
    ui->imageLabel->adjustSize();
    scaleFactor = 1.0;
}

void Application::fitToWindow()
{
    bool fitToWindow = ui->actionFitToWindow->isChecked();
    ui->scrollArea->setWidgetResizable(fitToWindow);
    if (!fitToWindow)
    {
        normalSize();
    }
    updateActions();
}

void Application::editProperties()
{
    if (propertyDialog == NULL)
        propertyDialog = new EditProperties((Ui::Application *)this);
    propertyDialog->exec();
}

void Application::about()
{
    QMessageBox::about(this, tr(ABOUT_VERSION),
                       tr(
                           "<p>MCam is a diagnostic program for Zeiss Axiocam USB 3.0 cameras</p>\n\
<p>MCam uses the 'Qt Library' according to the LGPL 2.1<br>(GNU Lesser General Public License Version 2.1)<br>\
See also the included license text file: 'lgpl-2.1.txt'</p>"));
}

void Application::updateActions()
{
    /*
    ui->actionZoomIn->setEnabled(!ui->actionFitToWindow->isChecked());
    ui->actionZoomOut->setEnabled(!ui->actionFitToWindow->isChecked());
    ui->actionNormalSize->setEnabled(!ui->actionFitToWindow->isChecked());
    ui->actionSave->setEnabled(ui->imageLabel->pixmap() != NULL);
    */
}

// public
void Application::doUpdateDevices()
{
    MCAM_LOG_INIT("Application::doUpdateDevices")
    long activeCameraIndex = thisMCamImagePtr->getActiveCameraIndex();

    updateDevicesMenu();
    updateDevicesComboBox();

    // try to stop / restart ContShot
    bool running = thisMCamImagePtr->isContShotRunning();
    bool initialized = false;

    if (activeCameraIndex >= 0)
    {
        initialized = thisCameraIFPtr->isCameraInitialized(activeCameraIndex);
        MCAM_LOGF_INFO("running=%d activeCameraIndex=%d isCameraInitialized=%d", running, activeCameraIndex, initialized);
        if ((!initialized) || (activeCameraIndex != cameraIndex))
        {
            if (running)
            {
                // camera not active or other camera was selected -> stop cont shot
                MCAM_LOGF_INFO("stop cont shot for cameraIndex=%d", activeCameraIndex);
                doContinuousShot(false);
                cameraIndexActiveContShotRestart = activeCameraIndex;
            }
        }
        else
        {
            // not running
            if (initialized)
            {
                // camera active -> need restart?
                if (cameraIndexActiveContShotRestart >= 0)
                {
                    MCAM_LOGF_INFO("restart cont shot for cameraIndexActiveContShotRestart=%d", cameraIndexActiveContShotRestart);

                    doContinuousShot(true);
                    cameraIndexActiveContShotRestart = -1;
                }
            }
        }
    }
    if (thisCameraIFPtr->getNumberOfCameras() > 0)
        setBusyLock(false);
    else
        setBusyLock(true);
}

// maintain device menu
void Application::updateDevicesMenu()
{
    long result = NOERR;
    static bool firstStart = true;
    QAction *actionDevice;

    // remove all camera entries
    QList<QAction *> actionsDevice = ui->menuDevice->actions();
    for (int i = 0; i < actionsDevice.size(); ++i)
    {
        actionDevice = actionsDevice.at(i);
        if (!actionDevice->isSeparator())
        {
            ui->menuDevice->removeAction(actionDevice);
            ui->actionGroupDevices->removeAction(actionDevice);
        }
    }
    long availableCameras = 0;
    // add new entries
    for (int i = 0; i < MCAM_MAX_NO_OF_CAMERAS; ++i)
    {
        if (thisCameraIFPtr->isCameraInitialized(i))
        {
            char buffer[1024];
            availableCameras++;
            thisCameraIFPtr->getDeviceString(i, buffer);
            actionDevice = ui->menuDevice->addAction(QString(buffer));
            actionDevice->setCheckable(true);
            actionDevice->setProperty("cameraIndex", i);
            ui->actionGroupDevices->addAction(actionDevice);
            connect(actionDevice, SIGNAL(changed()), this, SLOT(updateCameraIndex()));

            if (firstStart || cameraIndex < 0)
            {
                // use 1st camera in list
                firstStart = false;
                actionDevice->setChecked(true);
                cameraIndex = i;
            }
            if (i == cameraIndex && result == NOERR)
                actionDevice->setChecked(true);
            updateCameraGUIParamter(cameraIndex);
        }
    }

    if (availableCameras == 0)
    {
        if (!ui->menuDevice->actions().contains(ui->actionNoDevice))
        {
            ui->actionGroupDevices->addAction(ui->actionNoDevice);
            cameraIndex = -1;
        }
    }
    firstStart = false;
}
// update the entries in the devices combo box
void Application::updateDevicesComboBox()
{
    long result = NOERR;
    int comboIndex = 0;
    for (int i = 0; i < MCAM_MAX_NO_OF_CAMERAS; ++i)
        cameraComboIndexMapping[i] = -1;

    for (int i = 0; i < MCAM_MAX_NO_OF_CAMERAS; ++i)
    {
        if (thisCameraIFPtr->isCameraInitialized(i))
        {
            char buffer[1024];
            thisCameraIFPtr->getDeviceString(i, buffer);
            cameraComboIndexMapping[comboIndex++] = i;
        }
    }
}

// GUI call
// Camera was selected combo box
void Application::cameraSelectedComboBox(int index)
{
    MCAM_LOG_INIT("Application::cameraSelectedComboBox")
    if (index >= 0 && index < MCAM_MAX_NO_OF_CAMERAS)
    {
        MCAM_LOGF_INFO("cameraSelectedComboBox index=%d -> cameraIndex = %d", index, cameraComboIndexMapping[index]);
        if (cameraComboIndexMapping[index] >= 0)
        {
            if (cameraComboIndexMapping[index] != cameraIndex)
            {
                if (cameraIndex >= 0)
                    cameraIndexActiveContShotRestart = -1; // other camera
                // another camera was selected (no connect / disconnect)
                contShotRestartPending = thisMCamImagePtr->isContShotRunning();
                if (contShotRestartPending)
                    doContinuousShot(false);
                cameraIndex = cameraComboIndexMapping[index];
                // inform image class --> callback -->cameraSelected()
                thisMCamImagePtr->selectCamera(cameraIndex);
                updateCameraGUIParamter(cameraIndex);
                updateDevicesMenu();
            }
        }
    }
}

// GUI menu selection
// called if a camera was selected in camera menu or camera was added
// switch current camera to camera with selected index
void Application::updateCameraIndex()
{
    MCAM_LOG_INIT("Application::updateCameraIndex")
    long result = NOERR;
    QAction *qa = ui->actionGroupDevices->checkedAction();
    if (qa == NULL)
        return;
    int actionDeviceIndex = qa->property("cameraIndex").toInt(); // selected camera
    MCAM_LOGF_INFO("updateCameraIndex called actionDeviceIndex=%ld current=%ld", actionDeviceIndex, cameraIndex);

    if (actionDeviceIndex != cameraIndex && actionDeviceIndex >= 0)
    {
        if (cameraIndex >= 0)
            cameraIndexActiveContShotRestart = -1; // other camera

        // another camera was selected (no connect / disconnect)
        contShotRestartPending = thisMCamImagePtr->isContShotRunning();
        if (contShotRestartPending)
            doContinuousShot(false); // stop
        cameraIndex = actionDeviceIndex;
        MCAM_LOGF_INFO("selectCamera cameraIndex=%ld", cameraIndex);

        // inform image class --> callback -->cameraSelected()
        thisMCamImagePtr->selectCamera(cameraIndex);
        updateCameraGUIParamter(cameraIndex);

        // update combo box
        int comboIndex = -1;
        for (int i = 0; i < MCAM_MAX_NO_OF_CAMERAS; ++i)
        {
            if (cameraComboIndexMapping[i] == cameraIndex)
            {
                comboIndex = i;
                break;
            }
        }
    }
}

// called via signal from McamImage if selection of new camera was completed
void Application::cameraSelected(long cameraIndex)
{
    MCAM_LOG_INIT("Application::cameraSelected")

    MCAM_LOGF_INFO("Camera cameraIndex=%ld", cameraIndex);
    if (contShotRestartPending)
    {
        contShotRestartPending = false;
        doContinuousShot(true);
    }
}

void Application::startStressTest()
{
    cameraIndexActiveContShotRestart = -1;
    thisMCamTestPtr->startStressTest();
}

long Application::singleShot()
{
    cameraIndexActiveContShotRestart = -1;
    return thisMCamImagePtr->doSingleShot(cameraIndex);
}

// GUI menu callback
void Application::doSingleShot()
{
    thisMCamImagePtr->doSingleShot(cameraIndex);
    updateActions();
    updateTrigger();
}

// public
long Application::continuousShotStartStop(bool start, bool parmEnableMultiShot, long parmImages)
{
    long result = NOERR, result2 = NOERR;
    MCAM_LOG_INIT("Application::continuousShotStartStop")
    // check if MultiShot is requested
    if (parmEnableMultiShot)
    {
        BOOL hwTriggerEnabled = false;
        result = McammIsHardwareTriggerEnabled(cameraIndex, &hwTriggerEnabled);
        if (result == NOERR && (!hwTriggerEnabled))
            result = McammEnableMultiShot(cameraIndex, true, parmImages);
        if (result != NOERR)
        {
            MCAM_LOGF_ERROR("enable McammEnableMultiShot failed: images=%ld", multiShotImages);
            multiShotImages = 1;
            multiShotEnabled = false;
        }
        else
        {
            multiShotImages = parmImages;
            multiShotEnabled = parmEnableMultiShot;
            thisMCamImagePtr->setMultiShot(multiShotImages);
        }
    }
    else
    {
        multiShotImages = 1;
        multiShotEnabled = false;
        long result = McammEnableMultiShot(cameraIndex, false, 1);
        if (result != NOERR)
            MCAM_LOGF_ERROR("disable McammEnableMultiShot failed, result=%ld", result);
        thisMCamImagePtr->setMultiShot(0);
    }
    result2 = thisMCamImagePtr->doContinuousShot(cameraIndex, start);
    if (result == NOERR)
        result = result2;
    MCAM_LOGF_INFO("start=%d enableMultiShot=%d images=%d result=%d", start, parmEnableMultiShot, parmImages, result);
    return result;
}

long Application::continuousShotStartStop(bool start)
{
    return continuousShotStartStop(start, false, 1);
    //return thisMCamImagePtr->doContinuousShot(cameraIndex, start);
}

void Application::handleContShotButton()
{
    MCAM_LOG_INIT("Application::handleContShotButton")
    cameraIndexActiveContShotRestart = -1;
    MCAM_LOGF_INFO("ContShotButton pressed, running=%d", thisMCamImagePtr->isContShotRunning());
    if (thisMCamImagePtr->isContShotRunning())
    {
        doContinuousShot(false);
    }
    else
    {
        doContinuousShot(true);
        updateActions();
    }
}
void Application::doContinuousShot(bool start)
{
    doContinuousShot(start, false, 1);
}

// GUI callback
// also called on MultiShot stop
void Application::doContinuousShot(bool start, bool enableMultiShot, long mutliShotImages)
{
    MCAM_LOG_INIT("Application::doContinuousShot")
    long increment = 0;

    MCAM_LOGF_INFO("start=%d running=%d, multiShotEnabled=%d", start, thisMCamImagePtr->isContShotRunning(), multiShotEnabled);
    if (start == thisMCamImagePtr->isContShotRunning())
        return;
    // check if MultiShot is requested
    if (start)
    {
        if (multiShotEnabled)
        {
            BOOL hwTriggerEnabled = false;
            long result = McammIsHardwareTriggerEnabled(cameraIndex, &hwTriggerEnabled);
            printf("doContinuousShot multiShotEnabled, images=%ld\n", multiShotImages);
            if (result == NOERR && (!hwTriggerEnabled))
                long result = McammEnableMultiShot(cameraIndex, true, multiShotImages);
            if (result != NOERR)
            {
                MCAM_LOGF_ERROR("McammEnableMultiShot failed: images=%ld", multiShotImages);
            }
            else
                thisMCamImagePtr->setMultiShot(multiShotImages);
        }
        else
        {
            McammEnableMultiShot(cameraIndex, false, 1);
            thisMCamImagePtr->setMultiShot(0);
        }
    }
    else
    {
        //    	 McammEnableMultiShot(cameraIndex, false, 1);
        //    	 thisMCamImagePtr->setMultiShot(0);
    }

    McammGetCurrentImageNumberIncrement(cameraIndex, &increment);
    MCAM_LOGF_INFO("image increment = %d images, start=%d", increment, start);

    long result = thisMCamImagePtr->doContinuousShot(cameraIndex, start);
    if (result != NOERR)
        MCAM_LOGF_ERROR("cameraIndex=%ld, doContinuousShot failed. start=%d Result=%ld", cameraIndex, start, result);
    if ((result != NOERR) && start) // stop always possible
        return;                     // start did not work

    if (!start)
    {
        McammEnableMultiShot(cameraIndex, false, 1);
        thisMCamImagePtr->setMultiShot(0);
    }

    QAction *actionDevice;
    // find cont shot menu entry
    QList<QAction *> actionsDevice = ui->menuCamera->actions();

    // update menu entry
    for (int i = 0; i < actionsDevice.size(); ++i)
    {
        actionDevice = actionsDevice.at(i);
        if (actionDevice == ui->actionContinuousShot)
        {
            actionDevice->setChecked(start);
        }
    }
    updateTrigger();
    MCAM_LOGF_INFO("start=%d, running=%d, done ok", start, thisMCamImagePtr->isContShotRunning());
}

// GUI menu callback
void Application::doTileAdjustmentOff(bool enabled)
{
    if (enabled)
    {
        McammSetTileAdjustmentMode(cameraIndex, mcammTileAdjustmentOff);
    }
}

// GUI menu callback
void Application::doTileAdjustmentLinear(bool enabled)
{
    if (enabled)
    {
        McammSetTileAdjustmentMode(cameraIndex, mcammTileAdjustmentLinear);
    }
}

// GUI menu callback
void Application::doTileAdjustmentBilinear(bool enabled)
{
    if (enabled)
    {
        //FIXME: this is because the enum in mcam_zei_ex.h is incomplete
        McammSetTileAdjustmentMode(cameraIndex, mcammTileAdjustmentBiLinear);
    }
}

// GUI menu callback
void Application::doLineFlickerSuppressionOff(bool enabled)
{
    if (enabled)
    {
        McammSetLineFlickerSuppressionMode(cameraIndex, mcammLineFlickerSuppressionOff);
    }
}

// GUI menu callback
void Application::doLineFlickerSuppressionLinear(bool enabled)
{
    if (enabled)
    {
        McammSetLineFlickerSuppressionMode(cameraIndex, mcammLineFlickerSuppressionLinear);
    }
}

// GUI menu callback
void Application::doLineFlickerSuppressionBilinear(bool enabled)
{
    if (enabled)
    {
        McammSetLineFlickerSuppressionMode(cameraIndex, mcammLineFlickerSuppressionBiLinear);
    }
}

// GUI menu callback
void Application::calcBlackReference()
{
    MCAM_LOG_INIT("Application::calcBlackReference")
    if (!thisMCamImagePtr->isContShotRunning())
    {
        int result = McammCalculateBlackRefEx(cameraIndex, NULL, NULL);
        if (result != NOERR)
        {
            char msgBuffer[1024];
            sprintf(msgBuffer, "<p>Calcuation of BlackReference failed: Error: '%s' (%d).</p>", MCamCameraIF::mcamGetErrorString(result),
                    result);
            QMessageBox::warning(this, tr("BlackReference Calculation Error"), tr(msgBuffer));
            MCAM_LOGF_ERROR("%s", msgBuffer);
        }
        else
            MCAM_LOGF_INFO("McammCalculateBlackRefEx returned result=%d", result);
    }
    else
    {
        QMessageBox::warning(this, tr("BlackReference Calculation Error"),
                             tr("Cannot calculate black reference: Continuous Shot is running!"));
        MCAM_LOGF_ERROR("Cannot calculate black reference: Continuous Shot currently running!");
    }
}

// GUI menu callback
void Application::doBlackReference(bool enabled)
{
    MCAM_LOG_INIT("Application::doBlackReference")
    int result = McammSetBlackRef(cameraIndex, enabled);
    MCAM_LOGF_INFO("McammSetBlackRef returned result=%d", result);
}

// GUI menu callback
void Application::saveBlackReference()
{
    MCAM_LOG_INIT("Application::saveBlackReference")
    // creating data buffer
    long width, height;
    eMcamScanMode mode;
    int result = McammGetResolutionValues(cameraIndex, 0, &width, &height, &mode);
    if (result == NOERR)
    {
        long blackRefByteSize;
        result = McammGetBlackReferenceDataSize(cameraIndex, &blackRefByteSize);
        if (result == NOERR)
        {
            unsigned short *blackRef = new unsigned short[blackRefByteSize / sizeof(unsigned short)];
            result = McammSaveBlackRef(cameraIndex, blackRef, blackRefByteSize);
            if (result == NOERR)
            {
                QFile file("BlackReference.dat");
                if (file.open(QIODevice::WriteOnly))
                {
                    QDataStream stream(&file);
                    stream.setVersion(QDataStream::Qt_4_6);
                    QByteArray byteArray = QByteArray::fromRawData(reinterpret_cast<const char *>(blackRef), blackRefByteSize);
                    stream << byteArray;
                    file.close();
                    delete blackRef;
                    MCAM_LOGF_INFO("Black reference saved to: '%s", file.fileName().toStdString().c_str());
                }
                else
                {
                    MCAM_LOGF_ERROR("Could not open file to write black reference");
                }
            }
            else
            {
                MCAM_LOGF_ERROR("Could not save black reference. Error= %ld", result);
                delete blackRef;
            }
        }
        else
        {
            MCAM_LOGF_ERROR("Could not get black reference size. Error=%ld", result);
        }
    }
    else
    {
        MCAM_LOGF_ERROR("Could not get resolution values to save black reference. Error=%ld", result);
    }
}

// GUI menu callback
void Application::restoreBlackReference()
{
    MCAM_LOG_INIT("Application::restoreBlackReference")
    // creating data buffer
    long width, height;
    eMcamScanMode mode;
    int result = McammGetResolutionValues(cameraIndex, 0, &width, &height, &mode);
    if (result == NOERR)
    {
        long blackRefByteSize;
        result = McammGetBlackReferenceDataSize(cameraIndex, &blackRefByteSize);
        if (result == NOERR)
        {
            unsigned short *blackRef = new unsigned short[blackRefByteSize / sizeof(unsigned short)];
            QFile file("BlackReference.dat");
            if (file.open(QIODevice::ReadOnly))
            {
                QDataStream stream(&file);
                stream.setVersion(QDataStream::Qt_4_6);
                stream.readRawData(new char[4], 4); // TODO check how to disable stream header
                stream.readRawData(reinterpret_cast<char *>(blackRef), blackRefByteSize);
                file.close();
                result = McammRestoreBlackRef(cameraIndex, blackRef, blackRefByteSize);
                if (result == NOERR)
                {
                    MCAM_LOGF_ERROR("Black reference restored from: '%s'", file.fileName().toStdString().c_str());
                    delete blackRef;
                }
            }
            else
            {
                MCAM_LOGF_ERROR("Could not open file to restore black reference");
                delete blackRef;
            }
        }
        else
        {
            MCAM_LOGF_ERROR("Could not get black reference size. Error=%ld", result);
        }
    }
    else
    {
        MCAM_LOGF_ERROR("Could not get resolution values to restore black reference. Error=%ld", result);
    }
}

// GUI menu callback
void Application::calcWhiteReference()
{
    MCAM_LOG_INIT("Application::calcWhiteReference")
    if (!thisMCamImagePtr->isContShotRunning())
    {
        int result = McammCalculateWhiteRefEx(cameraIndex, NULL, NULL);
        if (result != NOERR)
        {
            char msgBuffer[1024];
            sprintf(msgBuffer, "<p>Calculation of WhiteReference failed: Error: '%s' (%d).</p>", MCamCameraIF::mcamGetErrorString(result),
                    result);
            QMessageBox::warning(this, tr("WhiteReference Calculation Error"), tr(msgBuffer));
            MCAM_LOGF_ERROR("%s", msgBuffer);
        }
    }
    else
    {
        QMessageBox::warning(this, tr("WhiteReference Calculation Error"),
                             tr("Cannot calculate white reference: Continuous Shot is running!"));
        MCAM_LOGF_ERROR("cannot calculate white reference: Continuous Shot is running!");
    }
}

// GUI menu callback
void Application::doWhiteReference(bool enabled)
{
    MCAM_LOG_INIT("Application::doWhiteReference")
    int result = McammSetWhiteRef(cameraIndex, enabled);
    MCAM_LOGF_INFO("McammSetWhiteRef executed: result=%d", result);
}

// GUI menu callback
void Application::saveWhiteReference()
{
    MCAM_LOG_INIT("Application::saveWhiteReference")
    // creating data buffer
    long width, height;
    eMcamScanMode mode;
    int result = McammGetResolutionValues(cameraIndex, 0, &width, &height, &mode);
    if (result == NOERR)
    {
        long whiteRefByteSize;
        result = McammGetWhiteReferenceDataSize(cameraIndex, &whiteRefByteSize);
        if (result == NOERR)
        {
            short *whiteRef = new short[whiteRefByteSize / sizeof(short)];
            result = McammGetWhiteTable(cameraIndex, whiteRef);
            if (result == NOERR)
            {
                QFile file("WhiteReference.dat");
                if (file.open(QIODevice::WriteOnly))
                {
                    QDataStream stream(&file);
                    stream.setVersion(QDataStream::Qt_4_6);
                    QByteArray byteArray = QByteArray::fromRawData(reinterpret_cast<const char *>(whiteRef), whiteRefByteSize);
                    stream << byteArray;
                    file.close();
                    delete whiteRef;
                    MCAM_LOGF_INFO("White reference saved to: '%s'", file.fileName().toStdString().c_str());
                }
                else
                {
                    MCAM_LOGF_ERROR("Could not open file to write white reference");
                    delete whiteRef;
                }
            }
            else
            {
                MCAM_LOGF_ERROR("Could not save white reference. Error=%ld", result);
                delete whiteRef;
            }
        }
        else
        {
            MCAM_LOGF_ERROR("Could not get white reference size. Error=%ld", result);
        }
    }
    else
    {
        MCAM_LOGF_ERROR("Could not get resolution values to save white reference. Error=%ld", result);
    }
}

// GUI menu callback
void Application::restoreWhiteReference()
{
    MCAM_LOG_INIT("Application::restoreWhiteReference")
    // creating data buffer
    long width, height;
    eMcamScanMode mode;
    int result = McammGetResolutionValues(cameraIndex, 0, &width, &height, &mode);
    if (result == NOERR)
    {
        long whiteRefByteSize;
        result = McammGetWhiteReferenceDataSize(cameraIndex, &whiteRefByteSize);
        if (result == NOERR)
        {
            short *whiteRef = new short[whiteRefByteSize / sizeof(short)];
            QFile file("WhiteReference.dat");
            if (file.open(QIODevice::ReadOnly))
            {
                QDataStream stream(&file);
                stream.setVersion(QDataStream::Qt_4_6);
                stream.readRawData(new char[4], 4); // TODO check how to disable stream header
                stream.readRawData(reinterpret_cast<char *>(whiteRef), whiteRefByteSize);
                file.close();
                result = McammSetWhiteTable(cameraIndex, whiteRef);
                if (result == NOERR)
                {
                    MCAM_LOGF_INFO("White reference restored from:'%s'", file.fileName().toStdString().c_str());
                }
                delete whiteRef;
            }
            else
            {
                MCAM_LOGF_ERROR("Could not open file to restore white reference.");
                delete whiteRef;
            }
        }
        else
        {
            MCAM_LOGF_ERROR("Could not get white reference size. Error=", result);
        }
    }
    else
    {
        MCAM_LOGF_ERROR("Could not get resolution values to restore white reference. Error=%ld", result);
    }
}

// GUI menu callback
void Application::scaleImage(double factor)
{
    Q_ASSERT(ui->imageLabel->pixmap());
    scaleFactor *= factor;
    ui->imageLabel->resize(scaleFactor * ui->imageLabel->pixmap()->size());

    adjustScrollBar(ui->scrollArea->horizontalScrollBar(), factor);
    adjustScrollBar(ui->scrollArea->verticalScrollBar(), factor);

    ui->actionZoomIn->setEnabled(scaleFactor < 3.0);
    ui->actionZoomOut->setEnabled(scaleFactor > 0.333);
}

void Application::adjustScrollBar(QScrollBar *scrollBar, double factor)
{
    scrollBar->setValue(int(factor * scrollBar->value() + ((factor - 1) * scrollBar->pageStep() / 2)));
}

// GUI callback
void Application::exposureTimeTimeUnitSelectedComboBox(int value)
{
    //printf("exposureTimeTimeUnitSelectedComboBox = %d currentExposureUnit=%d currentExposureValue=%ld\n",
    //      value, currentExposureUnit, currentExposureValue);
    if (value == 0)
    {
        if (currentExposureUnit == 1000)
            currentExposureValue *= 1000;
        else if (currentExposureUnit == 1000000)
            currentExposureValue *= 1000000;
        currentExposureUnit = 1;
    }
    else if (value == 1)
    {
        if (currentExposureUnit == 1)
            currentExposureValue /= 1000;
        if (currentExposureUnit == 1000000)
            currentExposureValue *= 1000;
        currentExposureUnit = 1000;
    }
    else if (value == 2)
    {
        if (currentExposureUnit == 1)
            currentExposureValue /= 1000000;
        if (currentExposureUnit == 1000)
            currentExposureValue /= 1000;
        currentExposureUnit = 1000000;
    }
    //printf("NEW currentExposureUnit=%d currentExposureValue=%ld\n",
    //        currentExposureUnit, currentExposureValue);
    updateCameraGUIParamter(cameraIndex);
}

// GUI callback
void Application::sliderExposureChanged(int value)
{
}

// GUI callback
void Application::spinBoxValueChanged(int value)
{ // 1 ... 100000
    long exposureTime = 0;
    long sliderValue = log10((double)value) / log10(SLIDER_LOG_BASE) + 0.5;
    long result = NOERR;
    long minE, maxE, incE;
    currentExposureValue = value;
    McammGetExposureRange(cameraIndex, &minE, &maxE, &incE);
    if (currentExposureValue * currentExposureUnit < minE)
        currentExposureValue = minE;
    if (currentExposureValue * currentExposureUnit > maxE)
        currentExposureValue = maxE / currentExposureUnit;

    McammSetExposure(cameraIndex, currentExposureValue * currentExposureUnit);
    result = McammGetCurrentExposure(cameraIndex, &exposureTime);
    if (result == NOERR)
    {
        currentExposureValue = exposureTime / currentExposureUnit;
    }
    updateCompressionMode();
}

// GUI callback
void Application::redColorChanged(int value)
{
    double red, green, blue;

    thisCameraIFPtr->getWhitePoint(&red, &green, &blue);
    red = value + 1;

    if (!loadSettingsPending)
    {
        thisCameraIFPtr->setWhitePoint(red, green, blue);
        thisCameraIFPtr->setWhiteBalance(cameraIndex, red, green, blue);
    }
}

// GUI callback
void Application::greenColorChanged(int value)
{
    double red, green, blue;
    thisCameraIFPtr->getWhitePoint(&red, &green, &blue);
    green = value + 1;
    if (!loadSettingsPending)
    {
        thisCameraIFPtr->setWhitePoint(red, green, blue);
        thisCameraIFPtr->setWhiteBalance(cameraIndex, red, green, blue);
    }
}

// GUI callback
void Application::blueColorChanged(int value)
{
    double red, green, blue;
    thisCameraIFPtr->getWhitePoint(&red, &green, &blue);
    blue = value + 1;

    if (!loadSettingsPending)
    {
        thisCameraIFPtr->setWhitePoint(red, green, blue);
        thisCameraIFPtr->setWhiteBalance(cameraIndex, red, green, blue);
    }
}

// reset to program start (mcam.properties) default
// GUI callback
void Application::handleResetColorButton()
{
    double red, green, blue;
    if (!loadSettingsPending)
    {
        thisCameraIFPtr->resetWhitePoint();
    }
    thisCameraIFPtr->getWhitePoint(&red, &green, &blue);

    if (!loadSettingsPending)
    {
        thisCameraIFPtr->setWhitePoint(red, green, blue);
        thisCameraIFPtr->setWhiteBalance(cameraIndex, red, green, blue);
    }
}

// reset to camera default
// GUI callback
void Application::handleDefaultColorButton()
{

    double red, green, blue;
    loadSettingsPending = true;

    red = WHITE_POINT_DEFAULT_RED;
    green = WHITE_POINT_DEFAULT_GREEN;
    blue = WHITE_POINT_DEFAULT_BLUE;

    thisCameraIFPtr->setWhitePoint(red, green, blue);
    thisCameraIFPtr->getWhitePoint(&red, &green, &blue);
    thisCameraIFPtr->setWhiteBalance(cameraIndex, red, green, blue);

    loadSettingsPending = false;
}

// only changed transient values in camera
void Application::colorTemperatureChanged(int value)
{
    thisMCamImagePtr->colorTemperatureChanged(cameraIndex, value);
}

// GUI callback
void Application::handleSaveColorButton()
{
    thisCameraIFPtr->saveMcamProperties();
}

void Application::setBusyLock(bool disabled) // true: locked  false: unlocked
{
    bool running = thisMCamImagePtr->isContShotRunning();
    BOOL hasPixelClocks = FALSE;
    BOOL hasMultiplePortModes = FALSE;
    BOOL hasHDR = FALSE;
    BOOL hasHighImageRateMode = FALSE;
    BOOL hasParmPiezoScan = FALSE;
    BOOL hasSubsampling = FALSE;
    BOOL hasAveraging = FALSE;
    BOOL hasHardwareTrigger = FALSE;
    BOOL hasGPIOs = FALSE;
    BOOL swTrigger = FALSE;

    MCammHasParameter(cameraIndex, mcammParmPixelClocks, &hasPixelClocks);
    MCammHasParameter(cameraIndex, mcammParmMultiplePortModes, &hasMultiplePortModes);
    MCammHasParameter(cameraIndex, mcammParmHDR, &hasHDR);
    MCammHasParameter(cameraIndex, mcammParmHighImageRateMode, &hasHighImageRateMode);
    MCammHasParameter(cameraIndex, mcammParmPiezoScan, &hasParmPiezoScan);
    MCammHasParameter(cameraIndex, mcammParmSubSampling, &hasSubsampling);
    MCammHasParameter(cameraIndex, mcammParmAveraging, &hasAveraging);
    MCammHasParameter(cameraIndex, mcammParmSyncHardwareTrigger, &hasHardwareTrigger);
    MCammHasParameter(cameraIndex, mcammParmGPOs, &hasGPIOs);

    McammGetSoftwareTrigger(cameraIndex, &swTrigger);
    ui->menuFile->setEnabled(!disabled);
    ui->menuCamera->setEnabled(!disabled);
    ui->menuImageProcessing->setEnabled(!disabled);
    ui->menuView->setEnabled(!disabled);

    //ui->noDiscardModeCheckBox->setEnabled(!disabled);

    enum ECameraType cameraType = MCAM_CAMERA_UNKNOWN;
    if (thisCameraIFPtr->getCameraType(cameraIndex, &cameraType) == NOERR)
    {
        if (cameraType != MCAM_CAMERA_CMOS || disabled)
            ui->menuLineFlickerSuppression->setEnabled(false);
        else
            ui->menuLineFlickerSuppression->setEnabled(true);
        if (cameraType != MCAM_CAMERA_CCD || disabled)
            ui->menuTileAdjustment->setEnabled(false);
        else
            ui->menuTileAdjustment->setEnabled(true);
    }
    else
    {
        ui->menuLineFlickerSuppression->setEnabled(!disabled);
        ui->menuTileAdjustment->setEnabled(!disabled);
    }

    bool sqrt = false;
}

void Application::updateTransferRate(QString rateStr)
{
}

// for auto stop /multishot
// will be called if all images of a multishot have been arrived
void Application::stopContShot()
{
    MCAM_LOG_INIT("Application::stopContShot")
    if (thisMCamImagePtr->isContShotRunning())
    {
        MCAM_LOGF_INFO("called - all images arrived");
        doContinuousShot(false);
        MCAM_LOGF_INFO("doContinuousShot - stopped");
        thisMCamTestPtr->multiShotCompleted();
    }
    else
    {
        MCAM_LOGF_INFO("ContShotRunning not running - extra images");
    }
}

void Application::limitImagesChecked(bool enabled)
{
}

void Application::multiShotSpinBox(int value)
{
    multiShotImages = value;
}

void Application::contShotStart(bool start)
{
    BOOL hasPixelClocks = FALSE;
    BOOL hasHDR = FALSE;
    BOOL hasHighImageRateMode = FALSE;
    BOOL hasParmPiezoScan = FALSE;
    BOOL hasSubsampling = FALSE;
    BOOL hasHardwareTrigger = FALSE;
    BOOL hasGPIOs = FALSE;
    BOOL swTrigger = FALSE;

    MCammHasParameter(cameraIndex, mcammParmPixelClocks, &hasPixelClocks);
    MCammHasParameter(cameraIndex, mcammParmHDR, &hasHDR);
    MCammHasParameter(cameraIndex, mcammParmHighImageRateMode, &hasHighImageRateMode);
    MCammHasParameter(cameraIndex, mcammParmPiezoScan, &hasParmPiezoScan);
    MCammHasParameter(cameraIndex, mcammParmSubSampling, &hasSubsampling);
    MCammHasParameter(cameraIndex, mcammParmSyncHardwareTrigger, &hasHardwareTrigger);
    MCammHasParameter(cameraIndex, mcammParmGPOs, &hasGPIOs);

    McammGetSoftwareTrigger(cameraIndex, &swTrigger);
}

// GUI callback
void Application::pixelClockSelected(int index)
{
    MCAM_LOG_INIT("Application::pixelClockSelected")
    long currentIndex = 0;
    long numberOfPixelClocks = 1;
    long result = NOERR;

    MCAM_LOGF_INFO("changed pixel clock to index=%d", index);
    result = McammGetCurrentPixelClock(cameraIndex, &currentIndex);
    MCAM_LOGF_INFO("current pixel clock index=%d", currentIndex);
    // change pixel clock if necessary
    if (result == NOERR && currentIndex != index)
    {
        result = McammGetNumberOfPixelClocks(cameraIndex, &numberOfPixelClocks);

        if (result == NOERR && index >= 0 && numberOfPixelClocks > 1)
        {
            long result = McammSetPixelClock(cameraIndex, index);
            if (result != NOERR)
                MCAM_LOGF_ERROR("failed to set pixel clock to index=%d", index);
        }
    }
    result = McammGetCurrentPixelClock(cameraIndex, &currentIndex);
}

// GUI callback
void Application::binningSelected(int index)
{
    MCAM_LOG_INIT("Application::binningSelected")
    long currentIndex = 0;
    RECT rcSize;

    MCAM_LOGF_INFO("changed binning to index=%d", index);
    long result = McammSetBinning(cameraIndex, index + 1);
    if (result != NOERR)
    {
        MCAM_LOGF_ERROR("failed to set binning to index=%d", index);
    }
    result = McammGetCurrentBinning(cameraIndex, &currentIndex);
    if (result == NOERR)
    {
        result = McammGetCurrentFrameSize(cameraIndex, &rcSize);
    }
    else
        MCAM_LOGF_ERROR("failed to get current binning result=%ld", result);
    updateCompressionMode();
}

// GUI callback
void Application::portsSelected(int index)
{
    MCAM_LOG_INIT("Application::portsSelected")
    long currentIndex = 0;
    MCAM_LOGF_INFO("changed port to index=%d", index);
    bool right = index > 0;
    bool bottom = index > 1;
    long result = McammUseSensorTaps(cameraIndex, right, bottom);
    if (result != NOERR)
        MCAM_LOGF_ERROR("failed to set taps right=%d bottom=%d, result=%ld", right, bottom, result);
    result = McammCurrentUsedSensorTaps(cameraIndex, &right, &bottom);
    if (result == NOERR)
    {
        MCAM_LOGF_INFO("current Taps right=%d bottom=%d", right, bottom);
        if (right)
            currentIndex = 1;
        if (bottom)
            currentIndex = 2;
    }
}

// GUI callback
void Application::handleFullROIButton()
{
}

// GUI callback
void Application::handleApplyROIButton()
{
    MCAM_LOG_INIT("Application::handleApplyROIButton")
    RECT rcSize;
    RECT rcSizeValidate;
    long result = NOERR;
    long subSampling;
    long binning;

    result = McammGetCurrentBinning(cameraIndex, &binning);
    result = MCammGetCurrentSubsampling(cameraIndex, &subSampling);
    rcSizeValidate = rcSize;

    // test McammValidateFrameSizeEx
    result = McammValidateFrameSizeEx(cameraIndex, &rcSizeValidate, binning, subSampling);
    if (result != NOERR)
        MCAM_LOGF_ERROR("McammValidateFrameSizeEx, result=%ld", result);
    else
    {
        result = McammSetFrameSize(cameraIndex, &rcSize);
        if (result != NOERR)
            MCAM_LOGF_ERROR("failed to set frame size, result=%ld", result);

        result = McammGetCurrentFrameSize(cameraIndex, &rcSize);
        if (result == NOERR)
        {
            if (rcSizeValidate.bottom != rcSize.bottom ||
                rcSizeValidate.left != rcSize.left ||
                rcSizeValidate.right != rcSize.right ||
                rcSizeValidate.top != rcSize.top)
            {
                MCAM_LOGF_ERROR("McammValidateFrameSizeEx differs: bottom (%d|%d) left (%d|%d) right (%d|%d) top (%d|%d)",
                                rcSizeValidate.bottom, rcSize.bottom, rcSizeValidate.left, rcSize.left,
                                rcSizeValidate.right, rcSize.right, rcSizeValidate.top, rcSize.top);
            }
        }
        handle8BitParms();
        updateCompressionMode();
    }
}

void Application::handle8BitParms()
{
    double startParm = 0;
    double endParm = 0;
    double gammaParm = 0;

    startParm /= 16383;
    endParm /= 16383;

    // printf("startParm=%lf endParm=%lf gamma=%lf\n", startParm, endParm, gammaParm);
    long result = MCammSet8BitOutputParms(cameraIndex, startParm, endParm, gammaParm);
    if (result == NOERR)
    {
        update8BitParms();
    }
}

// GUI callback
void Application::updateCameraGUIParamter(long cameraIndex)
{
    MCAM_LOG_INIT("Application::updateCameraGUIParamter")
    long result = NOERR;
    RECT rcSize;
    long currentIndex = 0;
    bool right = false;
    bool bottom = false;
    long exposureTime = 0;
    long index = 0;
    int currentCount = 0;
    long numberOfPixelClocks = 0;
    int i;
    BOOL hasPixelClocks = FALSE;
    BOOL hasMultiplePortModes = FALSE;

    if (cameraIndex < 0)
        return;

    if (!thisMCamImagePtr->isContShotRunning())
    {
        // update PixelClock combo box

        result = McammGetNumberOfPixelClocks(cameraIndex, &numberOfPixelClocks);

        if (currentCount != numberOfPixelClocks)
        {

            for (i = 0; i < numberOfPixelClocks; i++)
            {
                result = McammSetPixelClock(cameraIndex, i);
                if (result == NOERR)
                {
                    long value = 0;
                    char buffer[1024];
                    result = McammGetPixelClockValue(cameraIndex, i, &value);
                    sprintf(buffer, "%ld MHz", value / 1000000);
                }
            }
        }
    }
    result = McammGetCurrentFrameSize(cameraIndex, &rcSize);

    result = McammCurrentUsedSensorTaps(cameraIndex, &right, &bottom);
    if (result == NOERR)
    {
        if (right)
            currentIndex = 1;
        if (bottom)
            currentIndex = 2;
    }

    MCammHasParameter(cameraIndex, mcammParmMultiplePortModes, &hasMultiplePortModes);

    result = McammGetCurrentExposure(cameraIndex, &exposureTime);
    MCammHasParameter(cameraIndex, mcammParmPixelClocks, &hasPixelClocks);
    result = McammGetCurrentPixelClock(cameraIndex, &index);

    BOOL benable = FALSE;
    result = McammIsHardwareTriggerEnabled(cameraIndex, &benable);

    updateTrigger();
    updateBinning();
    update8BitParms();
    updateGPOGui();
    updateCameraMode();
    updateBpp();
    updateSubsampling();
    updateAveraging();
    updateHighRateModeChecked();
    updateTileAdjustmentSetting();
    updateLineFlickerSuppresionSetting();
    updateBufferChecked();
    updateHDRChecked();
}

void Application::updateTrigger()
{
    long result = NOERR;
    BOOL toEdge = false;
    BOOL debounce = false;
    BOOL binvert = FALSE;

    result = McammGetCurrentHardwareTriggerMode(cameraIndex, &toEdge, &debounce);

    long delay = 0;
    result = McammGetCurrentHardwareTriggerDelay(cameraIndex, &delay);

    result = McammGetCurrentHardwareTriggerPolarity(cameraIndex, &binvert);
}

void Application::updateBinning()
{
    long currentIndex = 0;
    long result = McammGetCurrentBinning(cameraIndex, &currentIndex);
}

// GUI callback from combo box 0: off 1: SW-trigger 2: HW-trigger
void Application::handleTriggerMode(int index)
{
    long result = NOERR;
    BOOL hwTrigger = FALSE;
    MCAM_LOG_INIT("Application::handleTriggerMode")
    MCAM_LOGF_INFO("set trigger to %d", index);

    // 1st switch off
    if (index != 1)
    {
        thisMCamImagePtr->setSoftwareTrigger(cameraIndex, false);
    }
    if (index != 2)
    {
        result = McammEnableHardwareTrigger(cameraIndex, FALSE);
        if (result != NOERR)
            MCAM_LOGF_ERROR("failed to set HardwareTriggerMode, result=%ld", result);
    }
    // now enable
    if (index == 1)
    {
        thisMCamImagePtr->setSoftwareTrigger(cameraIndex, true);
    }
    if (index == 2)
    {
        result = McammEnableHardwareTrigger(cameraIndex, TRUE);
        if (result != NOERR)
            MCAM_LOGF_ERROR("failed to set HardwareTriggerMode, result=%ld", result);
    }

    BOOL benable = FALSE;
    result = McammIsHardwareTriggerEnabled(cameraIndex, &benable);

    BOOL swTrigger = FALSE;
    McammGetSoftwareTrigger(cameraIndex, &swTrigger);
}

bool Application::isTriggerEnabled()
{
    return false;
}

// GUI callback
void Application::negativePolarityChecked(bool enabled)
{
    MCAM_LOG_INIT("Application::negativePolarityChecked")
    BOOL invert = FALSE;

    MCAM_LOGF_INFO("set negativePolarityChecked to %d", enabled);
    if (enabled)
        invert = TRUE;

    long result = McammSetHardwareTriggerPolarity(cameraIndex, invert);
    if (result != NOERR)
    {
        MCAM_LOGF_ERROR("failed to set HardwareTriggerPolarity, result=%ld", result);
    }
    BOOL binvert = FALSE;
    result = McammGetCurrentHardwareTriggerPolarity(cameraIndex, &binvert);
}

void Application::levelTriggerAndDebounceChecked(bool enabled)
{
}

void Application::spinBoxTriggerDelayValueChanged(int value)
{
}

// update GPO GUI
void Application::updateGPOGui()
{
}

// GUI Callback
// select GPO 0 ..2 changed
void Application::gpoIndexSelectedComboBox(int value)
{
    // load settings accordingly
    updateGPOGui();
}

// GUI Callback
void Application::gpoSrcSelectedComboBox(int value)
{
}

void Application::setGPOParameter()
{
}

// GUI Callback
void Application::gpoInvertedChecked(bool enabled)
{
    setGPOParameter();
}

// GUI Callback
void Application::gpoPulseSelectedComboBox(int value)
{
    setGPOParameter();
}

// GUI Callback
void Application::gpoDepaySelectedComboBox(int value)
{
    setGPOParameter();
}

void Application::updateHDRChecked()
{
    //BOOL benable;
    //McammGetHDRMode(cameraIndex, &benable);
}

void Application::HighRateModeChecked(bool enabled)
{
}

void Application::updateHighRateModeChecked()
{
}

void Application::BufferChecked(bool enabled)
{
}

bool Application::isBufferEnabledCurrentCamera()
{
    return cameraBufferEnabled;
}

void Application::updateBufferChecked()
{
}

void Application::updateTileAdjustmentSetting()
{
    MCammTileAdjustmentMode adjMode = mcammTileAdjustmentOff;
    long result = McammGetTileAdjustmentMode(cameraIndex, &adjMode);

    if (result == NOERR)
    {
        switch (adjMode)
        {
        case mcammTileAdjustmentOff:
            ui->actionTileAdjustmentOff->setChecked(true);
            break;
        case mcammTileAdjustmentLinear:
            ui->actionTileAdjustmentLinear->setChecked(true);
            break;
        default:
            break;
        }
    }
}

void Application::updateLineFlickerSuppresionSetting()
{
    MCammLineFlickerSuppressionMode adjMode = mcammLineFlickerSuppressionOff;
    long result = McammGetLineFlickerSuppressionMode(cameraIndex, &adjMode);

    if (result == NOERR)
    {
        switch (adjMode)
        {
        case mcammLineFlickerSuppressionOff:
            ui->actionLineFlickerSuppressionOff->setChecked(true);
            break;
        case mcammLineFlickerSuppressionLinear:
            ui->actionLineFlickerSuppressionLinear->setChecked(true);
            break;
        case mcammLineFlickerSuppressionBiLinear:
            ui->actionLineFlickerSuppressionBilinear->setChecked(true);
            break;
        default:
            break;
        }
    }
}

// called on Combo Box change
void Application::handleCompressionModeChange(int value)
{
}

// called after conditions change
void Application::updateCompressionMode()
{
}

// value 0: mcamScanModeLowQuality
// value 1: mcamScanModePiezodim1
// value 2: mcamScanModePiezodim2
// value 3: mcamScanModePiezodim3
void Application::handleCameraModeChange(int value)
{
    MCAM_LOG_INIT("Application::handleCameraModeChange")
    long result = NOERR;
    int Index = 0;
    if (value < 3)
        Index = value - 1;
    else
        Index = value;
    if (!thisMCamImagePtr->isContShotRunning())
    {
        long currentResolutionIndex = McammGetCurrentResolution(cameraIndex);
        if (currentResolutionIndex != Index)
        {
            result = McammSetResolution(cameraIndex, Index);
            if (result == NOERR)
                MCAM_LOGF_INFO("McammSetResolution, result=%ld", result);
            else
                MCAM_LOGF_ERROR("McammSetResolution, result=%ld", result);
        }
    }
    updateCameraMode();
}

// value 0: 8 bit
// value 1: 12 bit
// value 2: 16 bit
// value 3: 24 bit
// value 4: 36 bit
// value 5: 48 bit
void Application::handleCameraBPPChange(int value)
{
    MCAM_LOG_INIT("Application::handleCameraBPPChange")
    long result = NOERR;
    long bpp = 16;
    switch (value)
    {
    case 0:
        bpp = 8;
        break;
    case 1:
        bpp = 12;
        break;
    case 2:
        bpp = 14;
        break;
    case 3:
        bpp = 24;
        break;
    case 4:
        bpp = 36;
        break;
    case 5:
        bpp = 42;
        break;
    default:
        bpp = 14;
        break;
    }
    result = McammSetBitsPerPixel(cameraIndex, bpp);
    if (result == NOERR)
        MCAM_LOGF_INFO("McammSetBitsPerPixel, result=%ld", result);
    else
        MCAM_LOGF_ERROR("McammSetBitsPerPixel, result=%ld", result);

    updateBpp();
    updateBinning();
}

void Application::sqrt8BitChecked(bool enabled)
{
    handle8BitParms();
}

void Application::updateBpp()
{
    MCAM_LOG_INIT("Application::updateBpp")
    int index = 0;
    long result;
    long bpp = 0;

    result = McammGetCurrentBitsPerPixelEx(cameraIndex, &bpp); // final bpp

    if (result == NOERR)
        switch (bpp)
        {
        case 8:
            index = 0;
            break;
        case 12:
            index = 1;
            break;
        case 14:
            index = 2;
            break;
        case 24:
            index = 3;
            break;
        case 36:
            index = 4;
            break;
        case 42:
            index = 5;
            break;
        default:
            index = 2;
        }
    bool sqrt = false;

    if (index == 0 || index == 3)
        sqrt = true;
    else
        sqrt = false;

    updateBinning();
    updateAveraging();
}

void Application::handleSubsamplingChange(int value)
{
    long result;
    int currentIndex = 0;
    long subSampling = 1;
    BOOL acqRunning;

    if (value == 0)
        subSampling = 1;
    else
        subSampling = 2;

    result = McammIsAcquisitionRunning(cameraIndex, &acqRunning);

    if (!acqRunning)
        result = MCammSetSubsampling(cameraIndex, subSampling);
    if (result == NOERR)
    {
        // read back
        result = MCammGetCurrentSubsampling(cameraIndex, &subSampling);
        updateCameraGUIParamter(cameraIndex);
    }
}

void Application::updateSubsampling()
{
}

void Application::handleAveragingChecked(bool value)
{
    long result;
    BOOL enabled = false;

    result = MCammEnableAveraging(cameraIndex, value);
    if (result == NOERR)
    {
        // read back
        result = McammIsAveragingEnabled(cameraIndex, &enabled);
    }
}

void Application::updateAveraging()
{
    BOOL enabled = false;
    BOOL hasAveraging = false;

    MCammHasAveraging(cameraIndex, &hasAveraging);
}

void Application::update8BitParms()
{
    float startValue = 0;
    float endValue = 1;
    float gammaValue = 0.5;
    long result = MCammGetCurrent8BitOutputParms(cameraIndex, &startValue, &endValue, &gammaValue);
    if (result == NOERR)
    {
        int startValueInt = startValue * 16383;
        int endValueInt = endValue * 16383;
    }
}

// used for IPQuality and non piezo mode
void Application::updateCameraMode()
{
    MCAM_LOG_INIT("Application::updateCameraMode")
    BOOL hasParmPiezoScan = FALSE;
    int resIndex = 0;

    long Index = McammGetCurrentResolution(cameraIndex);
    MCAM_LOGF_DEBUG("McammGetCurrentResolution, Index=%ld", Index);

    if (Index < 3)
        resIndex = Index + 1;
    else if (Index >= 0)
        resIndex = Index;
}

void Application::histogram()
{
    bool isEnabled = ui->actionHistogram->isChecked();
    thisMCamImagePtr->enableHistogram(isEnabled);
}
bool Application::getHeaderVerificationErrorFlag()
{
    return thisMCamImagePtr->getHeaderVerificationErrorFlag();
}

void Application::executeUpdateGui(long cameraIndex)
{
    emit updateGui(cameraIndex);
}