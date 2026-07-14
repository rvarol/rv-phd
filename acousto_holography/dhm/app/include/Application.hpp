/*
 * Application.hpp
 *
 *  Created on:  Oct 21, 2011
 *      Author: ggraf
 *
 * Copyright CCD Videometrie GmbH 2015, All rights reserved.
 */

#ifndef APPLICATION_HPP
#define APPLICATION_HPP

#include "mcam.h"

#include "EditProperties.hpp"
#include "MCamCameraIF.hpp"
#include "MCamImage.hpp"
#include "MCamUtil.hpp"
#include "MCamTest.hpp"
#include "PicomotorController.hpp"
#include "HexapodController.hpp"


#define SLIDER_LOG_BASE 			1.00011513703

#define WHITE_POINT_DEFAULT_RED     192
#define WHITE_POINT_DEFAULT_GREEN   255
#define WHITE_POINT_DEFAULT_BLUE    129



class Application: public QMainWindow
{
    Q_OBJECT

    bool loadSettingsPending;
    long cameraIndex;
    char logPath[MAX_PATH * 2];
    char propertyPath[MAX_PATH * 2];
    EditProperties *propertyDialog;

    void closeEvent(QCloseEvent *bar);

    int output_image_count = 0;

public:
    PicomotorController pico;
    void saveImageSequence(int image_count);

    QMessageBox msgBox;
    MCamCameraIF *thisCameraIFPtr;
    MCamImage *thisMCamImagePtr;
    MCamTest *thisMCamTestPtr;
    int cameraComboIndexMapping[MCAM_MAX_NO_OF_CAMERAS];

    Application(QWidget *parent = 0);
    ~Application();
    void calcLogAndPropertyPath();
    MCamCameraIF* getCameraIF();
    long getCameraIndex();
    void executeUpdateGui(long cameraIndex);
    long singleShot();
    long continuousShotStartStop(bool start);
    long continuousShotStartStop(bool start, bool parmEnableMultiShot, long parmImages);
    Ui::Application *getUi();
    MCamImage *getMcamImagePtr();
    long cameraIndexActiveContShotRestart;
    bool isTriggerEnabled();
    void updateGPOGui();
    void setGPOParameter();
    bool contShotRestartPending;
    int currentExposureUnit;
    bool multiShotEnabled;
    long multiShotImages;

signals:
    void updateGui(long cameraIndex);

private slots:
    void open();
    void save();
    void exit();
    void updateDevicesMenu();
    void updateCameraIndex();
    void updateDevicesComboBox();
    void doSingleShot();
    void multiShotSpinBox(int value);
    void doContinuousShot(bool start, bool enableMultiShot, long mutliShotImages);
    void doContinuousShot(bool start);
    void loadSettings();
    void startStressTest();
  // void setImage(const QImage*);
    void doTileAdjustmentOff(bool enabled);
    void doTileAdjustmentLinear(bool enabled);
    void doTileAdjustmentBilinear(bool enabled);
    void doLineFlickerSuppressionOff(bool enabled);
    void doLineFlickerSuppressionLinear(bool enabled);
    void doLineFlickerSuppressionBilinear(bool enabled);
    void calcBlackReference();
    void doBlackReference(bool enabled);
    void saveBlackReference();
    void restoreBlackReference();
    void calcWhiteReference();
    void doWhiteReference(bool enabled);
    void saveWhiteReference();
    void restoreWhiteReference();
    void doLinGainImage(bool enabled);
    void zoomIn();
    void zoomOut();
    void normalSize();
    void fitToWindow();
    void histogram();
    void editProperties();
    void about();
    void colorTemperatureChanged(int value);
    void sliderExposureChanged(int value);
    void spinBoxValueChanged(int value);
    void redColorChanged(int value);
    void greenColorChanged(int value);
    void blueColorChanged(int value);
    void handleResetColorButton();
    void handleSaveColorButton();
    void handleDefaultColorButton();
    void pixelClockSelected(int);
    void cameraSelectedComboBox(int index);
    void handleCameraModeChange(int value);
    void handleCameraBPPChange(int value);
    void handleSubsamplingChange(int value);
    void binningSelected(int);
    void portsSelected(int);
    void handleFullROIButton();
    void handleApplyROIButton();
    void handleContShotButton();
    void negativePolarityChecked(bool enabled);
    void levelTriggerAndDebounceChecked(bool enabled);
    
    /* NEW FUNCTIONS START */

    void connectCameraHandler();
    void connectPicomotorHandler();
    
    void hexapodInitializeHandler();
    void hexapodHomeHandler();
    void hexapodZeroHandler();
    void autoAcqHandler();
    void hexapodPosUpdateHandler();
    void hexapodWHandler();
    void hexapodAHandler();
    void hexapodSHandler();
    void hexapodDHandler();
    void hexapodUpHandler();
    void hexapodCWHandler();
    void hexapodCCWHandler();
    void hexapodDownHandler();

    void connectHexapodHandler();
    void movePicomotorHandler();
    void getSnapshotHandler();
    void testHandler();
    void getImageHandler();
    void setExposureHandler();
    void continuousAcquisitionToggled(bool enabled);
    void picoIncMoveHandler();
    void picoDecMoveHandler();
    void picoSetFreqHandler();
    void picoDecHandler();
    void picoIncHandler();
    void picoStopHandler();
    /* NEW FUNCTIONS END */

    // gpo
    void spinBoxTriggerDelayValueChanged(int value);
    void gpoIndexSelectedComboBox(int value);
    void gpoSrcSelectedComboBox(int value);
    void gpoInvertedChecked(bool enabled);
    void gpoPulseSelectedComboBox(int value);
    void gpoDepaySelectedComboBox(int value);

    void updateHDRChecked();
    void HighRateModeChecked(bool enabled);
    void exposureTimeTimeUnitSelectedComboBox(int value);
    void handleCompressionModeChange(int value);
    void updateCompressionMode();
    void updateHighRateModeChecked();
    void BufferChecked(bool enabled);
    void updateBufferChecked();
    void updateTrigger();
    void updateBinning();
    void updateCameraMode();
    void updateBpp();
    void updateSubsampling();
    void update8BitParms();
    void sqrt8BitChecked(bool enabled);
    void handle8BitParms();
    void handleAveragingChecked(bool value);


public:
    bool isBufferEnabledCurrentCamera();
    bool getHeaderVerificationErrorFlag();

public slots:
    void setBusyLock(bool enabled);
    void doUpdateDevices();
    int showMessageBox(QString message);
    int dismissMessageBox();
    int selectCamera(long cameraIndex);
    void updateTransferRate(QString rateStr);
    void limitImagesChecked(bool enabled);
    void contShotStart(bool start);
    void handleTriggerMode(int index);
    void updateCameraGUIParamter(long cameraIndex);
    void cameraSelected(long cameraIndex);
    void doLoadSettings();
    bool displayImage(unsigned short* imageData, long sizeInPixel, int tindex);
    void stopContShot();
    void doNoCamera();
private:
    void updateActions();
    void scaleImage(double factor);
    void adjustScrollBar(QScrollBar* scrollBar, double factor);
    void updateTileAdjustmentSetting();
    void updateLineFlickerSuppresionSetting();
    void updateAveraging();
    void consecutiveSnapshot(QString,int);
    void consecutiveSnapshotAuto(QString,int);

    bool cameraBufferEnabled;

    Ui::Application *ui;
    double scaleFactor;
    long currentExposureValue;

    HexapodController hexa;
};

#endif // MCAM_HPP
