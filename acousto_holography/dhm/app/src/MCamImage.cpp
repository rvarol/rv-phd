/**
 * @file MCamImage.cpp
 * @author ggraf
 * @date 4.02.2015
 *
 * @brief Image handling of mcam
 *
 * Copyright CCD Videometrie GmbH 2015, All rights reserved.
 */
#include <math.h>
#include <Application.hpp>
#include "MCamImage.hpp"
#include "ui_mcam.h"


// context test purposes
//#include "test/context_test.h"

#define HIST_MAX 65535

// table for color temperature calculation
double RgbTab[][3] =
                {
                                { 419.87, 202.46, 72.27 }, // 2000K
                                { 396.73, 214.34, 100.46 }, { 376.68, 223.14, 124.19 }, { 359.03, 229.83, 144.99 },
                                { 343.32, 235.03, 163.53 }, { 329.21, 239.14, 180.19 }, { 316.38, 242.44, 195.22 },
                                { 304.68, 245.11, 208.91 }, { 292.49, 248.87, 214.08 }, { 282.10, 250.86, 225.48 },
                                { 272.43, 252.50, 236.06 }, { 263.45, 253.86, 245.87 },
                                { 255.00, 255.00, 255.00 }, // 5000K
                                { 247.06, 255.95, 263.52 }, { 239.57, 256.76, 271.43 }, { 232.51, 257.43, 278.77 },
                                { 225.86, 258.01, 285.58 }, { 219.56, 258.50, 291.91 }, { 213.54, 258.92, 297.84 },
                                { 207.84, 259.27, 303.35 }, { 202.39, 259.59, 308.50 }, { 197.15, 259.86, 313.35 },
                                { 192.10, 260.09, 317.92 }, { 187.36, 260.29, 322.14 }, { 182.73, 260.47, 326.15 }, // 8000K
                };

void *image_proc_main(void *parm);
static MCamImage* mcamImagePtr;

void *image_rate_main(void *parm)
{
    return mcamImagePtr->imageRateMain(parm);
}

void *image_proc_main(void *parm)
{
    return mcamImagePtr->imageProcMain(parm);
}

void *trigger_proc_main(void *parm)
{
    return mcamImagePtr->triggerProcMain(parm);
}

static BOOL imageCallback(unsigned short* data, long byteSize, long bufferNumber, LONGLONG timeStamp, void* userParam)
{
    return mcamImagePtr->imageCallback(data, byteSize, bufferNumber, timeStamp, userParam);
}

MCamImage::MCamImage(Application *applicationPtr)
{
    this->applicationPtr = applicationPtr;
    mcamImagePtr = this;

    disableQtPainting = false; // for test purposes

    callback_start_us = 0;
    setimage_us = 0;
    qimage_us = 0;
    ipTime_us = 0;
    ipTimeSum_us = 0;

    // continousShot handling
    threadStarted = false;
    rateThreadStarted = false;
    stopProcessing = false;
    bufferId = -1;

    swTriggerEnabled = false;
    stopTriggerProcStartError = false;

    incomingImageCounter = 0;
    imageCounter = 0;

    contShotRunningFlag = false;
    contShotRunningCameraIndex = 0;

    triggerProcMainRunning = false;

    incomingLastImageCounter = 0;
    lastImageCounter = 0;
    maxColorImageDataSize = 0;
    paintCounter = 0;
    currentFrameTime = 0;

    stopTriggerProc = false;

    isLinGainImage = false;

    activeCameraIndex = -1;

    cameraChangePending = false;
    pendingCameraIndex = -1;
    pendingSize = 0;

    lastQis = 0;

    histogramEnabled = false;
    headerVerificationError = false;
    for (int i = 0; i < MAX_NUMBER_OF_IMAGE_THREADS; i++) {
      tmpProcessedImageData[i] = NULL;
      tmpProcessedImageDataLocked[i] = 0;
    }
    cameraContext = NULL;

    imageNumberProcessed = 0;
    imageThreadStartError = false;

    multiShotFirstProcessedImage =  -1;
    multiShotEnabled = false;
    multiShotComplete = false;
    mcamSyncMode = false;
    mcamSaveImagesToFileMode = false;
    bufferStessTestStoreImages = applicationPtr->getCameraIF()->getMcamPropertyPtr()->bufferStessTestStoreImages;
    numberOfImagesPerLoop = applicationPtr->getCameraIF()->getMcamPropertyPtr()->numberOfImagesPerLoop;
    if (numberOfImagesPerLoop < 1)
      numberOfImagesPerLoop = 1;
    numberOfRawBuffers = applicationPtr->getCameraIF()->getMcamPropertyPtr()->numberOfRawBuffers;
    if (numberOfRawBuffers <= 0)
      numberOfRawBuffers=1;
    hold  =applicationPtr->getCameraIF()->getMcamPropertyPtr()->hold;
    bufferingType  =applicationPtr->getCameraIF()->getMcamPropertyPtr()->bufferingType;

    imageWorkerThreads = applicationPtr->getCameraIF()->getMcamPropertyPtr()->imageWorkerThreads;
    if (imageWorkerThreads < 1)
      imageWorkerThreads = 1;
    if (imageWorkerThreads > MAX_NUMBER_OF_IMAGE_THREADS)
      imageWorkerThreads = MAX_NUMBER_OF_IMAGE_THREADS;
    imageWorkerBuffers = imageWorkerThreads+1;
    arrivedMultiShotImages = 0;
    connect(this, SIGNAL(updateTransferRate(QString)), applicationPtr, SLOT(updateTransferRate(QString)));
    connect(this, SIGNAL(contShotStart(bool)), applicationPtr, SLOT(contShotStart(bool)));
    connect(this, SIGNAL(cameraSelected(long)), applicationPtr, SLOT(cameraSelected(long)));
    connect(this, SIGNAL(displayImage(unsigned short*, long, int)), applicationPtr, SLOT(displayImage(unsigned short*, long, int)));
    connect(this, SIGNAL(stopContShot()), applicationPtr, SLOT(stopContShot()));
}

MCamImage::~MCamImage()
{
  for (int i = 0; i < MAX_NUMBER_OF_IMAGE_THREADS; i++)
  if (tmpProcessedImageData[i] != NULL)
    free(tmpProcessedImageData[i]);
}

int MCamImage::init()
{
    return startImageThread();
}

int MCamImage::deInit()
{
    return stopImageThread(); //synchronous
}

int MCamImage::lockBufferMutex()
{
    return pthread_mutex_lock(&bufMutex);
}

int MCamImage::unlockBufferMutex()
{
    return pthread_mutex_unlock(&bufMutex);
}

void MCamImage::setHighGain(bool isLinGainImage)
{
    this->isLinGainImage = isLinGainImage;
}

void MCamImage::enableHistogram(bool doEnable) {
	histogramEnabled = doEnable;
}

long MCamImage::setSoftwareTrigger(long cameraIndex, bool enableSWTrigger)
{
    MCAM_LOG_INIT("MCamImage::setSoftwareTrigger")
    if (cameraIndex < 0)
        return NODEVICEFOUND;
    swTriggerEnabled = enableSWTrigger;
    long result = McammSetSoftwareTrigger(cameraIndex, enableSWTrigger);
    MCAM_LOGFI_INFO("set to %d, result=%ld", swTriggerEnabled, result);
    result = McammSetTriggerWaitFrameDelay(cameraIndex, swTriggerEnabled); // camera return busy until it is possible to trigger
    MCAM_LOGFI_INFO("wait frame delay set to %d, result=%ld", swTriggerEnabled, result);
    return result;
}


// caution: no buffers allocated yet
int MCamImage::startImageThread()
{
    MCAM_LOG_INIT("MCamImage::startImageThread")
    int i, ret = 0;

    stopProcessing = false;
    bufferId = -1;
    for (i = 0; i < imageWorkerBuffers; i++) {
        bufinfo[i].state = ACQ_IMGBUF_UNUSED;
        bufinfo[i].buffer = NULL;
        bufinfo[i].bufferSize = 0;
        bufinfo[i].seqno = 0;
        bufinfo[i].overwrites = 0;
    }

    pthread_mutex_init(&bufMutex, NULL);
    pthread_mutex_init(&multiShotMutex, NULL);

    sem_init(&psem, 0, 0);

    imageThreadStartError = false;
    for (i = 0; i < imageWorkerThreads; i++) {
      int ret = 0;
      threadPoolTaskInfo[i].index = i;
      ret = pthread_create(&threadPoolTaskInfo[i].tid, NULL, &image_proc_main, (void*) &threadPoolTaskInfo[i]);
      if (ret != 0) {
         imageThreadStartError = true;
         MCAM_LOGF_ERROR("pthread_create #%d failed, ret=%d!", i, ret);
      }
      // decrease priority
#ifdef _WIN32
      bool res = false;
      if ((STRESSTEST_IMGDELAY & applicationPtr->getCameraIF()->getMcamPropertyPtr()->stressTestMask) != 0) {
        res = SetThreadPriority(threadPoolTaskInfo[i].tid.h, THREAD_PRIORITY_LOWEST);
        if (!res)
            MCAM_LOGF_ERROR("SetThreadPriority ret=%d lastError=%d\n", res, GetLastError());
      }
#else
      int policy = SCHED_OTHER;
      int maxp, minp, sched;
      struct sched_param schedparam;

      schedparam.sched_priority = 0;
      ret = pthread_setschedparam(pthread_self(), policy, &schedparam);
      if (ret != 0) {
        MCAM_LOGF_ERROR ("pthread_setschedparam ret=%d policy=%d required_prio=%d",
                   ret, policy, schedparam.sched_priority);
      } else {
        MCAM_LOGF_INFO ("OK pthread_setschedprio ret=%d policy=%d required_prio=%d (minp=%d maxp=%d)",
                   ret, policy, schedparam.sched_priority, minp, maxp);
       }

#endif
    }
    // start image rate thread
    ret = pthread_create(&threadImageRateMonitorTid, NULL, &image_rate_main, NULL);
    if (ret != 0) {
      imageThreadStartError = true;
      MCAM_LOGF_ERROR("pthread_create rate monitor failed, ret=%d", ret);
    }
    return ret;
}


