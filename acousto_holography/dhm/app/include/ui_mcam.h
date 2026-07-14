/********************************************************************************
** Form generated from reading UI file 'mcam.ui'
**
** Created by: Qt User Interface Compiler version 4.8.7
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MCAM_H
#define UI_MCAM_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QActionGroup>
#include <QtGui/QApplication>
#include <QtGui/QButtonGroup>
#include <QtGui/QCheckBox>
#include <QtGui/QGridLayout>
#include <QtGui/QGroupBox>
#include <QtGui/QHBoxLayout>
#include <QtGui/QHeaderView>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QMainWindow>
#include <QtGui/QMenu>
#include <QtGui/QMenuBar>
#include <QtGui/QPushButton>
#include <QtGui/QScrollArea>
#include <QtGui/QSpacerItem>
#include <QtGui/QStatusBar>
#include <QtGui/QTabWidget>
#include <QtGui/QVBoxLayout>
#include <QtGui/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Application
{
public:
    QAction *actionOpen;
    QAction *actionSave;
    QAction *actionExit;
    QAction *actionNoDevice;
    QAction *actionSingleShot;
    QAction *actionContinuousShot;
    QAction *actionLoadSettings;
    QAction *actionStartStressTest;
    QAction *actionTileAdjustmentOff;
    QAction *actionTileAdjustmentLinear;
    QAction *actionTileAdjustmentBilinear;
    QAction *actionLineFlickerSuppressionOff;
    QAction *actionLineFlickerSuppressionLinear;
    QAction *actionLineFlickerSuppressionBilinear;
    QAction *actionCalcBlackReference;
    QAction *actionEnableBlackReference;
    QAction *actionSaveBlackReference;
    QAction *actionRestoreBlackReference;
    QAction *actionCalcWhiteReference;
    QAction *actionEnableWhiteReference;
    QAction *actionSaveWhiteReference;
    QAction *actionRestoreWhiteReference;
    QAction *sqrtImage;
    QAction *linGainImage;
    QAction *actionZoomIn;
    QAction *actionZoomOut;
    QAction *actionNormalSize;
    QAction *actionFitToWindow;
    QAction *actionEditProperties;
    QAction *actionAbout;
    QAction *actionHistogram;
    QWidget *centralWidget;
    QHBoxLayout *horizontalLayout;
    QVBoxLayout *imageLayout;
    QHBoxLayout *horizontalLayout_4;
    QVBoxLayout *verticalLayout_8;
    QTabWidget *tabWidget;
    QWidget *tab;
    QVBoxLayout *verticalLayout_5;
    QHBoxLayout *horizontalLayout_6;
    QScrollArea *scrollArea;
    QLabel *imageLabel;
    QWidget *tab_2;
    QTabWidget *tabWidget_2;
    QWidget *tab_3;
    QWidget *horizontalLayoutWidget;
    QHBoxLayout *horizontalLayout_3;
    QWidget *tab_4;
    QWidget *horizontalLayoutWidget_2;
    QHBoxLayout *horizontalLayout_5;
    QWidget *tab_7;
    QVBoxLayout *verticalLayout_4;
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout_3;
    QVBoxLayout *verticalLayout_6;
    QGridLayout *gridLayout_7;
    QPushButton *hexapodInitializeButton;
    QLineEdit *hexapodStepSizeLineEdit;
    QPushButton *hexapodHomeButton;
    QPushButton *hexapodZeroButton;
    QLabel *label_4;
    QGridLayout *gridLayout_6;
    QPushButton *hexapodDButton;
    QPushButton *hexapodUpButton;
    QPushButton *hexapodDownButton;
    QPushButton *hexapodSButton;
    QPushButton *hexapodWButton;
    QPushButton *hexapodAButton;
    QPushButton *hexapodCWButton;
    QPushButton *hexapodCCWButton;
    QGroupBox *autoAcqGroupBox;
    QWidget *gridLayoutWidget;
    QGridLayout *gridLayout_5;
    QPushButton *autoAcqButton;
    QLineEdit *autoAcqStepSizeYLineEdit;
    QLineEdit *autoAcqXStepCountLineEdit;
    QCheckBox *xReverseCheckBox;
    QCheckBox *yReverseCheckbox;
    QLineEdit *autoAcqYStepCountLineEdit;
    QLabel *xStepCountLabel;
    QLabel *label_10;
    QLineEdit *autoAcqStepSizeXLineEdit;
    QLabel *label_9;
    QLabel *label_8;
    QLineEdit *autoAcqStepReverseLineEdit;
    QGroupBox *picomotorGroupBox;
    QVBoxLayout *verticalLayout;
    QGridLayout *gridLayout_4;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *picoDecButton;
    QPushButton *picoStopButton;
    QPushButton *picoIncButton;
    QLabel *label_5;
    QPushButton *picoSetFreqButton;
    QLabel *label_15;
    QLineEdit *picoStepLineEdit;
    QPushButton *picoIncMoveButton;
    QCheckBox *syncedSnapshotCheckBox;
    QLineEdit *picoFrequencyLineEdit;
    QLabel *label_13;
    QLineEdit *stepIntervalLineEdit;
    QLabel *label_14;
    QGroupBox *acquisitionGroupBox;
    QVBoxLayout *verticalLayout_7;
    QGridLayout *gridLayout;
    QGridLayout *gridLayout_3;
    QLineEdit *lineEdit;
    QLineEdit *lineEdit_2;
    QLineEdit *lineEdit_3;
    QLineEdit *lineEdit_4;
    QLabel *roiLabel;
    QLabel *exposureLabel;
    QCheckBox *continuousAcquisitionCheckBox;
    QLineEdit *exposureLineEdit;
    QPushButton *setExposureButton;
    QPushButton *snapshotButton;
    QGroupBox *connectionGroupBox;
    QVBoxLayout *verticalLayout_2;
    QGridLayout *gridLayout_2;
    QLabel *label;
    QLabel *label_3;
    QPushButton *connectPicomotorButton;
    QLabel *label_2;
    QPushButton *connectHexapodButton;
    QPushButton *connectCameraButton;
    QSpacerItem *verticalSpacer_2;
    QMenuBar *menuBar;
    QMenu *menuFile;
    QMenu *menuCamera;
    QMenu *menuDevice;
    QActionGroup *actionGroupDevices;
    QMenu *menuImageProcessing;
    QMenu *menuTileAdjustment;
    QActionGroup *actionGroupTileAdjustment;
    QMenu *menuLineFlickerSuppression;
    QActionGroup *actionGroupLineFlickerSuppression;
    QMenu *menuBlackReference;
    QMenu *menuWhiteReference;
    QMenu *menuView;
    QMenu *menuConfig;
    QMenu *menuHelp;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *Application)
    {
        if (Application->objectName().isEmpty())
            Application->setObjectName(QString::fromUtf8("Application"));
        Application->setWindowModality(Qt::NonModal);
        Application->resize(1610, 1179);
        QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(Application->sizePolicy().hasHeightForWidth());
        Application->setSizePolicy(sizePolicy);
        Application->setMaximumSize(QSize(16777215, 16777215));
        Application->setStyleSheet(QString::fromUtf8(""));
        actionOpen = new QAction(Application);
        actionOpen->setObjectName(QString::fromUtf8("actionOpen"));
        actionSave = new QAction(Application);
        actionSave->setObjectName(QString::fromUtf8("actionSave"));
        actionSave->setEnabled(true);
        actionExit = new QAction(Application);
        actionExit->setObjectName(QString::fromUtf8("actionExit"));
        actionNoDevice = new QAction(Application);
        actionNoDevice->setObjectName(QString::fromUtf8("actionNoDevice"));
        actionNoDevice->setEnabled(true);
        actionSingleShot = new QAction(Application);
        actionSingleShot->setObjectName(QString::fromUtf8("actionSingleShot"));
        actionContinuousShot = new QAction(Application);
        actionContinuousShot->setObjectName(QString::fromUtf8("actionContinuousShot"));
        actionContinuousShot->setCheckable(true);
        actionLoadSettings = new QAction(Application);
        actionLoadSettings->setObjectName(QString::fromUtf8("actionLoadSettings"));
        actionStartStressTest = new QAction(Application);
        actionStartStressTest->setObjectName(QString::fromUtf8("actionStartStressTest"));
        actionTileAdjustmentOff = new QAction(Application);
        actionTileAdjustmentOff->setObjectName(QString::fromUtf8("actionTileAdjustmentOff"));
        actionTileAdjustmentOff->setCheckable(true);
        actionTileAdjustmentLinear = new QAction(Application);
        actionTileAdjustmentLinear->setObjectName(QString::fromUtf8("actionTileAdjustmentLinear"));
        actionTileAdjustmentLinear->setCheckable(true);
        actionTileAdjustmentBilinear = new QAction(Application);
        actionTileAdjustmentBilinear->setObjectName(QString::fromUtf8("actionTileAdjustmentBilinear"));
        actionTileAdjustmentBilinear->setCheckable(true);
        actionLineFlickerSuppressionOff = new QAction(Application);
        actionLineFlickerSuppressionOff->setObjectName(QString::fromUtf8("actionLineFlickerSuppressionOff"));
        actionLineFlickerSuppressionOff->setCheckable(true);
        actionLineFlickerSuppressionLinear = new QAction(Application);
        actionLineFlickerSuppressionLinear->setObjectName(QString::fromUtf8("actionLineFlickerSuppressionLinear"));
        actionLineFlickerSuppressionLinear->setCheckable(true);
        actionLineFlickerSuppressionBilinear = new QAction(Application);
        actionLineFlickerSuppressionBilinear->setObjectName(QString::fromUtf8("actionLineFlickerSuppressionBilinear"));
        actionLineFlickerSuppressionBilinear->setCheckable(true);
        actionCalcBlackReference = new QAction(Application);
        actionCalcBlackReference->setObjectName(QString::fromUtf8("actionCalcBlackReference"));
        actionEnableBlackReference = new QAction(Application);
        actionEnableBlackReference->setObjectName(QString::fromUtf8("actionEnableBlackReference"));
        actionEnableBlackReference->setCheckable(true);
        actionSaveBlackReference = new QAction(Application);
        actionSaveBlackReference->setObjectName(QString::fromUtf8("actionSaveBlackReference"));
        actionRestoreBlackReference = new QAction(Application);
        actionRestoreBlackReference->setObjectName(QString::fromUtf8("actionRestoreBlackReference"));
        actionCalcWhiteReference = new QAction(Application);
        actionCalcWhiteReference->setObjectName(QString::fromUtf8("actionCalcWhiteReference"));
        actionEnableWhiteReference = new QAction(Application);
        actionEnableWhiteReference->setObjectName(QString::fromUtf8("actionEnableWhiteReference"));
        actionEnableWhiteReference->setCheckable(true);
        actionSaveWhiteReference = new QAction(Application);
        actionSaveWhiteReference->setObjectName(QString::fromUtf8("actionSaveWhiteReference"));
        actionRestoreWhiteReference = new QAction(Application);
        actionRestoreWhiteReference->setObjectName(QString::fromUtf8("actionRestoreWhiteReference"));
        sqrtImage = new QAction(Application);
        sqrtImage->setObjectName(QString::fromUtf8("sqrtImage"));
        sqrtImage->setCheckable(true);
        sqrtImage->setEnabled(true);
        linGainImage = new QAction(Application);
        linGainImage->setObjectName(QString::fromUtf8("linGainImage"));
        linGainImage->setCheckable(true);
        linGainImage->setEnabled(true);
        actionZoomIn = new QAction(Application);
        actionZoomIn->setObjectName(QString::fromUtf8("actionZoomIn"));
        actionZoomIn->setEnabled(false);
        actionZoomOut = new QAction(Application);
        actionZoomOut->setObjectName(QString::fromUtf8("actionZoomOut"));
        actionZoomOut->setEnabled(false);
        actionNormalSize = new QAction(Application);
        actionNormalSize->setObjectName(QString::fromUtf8("actionNormalSize"));
        actionNormalSize->setEnabled(false);
        actionFitToWindow = new QAction(Application);
        actionFitToWindow->setObjectName(QString::fromUtf8("actionFitToWindow"));
        actionFitToWindow->setCheckable(true);
        actionFitToWindow->setEnabled(false);
        actionEditProperties = new QAction(Application);
        actionEditProperties->setObjectName(QString::fromUtf8("actionEditProperties"));
        actionAbout = new QAction(Application);
        actionAbout->setObjectName(QString::fromUtf8("actionAbout"));
        actionHistogram = new QAction(Application);
        actionHistogram->setObjectName(QString::fromUtf8("actionHistogram"));
        actionHistogram->setCheckable(true);
        centralWidget = new QWidget(Application);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        centralWidget->setMinimumSize(QSize(0, 0));
        centralWidget->setMaximumSize(QSize(16777215, 16777215));
        horizontalLayout = new QHBoxLayout(centralWidget);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        imageLayout = new QVBoxLayout();
        imageLayout->setObjectName(QString::fromUtf8("imageLayout"));
        imageLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(0);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setContentsMargins(-1, 0, -1, -1);
        verticalLayout_8 = new QVBoxLayout();
        verticalLayout_8->setObjectName(QString::fromUtf8("verticalLayout_8"));
        verticalLayout_8->setContentsMargins(0, 0, 0, -1);
        tabWidget = new QTabWidget(centralWidget);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        sizePolicy.setHeightForWidth(tabWidget->sizePolicy().hasHeightForWidth());
        tabWidget->setSizePolicy(sizePolicy);
        tabWidget->setMinimumSize(QSize(1250, 0));
        tabWidget->setMaximumSize(QSize(16777215, 16777215));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        verticalLayout_5 = new QVBoxLayout(tab);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        horizontalLayout_6->setSizeConstraint(QLayout::SetDefaultConstraint);
        scrollArea = new QScrollArea(tab);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(scrollArea->sizePolicy().hasHeightForWidth());
        scrollArea->setSizePolicy(sizePolicy1);
        scrollArea->setMinimumSize(QSize(1200, 760));
        scrollArea->setMaximumSize(QSize(1200, 760));
        scrollArea->setFrameShape(QFrame::NoFrame);
        scrollArea->setFrameShadow(QFrame::Plain);
        scrollArea->setLineWidth(0);
        imageLabel = new QLabel();
        imageLabel->setObjectName(QString::fromUtf8("imageLabel"));
        imageLabel->setProperty("geometry",QRect(0, 0, 6, 14));
        QSizePolicy sizePolicy2(QSizePolicy::Ignored, QSizePolicy::Ignored);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(imageLabel->sizePolicy().hasHeightForWidth());
        imageLabel->setSizePolicy(sizePolicy2);
        imageLabel->setScaledContents(true);
        scrollArea->setWidget(imageLabel);

        horizontalLayout_6->addWidget(scrollArea);


        verticalLayout_5->addLayout(horizontalLayout_6);

        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        tabWidget->addTab(tab_2, QString());

        verticalLayout_8->addWidget(tabWidget);

        tabWidget_2 = new QTabWidget(centralWidget);
        tabWidget_2->setObjectName(QString::fromUtf8("tabWidget_2"));
        sizePolicy.setHeightForWidth(tabWidget_2->sizePolicy().hasHeightForWidth());
        tabWidget_2->setSizePolicy(sizePolicy);
        tabWidget_2->setMinimumSize(QSize(1250, 0));
        tabWidget_2->setMaximumSize(QSize(16777215, 16777215));
        tab_3 = new QWidget();
        tab_3->setObjectName(QString::fromUtf8("tab_3"));
        horizontalLayoutWidget = new QWidget(tab_3);
        horizontalLayoutWidget->setObjectName(QString::fromUtf8("horizontalLayoutWidget"));
        horizontalLayoutWidget->setProperty("geometry",QRect(3, 10, 1801, 191));
        horizontalLayout_3 = new QHBoxLayout(horizontalLayoutWidget);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        tabWidget_2->addTab(tab_3, QString());
        tab_4 = new QWidget();
        tab_4->setObjectName(QString::fromUtf8("tab_4"));
        horizontalLayoutWidget_2 = new QWidget(tab_4);
        horizontalLayoutWidget_2->setObjectName(QString::fromUtf8("horizontalLayoutWidget_2"));
        horizontalLayoutWidget_2->setProperty("geometry",QRect(10, 10, 1071, 261));
        horizontalLayout_5 = new QHBoxLayout(horizontalLayoutWidget_2);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
        tabWidget_2->addTab(tab_4, QString());
        tab_7 = new QWidget();
        tab_7->setObjectName(QString::fromUtf8("tab_7"));
        tabWidget_2->addTab(tab_7, QString());

        verticalLayout_8->addWidget(tabWidget_2);


        horizontalLayout_4->addLayout(verticalLayout_8);

        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        groupBox = new QGroupBox(centralWidget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        sizePolicy1.setHeightForWidth(groupBox->sizePolicy().hasHeightForWidth());
        groupBox->setSizePolicy(sizePolicy1);
        groupBox->setMaximumSize(QSize(16777215, 16777215));
        verticalLayout_3 = new QVBoxLayout(groupBox);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_6 = new QVBoxLayout();
        verticalLayout_6->setSpacing(10);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        verticalLayout_6->setContentsMargins(-1, 0, -1, 0);
        gridLayout_7 = new QGridLayout();
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        gridLayout_7->setContentsMargins(-1, 0, -1, -1);
        hexapodInitializeButton = new QPushButton(groupBox);
        hexapodInitializeButton->setObjectName(QString::fromUtf8("hexapodInitializeButton"));
        QSizePolicy sizePolicy3(QSizePolicy::Preferred, QSizePolicy::Maximum);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(hexapodInitializeButton->sizePolicy().hasHeightForWidth());
        hexapodInitializeButton->setSizePolicy(sizePolicy3);

        gridLayout_7->addWidget(hexapodInitializeButton, 0, 0, 1, 1);

        hexapodStepSizeLineEdit = new QLineEdit(groupBox);
        hexapodStepSizeLineEdit->setObjectName(QString::fromUtf8("hexapodStepSizeLineEdit"));
        QSizePolicy sizePolicy4(QSizePolicy::Maximum, QSizePolicy::Maximum);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(hexapodStepSizeLineEdit->sizePolicy().hasHeightForWidth());
        hexapodStepSizeLineEdit->setSizePolicy(sizePolicy4);

        gridLayout_7->addWidget(hexapodStepSizeLineEdit, 2, 1, 1, 1);

        hexapodHomeButton = new QPushButton(groupBox);
        hexapodHomeButton->setObjectName(QString::fromUtf8("hexapodHomeButton"));
        sizePolicy3.setHeightForWidth(hexapodHomeButton->sizePolicy().hasHeightForWidth());
        hexapodHomeButton->setSizePolicy(sizePolicy3);

        gridLayout_7->addWidget(hexapodHomeButton, 0, 1, 1, 1);

        hexapodZeroButton = new QPushButton(groupBox);
        hexapodZeroButton->setObjectName(QString::fromUtf8("hexapodZeroButton"));
        sizePolicy3.setHeightForWidth(hexapodZeroButton->sizePolicy().hasHeightForWidth());
        hexapodZeroButton->setSizePolicy(sizePolicy3);

        gridLayout_7->addWidget(hexapodZeroButton, 0, 2, 1, 1);

        label_4 = new QLabel(groupBox);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        gridLayout_7->addWidget(label_4, 2, 0, 1, 1);


        verticalLayout_6->addLayout(gridLayout_7);

        gridLayout_6 = new QGridLayout();
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        gridLayout_6->setContentsMargins(0, 0, 0, 0);
        hexapodDButton = new QPushButton(groupBox);
        hexapodDButton->setObjectName(QString::fromUtf8("hexapodDButton"));
        sizePolicy4.setHeightForWidth(hexapodDButton->sizePolicy().hasHeightForWidth());
        hexapodDButton->setSizePolicy(sizePolicy4);
        hexapodDButton->setMinimumSize(QSize(50, 50));
        hexapodDButton->setMaximumSize(QSize(50, 50));

        gridLayout_6->addWidget(hexapodDButton, 0, 1, 1, 1);

        hexapodUpButton = new QPushButton(groupBox);
        hexapodUpButton->setObjectName(QString::fromUtf8("hexapodUpButton"));
        sizePolicy4.setHeightForWidth(hexapodUpButton->sizePolicy().hasHeightForWidth());
        hexapodUpButton->setSizePolicy(sizePolicy4);
        hexapodUpButton->setMinimumSize(QSize(50, 50));
        hexapodUpButton->setMaximumSize(QSize(50, 50));

        gridLayout_6->addWidget(hexapodUpButton, 0, 2, 1, 1);

        hexapodDownButton = new QPushButton(groupBox);
        hexapodDownButton->setObjectName(QString::fromUtf8("hexapodDownButton"));
        sizePolicy4.setHeightForWidth(hexapodDownButton->sizePolicy().hasHeightForWidth());
        hexapodDownButton->setSizePolicy(sizePolicy4);
        hexapodDownButton->setMinimumSize(QSize(50, 50));
        hexapodDownButton->setMaximumSize(QSize(50, 50));

        gridLayout_6->addWidget(hexapodDownButton, 1, 2, 1, 1);

        hexapodSButton = new QPushButton(groupBox);
        hexapodSButton->setObjectName(QString::fromUtf8("hexapodSButton"));
        sizePolicy4.setHeightForWidth(hexapodSButton->sizePolicy().hasHeightForWidth());
        hexapodSButton->setSizePolicy(sizePolicy4);
        hexapodSButton->setMinimumSize(QSize(50, 50));
        hexapodSButton->setMaximumSize(QSize(50, 50));

        gridLayout_6->addWidget(hexapodSButton, 1, 1, 1, 1);

        hexapodWButton = new QPushButton(groupBox);
        hexapodWButton->setObjectName(QString::fromUtf8("hexapodWButton"));
        sizePolicy4.setHeightForWidth(hexapodWButton->sizePolicy().hasHeightForWidth());
        hexapodWButton->setSizePolicy(sizePolicy4);
        hexapodWButton->setMinimumSize(QSize(50, 50));
        hexapodWButton->setMaximumSize(QSize(50, 50));

        gridLayout_6->addWidget(hexapodWButton, 1, 0, 1, 1);

        hexapodAButton = new QPushButton(groupBox);
        hexapodAButton->setObjectName(QString::fromUtf8("hexapodAButton"));
        sizePolicy4.setHeightForWidth(hexapodAButton->sizePolicy().hasHeightForWidth());
        hexapodAButton->setSizePolicy(sizePolicy4);
        hexapodAButton->setMinimumSize(QSize(50, 50));
        hexapodAButton->setMaximumSize(QSize(50, 50));

        gridLayout_6->addWidget(hexapodAButton, 0, 0, 1, 1);

        hexapodCWButton = new QPushButton(groupBox);
        hexapodCWButton->setObjectName(QString::fromUtf8("hexapodCWButton"));
        hexapodCWButton->setMinimumSize(QSize(50, 50));
        hexapodCWButton->setMaximumSize(QSize(50, 50));

        gridLayout_6->addWidget(hexapodCWButton, 0, 3, 1, 1);

        hexapodCCWButton = new QPushButton(groupBox);
        hexapodCCWButton->setObjectName(QString::fromUtf8("hexapodCCWButton"));
        QSizePolicy sizePolicy5(QSizePolicy::Minimum, QSizePolicy::Fixed);
        sizePolicy5.setHorizontalStretch(50);
        sizePolicy5.setVerticalStretch(50);
        sizePolicy5.setHeightForWidth(hexapodCCWButton->sizePolicy().hasHeightForWidth());
        hexapodCCWButton->setSizePolicy(sizePolicy5);
        hexapodCCWButton->setMinimumSize(QSize(50, 50));

        gridLayout_6->addWidget(hexapodCCWButton, 1, 3, 1, 1);


        verticalLayout_6->addLayout(gridLayout_6);


        verticalLayout_3->addLayout(verticalLayout_6);


        verticalLayout_4->addWidget(groupBox);

        autoAcqGroupBox = new QGroupBox(centralWidget);
        autoAcqGroupBox->setObjectName(QString::fromUtf8("autoAcqGroupBox"));
        sizePolicy.setHeightForWidth(autoAcqGroupBox->sizePolicy().hasHeightForWidth());
        autoAcqGroupBox->setSizePolicy(sizePolicy);
        autoAcqGroupBox->setMinimumSize(QSize(0, 200));
        gridLayoutWidget = new QWidget(autoAcqGroupBox);
        gridLayoutWidget->setObjectName(QString::fromUtf8("gridLayoutWidget"));
        gridLayoutWidget->setProperty("geometry",QRect(10, 30, 364, 151));
        sizePolicy1.setHeightForWidth(gridLayoutWidget->sizePolicy().hasHeightForWidth());
        gridLayoutWidget->setSizePolicy(sizePolicy1);
        gridLayout_5 = new QGridLayout(gridLayoutWidget);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        gridLayout_5->setContentsMargins(0, 0, 0, 0);
        autoAcqButton = new QPushButton(gridLayoutWidget);
        autoAcqButton->setObjectName(QString::fromUtf8("autoAcqButton"));
        sizePolicy1.setHeightForWidth(autoAcqButton->sizePolicy().hasHeightForWidth());
        autoAcqButton->setSizePolicy(sizePolicy1);

        gridLayout_5->addWidget(autoAcqButton, 5, 1, 1, 2);

        autoAcqStepSizeYLineEdit = new QLineEdit(gridLayoutWidget);
        autoAcqStepSizeYLineEdit->setObjectName(QString::fromUtf8("autoAcqStepSizeYLineEdit"));
        sizePolicy1.setHeightForWidth(autoAcqStepSizeYLineEdit->sizePolicy().hasHeightForWidth());
        autoAcqStepSizeYLineEdit->setSizePolicy(sizePolicy1);

        gridLayout_5->addWidget(autoAcqStepSizeYLineEdit, 3, 2, 1, 1);

        autoAcqXStepCountLineEdit = new QLineEdit(gridLayoutWidget);
        autoAcqXStepCountLineEdit->setObjectName(QString::fromUtf8("autoAcqXStepCountLineEdit"));
        sizePolicy1.setHeightForWidth(autoAcqXStepCountLineEdit->sizePolicy().hasHeightForWidth());
        autoAcqXStepCountLineEdit->setSizePolicy(sizePolicy1);

        gridLayout_5->addWidget(autoAcqXStepCountLineEdit, 0, 1, 1, 1);

        xReverseCheckBox = new QCheckBox(gridLayoutWidget);
        xReverseCheckBox->setObjectName(QString::fromUtf8("xReverseCheckBox"));
        sizePolicy1.setHeightForWidth(xReverseCheckBox->sizePolicy().hasHeightForWidth());
        xReverseCheckBox->setSizePolicy(sizePolicy1);

        gridLayout_5->addWidget(xReverseCheckBox, 0, 2, 1, 1);

        yReverseCheckbox = new QCheckBox(gridLayoutWidget);
        yReverseCheckbox->setObjectName(QString::fromUtf8("yReverseCheckbox"));
        sizePolicy1.setHeightForWidth(yReverseCheckbox->sizePolicy().hasHeightForWidth());
        yReverseCheckbox->setSizePolicy(sizePolicy1);

        gridLayout_5->addWidget(yReverseCheckbox, 2, 2, 1, 1);

        autoAcqYStepCountLineEdit = new QLineEdit(gridLayoutWidget);
        autoAcqYStepCountLineEdit->setObjectName(QString::fromUtf8("autoAcqYStepCountLineEdit"));
        sizePolicy1.setHeightForWidth(autoAcqYStepCountLineEdit->sizePolicy().hasHeightForWidth());
        autoAcqYStepCountLineEdit->setSizePolicy(sizePolicy1);

        gridLayout_5->addWidget(autoAcqYStepCountLineEdit, 2, 1, 1, 1);

        xStepCountLabel = new QLabel(gridLayoutWidget);
        xStepCountLabel->setObjectName(QString::fromUtf8("xStepCountLabel"));
        sizePolicy1.setHeightForWidth(xStepCountLabel->sizePolicy().hasHeightForWidth());
        xStepCountLabel->setSizePolicy(sizePolicy1);

        gridLayout_5->addWidget(xStepCountLabel, 0, 0, 1, 1);

        label_10 = new QLabel(gridLayoutWidget);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        sizePolicy1.setHeightForWidth(label_10->sizePolicy().hasHeightForWidth());
        label_10->setSizePolicy(sizePolicy1);

        gridLayout_5->addWidget(label_10, 3, 0, 1, 1);

        autoAcqStepSizeXLineEdit = new QLineEdit(gridLayoutWidget);
        autoAcqStepSizeXLineEdit->setObjectName(QString::fromUtf8("autoAcqStepSizeXLineEdit"));
        sizePolicy1.setHeightForWidth(autoAcqStepSizeXLineEdit->sizePolicy().hasHeightForWidth());
        autoAcqStepSizeXLineEdit->setSizePolicy(sizePolicy1);

        gridLayout_5->addWidget(autoAcqStepSizeXLineEdit, 3, 1, 1, 1);

        label_9 = new QLabel(gridLayoutWidget);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        sizePolicy1.setHeightForWidth(label_9->sizePolicy().hasHeightForWidth());
        label_9->setSizePolicy(sizePolicy1);

        gridLayout_5->addWidget(label_9, 2, 0, 1, 1);

        label_8 = new QLabel(gridLayoutWidget);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        sizePolicy1.setHeightForWidth(label_8->sizePolicy().hasHeightForWidth());
        label_8->setSizePolicy(sizePolicy1);

        gridLayout_5->addWidget(label_8, 4, 0, 1, 1);

        autoAcqStepReverseLineEdit = new QLineEdit(gridLayoutWidget);
        autoAcqStepReverseLineEdit->setObjectName(QString::fromUtf8("autoAcqStepReverseLineEdit"));
        sizePolicy1.setHeightForWidth(autoAcqStepReverseLineEdit->sizePolicy().hasHeightForWidth());
        autoAcqStepReverseLineEdit->setSizePolicy(sizePolicy1);

        gridLayout_5->addWidget(autoAcqStepReverseLineEdit, 4, 1, 1, 1);


        verticalLayout_4->addWidget(autoAcqGroupBox);

        picomotorGroupBox = new QGroupBox(centralWidget);
        picomotorGroupBox->setObjectName(QString::fromUtf8("picomotorGroupBox"));
        sizePolicy.setHeightForWidth(picomotorGroupBox->sizePolicy().hasHeightForWidth());
        picomotorGroupBox->setSizePolicy(sizePolicy);
        picomotorGroupBox->setMinimumSize(QSize(0, 0));
        picomotorGroupBox->setMaximumSize(QSize(16777215, 16777215));
        verticalLayout = new QVBoxLayout(picomotorGroupBox);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        gridLayout_4 = new QGridLayout();
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        gridLayout_4->setContentsMargins(-1, 0, -1, -1);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        picoDecButton = new QPushButton(picomotorGroupBox);
        picoDecButton->setObjectName(QString::fromUtf8("picoDecButton"));
        sizePolicy3.setHeightForWidth(picoDecButton->sizePolicy().hasHeightForWidth());
        picoDecButton->setSizePolicy(sizePolicy3);

        horizontalLayout_2->addWidget(picoDecButton);

        picoStopButton = new QPushButton(picomotorGroupBox);
        picoStopButton->setObjectName(QString::fromUtf8("picoStopButton"));
        sizePolicy3.setHeightForWidth(picoStopButton->sizePolicy().hasHeightForWidth());
        picoStopButton->setSizePolicy(sizePolicy3);

        horizontalLayout_2->addWidget(picoStopButton);

        picoIncButton = new QPushButton(picomotorGroupBox);
        picoIncButton->setObjectName(QString::fromUtf8("picoIncButton"));
        sizePolicy4.setHeightForWidth(picoIncButton->sizePolicy().hasHeightForWidth());
        picoIncButton->setSizePolicy(sizePolicy4);

        horizontalLayout_2->addWidget(picoIncButton);


        gridLayout_4->addLayout(horizontalLayout_2, 3, 2, 1, 2);

        label_5 = new QLabel(picomotorGroupBox);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        sizePolicy3.setHeightForWidth(label_5->sizePolicy().hasHeightForWidth());
        label_5->setSizePolicy(sizePolicy3);

        gridLayout_4->addWidget(label_5, 0, 0, 1, 2);

        picoSetFreqButton = new QPushButton(picomotorGroupBox);
        picoSetFreqButton->setObjectName(QString::fromUtf8("picoSetFreqButton"));
        sizePolicy4.setHeightForWidth(picoSetFreqButton->sizePolicy().hasHeightForWidth());
        picoSetFreqButton->setSizePolicy(sizePolicy4);

        gridLayout_4->addWidget(picoSetFreqButton, 0, 3, 1, 1);

        label_15 = new QLabel(picomotorGroupBox);
        label_15->setObjectName(QString::fromUtf8("label_15"));
        sizePolicy3.setHeightForWidth(label_15->sizePolicy().hasHeightForWidth());
        label_15->setSizePolicy(sizePolicy3);

        gridLayout_4->addWidget(label_15, 2, 0, 1, 2);

        picoStepLineEdit = new QLineEdit(picomotorGroupBox);
        picoStepLineEdit->setObjectName(QString::fromUtf8("picoStepLineEdit"));
        sizePolicy4.setHeightForWidth(picoStepLineEdit->sizePolicy().hasHeightForWidth());
        picoStepLineEdit->setSizePolicy(sizePolicy4);

        gridLayout_4->addWidget(picoStepLineEdit, 1, 2, 1, 1);

        picoIncMoveButton = new QPushButton(picomotorGroupBox);
        picoIncMoveButton->setObjectName(QString::fromUtf8("picoIncMoveButton"));
        sizePolicy4.setHeightForWidth(picoIncMoveButton->sizePolicy().hasHeightForWidth());
        picoIncMoveButton->setSizePolicy(sizePolicy4);
        picoIncMoveButton->setMaximumSize(QSize(16777215, 16777215));

        gridLayout_4->addWidget(picoIncMoveButton, 1, 3, 1, 1);

        syncedSnapshotCheckBox = new QCheckBox(picomotorGroupBox);
        syncedSnapshotCheckBox->setObjectName(QString::fromUtf8("syncedSnapshotCheckBox"));
        sizePolicy4.setHeightForWidth(syncedSnapshotCheckBox->sizePolicy().hasHeightForWidth());
        syncedSnapshotCheckBox->setSizePolicy(sizePolicy4);

        gridLayout_4->addWidget(syncedSnapshotCheckBox, 2, 3, 1, 1);

        picoFrequencyLineEdit = new QLineEdit(picomotorGroupBox);
        picoFrequencyLineEdit->setObjectName(QString::fromUtf8("picoFrequencyLineEdit"));
        sizePolicy4.setHeightForWidth(picoFrequencyLineEdit->sizePolicy().hasHeightForWidth());
        picoFrequencyLineEdit->setSizePolicy(sizePolicy4);

        gridLayout_4->addWidget(picoFrequencyLineEdit, 0, 2, 1, 1);

        label_13 = new QLabel(picomotorGroupBox);
        label_13->setObjectName(QString::fromUtf8("label_13"));
        sizePolicy3.setHeightForWidth(label_13->sizePolicy().hasHeightForWidth());
        label_13->setSizePolicy(sizePolicy3);

        gridLayout_4->addWidget(label_13, 1, 0, 1, 2);

        stepIntervalLineEdit = new QLineEdit(picomotorGroupBox);
        stepIntervalLineEdit->setObjectName(QString::fromUtf8("stepIntervalLineEdit"));
        sizePolicy4.setHeightForWidth(stepIntervalLineEdit->sizePolicy().hasHeightForWidth());
        stepIntervalLineEdit->setSizePolicy(sizePolicy4);

        gridLayout_4->addWidget(stepIntervalLineEdit, 2, 2, 1, 1);

        label_14 = new QLabel(picomotorGroupBox);
        label_14->setObjectName(QString::fromUtf8("label_14"));
        sizePolicy3.setHeightForWidth(label_14->sizePolicy().hasHeightForWidth());
        label_14->setSizePolicy(sizePolicy3);

        gridLayout_4->addWidget(label_14, 3, 0, 1, 2);


        verticalLayout->addLayout(gridLayout_4);


        verticalLayout_4->addWidget(picomotorGroupBox);

        acquisitionGroupBox = new QGroupBox(centralWidget);
        acquisitionGroupBox->setObjectName(QString::fromUtf8("acquisitionGroupBox"));
        sizePolicy.setHeightForWidth(acquisitionGroupBox->sizePolicy().hasHeightForWidth());
        acquisitionGroupBox->setSizePolicy(sizePolicy);
        acquisitionGroupBox->setMaximumSize(QSize(16777215, 16777215));
        verticalLayout_7 = new QVBoxLayout(acquisitionGroupBox);
        verticalLayout_7->setObjectName(QString::fromUtf8("verticalLayout_7"));
        gridLayout = new QGridLayout();
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout_3 = new QGridLayout();
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        gridLayout_3->setContentsMargins(2, 2, 2, 2);
        lineEdit = new QLineEdit(acquisitionGroupBox);
        lineEdit->setObjectName(QString::fromUtf8("lineEdit"));
        sizePolicy4.setHeightForWidth(lineEdit->sizePolicy().hasHeightForWidth());
        lineEdit->setSizePolicy(sizePolicy4);

        gridLayout_3->addWidget(lineEdit, 0, 1, 1, 1);

        lineEdit_2 = new QLineEdit(acquisitionGroupBox);
        lineEdit_2->setObjectName(QString::fromUtf8("lineEdit_2"));
        sizePolicy4.setHeightForWidth(lineEdit_2->sizePolicy().hasHeightForWidth());
        lineEdit_2->setSizePolicy(sizePolicy4);

        gridLayout_3->addWidget(lineEdit_2, 0, 0, 1, 1);

        lineEdit_3 = new QLineEdit(acquisitionGroupBox);
        lineEdit_3->setObjectName(QString::fromUtf8("lineEdit_3"));
        sizePolicy4.setHeightForWidth(lineEdit_3->sizePolicy().hasHeightForWidth());
        lineEdit_3->setSizePolicy(sizePolicy4);

        gridLayout_3->addWidget(lineEdit_3, 1, 0, 1, 1);

        lineEdit_4 = new QLineEdit(acquisitionGroupBox);
        lineEdit_4->setObjectName(QString::fromUtf8("lineEdit_4"));
        sizePolicy4.setHeightForWidth(lineEdit_4->sizePolicy().hasHeightForWidth());
        lineEdit_4->setSizePolicy(sizePolicy4);

        gridLayout_3->addWidget(lineEdit_4, 1, 1, 1, 1);


        gridLayout->addLayout(gridLayout_3, 1, 1, 1, 2);

        roiLabel = new QLabel(acquisitionGroupBox);
        roiLabel->setObjectName(QString::fromUtf8("roiLabel"));
        sizePolicy4.setHeightForWidth(roiLabel->sizePolicy().hasHeightForWidth());
        roiLabel->setSizePolicy(sizePolicy4);

        gridLayout->addWidget(roiLabel, 1, 0, 1, 1);

        exposureLabel = new QLabel(acquisitionGroupBox);
        exposureLabel->setObjectName(QString::fromUtf8("exposureLabel"));
        sizePolicy4.setHeightForWidth(exposureLabel->sizePolicy().hasHeightForWidth());
        exposureLabel->setSizePolicy(sizePolicy4);

        gridLayout->addWidget(exposureLabel, 0, 0, 1, 1);

        continuousAcquisitionCheckBox = new QCheckBox(acquisitionGroupBox);
        continuousAcquisitionCheckBox->setObjectName(QString::fromUtf8("continuousAcquisitionCheckBox"));
        sizePolicy4.setHeightForWidth(continuousAcquisitionCheckBox->sizePolicy().hasHeightForWidth());
        continuousAcquisitionCheckBox->setSizePolicy(sizePolicy4);

        gridLayout->addWidget(continuousAcquisitionCheckBox, 2, 0, 1, 1);

        exposureLineEdit = new QLineEdit(acquisitionGroupBox);
        exposureLineEdit->setObjectName(QString::fromUtf8("exposureLineEdit"));
        sizePolicy4.setHeightForWidth(exposureLineEdit->sizePolicy().hasHeightForWidth());
        exposureLineEdit->setSizePolicy(sizePolicy4);
        exposureLineEdit->setMinimumSize(QSize(0, 0));

        gridLayout->addWidget(exposureLineEdit, 0, 1, 1, 1);

        setExposureButton = new QPushButton(acquisitionGroupBox);
        setExposureButton->setObjectName(QString::fromUtf8("setExposureButton"));
        sizePolicy4.setHeightForWidth(setExposureButton->sizePolicy().hasHeightForWidth());
        setExposureButton->setSizePolicy(sizePolicy4);

        gridLayout->addWidget(setExposureButton, 0, 2, 1, 1);

        snapshotButton = new QPushButton(acquisitionGroupBox);
        snapshotButton->setObjectName(QString::fromUtf8("snapshotButton"));
        sizePolicy4.setHeightForWidth(snapshotButton->sizePolicy().hasHeightForWidth());
        snapshotButton->setSizePolicy(sizePolicy4);

        gridLayout->addWidget(snapshotButton, 2, 2, 1, 1);


        verticalLayout_7->addLayout(gridLayout);


        verticalLayout_4->addWidget(acquisitionGroupBox);

        connectionGroupBox = new QGroupBox(centralWidget);
        connectionGroupBox->setObjectName(QString::fromUtf8("connectionGroupBox"));
        sizePolicy.setHeightForWidth(connectionGroupBox->sizePolicy().hasHeightForWidth());
        connectionGroupBox->setSizePolicy(sizePolicy);
        connectionGroupBox->setMinimumSize(QSize(0, 0));
        connectionGroupBox->setMaximumSize(QSize(16777215, 16777215));
        verticalLayout_2 = new QVBoxLayout(connectionGroupBox);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        gridLayout_2 = new QGridLayout();
        gridLayout_2->setSpacing(0);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setContentsMargins(0, -1, -1, -1);
        label = new QLabel(connectionGroupBox);
        label->setObjectName(QString::fromUtf8("label"));
        sizePolicy4.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy4);

        gridLayout_2->addWidget(label, 0, 0, 1, 1);

        label_3 = new QLabel(connectionGroupBox);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        sizePolicy4.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy4);

        gridLayout_2->addWidget(label_3, 1, 0, 1, 1);

        connectPicomotorButton = new QPushButton(connectionGroupBox);
        connectPicomotorButton->setObjectName(QString::fromUtf8("connectPicomotorButton"));
        QSizePolicy sizePolicy6(QSizePolicy::Maximum, QSizePolicy::Preferred);
        sizePolicy6.setHorizontalStretch(0);
        sizePolicy6.setVerticalStretch(0);
        sizePolicy6.setHeightForWidth(connectPicomotorButton->sizePolicy().hasHeightForWidth());
        connectPicomotorButton->setSizePolicy(sizePolicy6);
        connectPicomotorButton->setStyleSheet(QString::fromUtf8("background: green"));

        gridLayout_2->addWidget(connectPicomotorButton, 1, 1, 1, 1);

        label_2 = new QLabel(connectionGroupBox);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        sizePolicy4.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy4);

        gridLayout_2->addWidget(label_2, 2, 0, 1, 1);

        connectHexapodButton = new QPushButton(connectionGroupBox);
        connectHexapodButton->setObjectName(QString::fromUtf8("connectHexapodButton"));
        sizePolicy4.setHeightForWidth(connectHexapodButton->sizePolicy().hasHeightForWidth());
        connectHexapodButton->setSizePolicy(sizePolicy4);
        connectHexapodButton->setStyleSheet(QString::fromUtf8("background: green"));

        gridLayout_2->addWidget(connectHexapodButton, 2, 1, 1, 1);

        connectCameraButton = new QPushButton(connectionGroupBox);
        connectCameraButton->setObjectName(QString::fromUtf8("connectCameraButton"));
        sizePolicy4.setHeightForWidth(connectCameraButton->sizePolicy().hasHeightForWidth());
        connectCameraButton->setSizePolicy(sizePolicy4);
        connectCameraButton->setStyleSheet(QString::fromUtf8("background: green"));

        gridLayout_2->addWidget(connectCameraButton, 0, 1, 1, 1);


        verticalLayout_2->addLayout(gridLayout_2);


        verticalLayout_4->addWidget(connectionGroupBox);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_4->addItem(verticalSpacer_2);


        horizontalLayout_4->addLayout(verticalLayout_4);


        imageLayout->addLayout(horizontalLayout_4);


        horizontalLayout->addLayout(imageLayout);

        Application->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(Application);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setProperty("geometry",QRect(0, 0, 1610, 22));
        menuFile = new QMenu(menuBar);
        menuFile->setObjectName(QString::fromUtf8("menuFile"));
        menuCamera = new QMenu(menuBar);
        menuCamera->setObjectName(QString::fromUtf8("menuCamera"));
        menuDevice = new QMenu(menuCamera);
        menuDevice->setObjectName(QString::fromUtf8("menuDevice"));
        actionGroupDevices = new QActionGroup(menuDevice);
        actionGroupDevices->setObjectName(QString::fromUtf8("actionGroupDevices"));
        actionGroupDevices->setProperty("geometry",QRect(0, 0, 100, 30));
        menuImageProcessing = new QMenu(menuBar);
        menuImageProcessing->setObjectName(QString::fromUtf8("menuImageProcessing"));
        menuTileAdjustment = new QMenu(menuImageProcessing);
        menuTileAdjustment->setObjectName(QString::fromUtf8("menuTileAdjustment"));
        actionGroupTileAdjustment = new QActionGroup(menuTileAdjustment);
        actionGroupTileAdjustment->setObjectName(QString::fromUtf8("actionGroupTileAdjustment"));
        actionGroupTileAdjustment->setProperty("geometry",QRect(0, 0, 100, 30));
        menuLineFlickerSuppression = new QMenu(menuImageProcessing);
        menuLineFlickerSuppression->setObjectName(QString::fromUtf8("menuLineFlickerSuppression"));
        actionGroupLineFlickerSuppression = new QActionGroup(menuLineFlickerSuppression);
        actionGroupLineFlickerSuppression->setObjectName(QString::fromUtf8("actionGroupLineFlickerSuppression"));
        actionGroupLineFlickerSuppression->setProperty("geometry",QRect(0, 0, 100, 30));
        menuBlackReference = new QMenu(menuImageProcessing);
        menuBlackReference->setObjectName(QString::fromUtf8("menuBlackReference"));
        menuWhiteReference = new QMenu(menuImageProcessing);
        menuWhiteReference->setObjectName(QString::fromUtf8("menuWhiteReference"));
        menuView = new QMenu(menuBar);
        menuView->setObjectName(QString::fromUtf8("menuView"));
        menuConfig = new QMenu(menuBar);
        menuConfig->setObjectName(QString::fromUtf8("menuConfig"));
        menuHelp = new QMenu(menuBar);
        menuHelp->setObjectName(QString::fromUtf8("menuHelp"));
        Application->setMenuBar(menuBar);
        statusbar = new QStatusBar(Application);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        Application->setStatusBar(statusbar);

        menuBar->addAction(menuFile->menuAction());
        menuBar->addAction(menuCamera->menuAction());
        menuBar->addAction(menuImageProcessing->menuAction());
        menuBar->addAction(menuView->menuAction());
        menuBar->addAction(menuConfig->menuAction());
        menuBar->addAction(menuHelp->menuAction());
        menuFile->addAction(actionOpen);
        menuFile->addAction(actionSave);
        menuFile->addSeparator();
        menuFile->addAction(actionExit);
        menuCamera->addAction(menuDevice->menuAction());
        menuCamera->addAction(actionSingleShot);
        menuCamera->addAction(actionContinuousShot);
        menuCamera->addAction(actionLoadSettings);
        menuCamera->addAction(actionStartStressTest);
        menuDevice->addSeparator();
        menuDevice->addAction(actionNoDevice);
        menuImageProcessing->addAction(menuTileAdjustment->menuAction());
        menuImageProcessing->addAction(menuLineFlickerSuppression->menuAction());
        menuImageProcessing->addAction(menuBlackReference->menuAction());
        menuImageProcessing->addAction(menuWhiteReference->menuAction());
        menuTileAdjustment->addAction(actionTileAdjustmentOff);
        menuTileAdjustment->addAction(actionTileAdjustmentLinear);
        menuTileAdjustment->addAction(actionTileAdjustmentBilinear);
        actionGroupTileAdjustment->addAction(actionTileAdjustmentOff);
        actionGroupTileAdjustment->addAction(actionTileAdjustmentLinear);
        actionGroupTileAdjustment->addAction(actionTileAdjustmentBilinear);
        menuLineFlickerSuppression->addAction(actionLineFlickerSuppressionOff);
        menuLineFlickerSuppression->addAction(actionLineFlickerSuppressionLinear);
        menuLineFlickerSuppression->addAction(actionLineFlickerSuppressionBilinear);
        actionGroupLineFlickerSuppression->addAction(actionLineFlickerSuppressionOff);
        actionGroupLineFlickerSuppression->addAction(actionLineFlickerSuppressionLinear);
        actionGroupLineFlickerSuppression->addAction(actionLineFlickerSuppressionBilinear);
        menuBlackReference->addAction(actionCalcBlackReference);
        menuBlackReference->addAction(actionEnableBlackReference);
        menuBlackReference->addAction(actionSaveBlackReference);
        menuBlackReference->addAction(actionRestoreBlackReference);
        menuWhiteReference->addAction(actionCalcWhiteReference);
        menuWhiteReference->addAction(actionEnableWhiteReference);
        menuWhiteReference->addAction(actionSaveWhiteReference);
        menuWhiteReference->addAction(actionRestoreWhiteReference);
        menuView->addAction(linGainImage);
        menuView->addSeparator();
        menuView->addAction(actionZoomIn);
        menuView->addAction(actionZoomOut);
        menuView->addAction(actionNormalSize);
        menuView->addSeparator();
        menuView->addAction(actionFitToWindow);
        menuView->addSeparator();
        menuView->addAction(actionHistogram);
        menuConfig->addAction(actionEditProperties);
        menuHelp->addAction(actionAbout);

        retranslateUi(Application);
        QObject::connect(actionOpen, SIGNAL(triggered()), Application, SLOT(open()));
        QObject::connect(actionSave, SIGNAL(triggered()), Application, SLOT(save()));
        QObject::connect(actionExit, SIGNAL(triggered()), Application, SLOT(exit()));
        QObject::connect(actionSingleShot, SIGNAL(triggered()), Application, SLOT(doSingleShot()));
        QObject::connect(actionContinuousShot, SIGNAL(toggled(bool)), Application, SLOT(doContinuousShot(bool)));
        QObject::connect(actionLoadSettings, SIGNAL(triggered()), Application, SLOT(loadSettings()));
        QObject::connect(actionStartStressTest, SIGNAL(triggered()), Application, SLOT(startStressTest()));
        QObject::connect(actionTileAdjustmentOff, SIGNAL(toggled(bool)), Application, SLOT(doTileAdjustmentOff(bool)));
        QObject::connect(actionTileAdjustmentLinear, SIGNAL(toggled(bool)), Application, SLOT(doTileAdjustmentLinear(bool)));
        QObject::connect(actionTileAdjustmentBilinear, SIGNAL(toggled(bool)), Application, SLOT(doTileAdjustmentBilinear(bool)));
        QObject::connect(actionLineFlickerSuppressionOff, SIGNAL(toggled(bool)), Application, SLOT(doLineFlickerSuppressionOff(bool)));
        QObject::connect(actionLineFlickerSuppressionLinear, SIGNAL(toggled(bool)), Application, SLOT(doLineFlickerSuppressionLinear(bool)));
        QObject::connect(actionLineFlickerSuppressionBilinear, SIGNAL(toggled(bool)), Application, SLOT(doLineFlickerSuppressionBilinear(bool)));
        QObject::connect(actionCalcBlackReference, SIGNAL(triggered()), Application, SLOT(calcBlackReference()));
        QObject::connect(actionEnableBlackReference, SIGNAL(toggled(bool)), Application, SLOT(doBlackReference(bool)));
        QObject::connect(actionSaveBlackReference, SIGNAL(triggered()), Application, SLOT(saveBlackReference()));
        QObject::connect(actionRestoreBlackReference, SIGNAL(triggered()), Application, SLOT(restoreBlackReference()));
        QObject::connect(actionCalcWhiteReference, SIGNAL(triggered()), Application, SLOT(calcWhiteReference()));
        QObject::connect(actionEnableWhiteReference, SIGNAL(toggled(bool)), Application, SLOT(doWhiteReference(bool)));
        QObject::connect(actionSaveWhiteReference, SIGNAL(triggered()), Application, SLOT(saveWhiteReference()));
        QObject::connect(actionRestoreWhiteReference, SIGNAL(triggered()), Application, SLOT(restoreWhiteReference()));
        QObject::connect(linGainImage, SIGNAL(toggled(bool)), Application, SLOT(doLinGainImage(bool)));
        QObject::connect(actionZoomIn, SIGNAL(triggered()), Application, SLOT(zoomIn()));
        QObject::connect(actionZoomOut, SIGNAL(triggered()), Application, SLOT(zoomOut()));
        QObject::connect(actionNormalSize, SIGNAL(triggered()), Application, SLOT(normalSize()));
        QObject::connect(actionFitToWindow, SIGNAL(triggered()), Application, SLOT(fitToWindow()));
        QObject::connect(actionEditProperties, SIGNAL(triggered()), Application, SLOT(editProperties()));
        QObject::connect(actionAbout, SIGNAL(triggered()), Application, SLOT(about()));
        QObject::connect(actionHistogram, SIGNAL(triggered()), Application, SLOT(histogram()));

        tabWidget->setCurrentIndex(0);
        tabWidget_2->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(Application);
    } // setupUi

    void retranslateUi(QMainWindow *Application)
    {
        Application->setWindowTitle(QApplication::translate("Application", "Holographic Recorder", 0, QApplication::UnicodeUTF8));
        actionOpen->setText(QApplication::translate("Application", "Open ...", 0, QApplication::UnicodeUTF8));
        actionOpen->setShortcut(QApplication::translate("Application", "Ctrl+O", 0, QApplication::UnicodeUTF8));
        actionSave->setText(QApplication::translate("Application", "Save ...", 0, QApplication::UnicodeUTF8));
        actionSave->setShortcut(QApplication::translate("Application", "Ctrl+S", 0, QApplication::UnicodeUTF8));
        actionExit->setText(QApplication::translate("Application", "Exit", 0, QApplication::UnicodeUTF8));
        actionExit->setShortcut(QApplication::translate("Application", "Ctrl+Q", 0, QApplication::UnicodeUTF8));
        actionNoDevice->setText(QApplication::translate("Application", "No Device", 0, QApplication::UnicodeUTF8));
        actionSingleShot->setText(QApplication::translate("Application", "SingleShot", 0, QApplication::UnicodeUTF8));
        actionSingleShot->setShortcut(QApplication::translate("Application", "F6", 0, QApplication::UnicodeUTF8));
        actionContinuousShot->setText(QApplication::translate("Application", "ContinuousShot", 0, QApplication::UnicodeUTF8));
        actionContinuousShot->setShortcut(QApplication::translate("Application", "F7", 0, QApplication::UnicodeUTF8));
        actionLoadSettings->setText(QApplication::translate("Application", "Load Settings", 0, QApplication::UnicodeUTF8));
        actionLoadSettings->setShortcut(QApplication::translate("Application", "F8", 0, QApplication::UnicodeUTF8));
        actionStartStressTest->setText(QApplication::translate("Application", "Start Stress Test", 0, QApplication::UnicodeUTF8));
        actionStartStressTest->setShortcut(QApplication::translate("Application", "F9", 0, QApplication::UnicodeUTF8));
        actionTileAdjustmentOff->setText(QApplication::translate("Application", "Off", 0, QApplication::UnicodeUTF8));
        actionTileAdjustmentLinear->setText(QApplication::translate("Application", "Linear", 0, QApplication::UnicodeUTF8));
        actionTileAdjustmentBilinear->setText(QApplication::translate("Application", "Bilinear", 0, QApplication::UnicodeUTF8));
        actionLineFlickerSuppressionOff->setText(QApplication::translate("Application", "Off", 0, QApplication::UnicodeUTF8));
        actionLineFlickerSuppressionLinear->setText(QApplication::translate("Application", "Linear", 0, QApplication::UnicodeUTF8));
        actionLineFlickerSuppressionBilinear->setText(QApplication::translate("Application", "Bilinear", 0, QApplication::UnicodeUTF8));
        actionCalcBlackReference->setText(QApplication::translate("Application", "Calculate Black Reference", 0, QApplication::UnicodeUTF8));
        actionEnableBlackReference->setText(QApplication::translate("Application", "Enable Black Reference", 0, QApplication::UnicodeUTF8));
        actionSaveBlackReference->setText(QApplication::translate("Application", "Save Black Reference", 0, QApplication::UnicodeUTF8));
        actionRestoreBlackReference->setText(QApplication::translate("Application", "Restore Black Reference", 0, QApplication::UnicodeUTF8));
        actionCalcWhiteReference->setText(QApplication::translate("Application", "Calculate White Reference", 0, QApplication::UnicodeUTF8));
        actionEnableWhiteReference->setText(QApplication::translate("Application", "Enable White Reference", 0, QApplication::UnicodeUTF8));
        actionSaveWhiteReference->setText(QApplication::translate("Application", "Save White Reference", 0, QApplication::UnicodeUTF8));
        actionRestoreWhiteReference->setText(QApplication::translate("Application", "Restore White Reference", 0, QApplication::UnicodeUTF8));
        sqrtImage->setText(QApplication::translate("Application", "Square Root", 0, QApplication::UnicodeUTF8));
        sqrtImage->setShortcut(QApplication::translate("Application", "Ctrl+Shift+S", 0, QApplication::UnicodeUTF8));
        linGainImage->setText(QApplication::translate("Application", "High Gain", 0, QApplication::UnicodeUTF8));
        linGainImage->setShortcut(QApplication::translate("Application", "Ctrl+Shift+G", 0, QApplication::UnicodeUTF8));
        actionZoomIn->setText(QApplication::translate("Application", "Zoom In (25%)", 0, QApplication::UnicodeUTF8));
        actionZoomIn->setShortcut(QApplication::translate("Application", "Ctrl++", 0, QApplication::UnicodeUTF8));
        actionZoomOut->setText(QApplication::translate("Application", "Zoom Out (25%)", 0, QApplication::UnicodeUTF8));
        actionZoomOut->setShortcut(QApplication::translate("Application", "Ctrl+-", 0, QApplication::UnicodeUTF8));
        actionNormalSize->setText(QApplication::translate("Application", "Normal Size", 0, QApplication::UnicodeUTF8));
        actionNormalSize->setShortcut(QApplication::translate("Application", "Ctrl+R", 0, QApplication::UnicodeUTF8));
        actionFitToWindow->setText(QApplication::translate("Application", "Fit To Window", 0, QApplication::UnicodeUTF8));
        actionFitToWindow->setShortcut(QApplication::translate("Application", "Ctrl+F", 0, QApplication::UnicodeUTF8));
        actionEditProperties->setText(QApplication::translate("Application", "Configure Axiocam DLL Properties", 0, QApplication::UnicodeUTF8));
        actionAbout->setText(QApplication::translate("Application", "About", 0, QApplication::UnicodeUTF8));
        actionAbout->setShortcut(QApplication::translate("Application", "Ctrl+A", 0, QApplication::UnicodeUTF8));
        actionHistogram->setText(QApplication::translate("Application", "Histogram", 0, QApplication::UnicodeUTF8));
        actionHistogram->setShortcut(QApplication::translate("Application", "Ctrl+H", 0, QApplication::UnicodeUTF8));
        tabWidget->setTabText(tabWidget->indexOf(tab), QApplication::translate("Application", "Camera", 0, QApplication::UnicodeUTF8));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QApplication::translate("Application", "Function Generator", 0, QApplication::UnicodeUTF8));
        tabWidget_2->setTabText(tabWidget_2->indexOf(tab_3), QApplication::translate("Application", "Configuration", 0, QApplication::UnicodeUTF8));
        tabWidget_2->setTabText(tabWidget_2->indexOf(tab_4), QApplication::translate("Application", "Action", 0, QApplication::UnicodeUTF8));
        tabWidget_2->setTabText(tabWidget_2->indexOf(tab_7), QApplication::translate("Application", "Acquisiton", 0, QApplication::UnicodeUTF8));
        groupBox->setTitle(QApplication::translate("Application", "Hexapod", 0, QApplication::UnicodeUTF8));
        hexapodInitializeButton->setText(QApplication::translate("Application", "Initialize", 0, QApplication::UnicodeUTF8));
        hexapodStepSizeLineEdit->setText(QApplication::translate("Application", "0.5", 0, QApplication::UnicodeUTF8));
        hexapodHomeButton->setText(QApplication::translate("Application", "Home", 0, QApplication::UnicodeUTF8));
        hexapodZeroButton->setText(QApplication::translate("Application", "Zero", 0, QApplication::UnicodeUTF8));
        label_4->setText(QApplication::translate("Application", "Step Size:", 0, QApplication::UnicodeUTF8));
        hexapodDButton->setText(QApplication::translate("Application", "\342\206\222", 0, QApplication::UnicodeUTF8));
        hexapodUpButton->setText(QApplication::translate("Application", "\342\226\262", 0, QApplication::UnicodeUTF8));
        hexapodDownButton->setText(QApplication::translate("Application", "\342\226\274", 0, QApplication::UnicodeUTF8));
        hexapodSButton->setText(QApplication::translate("Application", "\342\206\223", 0, QApplication::UnicodeUTF8));
        hexapodWButton->setText(QApplication::translate("Application", "\342\206\221", 0, QApplication::UnicodeUTF8));
        hexapodAButton->setText(QApplication::translate("Application", "\342\206\220", 0, QApplication::UnicodeUTF8));
        hexapodCWButton->setText(QApplication::translate("Application", "CW", 0, QApplication::UnicodeUTF8));
        hexapodCCWButton->setText(QApplication::translate("Application", "CCW", 0, QApplication::UnicodeUTF8));
        autoAcqGroupBox->setTitle(QApplication::translate("Application", "Automated Acquisition", 0, QApplication::UnicodeUTF8));
        autoAcqButton->setText(QApplication::translate("Application", "Start", 0, QApplication::UnicodeUTF8));
        autoAcqStepSizeYLineEdit->setText(QApplication::translate("Application", "1", 0, QApplication::UnicodeUTF8));
        autoAcqXStepCountLineEdit->setText(QApplication::translate("Application", "1", 0, QApplication::UnicodeUTF8));
        xReverseCheckBox->setText(QApplication::translate("Application", "Reverse", 0, QApplication::UnicodeUTF8));
        yReverseCheckbox->setText(QApplication::translate("Application", "Reverse", 0, QApplication::UnicodeUTF8));
        autoAcqYStepCountLineEdit->setText(QApplication::translate("Application", "1", 0, QApplication::UnicodeUTF8));
        xStepCountLabel->setText(QApplication::translate("Application", "X Step:", 0, QApplication::UnicodeUTF8));
        label_10->setText(QApplication::translate("Application", "Step Size:", 0, QApplication::UnicodeUTF8));
        autoAcqStepSizeXLineEdit->setText(QApplication::translate("Application", "1", 0, QApplication::UnicodeUTF8));
        label_9->setText(QApplication::translate("Application", "Y Step:", 0, QApplication::UnicodeUTF8));
        label_8->setText(QApplication::translate("Application", "Reverse:", 0, QApplication::UnicodeUTF8));
        autoAcqStepReverseLineEdit->setText(QApplication::translate("Application", "-1", 0, QApplication::UnicodeUTF8));
        picomotorGroupBox->setTitle(QApplication::translate("Application", "Picomotor", 0, QApplication::UnicodeUTF8));
        picoDecButton->setText(QApplication::translate("Application", "\302\253", 0, QApplication::UnicodeUTF8));
        picoStopButton->setText(QApplication::translate("Application", "\342\254\233", 0, QApplication::UnicodeUTF8));
        picoIncButton->setText(QApplication::translate("Application", "\302\273", 0, QApplication::UnicodeUTF8));
        label_5->setText(QApplication::translate("Application", "Frequency:", 0, QApplication::UnicodeUTF8));
        picoSetFreqButton->setText(QApplication::translate("Application", "Set", 0, QApplication::UnicodeUTF8));
        label_15->setText(QApplication::translate("Application", "Step Interval:", 0, QApplication::UnicodeUTF8));
        picoIncMoveButton->setText(QApplication::translate("Application", "Move", 0, QApplication::UnicodeUTF8));
        syncedSnapshotCheckBox->setText(QApplication::translate("Application", "Sync", 0, QApplication::UnicodeUTF8));
        label_13->setText(QApplication::translate("Application", "Relative:", 0, QApplication::UnicodeUTF8));
        stepIntervalLineEdit->setText(QApplication::translate("Application", "1", 0, QApplication::UnicodeUTF8));
        label_14->setText(QApplication::translate("Application", "Continuous:", 0, QApplication::UnicodeUTF8));
        acquisitionGroupBox->setTitle(QApplication::translate("Application", "Camera Acquisition", 0, QApplication::UnicodeUTF8));
        roiLabel->setText(QApplication::translate("Application", "ROI:", 0, QApplication::UnicodeUTF8));
        exposureLabel->setText(QApplication::translate("Application", "Exposure:", 0, QApplication::UnicodeUTF8));
        continuousAcquisitionCheckBox->setText(QApplication::translate("Application", "Continuous", 0, QApplication::UnicodeUTF8));
        setExposureButton->setText(QApplication::translate("Application", "Set", 0, QApplication::UnicodeUTF8));
        snapshotButton->setText(QApplication::translate("Application", "Snapshot", 0, QApplication::UnicodeUTF8));
        connectionGroupBox->setTitle(QApplication::translate("Application", "Connection", 0, QApplication::UnicodeUTF8));
        label->setText(QApplication::translate("Application", "Camera:", 0, QApplication::UnicodeUTF8));
        label_3->setText(QApplication::translate("Application", "Picomotor:", 0, QApplication::UnicodeUTF8));
        connectPicomotorButton->setText(QApplication::translate("Application", "Connect", 0, QApplication::UnicodeUTF8));
        label_2->setText(QApplication::translate("Application", "Hexapod:", 0, QApplication::UnicodeUTF8));
        connectHexapodButton->setText(QApplication::translate("Application", "Connect", 0, QApplication::UnicodeUTF8));
        connectCameraButton->setText(QApplication::translate("Application", "Connect", 0, QApplication::UnicodeUTF8));
        menuFile->setTitle(QApplication::translate("Application", "File", 0, QApplication::UnicodeUTF8));
        menuCamera->setTitle(QApplication::translate("Application", "Camera", 0, QApplication::UnicodeUTF8));
        menuDevice->setTitle(QApplication::translate("Application", "Device", 0, QApplication::UnicodeUTF8));
        menuImageProcessing->setTitle(QApplication::translate("Application", "Image Processing", 0, QApplication::UnicodeUTF8));
        menuTileAdjustment->setTitle(QApplication::translate("Application", "Tile adjustment", 0, QApplication::UnicodeUTF8));
        menuLineFlickerSuppression->setTitle(QApplication::translate("Application", "Line flicker suppresion", 0, QApplication::UnicodeUTF8));
        menuBlackReference->setTitle(QApplication::translate("Application", "Black Reference", 0, QApplication::UnicodeUTF8));
        menuWhiteReference->setTitle(QApplication::translate("Application", "White Reference", 0, QApplication::UnicodeUTF8));
        menuView->setTitle(QApplication::translate("Application", "View", 0, QApplication::UnicodeUTF8));
        menuConfig->setTitle(QApplication::translate("Application", "Configuration", 0, QApplication::UnicodeUTF8));
        menuHelp->setTitle(QApplication::translate("Application", "Help", 0, QApplication::UnicodeUTF8));
    } // retranslateUi

};

namespace Ui {
    class Application: public Ui_Application {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MCAM_H
