/**
 * @file MCamImage.h
 * @author ggraf
 * @date 14.02.2015
 *
 * @brief header file for mcam image handling
 *
 * Copyright CCD Videometrie GmbH 2015, All rights reserved.
 */
#ifndef MCAMIMAGE_H_
#define MCAMIMAGE_H_

#include "mcam.h"

#include <string>
#include <iostream>
#include <fstream>
#include <QObject>

class Application;


#define MAX_NUMBER_OF_IMAGE_THREADS  15
//#define NUMBER_OF_IMG_BUFFERS     (MAX_NUMBER_OF_IMAGE_THREADS + 1)

typedef enum _imgbuf_stat
{
    ACQ_IMGBUF_UNUSED,    // free buffer - not used / already processed
    ACQ_IMGBUF_WRITING,   // buffer is currently used by USB
    ACQ_IMGBUF_READING,   // buffer will be currently read/ processed
    ACQ_IMGBUF_USED       // buffer retrieval completed but buffer not yet started to process
} Imgbuf_stat;

// image buffer maintainance
typedef struct _imgbuf
{
    unsigned short cameraindex;
    unsigned char *buffer;
    unsigned int bufferSize;
    Imgbuf_stat state;
    long seqno;
    long overwrites;
    long size;
    long long timeStamp;
    void* userParam;
} Buffer_info_t;

typedef struct {
  int index;
  pthread_t tid;
} ThreadPool_task_t;



class MCamImage: QObject
{
    Q_OBJECT
    Application *applicationPtr;
    bool disableQtPainting;
    long activeCameraIndex;
    bool isLinGainImage;
    long multiShotFirstProcessedImage;
    long multiShotImages;
    long arrivedMultiShotImages;
    bool multiShotEnabled;
    bool multiShotComplete;

    // ContinuousShot handling
    bool threadStarted;
    bool rateThreadStarted;
    bool stopProcessing;
    sem_t psem;

    pthread_t threadImageRateMonitorTid;
    ThreadPool_task_t threadPoolTaskInfo[MAX_NUMBER_OF_IMAGE_THREADS];
    pthread_t iTriggerTid;
    Buffer_info_t bufinfo[MAX_NUMBER_OF_IMAGE_THREADS+1];
    pthread_mutex_t bufMutex;
    pthread_mutex_t multiShotMutex;
    int bufferId;

    unsigned short *tmpProcessedImageData[MAX_NUMBER_OF_IMAGE_THREADS];
    int tmpProcessedImageDataLocked[MAX_NUMBER_OF_IMAGE_THREADS];
    void* cameraContext;

    bool swTriggerEnabled;
    long incomingImageCounter;
    long imageCounter;

    bool contShotRunningFlag;
    long contShotRunningCameraIndex;

    bool triggerProcMainRunning;

    long incomingLastImageCounter;
    unsigned long usbLastImageCounter;
    long lastImageCounter;
    long maxColorImageDataSize;
    long paintCounter;
    unsigned long currentFrameTime;
    bool stopTriggerProc;
    bool stopTriggerProcStartError;
    bool cameraChangePending;
    long pendingCameraIndex;
    long pendingSize;

    bool imageThreadStartError;

    // performance measurement
    uint64_t callback_start_us;
    uint64_t setimage_us;
    uint64_t qimage_us;
    uint64_t ipTime_us;
    uint64_t ipTimeSum_us;
    QString rateStr;
    uint64_t lastQis;

    bool histogramEnabled;
    bool headerVerificationError;
    unsigned long imageNumberProcessed; // last image number processed and displayed

    bool mcamSyncMode;
    bool mcamSaveImagesToFileMode;
    int imageWorkerThreads;
    int imageWorkerBuffers;
    bool bufferStessTestStoreImages;
    int numberOfImagesPerLoop;
    int numberOfRawBuffers;
    int hold;
    int bufferingType;
    int axTriggerSetPeriodTime;
    int numberOfloadThreads;
    int loadTypeMask;
    int errorFlag;

    int  mulitShotImageHandler(unsigned short* data, long byteSize);
    int saveRawImageToTIFF(unsigned short* destImage, int index);


public:
    MCamImage(Application *applicationPtr);
    virtual ~MCamImage();

    int init();
    int deInit();
    int selectCamera(long cameraIndex);
    void setHighGain(bool isLinGainImage);
    void enableHistogram(bool doEnable);
    void setSqrt(bool isSqrtImage);
    long setSoftwareTrigger(long cameraIndex, bool enableSWTrigger);
    void *imageProcMain(void *parm);
    void *imageRateMain(void *parm);
    void *triggerProcMain(void *parm);
    bool processImage(unsigned short* data, long byteSize, long long timeStamp, void* userParam, int tindex);
    bool setImage(const QImage* image);
    long doSingleShot(long cameraIndex);
    long saveSingleShot(long cameraIndex, std::string file_name);
    long doContinuousShot(long cameraIndex, bool start);
    void setMultiShot(long images);
    bool isContShotRunning();
    long getActiveCameraIndex();
    bool imageCallback(unsigned short* data, long byteSize, long bufferNumber, long long timeStamp, void* userParam);
    void createQImage(unsigned short* sourceImage, long byteSize, QImage* image);
    void colorTemperatureChanged(long cameraIndex, int value);
    int startImageThread();
    int stopImageThread();
    int lockBufferMutex();

    void executeSaveImage(char* filename);
    unsigned short* queryImageData(long cameraIndex);
    long getImageSize(long cameraIndex);
    QImage* queryQImage(long cameraIndex);

    int unlockBufferMutex();
    bool getHeaderVerificationErrorFlag();
    bool verifyImageHeader(unsigned short* data, long byteSize);
    bool executeDisplayImage(unsigned short* imageData, long sizeInPixel, int tindex);
    void setSyncMode(bool parmSyncMode);
    void setSaveImagesToFileMode(bool parmDoSave);
    void emitStopContShot();
    void refreshStatusLine(unsigned long usbImages, unsigned long delayUsbSum, unsigned long  maxUsbDelay,
    							      unsigned long  delayCameraSum, unsigned long maxCameraDelay,
    								  float usbRate, float inRate, unsigned long inImages, float dispRate);

    void setErrorFlag(int error);
    int getErrorFlag();
signals:
    void updateTransferRate(QString rateStr);
    void contShotStart(bool start);
    int cameraSelected(long cameraIndex);
    bool displayImage(unsigned short* imageData, long sizeInPixel, int tindex);
    void stopContShot();
};

#endif /* MCAMIMAGE_H_ */