int MCamImage::selectCamera(long cameraIndex) {
  MCAM_LOG_INIT("MCamImage::cameraSelected")
  long size = 0;
  long maxSize = 0;
  long result = NOERR;
  BOOL hasColor = false;
  int ret = 0;

  MCAM_LOGFI_INFO("cameraSelected, try to change to cameraIndex=%d", cameraIndex);

  if (activeCameraIndex == cameraIndex)
    return 0;
  result = McammGetMaxRawImageDataSize(cameraIndex, &size);
  if (result != NOERR) {
    MCAM_LOGFI_ERROR("McammGetMaxRawImageDataSize failed, result = %ld", result);
    return 1;
  }
  cameraChangePending = true;
  pendingCameraIndex = cameraIndex;
  result = McammHasBitsPerPixel(cameraIndex, MCAM_BPP_COLOR, &hasColor);
  if (result == NOERR && !hasColor)
    result = McammHasBitsPerPixel(cameraIndex, MCAM_BPP_COLOR_8, &hasColor);
  if (result == NOERR && !hasColor)
    result = McammHasBitsPerPixel(cameraIndex, MCAM_BPP_COLOR_12, &hasColor);

  pendingSize = size;
  if (hasColor)
    pendingSize *= 3;

  MCAM_LOGFI_INFO("trigger change to cameraIndex=%d size=%ld bytes", pendingCameraIndex, pendingSize);
  for (int i = 0; i < imageWorkerThreads; i++)
    if (tmpProcessedImageData[i] != NULL)
      free(tmpProcessedImageData[i]);

  result = McammGetMaxImageDataSize(cameraIndex, &maxSize);
  if (result == NOERR)  {
    for (int i = 0; i < imageWorkerThreads; i++) {
        tmpProcessedImageData[i] = (unsigned short *) malloc(maxSize);
      if (tmpProcessedImageData[i] == NULL) {
          MCAM_LOGFI_INFO("cannot allocate memory");
          ret = 1;
          break;
      }
    }
  } else {
    MCAM_LOGFI_INFO("McammGetMaxImageDataSize failed, result=%d", result);
    ret = 1;
  }
  imageNumberProcessed = 0;
  sem_post(&psem);

  return ret;
}

int MCamImage::stopImageThread()
{
    MCAM_LOG_INIT("MCamImage::stopImageThread")
    int done = 0;
    int i;
    int ret = 0;
    stopProcessing = true;

    for (i = 0; i < imageWorkerThreads; i++) {
      sem_post(&psem);
    }
    for (i = 0; i < 100; i++) {
        if ((!threadStarted) && (!rateThreadStarted)) {
            done = 1;
            break;
        }
        MCamUtil::sleep(50);
    }
    if (done) {
        if (!imageThreadStartError) {
          MCAM_LOGF_STATUS("joining rate monitor thread");
          pthread_join(threadImageRateMonitorTid, NULL);
          for (i = 0; i < imageWorkerThreads; i++) {
            MCAM_LOGF_STATUS("joining thread #%d", i);
            pthread_join(threadPoolTaskInfo[i].tid, NULL);
         }
      }
      ret = 0;
    } else {
        ret = 1;
        MCAM_LOGF_ERROR("stopImageProcessing failed!");
    }
    return ret;
}

// trigger  new images with low latency in a loop
// use case: request a well defined number of images in a user controlled speed
void *MCamImage::triggerProcMain(void *parm)
{
    MCAM_LOG_INIT("MCamImage::triggerProcMain")
    long result;
    BOOL ready = false;
    triggerProcMainRunning = true;
    MCAM_LOGF_INFO("started sw trigger thread");
    while (!stopTriggerProc) {
        result = McammExecuteSoftwareTrigger(activeCameraIndex);
        if (result != NOERR) {
            if (result != CAMERABUSY) {
                MCAM_LOGF_ERROR("#####ERROR McammExecuteSoftwareTrigger result=%ld", result);
                break;
            } else {
                MCamUtil::sleep(5);
            }
        }
    }
    MCAM_LOGF_INFO("SW trigger thread ends");
    triggerProcMainRunning = false;
    return NULL;
}

// used by singleShot and ContShot processing
// input:  raw camera image RGB
// output: QImage
void MCamImage::createQImage(unsigned short* imageData, long byteSize, QImage* image)
{
    MCAM_LOG_INIT("MCamImage::createQImage")
    IMAGE_HEADER* header = (IMAGE_HEADER*) imageData;

    long width = 0;
    long height = 0;
    long hist[HIST_MAX +1];
    bool isColorImage = 0;
    unsigned short* pixel = NULL;
    uint8_t *pixel_8 = NULL;
    QRgb* line = NULL;
    int blue, green, red, corr, basket, basketvalue;

    for (int i = 0; i <= HIST_MAX; i++)
        hist[i] = 0;

    width = header->roiWidth / header->binX / header->subSampX;
    height = header->roiHeight / header->binY / header->subSampY;

    isColorImage = header->bitsPerPixel == MCAM_BPP_COLOR || header->bitsPerPixel == MCAM_BPP_COLOR_12 ||header->bitsPerPixel == MCAM_BPP_COLOR_8;

    // painting raw camera data to image
    pixel = (unsigned short*) imageData + header->headerSize / 2;
    pixel_8 = (uint8_t *) pixel;

    if (histogramEnabled || isLinGainImage) {
      // create histogram
      if (header->bitsPerPixel == MCAM_BPP_COLOR_8 || header->bitsPerPixel == MCAM_BPP_MONO_8) {
        basket = (255 / width) + 1;
        for (int y = 0; y < height; y++)
              for (int x = 0; x < width; x++){
                  if (isColorImage) {
                      hist[*pixel_8++]++;
                      hist[*pixel_8++]++;
                      hist[*pixel_8++]++;
                  } else {
                      hist[*pixel_8++]++;
                  }
              }
      } else {
        basket = (16383 / width) + 1;
        for (int y = 0; y < height; y++)
          for (int x = 0; x < width; x++){
              if (isColorImage) {
                  hist[*pixel++]++;
                  hist[*pixel++]++;
                  hist[*pixel++]++;
              } else {
                  hist[*pixel++]++;
              }
          }
      }
    }
    if (histogramEnabled) {
      pixel = (unsigned short*) imageData + header->headerSize / 2;
      pixel_8 = (uint8_t *) pixel;

      for(int x=0;x<16384/basket;x++) {
        basketvalue = hist[basket*x];
        for(int y=1;y<basket;y++){
          basketvalue += hist[basket*x+y];
        }
        corr = (int32_t)(sqrt((double)basketvalue) + 0.5);
        if(corr >= height-1)
          corr = height-2;
        if (header->bitsPerPixel == MCAM_BPP_COLOR_8 || header->bitsPerPixel == MCAM_BPP_MONO_8) {
          if (isColorImage) {
            for(int y=1;y<=corr;y++){
              pixel_8[3*(y * width + x)] = 255;
              pixel_8[3*(y * width + x)+1] = 255;
              pixel_8[3*(y * width + x)+2] = 255;
            }
          }
          else {
            for(int y=1;y<=corr;y++)
              pixel_8[y * width + x] = 255;
          }
        } else {
          if (isColorImage) {
            for(int y=1;y<=corr;y++){
              pixel[3*(y * width + x)] = 4095;
              pixel[3*(y * width + x)+1] = 4095;
              pixel[3*(y * width + x)+2] = 4095;
            }
          }
          else {
            for(int y=1;y<=corr;y++)
              pixel[y * width + x] = 4095;
          }
        }
      }
    }

    long entries = width*height;
    long lowerlimit = 0;
    long upperlimit = 0;
    int i = 0;
    int error = 0;

    if (histogramEnabled || isLinGainImage) {
      if (isColorImage)
        entries *= 3;
      while (lowerlimit < entries/100) {
        lowerlimit += hist[i++];
        if (i > HIST_MAX)
          break;
      }
      lowerlimit = i;

      i = HIST_MAX;
      while(upperlimit < entries/100) {
        if (i <= 0)
          break;
        upperlimit += hist[i--];
      }
      upperlimit = i;
      if (upperlimit < 1)
          upperlimit = 1;

      if(upperlimit <= lowerlimit)
        lowerlimit = upperlimit - 1;

      for(i=0;i<lowerlimit;i++) {
        if (i > HIST_MAX)
          break;
        hist[i] = 0;
      }
      for(i=lowerlimit;i<upperlimit;i++) {
        if (i > HIST_MAX)
          break;
        hist[i] = 255*(i-lowerlimit)/(upperlimit-lowerlimit);
      }
      for(i=upperlimit;i<=HIST_MAX;i++)
        hist[i] = 255;
    }

    pixel = (unsigned short*) imageData + header->headerSize / 2;
    pixel_8 = (uint8_t *) pixel;

    for (int y = 0; y < height; ++y) {
        line = (QRgb*) image->scanLine(y);
        if (!isLinGainImage) {
            if (header->bitsPerPixel == MCAM_BPP_COLOR || header->bitsPerPixel == MCAM_BPP_MONO) {
                for (int x = 0; x < width; ++x) {
                  if (isColorImage) {
                      blue = *pixel++ >> 6;
                      green = *pixel++ >> 6;
                      red = *pixel++ >> 6;
                  } else {
                      red = green = blue = *pixel++ >> 6;
                  }
                  line[x] = qRgb(red, green, blue);
                }
              } else if (header->bitsPerPixel == MCAM_BPP_COLOR_12 || header->bitsPerPixel == MCAM_BPP_MONO_12) {
                 for (int x = 0; x < width; ++x) {
                     if (isColorImage) {
                         blue = *pixel++ >> 4;
                         green = *pixel++ >> 4;
                         red = *pixel++ >> 4;
                     } else {
                         red = green = blue = *pixel++ >> 4;
                     }
                     line[x] = qRgb(red, green, blue);
                 }
            } else if (header->bitsPerPixel == MCAM_BPP_COLOR_8 || header->bitsPerPixel == MCAM_BPP_MONO_8) { // 8 bit
              for (int x = 0; x < width; ++x) {
                if (isColorImage) {
                    blue = *pixel_8++;
                    green = *pixel_8++;
                    red = *pixel_8++;
                } else {
                    red = green = blue = *pixel_8++;
                }
                line[x] = qRgb(red, green, blue);
              }
           } else {
             if (error == 0) {
                MCAM_LOGF_ERROR("unsupported bits per pixel: bpp=%ld", header->bitsPerPixel);
                error = 1;
             }
           }
        } else {
            // High Gain
            if (header->bitsPerPixel == MCAM_BPP_COLOR_8 || header->bitsPerPixel == MCAM_BPP_MONO_8) {
              // 8 bit
              for (int x = 0; x < width; ++x) {
                 if (isColorImage) {
                   // color
                   blue = hist[*pixel_8++];
                     if (blue < 0)
                         blue = 0;
                     if (blue > 255)
                         blue = 255;
                     green = hist[*pixel_8++];
                     if (green < 0)
                         green = 0;
                     if (green > 255)
                         green = 255;
                     red = hist[*pixel_8++];
                     if (red < 0)
                         red = 0;
                     if (red > 255)
                         red = 255;
                 } else {
                     // bw
                     red = green = blue = hist[*pixel_8++];
                     if (blue < 0)
                         red = green = blue = 0;
                     if (blue > 255)
                         red = green = blue = 255;
                 }
                 line[x] = qRgb(red, green, blue);
              }
            } else {
              for (int x = 0; x < width; ++x) {
                  if (isColorImage) {
                    // color
                    blue = hist[*pixel++];
                      if (blue < 0)
                          blue = 0;
                      if (blue > 255)
                          blue = 255;
                      green = hist[*pixel++];
                      if (green < 0)
                          green = 0;
                      if (green > 255)
                          green = 255;
                      red = hist[*pixel++];
                      if (red < 0)
                          red = 0;
                      if (red > 255)
                          red = 255;
                  } else {
                      // bw
                      red = green = blue = hist[*pixel++];
                      if (blue < 0)
                          red = green = blue = 0;
                      if (blue > 255)
                          red = green = blue = 255;
                  }
                  line[x] = qRgb(red, green, blue);
              }
            }
        }
    }
}

// used by MCamImage::imageProcMain (ContShot)
// measure and display image
// allocates QImage, free in setImage()

// return true on error
bool MCamImage::verifyImageHeader(unsigned short* data, long byteSize) {
  MCAM_LOG_INIT("MCamImage::verifyImageHeader")

  IMAGE_HEADER* header = (IMAGE_HEADER*) data;
  bool returnFlag = false;
  long pixelSizeBytes = 0;
  long chkByteSize = 0;
  /*
  long rawSizeBytesNumPackets = 0;
  long rawChkByteSize = 0;
  */
  if (header->binY != header->binX) {
         MCAM_LOGF_ERROR("imageNo=%d unsupported binning: binX=%d != binY=%d, finalBinXY=%d finalBitsPerPixel=%d",
             header->imageNumber, header->binX, header->binY, header->finalBinXY, header->finalBitsPerPixel);
         returnFlag = true;
  }

  // size verification
  switch (header->bitsPerPixel) {
    case 8:
      pixelSizeBytes = 1;
      break;
    case 12:
    case 14:
      pixelSizeBytes = 2;
      break;
    case 24:
      pixelSizeBytes = 3;
      break;
    case 36:
    case 42:
      pixelSizeBytes = 6;
      break;
    default:
      MCAM_LOGF_ERROR("unsupported bits per pixel: bpp=%ld", header->bitsPerPixel);
      headerVerificationError = true;
      return false;
  }
  chkByteSize = ((header->roiWidth / header->binX / header->subSampX) * (header->roiHeight / header->binY / header->subSampY) * pixelSizeBytes) + 1024;
  if ((chkByteSize % 16384) != 0) {
    chkByteSize = ((chkByteSize / 16384) + 1) * 16384;
  }
  if (chkByteSize != byteSize) {
    returnFlag = true;
    MCAM_LOGF_ERROR("chkbyteSize=%ld byteSize=%ld width=%d height=%d binX=%d subSampX=%d binY=%d subsampY=%d bitsPerPixel=%d finalBitsPerPixel=%d",
           chkByteSize, byteSize, header->roiWidth, header->roiHeight, header->binX, header->subSampX,
           header->binY, header->subSampY, header->bitsPerPixel, header->finalBitsPerPixel);
  }

  /*
  rawSizeBytesNumPackets = header->numPackets * 16384;
  rawChkByteSize =(((header->roiWidth / header->binX / header->subSampX) * (header->roiHeight / header->binY / header->subSampY)))
                      * ((header->bytesPerPixel >> 16) & 0xffff) / (header->bytesPerPixel & 0xffff);
  if (rawSizeBytesNumPackets < rawChkByteSize) {
    MCAM_LOGF_ERROR("plausicheck failed rawSizeBytesNumPackets %ld < %ld rawChkByteSize %x", rawSizeBytesNumPackets, rawChkByteSize,header->bytesPerPixel);
    returnFlag = true;
  }
  */
  return returnFlag;
}

// provides status line and monitors image timeouts
void *MCamImage::imageRateMain(void *parm)
{
  MCAM_LOG_INIT("MCamImage::imageRateMain")
  long lastIimageCounter = -1;
  float imgDelaySum=0;
  unsigned long maxImgDelayUsb=0;
  unsigned long maxImgDelayCam=0;
  unsigned long totImages=0;
  unsigned long usbImages;
  unsigned long inImages=0;
  long updateTimeDiff = 1000000;
  int timeoutCounter = 0;
  int sleepCounter = 1;

  rateThreadStarted = true;

  MCAM_LOGF_STATUS("image thread rate monitor started");

  while (!stopProcessing) {
    MCamUtil::sleep(updateTimeDiff/1000/5);
    sleepCounter++;
    if ((sleepCounter % 5) != 0)
      continue;
    if (activeCameraIndex < 0)
      continue;
    if (contShotRunningCameraIndex != -1) { // not yet stopped
      if (lastImageCounter < 0) {
          unsigned long delayUsbSum, maxUsbDelay;
          unsigned long delayCameraSum, maxCameraDelay;

          // initialize once
           // get statistics from USB Layer (incoming images!)
          McammUSBGetStatistics(activeCameraIndex, &usbLastImageCounter,
                          &delayUsbSum, &maxUsbDelay, &delayCameraSum, &maxCameraDelay);
            callback_start_us = MCamUtil::getTimeMiroseconds();
            lastImageCounter = imageCounter;
            incomingLastImageCounter = incomingImageCounter;

            ipTimeSum_us = 0;
            setimage_us = 0;
            qimage_us = 0;
            paintCounter = 0;
            imgDelaySum = 0 ;
            totImages = 0;
            maxImgDelayUsb = 0;
            maxImgDelayCam = 0;
            usbImages = 0;
            inImages= 0;
        } else {
            unsigned long delayUsbSum, maxUsbDelay;
            unsigned long delayCameraSum, maxCameraDelay;
            // measure back to last call
            uint64_t callback_diff_us = MCamUtil::getTimeMiroseconds() - callback_start_us;
            float f = (imageCounter - lastImageCounter) * 1000000;
            if (callback_diff_us > 0)
                f /= callback_diff_us;
            else
                f = 0;
            inImages += incomingImageCounter - incomingLastImageCounter;
            float fi = (incomingImageCounter - incomingLastImageCounter) * 1000000;
            if (callback_diff_us > 0)
                fi /= callback_diff_us;
            else
                fi = 0;

            float fp = paintCounter * 1000000;
            if (setimage_us + qimage_us > 0)
                fp /= setimage_us + qimage_us;
            else
                fp = 0;

            // get statistics from USB Layer (incoming images!)
            McammUSBGetStatistics(activeCameraIndex, &usbImages,
                          &delayUsbSum, &maxUsbDelay, &delayCameraSum, &maxCameraDelay);

            maxImgDelayUsb = maxUsbDelay;
            maxImgDelayCam = maxCameraDelay;

            float fu = 0;
            if (usbImages > usbLastImageCounter) {
              timeoutCounter = 0;
              fu = (usbImages - usbLastImageCounter) * 1000000;
              if (callback_diff_us > 0)
                   fu /= callback_diff_us;
               else
                   fu = 0;
            }
            float ipAvgTime = 0;
            if (imageCounter > lastImageCounter) {
              timeoutCounter = 0;
              ipAvgTime = ipTimeSum_us / (1000 * (imageCounter - lastImageCounter));
            } else
              ipAvgTime = 0;
            timeoutCounter++;
            MCAM_LOGF_INFO("CAM#%ld images= %ld elapsed time = %lld us ipTimeAvgPerImage_us = %.1f ms images=%ld UsbRate=%5.2f InRate=%5.2f FPS (Imgs=%lu UsbX=%lu us CamX=%lu us)",
                            activeCameraIndex, imageCounter, callback_diff_us, ipAvgTime,
                            imageCounter - lastImageCounter, fu, fi,
                            inImages, maxImgDelayUsb, maxImgDelayCam);

            refreshStatusLine(usbImages, delayUsbSum, maxUsbDelay,
                        delayCameraSum, maxCameraDelay,
                      fu, fi,  inImages, f);

            if (contShotRunningCameraIndex != -1) { // not yet stopped
              emit updateTransferRate(rateStr);
              BOOL inMemory = false;
              BOOL hold = false;

              if (timeoutCounter > 120) {
                if (errorFlag == 0)
                  setErrorFlag(READERROR);
                MCAM_LOGF_ERROR("Timeout - no image after %d s -> stop ContShot",  timeoutCounter/2);
                emitStopContShot();
              }
            }

            callback_start_us = MCamUtil::getTimeMiroseconds();
            lastImageCounter = imageCounter;
            incomingLastImageCounter = incomingImageCounter;
            usbLastImageCounter = usbImages;
            ipTimeSum_us = 0;
            setimage_us = 0;
            qimage_us = 0;
            paintCounter = 0;
        }
    }
  }
  rateThreadStarted = false;
  return NULL;
}
// cont shot only
bool MCamImage::processImage(unsigned short* data, long byteSize, long long timeStamp, void* userParam, int tindex)
{
    MCAM_LOG_INIT("MCamImage::processImage")
    IMAGE_HEADER* header = (IMAGE_HEADER*) data;
    QImage* image = NULL;
    uint64_t qis = MCamUtil::getTimeMiroseconds();
    static float imgDelaySum=0;
    static unsigned long maxImgDelayUsb=0;
    static unsigned long maxImgDelayCam=0;
    static unsigned long totImages=0;
    static unsigned long usbImages;
    static unsigned long inImages=0;
//    int reason;
    int bytesPerPixel = 0;
    int wait= 0;

    if (verifyImageHeader(data, byteSize)) {
      headerVerificationError = true;
      return false;
    }

    qimage_us += MCamUtil::getTimeMiroseconds() - qis;
    qis = MCamUtil::getTimeMiroseconds();

    // byte size to pixelSize
    if (header->bitsPerPixel == MCAM_BPP_MONO_8 || header->bitsPerPixel == MCAM_BPP_COLOR_8)
      bytesPerPixel = 1;
    else
      bytesPerPixel = 2;

    emit displayImage(data, byteSize/bytesPerPixel, tindex);

    qimage_us += MCamUtil::getTimeMiroseconds() - qis;
    qimage_us -= ipTime_us;
    ipTimeSum_us += ipTime_us;

    imageCounter++;

    // wait until image has been displayed
    do {
     MCamUtil::sleep(20);
     if (wait++ > 100) {
       MCAM_LOGF_ERROR("timeout waiting for image %ld to be displayed", header->imageNumber);
       break;
     }
    } while (imageNumberProcessed < header->imageNumber);
    return true;
}

void MCamImage::refreshStatusLine(unsigned long usbImages, unsigned long delayUsbSum, unsigned long  maxUsbDelay,
							      unsigned long  delayCameraSum, unsigned long maxCameraDelay,
								  float usbRate, float inRate, unsigned long inImages, float dispRate ) {

  static unsigned long usbLastImageCounter;
	static uint64_t lastTimestamp_us;
	static float last_fu;

    uint64_t current_us = MCamUtil::getTimeMiroseconds();
    uint64_t diff_us = current_us - lastTimestamp_us;
    char rateBuffer[512];

    if (!contShotRunningFlag)
    memset(rateBuffer, '\0', sizeof(rateBuffer));
    sprintf(rateBuffer, "Usb: %5.1f fps  UsbImgs: %ld MaxDelays:(Usb=%lu us Cam=%lu us) In: %.1f fps InImgs=%lu Disp: %.1f fps",
        usbRate, usbImages,maxUsbDelay, maxCameraDelay, inRate, inImages, dispRate);
    rateStr = rateBuffer;

    if (contShotRunningCameraIndex != -1) // not yet stopped
      emit updateTransferRate(rateStr);
}

void MCamImage::setErrorFlag(int error) {
  errorFlag = error;
}
int MCamImage::getErrorFlag() {
  return errorFlag;
}


// cont shot: incoming images from "MCamImage::imageCallback"
// number of threads on this function: imageWorkerThreads
void *MCamImage::imageProcMain(void *parm)
{
    MCAM_LOG_INIT("MCamImage::imageProcMain")
    int i;
    int found = 0;
    long oldest_seqno = 0;

    threadStarted = true;
    lastQis = 0;
    ThreadPool_task_t *tInfo = (ThreadPool_task_t*) parm;  // points to thread specific info

    MCAM_LOGF_STATUS("image thread index=%d started", tInfo->index);

    while (!stopProcessing) {
        sem_wait(&psem);
        if (cameraChangePending) {
            // a camera change was triggered --> check if idle and then allocate new buffers (different size!)
           MCAM_LOGF_INFO("cameraChangePending detected, pendingCameraIndex=%ld", pendingCameraIndex);
           bool found = false;
           lockBufferMutex();
           for (int i = 0; i < imageWorkerBuffers; i++) {
             if (bufinfo[i].state != ACQ_IMGBUF_UNUSED)
               found=true;
           }

           if (found) {
               MCAM_LOGF_INFO("used buffer found ...");
           } else {
             for (int i = 0; i < imageWorkerBuffers; i++) {
               if (bufinfo[i].buffer != NULL) {
                 delete [] bufinfo[i].buffer;
                 bufinfo[i].bufferSize = 0;
               }
               bufinfo[i].buffer = new unsigned char [pendingSize];
               bufinfo[i].bufferSize = pendingSize;
               MCAM_LOGF_INFO("allocated buffer #%d, size=%ld bytes", i, pendingSize);
             }
             activeCameraIndex = pendingCameraIndex;
             cameraChangePending = false;
             // confirm to Application
             emit cameraSelected(activeCameraIndex);
           }
           unlockBufferMutex();
        }
        found = -1;
        if (!stopProcessing) {
            int usedBufferCount;

            lockBufferMutex();
            usedBufferCount = 0;
            oldest_seqno = LONG_MAX;
            for (i = 0; i < imageWorkerBuffers; i++) {
                if (bufinfo[i].state == ACQ_IMGBUF_USED || bufinfo[i].state == ACQ_IMGBUF_READING)
                  usedBufferCount++;
                if (bufinfo[i].state == ACQ_IMGBUF_USED) {
                    if (bufinfo[i].seqno < oldest_seqno) {
                        oldest_seqno = bufinfo[i].seqno;
                        found = i;
                    }
                }
            }
            if (found >= 0) {
                bufinfo[found].state = ACQ_IMGBUF_READING;
                unlockBufferMutex();
            } else {
                unlockBufferMutex();
                continue;
            }
            IMAGE_HEADER *pheader = (IMAGE_HEADER *) bufinfo[found].buffer;
            mulitShotImageHandler((unsigned short*) bufinfo[found].buffer, (long) bufinfo[found].size);
            if (multiShotEnabled)
              MCAM_LOGF_INFO("processing image #%d seqNo=%d (arrivedMultiShotImages #%d)", pheader->imageNumber, bufinfo[found].seqno, arrivedMultiShotImages);
            else
              MCAM_LOGF_INFO("processing image #%d seqNo=%d", pheader->imageNumber, bufinfo[found].seqno);

            bool processRawImage = applicationPtr->getCameraIF()->getColorMatrixMode(activeCameraIndex) <= mcammPipelineStageExceptMatrix;
            if (found >= 0) {
                // process the image
                // call processing if applicable
                if (processRawImage) {
                    long selectedBisPerPixel = 0;
                    void *currentContext = cameraContext;
#ifdef MCAM_CONTEXT_TEST
                    // converts to V1_00 or V1_10 or keeps V1_20 context versions
                    currentContext = contextVersionTest(cameraContext);
#endif
                    long result;
                    unsigned short *destImage = NULL;
                    if (applicationPtr->getCameraIF()->getColorMatrixMode(activeCameraIndex) == mcammPipelineStageExceptMatrix) {
                      destImage = (unsigned short*) bufinfo[found].buffer;
                      result = McammExecuteIPFunction(currentContext, NULL, (unsigned short*) bufinfo[found].buffer);
                      if (result != NOERR)
                        setErrorFlag(result);
                    }
                    else {
                      // no IPProcessing done yet
                      if (applicationPtr->getCameraIF()->getMcamPropertyPtr()->rawImageMode) {
                        // special test: deliver raw image
                        char fileName[2048];
                        static int imageCount;
                        if (imageCount + 1 > applicationPtr->getCameraIF()->getMcamPropertyPtr()->rawImageMode)
                          imageCount = 0;
                        if (mcamSaveImagesToFileMode) {
                          sprintf(fileName, "McamRawAutoImage_%d.tif", imageCount++);
                          result = McammSaveRawImageToTIFF(activeCameraIndex, (unsigned short*) bufinfo[found].buffer, fileName);
                        }
                        destImage = (unsigned short*) bufinfo[found].buffer;
                        result = NOERR;
                      } else {
                        if (tmpProcessedImageDataLocked[tInfo->index] == 0) {
                           tmpProcessedImageDataLocked[tInfo->index] = 1;
                           result = McammExecuteIPFunction(currentContext, tmpProcessedImageData[tInfo->index], (unsigned short*) bufinfo[found].buffer);
                           if (result != NOERR)
                             setErrorFlag(result);
                           destImage = tmpProcessedImageData[tInfo->index];
                        } else {
                           // thread busy -> discard
                          /*
                           static int d;
                           printf("d");
                           if (d++ > 80) {
                              printf("\n");
                              d = 0;
                           }
                           */
                           destImage = NULL;
                        }
                      }
                    }
                    if (result == NOERR && destImage != NULL) {
                      // calculate new image size, because bufinfo[found].size is the raw image size
                      IMAGE_HEADER *header = (IMAGE_HEADER *) destImage;
                      long imageByteSize = 0;
                      int bytesPerPixel = 0;

                      if (header->finalBitsPerPixel <= 8)
                        bytesPerPixel = 1;
                      else if (header->finalBitsPerPixel <= 16)
                         bytesPerPixel = 2;
                      else if (header->finalBitsPerPixel <= 24)
                          bytesPerPixel = 3;
                      else
                        bytesPerPixel = 6;
                      // correct on rawImage mode
                      if (applicationPtr->getCameraIF()->getMcamPropertyPtr()->rawImageMode) {
                        // no color expansion to 3 x
                        if (bytesPerPixel == 3)
                          bytesPerPixel = 1;
                        else if (bytesPerPixel == 6)
                          bytesPerPixel = 2;
                      }
                      imageByteSize = 1024 + (bytesPerPixel * (header->roiWidth / header->binX / header->subSampX) * (header->roiHeight / header->binY / header->subSampX));
                      // round to 16k
                      if ((imageByteSize % 16384) != 0)
                        imageByteSize = ((imageByteSize / 16384) + 1) * 16384;

                        processImage(destImage, imageByteSize, bufinfo[found].timeStamp,
                                  bufinfo[found].userParam,tInfo->index);
                      	if (mcamSaveImagesToFileMode)
                      		saveRawImageToTIFF(destImage,arrivedMultiShotImages);
                    //  printf("thread #%d processing image #%d DONE\n",tInfo->index, header->imageNumber);
                    }
                    else if (destImage != NULL){
                      MCAM_LOGF_ERROR("image processing failed McammExecuteIPFunction. result=%d", result);
                    }
                } else { //processRawImage
                  // image already fully processd
                  processImage((unsigned short*) bufinfo[found].buffer, (long) bufinfo[found].size, bufinfo[found].timeStamp,
                                                  bufinfo[found].userParam, -1);
                }

            } // found >= 0
            lockBufferMutex();
            // free this image buffer
            if (found >= 0 && found < imageWorkerBuffers)
                bufinfo[found].state = ACQ_IMGBUF_UNUSED;
            unlockBufferMutex();
        }
    }
    threadStarted = false;
    MCAM_LOGF_STATUS("Stopped image thread");
    return NULL;
}

void MCamImage::emitStopContShot() {
  emit stopContShot();
}

// count number of incloming images ans stop contShot if all images have been arrived
//
// Multiple Threads calling parallel here!
int  MCamImage::mulitShotImageHandler(unsigned short* data, long byteSize) {
  MCAM_LOG_INIT("MCamImage::mulitShotImageHandler")
  IMAGE_HEADER* header = NULL;
  bool doEmit = false;

  pthread_mutex_lock(&multiShotMutex);

  header = (IMAGE_HEADER*) data;
  if (multiShotFirstProcessedImage < 0 && multiShotEnabled) {
      multiShotFirstProcessedImage = header->imageNumber;
      multiShotComplete = false;
      arrivedMultiShotImages=1;
      MCAM_LOGF_INFO("multiShot 1st image received: %ld", multiShotFirstProcessedImage);
  } else {
    arrivedMultiShotImages++;
  }

  if (multiShotEnabled && multiShotFirstProcessedImage > 0 && arrivedMultiShotImages == multiShotImages) {
      // count images
    MCAM_LOGF_INFO("multishot ends: current imageNumber=%ld multiShotFirstProcessedImage=%ld multiShotImages=%ld arrivedMultiShotImages=%ld",
           header->imageNumber, multiShotFirstProcessedImage, multiShotImages, arrivedMultiShotImages);
    multiShotComplete = true;
    doEmit = true;
  } else {
    MCAM_LOGF_DEBUG("multishot not yet complete: current imageNumber=%ld multiShotFirstProcessedImage=%ld multiShotImages=%ld arrivedMultiShotImages=%ld",
         header->imageNumber, multiShotFirstProcessedImage, multiShotImages, arrivedMultiShotImages);
  }

  pthread_mutex_unlock(&multiShotMutex);

  if (doEmit)
    emit stopContShot();
  return 0;
}

void MCamImage::setSaveImagesToFileMode(bool parmDoSave) {
	mcamSaveImagesToFileMode = parmDoSave;
}

int MCamImage::saveRawImageToTIFF(unsigned short* destImage, int index) {
  char fileName[2048];
  sprintf(fileName, "McamImage_%d.tif", index);
  long result = McammSaveRawImageToTIFF(activeCameraIndex, (unsigned short*) destImage, fileName);
  if (result != NOERR)
    return 1;
  else
    return 0;
}

bool MCamImage::setImage(const QImage* image)
{
    bool ret = false;
    if (!disableQtPainting) {
        uint64_t fts64, fte64;
        fts64 = MCamUtil::getTimeMiroseconds();

        applicationPtr->getUi()->imageLabel->setPixmap(QPixmap::fromImage(*image));

        applicationPtr->getUi()->actionFitToWindow->setEnabled(true);

        if (!applicationPtr->getUi()->actionFitToWindow->isChecked()) {
            applicationPtr->getUi()->imageLabel->adjustSize();
        }

        fte64 = MCamUtil::getTimeMiroseconds();
        setimage_us += fte64 - fts64;
        ret = true;
    }
    delete image;
    return ret;
}

long MCamImage::saveSingleShot(long cameraIndex, std::string file_name) {
  
    MCAM_LOG_INIT("MCamImage::doSingleShot")
    long result = NOERR;
    long imageSize;
    BOOL benabled = false;
    long bpp = 0;
    long bytesPerPixel = 0;
    bool waitErr = false;

    headerVerificationError = false;

    if (cameraIndex < 0) {
        return NODEVICEFOUND;
    }

    if (activeCameraIndex != cameraIndex) {
      return PARAMERR;
    }
    result = McammGetSoftwareTrigger(cameraIndex, &benabled);
    if (result != 0) {
       MCAM_LOGF_ERROR("McammGetSoftwareTrigger failed result=%d", result);
       return result;
    }
    if (benabled) {
    	result = McammSetSoftwareTrigger(cameraIndex, FALSE);
    	if (result != 0) {
    		MCAM_LOGF_ERROR("McammSetSoftwareTrigger failed result=%d", result);
    	    return result;
        }
    }

    if ((result = McammGetCurrentImageDataSize(cameraIndex, &imageSize)) != 0) {
        MCAM_LOGF_ERROR("McammGetCurrentImageDataSize failed, ret%d", result);
        return result;
    }
    // printf("Current image data size: %d MB\n", imageSize / 1000 /1000);
    // 16 bit image size
    McammGetCurrentBitsPerPixelEx(cameraIndex, &bpp);
    // byte size to pixelSize
    if (bpp == MCAM_BPP_MONO_8 || bpp == MCAM_BPP_COLOR_8)
      bytesPerPixel = 1;
    else
      bytesPerPixel = 2;

    imageSize /= bytesPerPixel;

    // prepare image data
    unsigned short* imageData = new unsigned short[imageSize];
    if (imageData == NULL) {
      MCAM_LOGF_ERROR("cannot allocate memory for image");
      return NOMEMERR;
    }
    // acquire image - image allocated by user
    uint64_t qstart = MCamUtil::getTimeMiroseconds();

    // caution imageSize in pixels: 2 Bytes each
    result = McammAcquisitionEx(cameraIndex, imageData, imageSize, NULL, NULL);

    std::ofstream image_output_file;
    image_output_file.open (file_name);

    for (int i = 0; i < imageSize; i++) {
      image_output_file << imageData[i] << ",";
    }
    image_output_file.close();

    if (result != 0) {
        MCAM_LOGF_ERROR("McammAcquisitionEx failed result=%d", result);
    } else {
        uint64_t qend = MCamUtil::getTimeMiroseconds();
        IMAGE_HEADER* header = (IMAGE_HEADER*) imageData;
        MCAM_LOGF_INFO("McammAcquisitionEx image acquired time= %lld ms, image #%d", (qend - qstart) / 1000, header->imageNumber);
        // caution: supply imageSize in bytes!
        if (verifyImageHeader(imageData, imageSize * bytesPerPixel)) {
          headerVerificationError = true;
          result = PARAMERR;
        }
    }
    if (result == NOERR) {
        IMAGE_HEADER* header = (IMAGE_HEADER*) imageData;
        emit displayImage(imageData, imageSize, -1);

        // wait until image has been displayed
        int wait = 0;
        do {
          MCamUtil::sleep(20);
          if (wait++ > 100){
             MCAM_LOGF_ERROR("timeout waiting for image %ld to be displayed", header->imageNumber);
             waitErr=true;
             break;
           }
        } while (imageNumberProcessed < header->imageNumber);
    }
    if (!waitErr) // fixme solve
      delete[] imageData;
    // re-enable SW-Trigger if necessary
    if (benabled) {
    	result = McammSetSoftwareTrigger(cameraIndex, benabled);
    	if (result != 0) {
    		MCAM_LOGF_ERROR("McammSetSoftwareTrigger failed o restore result=%d", result);
    		return result;
    	}
    }
    return result;
}

// execute single shot
long MCamImage::doSingleShot(long cameraIndex)
{
    MCAM_LOG_INIT("MCamImage::doSingleShot")
    long result = NOERR;
    long imageSize;
    BOOL benabled = false;
    long bpp = 0;
    long bytesPerPixel = 0;
    bool waitErr = false;

    headerVerificationError = false;
    /*
    long minDegrees, maxDegrees;
    McammGetSensorTemperatureRange(cameraIndex, &minDegrees, &maxDegrees);

    printf("minDegrees=%ld, maxDegrees=%ld\n", minDegrees, maxDegrees);
    McammSetSensorTemperature(cameraIndex, 33);
    long  degrees;
    McammGetSensorTemperature(cameraIndex, &degrees );
    printf("degrees=%ld\n", degrees);
    McammResetSensorTemperature(cameraIndex);

    McammGetSensorTemperature(cameraIndex, &degrees );
    printf("degrees=%ld\n", degrees);
    */
    if (cameraIndex < 0) {
        MCAM_LOGF_ERROR("no camera available -> abort!");
        return NODEVICEFOUND;
    }

    if (activeCameraIndex != cameraIndex) {
      MCAM_LOGF_ERROR("invalid activeCameraIndex=%d, cameraIndex=%d", activeCameraIndex, cameraIndex);
      return PARAMERR;
    }
    result = McammGetSoftwareTrigger(cameraIndex, &benabled);
    if (result != 0) {
       MCAM_LOGF_ERROR("McammGetSoftwareTrigger failed result=%d", result);
       return result;
    }
    if (benabled) {
    	result = McammSetSoftwareTrigger(cameraIndex, FALSE);
    	if (result != 0) {
    		MCAM_LOGF_ERROR("McammSetSoftwareTrigger failed result=%d", result);
    	    return result;
        }
    }

    if ((result = McammGetCurrentImageDataSize(cameraIndex, &imageSize)) != 0) {
        MCAM_LOGF_ERROR("McammGetCurrentImageDataSize failed, ret%d", result);
        return result;
    }
    // printf("Current image data size: %d MB\n", imageSize / 1000 /1000);
    // 16 bit image size
    McammGetCurrentBitsPerPixelEx(cameraIndex, &bpp);
    // byte size to pixelSize
    if (bpp == MCAM_BPP_MONO_8 || bpp == MCAM_BPP_COLOR_8)
      bytesPerPixel = 1;
    else
      bytesPerPixel = 2;

    imageSize /= bytesPerPixel;

    // prepare image data
    unsigned short* imageData = new unsigned short[imageSize];
    if (imageData == NULL) {
      MCAM_LOGF_ERROR("cannot allocate memory for image");
      return NOMEMERR;
    }
    // acquire image - image allocated by user
    uint64_t qstart = MCamUtil::getTimeMiroseconds();

    // caution imageSize in pixels: 2 Bytes each
    result = McammAcquisitionEx(cameraIndex, imageData, imageSize, NULL, NULL);

    if (result != 0) {
        MCAM_LOGF_ERROR("McammAcquisitionEx failed result=%d", result);
    } else {
        uint64_t qend = MCamUtil::getTimeMiroseconds();
        IMAGE_HEADER* header = (IMAGE_HEADER*) imageData;
        MCAM_LOGF_INFO("McammAcquisitionEx image acquired time= %lld ms, image #%d", (qend - qstart) / 1000, header->imageNumber);
        // caution: supply imageSize in bytes!
        if (verifyImageHeader(imageData, imageSize * bytesPerPixel)) {
          headerVerificationError = true;
          result = PARAMERR;
        }
    }

    if (result == NOERR) {
        IMAGE_HEADER* header = (IMAGE_HEADER*) imageData;
        emit displayImage(imageData, imageSize, -1);

        // wait until image has been displayed
        int wait = 0;
        do {
          MCamUtil::sleep(20);
          if (wait++ > 100){
             MCAM_LOGF_ERROR("timeout waiting for image %ld to be displayed", header->imageNumber);
             waitErr=true;
             break;
           }
        } while (imageNumberProcessed < header->imageNumber);
    }

    if (!waitErr) // fixme solve
      delete[] imageData;
    // re-enable SW-Trigger if necessary
    if (benabled) {
    	result = McammSetSoftwareTrigger(cameraIndex, benabled);
    	if (result != 0) {
    		MCAM_LOGF_ERROR("McammSetSoftwareTrigger failed o restore result=%d", result);
    		return result;
    	}
    }
    return result;
}

long MCamImage::getImageSize(long cameraIndex) {
    long result = NOERR;
    long imageSize;
    BOOL benabled = false;
    long bpp = 0;
    long bytesPerPixel = 0;
    bool waitErr = false;

    headerVerificationError = false;

    if (cameraIndex < 0) {
        return -1;
    }

    if (activeCameraIndex != cameraIndex) {
      return -1;
    }
    result = McammGetSoftwareTrigger(cameraIndex, &benabled);
    if (result != 0) {
       return -1;
    }
    if (benabled) {
    	result = McammSetSoftwareTrigger(cameraIndex, FALSE);
    	if (result != 0) {
    	    return -1;
        }
    }

    if ((result = McammGetCurrentImageDataSize(cameraIndex, &imageSize)) != 0) {
        return -1;
    }
    // printf("Current image data size: %d MB\n", imageSize / 1000 /1000);
    // 16 bit image size
    McammGetCurrentBitsPerPixelEx(cameraIndex, &bpp);
    // byte size to pixelSize
    if (bpp == MCAM_BPP_MONO_8 || bpp == MCAM_BPP_COLOR_8)
      bytesPerPixel = 1;
    else
      bytesPerPixel = 2;

    imageSize /= bytesPerPixel;

    return imageSize;
}

unsigned short* MCamImage::queryImageData(long cameraIndex) {
    long result = NOERR;
    long imageSize;
    BOOL benabled = false;
    long bpp = 0;
    long bytesPerPixel = 0;
    bool waitErr = false;

    headerVerificationError = false;

    if (cameraIndex < 0) {
        return nullptr;
    }

    if (activeCameraIndex != cameraIndex) {
      return nullptr;
    }
    result = McammGetSoftwareTrigger(cameraIndex, &benabled);
    if (result != 0) {
       return nullptr;
    }
    if (benabled) {
    	result = McammSetSoftwareTrigger(cameraIndex, FALSE);
    	if (result != 0) {
    	    return nullptr;
        }
    }

    if ((result = McammGetCurrentImageDataSize(cameraIndex, &imageSize)) != 0) {
        return nullptr;
    }
    // printf("Current image data size: %d MB\n", imageSize / 1000 /1000);
    // 16 bit image size
    McammGetCurrentBitsPerPixelEx(cameraIndex, &bpp);
    // byte size to pixelSize
    if (bpp == MCAM_BPP_MONO_8 || bpp == MCAM_BPP_COLOR_8)
      bytesPerPixel = 1;
    else
      bytesPerPixel = 2;

    imageSize /= bytesPerPixel;

    // prepare image data
    unsigned short* imageData = new unsigned short[imageSize];
    if (imageData == NULL) {
      return nullptr;
    }
    // acquire image - image allocated by user
    uint64_t qstart = MCamUtil::getTimeMiroseconds();

    // caution imageSize in pixels: 2 Bytes each
    result = McammAcquisitionEx(cameraIndex, imageData, imageSize, NULL, NULL);

    if (result != 0) {
        return nullptr;
    } else {
        return imageData;
    }
}

QImage* MCamImage::queryQImage(long cameraIndex) {
  
    long result = NOERR;
    long imageSize;
    BOOL benabled = false;
    long bpp = 0;
    long bytesPerPixel = 0;
    bool waitErr = false;

    headerVerificationError = false;

    if (cameraIndex < 0) {
        return nullptr;
    }

    if (activeCameraIndex != cameraIndex) {
      return nullptr;
    }
    result = McammGetSoftwareTrigger(cameraIndex, &benabled);
    if (result != 0) {
       return nullptr;
    }
    if (benabled) {
    	result = McammSetSoftwareTrigger(cameraIndex, FALSE);
    	if (result != 0) {
    	    return nullptr;
        }
    }

    if ((result = McammGetCurrentImageDataSize(cameraIndex, &imageSize)) != 0) {
        return nullptr;
    }
    // printf("Current image data size: %d MB\n", imageSize / 1000 /1000);
    // 16 bit image size
    McammGetCurrentBitsPerPixelEx(cameraIndex, &bpp);
    // byte size to pixelSize
    if (bpp == MCAM_BPP_MONO_8 || bpp == MCAM_BPP_COLOR_8)
      bytesPerPixel = 1;
    else
      bytesPerPixel = 2;

    imageSize /= bytesPerPixel;

    // prepare image data
    unsigned short* imageData = new unsigned short[imageSize];
    if (imageData == NULL) {
      return nullptr;
    }
    // acquire image - image allocated by user
    uint64_t qstart = MCamUtil::getTimeMiroseconds();

    // caution imageSize in pixels: 2 Bytes each
    result = McammAcquisitionEx(cameraIndex, imageData, imageSize, NULL, NULL);

    if (result != 0) {
        return nullptr;
    }

    QImage* qimage = NULL;
    IMAGE_HEADER* header = (IMAGE_HEADER*) imageData;

    qimage = new QImage(header->roiWidth / header->binX / header->subSampX, 
        header->roiHeight / header->binY / header->subSampX, 
        QImage::Format_RGB32);

    if (qimage == NULL) {
      return nullptr;
    } else {
      createQImage(imageData, imageSize, qimage);
    }

    return qimage;
}

// must be executed in context on Gui/Application Thread
bool MCamImage::executeDisplayImage(unsigned short* imageData, long sizeInPixel, int tindex) {
  MCAM_LOG_INIT("MCamImage::displayImage")

  QImage* qimage = NULL;
  IMAGE_HEADER* header = (IMAGE_HEADER*) imageData;

  qimage = new QImage(header->roiWidth / header->binX / header->subSampX, header->roiHeight / header->binY / header->subSampX, QImage::Format_RGB32);
  if (qimage == NULL) {
     MCAM_LOGF_ERROR("cannot allocate memory for QImage");
     return false;
  } else {
    createQImage(imageData, sizeInPixel, qimage);
    setImage(qimage);
  }
  imageNumberProcessed = header->imageNumber;
 // MCAM_LOGF_INFO("image no  = %ld", header->imageNumber);
  // if (qimage != NULL)
  //  delete qimage;
  if (tindex >= 0) {
    if (tmpProcessedImageDataLocked[tindex] == 1) {
      tmpProcessedImageDataLocked[tindex] = 0;
    }
  }
  return true;
}

void MCamImage::executeSaveImage(char* filename) {
  /*
    QImage* qimage = NULL;
    IMAGE_HEADER* header = (IMAGE_HEADER*) imageData;

    qimage = new QImage(header->roiWidth / header->binX / header->subSampX, 
                      header->roiHeight / header->binY / header->subSampX, 
                      Image::Format_RGB32);

    if (qimage == NULL) {
        MCAM_LOGF_ERROR("cannot allocate memory for QImage");
    } else {
        createQImage(imageData, last_image_size, qimage);
        qimage->save(filename);
    }
    */
}

// a new image arrived from DLL (via ::imageCallback global function)
// fetch a buffer and copy image to buffer
// inform image thread "imageProcMain" above --> continue processing in this thread
bool MCamImage::imageCallback(unsigned short* data, long byteSize, long bufferNumber, LONGLONG timeStamp, void* userParam)
{
    MCAM_LOG_INIT("MCamImage::imageCallback")
    int i = 0;
    int found = -1;
    long last_seqno = -1;
    long oldest_seqno = LONG_MAX;
    int ret = 0;
    int localSyncMode;

    if (activeCameraIndex < 0) {
      MCAM_LOGF_ERROR("invalid cameraIndex = %ld",activeCameraIndex);
      return false;
    }

    lockBufferMutex();

    incomingImageCounter++;
    do {
      localSyncMode = mcamSyncMode;
      for (i = 0; i < imageWorkerBuffers; i++) {
          if ((found < 0) && (bufinfo[i].state == ACQ_IMGBUF_UNUSED)) {
              found = i;
          }
          if (bufinfo[i].seqno > last_seqno) {
              last_seqno = bufinfo[i].seqno;
          }
      }
      if (!localSyncMode) {
        if (found < 0) {
            // no free buffer found -> override the oldest used used buffer
            // - never overwrite a buffer in state WRITING or READING
            for (i = 0; i < imageWorkerBuffers; i++) {
                if (bufinfo[i].state == ACQ_IMGBUF_USED) {
                    if (bufinfo[i].seqno < oldest_seqno) {
                        oldest_seqno = bufinfo[i].seqno;  // fixme: handle wrap around -> long
                        found = i;
                    }
                }
            }
        }
      }
      if (found < 0 && localSyncMode) {
    	static int w;

        unlockBufferMutex();

        MCamUtil::sleep(50);
        printf("w");
        if (w++ > 80) {
        	 printf("\n");
        	 w = 0;
        }

        lockBufferMutex();

      }
    } while (localSyncMode != 0 && found <0);

    if (found < 0) {
        // should never happen: no buffer found at all!
        MCAM_LOGF_ERROR("ERROR: no free image buffer! sycMode=%d localSyncMode=%d", mcamSyncMode, localSyncMode);
        for (i = 0; i < imageWorkerBuffers; i++) {
            MCAM_LOGF_ERROR("DUMP bufinfo.state[%d]=%d seqno=%ld", i, bufinfo[i].state, bufinfo[i].seqno);
        }
    } else {
        // use buffer
        memcpy(bufinfo[found].buffer, data, byteSize);
        bufinfo[found].size = byteSize;
        bufinfo[found].timeStamp = timeStamp;
        bufinfo[found].userParam = userParam;
        bufferId = found;
        bufinfo[bufferId].state = ACQ_IMGBUF_USED;
        bufinfo[found].seqno = last_seqno + 1;
        sem_post(&psem);
    }
    unlockBufferMutex();
    return true;
}

void MCamImage::setSyncMode(bool parmSyncMode) {
  MCAM_LOG_INIT("MCamImage::setSyncMode")
  mcamSyncMode = parmSyncMode;
  MCAM_LOGF_INFO("setSyncMode = %d", mcamSyncMode);
}

bool MCamImage::isContShotRunning()
{
  return contShotRunningFlag;
}

long MCamImage::getActiveCameraIndex() {
  return activeCameraIndex;
}
// start/stop contShot processing
// after successful start images will arrive at "MCamImage::imageCallback"
long MCamImage::doContinuousShot(long cameraIndex, bool start)
{
    MCAM_LOG_INIT("MCamImage::doContinuousShot")
    long result = NOERR;
    unsigned long imgByteSize = 0;

    if (cameraIndex < 0) {
        contShotRunningFlag = false;
        rateStr = tr("InRate: 0 fps DispRate: 0 fps");
        emit updateTransferRate(rateStr);
        return NODEVICEFOUND;
    }

    if (activeCameraIndex != cameraIndex) {
       MCAM_LOGF_ERROR("invalid activeCameraIndex=%d, cameraIndex=%d", activeCameraIndex, cameraIndex);
       return PARAMERR;
    }
    if (start) {
        headerVerificationError = false;
        McammUSBResetStatistics(activeCameraIndex);
        // set continuous shot callback function
        result = McammGetIPInfo(cameraIndex, &cameraContext, NULL, &::imageCallback, &imgByteSize);
        if (result == NOERR) {
            contShotRunningFlag = true;
            emit contShotStart(contShotRunningFlag);
            contShotRunningCameraIndex = cameraIndex;
            // start continuous shot
            lastImageCounter = -1;
            currentFrameTime = 0;

            MCAM_LOGF_INFO("McammGetIPInfo, imageByteSize=%ld", imgByteSize);
            result = McammStartContinuousAcquisition(cameraIndex, THREAD_PRIORITY_TIME_CRITICAL, NULL);
            if (result == NOERR) {
                MCAM_LOGF_INFO("Continuous shot started");
                result = McammGetCurrentFrameTime(cameraIndex, &(currentFrameTime));
                if (result == NOERR) {
                    float rate = 1000000.0 / currentFrameTime;
                    MCAM_LOGF_INFO("Continuous shot started frameTime= %ld ms MaxRate= %.2f", currentFrameTime, rate);
                    if (swTriggerEnabled) {
                        stopTriggerProc = false;
                        if (pthread_create(&iTriggerTid, NULL, &trigger_proc_main, NULL) != 0) {
                            MCAM_LOGF_ERROR("error creating trigger_proc_main thread");
                            stopTriggerProcStartError = true;
                        } else
                          stopTriggerProcStartError = false;

                    }
                } else {
                    MCAM_LOGF_ERROR("Retrieving of FrameTime failed");
                }
            } else {
                MCAM_LOGF_ERROR("Setting continuous start failed, result=%ld", result);
            }

        } else {
            MCAM_LOGFI_ERROR("Setting continuous shot callback function failed");
        }
    } else {
        // stop ContShot
        BOOL toEdge, deBounce;
        BOOL invert;
        unsigned long usbImages, delayUsbSum, maxUsbDelay, delayCameraSum, maxCameraDelay;

        contShotRunningCameraIndex = -1;

        // store current settings for restoration later
        // (McammStopContinuousAcquisition clears all trigger flags)
        McammGetCurrentHardwareTriggerMode(cameraIndex, &toEdge, &deBounce);
        McammGetCurrentHardwareTriggerPolarity(cameraIndex, &invert);

        bool multiShotEnabled = false;
        long imageCount = 0;

        result = McammIsMultiShotEnabled(cameraIndex, &multiShotEnabled, &imageCount);
        if (result == NOERR)
          MCAM_LOGF_INFO("multiShotComplete=%d multiShotEnabled=%d, imageCount=%d result=%d",
                multiShotComplete, multiShotEnabled, imageCount, result);
        if (result == NOERR && multiShotEnabled && multiShotComplete) {
          MCAM_LOGF_INFO("found a completed multiShot -> skipping McammStopContinuousAcquisition");
        } else
            result = McammStopContinuousAcquisition(cameraIndex);

        if (result == NOERR) {
            MCAM_LOGF_INFO("Continuous shot stopped");
        } else {
            MCAM_LOGF_WARN("Setting continuous stop failed. ret=%ld", result);
        }
        contShotRunningFlag = false;
        // restore trigger mode
        McammSetHardwareTriggerMode(cameraIndex, toEdge, deBounce);
        McammSetHardwareTriggerPolarity(cameraIndex, invert);
        McammUSBGetStatistics(activeCameraIndex, &usbImages,
                               		&delayUsbSum, &maxUsbDelay, &delayCameraSum, &maxCameraDelay);
        char rateBuffer[512];

        memset(rateBuffer, '\0', sizeof(rateBuffer));
        sprintf(rateBuffer, "Statistics: UsbImgs: %ld   MaxDelays:(Usb=%ld us Cam=%ld us) TotalDelaySum:(Usb=%ld ms Cam=%ld ms)",
        		usbImages, maxUsbDelay, maxCameraDelay, delayUsbSum/1000, delayCameraSum/1000);
        MCAM_LOGF_STATUS("Statistics: UsbImgs: %ld   MaxDelays:(Usb=%ld us Cam=%ld us) TotalDelaySum:(Usb=%ld ms Cam=%ld ms)",
        		usbImages, maxUsbDelay, maxCameraDelay, delayUsbSum/1000, delayCameraSum/1000);
        rateStr = rateBuffer;
        emit updateTransferRate(rateStr);
        emit contShotStart(contShotRunningFlag); // update GUI
        if (swTriggerEnabled) {
            int count = 0;
            stopTriggerProc = true;
            do {
                MCamUtil::sleep(50);
            } while (triggerProcMainRunning && count++ < 100);
            if (!triggerProcMainRunning) {
              if (!stopTriggerProcStartError) {
                pthread_join(iTriggerTid, NULL);
                MCAM_LOGF_STATUS("joined trigger_proc_main");
              }
            } else {
              MCAM_LOGF_ERROR("triggerProcMain still running Running");
              result = STOPERROR;
            }
        }
    }
    return result;
}

// only changes transient values in camera
void MCamImage::colorTemperatureChanged(long cameraIndex, int value)
{ // 0 .. 100
    MCAM_LOG_INIT("MCamImage::colorTemperatureChanged")

    MCAM_LOGF_INFO("colorTemperatureChanged: value=%d", value);
    double red, green, blue;
    double newRed, newGreen, newBlue;

    double dval = value; // 0 - 100
    double temp = 2000 + dval * 60;  // 2000 .. 8000
    double indexNotRounded = (temp - 2000) * 24 / 6000;

    int index1 = floor(indexNotRounded);
    int index2;

    if (cameraIndex < 0)
        return;

    if (index1 + 1 > 24)
        index2 = 24;
    else
        index2 = index1;

    double d = indexNotRounded - index1;

    red = RgbTab[index1][0] + d * (RgbTab[index2][0] - RgbTab[index1][0]);
    green = RgbTab[index1][1] + d * (RgbTab[index2][1] - RgbTab[index1][1]);
    blue = RgbTab[index1][2] + d * (RgbTab[index2][2] - RgbTab[index1][2]);
    MCAM_LOGF_DEBUG("d=%lf index1=%d index2=%d Result= %lf %lf %lf", d, index1, index2, red, green, blue);

    double whitePointRed, whitePointGreen, whitePointBlue;
    applicationPtr->thisCameraIFPtr->getWhitePoint(&whitePointRed, &whitePointGreen, &whitePointBlue);

    MCAM_LOGF_DEBUG("getWhitePoint: Red=%lf Green=%lf Blue=%lf", whitePointRed, whitePointGreen, whitePointBlue);

    double factorRed = whitePointRed;
    factorRed /= red;
    double factorGreen = whitePointGreen;
    factorGreen /= green;
    double factorBlue = whitePointBlue;
    factorBlue /= blue;
    MCAM_LOGF_DEBUG("factorRed=%lf factorGreen=%lf factorBlue=%lf", factorRed, factorGreen, factorBlue);

    newRed = factorRed;
    newGreen = factorGreen;
    newBlue = factorBlue;
    MCAM_LOGF_DEBUG("newRed=%lf newGreen=%lf newBlue=%lf", newRed, newGreen, newBlue);
    applicationPtr->thisCameraIFPtr->setWhiteBalance(cameraIndex, newRed, newGreen, newBlue);
}

bool MCamImage::getHeaderVerificationErrorFlag() {
  return headerVerificationError;
}

void MCamImage::setMultiShot(long images) {
  MCAM_LOG_INIT("MCamImage::setMultiShot")

  multiShotImages = images;
  multiShotFirstProcessedImage = -1;

  if (images == 0)
    multiShotEnabled = false;
  else
    multiShotEnabled = true;
  MCAM_LOGF_INFO("multiShotEnabled=%d multiShotImages=%d", multiShotEnabled, multiShotImages);
}
