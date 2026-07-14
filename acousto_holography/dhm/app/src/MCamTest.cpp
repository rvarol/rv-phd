/**
 * @file MCamTest.cpp
 * @author ggraf
 * @date 15.02.2015
 *
 * @brief Test modude of mcam
 *
 * Copyright CCD Videometrie GmbH 2015, All rights reserved.
 */
#include <stdio.h>

#include "mcam_zei.h"
#include "mcam_zei_ex.h"

#include <Application.hpp>
#include "MCamTest.hpp"


#ifdef _WIN32
  #pragma warning( disable : 4996 )
#endif

#define INTERVALL 100

static MCamTest* mcamTestPtr;
static bool holdActive;
int loadType = 0;

void *stress_proc_main(void *parm)
{
  return (mcamTestPtr->stressProcMain(parm));
}

void *load_proc_main(void *parm)
{
  return (mcamTestPtr->loadProcMain(parm));
}

MCamTest::MCamTest(Application *applicationPtr)
{
  int i;
  mcamTestPtr = this;
  this->applicationPtr = applicationPtr;
  stopStressProc = 0;
  stressMsgBox = NULL;
  stressTestResult = 0;
  numberOfPixelClocks = 1;
  maxROI.bottom = 0;
  maxROI.top = 0;
  maxROI.left = 0;
  maxROI.right = 0;
  minROI.bottom = 0;
  minROI.top = 0;
  minROI.left = 0;
  minROI.right = 0;
  //iStressTid = 0;
  multiShotRunning = false;
  stressContShotRunning = 0;
  for (i= 0; i < MCAM_MAX_LOAD_THREADS; i++)
    iloadHelper[i] = i;
}

MCamTest::~MCamTest()
{
}

// generate random number between min and max
int MCamTest::getRand(int min, int max)
{
  if (min >= max) {
    return min;
  }
  return rand() % (max - min + 1) + min;
}



bool MCamTest::isTestEnabled(long mask) {
  if ((mask & applicationPtr->getCameraIF()->getMcamPropertyPtr()->stressTestMask) != 0)
    return true;
  else
    return false;
}

// change camera parameter for stress test
long MCamTest::executeModifier(int contShotRunning)
{
  MCAM_LOG_INIT("MCamTest::executeModifier")
  long result = 0;
  long result2 = 0;

  int modifier = getRand(0, 10);
  // modifier = 0   --> no modification
  // modifier = 1   --> pixelFreq
  // modifier = 2   --> ROI
  // modifier = 3   --> Binning
  // modifier = 4   --> Exposure
  // modifier = 5   --> Bits per pixel
  // modifier = 6   --> Subsampling factor
  // modifier = 7   --> HDR
  // modifier = 8   --> IPQuality
  // modifier = 9   --> HIR
  // modifier = 10  --> colormatrix mode
  // modifier = 11  --> CURRENTLY NOT USED ... ResolutionIndex (piezo modi)

  if (modifier == 0) {
    ; // no modification
  } else if (modifier == 1 && (!contShotRunning) && isTestEnabled(STRESSTEST_PIXELFREQ)) {
    // pixelfreq
    int pixelFreq = getRand(0, 1);

    if ((!applicationPtr->isTriggerEnabled()) && (numberOfPixelClocks > 1)) {
      result = McammSetPixelClock(applicationPtr->getCameraIndex(), pixelFreq);
      if (result == NOERR)
        MCAM_LOGF_INFO("### MOD PIXEL ### Set Pixel Clock to %d, result=%d", pixelFreq, result);
      else {
        MCAM_LOGF_ERROR("contShotRunning=%d ### ERROR MOD PIXEL ### Set Pixel Clock to %d failed, result=%d (error ignored, assume USB 2.0)", contShotRunning, pixelFreq,
            result);
        result = 0;
      }
    }
  } else if (modifier == 2 && isTestEnabled(STRESSTEST_ROI)) {
    // ROI
    RECT newROI;
    RECT currROI;
    BOOL hasSubsampling = false;
    long subSampling = 1;
    long binning = 1;
    long binning2 = 1;

    int x = getRand(0, maxROI.right - maxROI.left);
    int y = getRand(0, maxROI.bottom - maxROI.top);
    int width = getRand(minROI.right, maxROI.right - maxROI.left);
    int height = getRand(minROI.bottom, maxROI.bottom - maxROI.top);

    newROI.left = x;
    newROI.right = x + width;
    newROI.top = y;
    newROI.bottom = y + height;
    if (newROI.right > maxROI.right - maxROI.left)
      newROI.right = maxROI.right - maxROI.left;
    if (newROI.bottom > maxROI.bottom - maxROI.top) {
      newROI.bottom = maxROI.bottom - maxROI.top;
    }

    result = McammSetFrameSize(applicationPtr->getCameraIndex(), &newROI);
    result2 = McammGetCurrentFrameSize(applicationPtr->getCameraIndex(), &currROI);
    if (result == NOERR && result2 == NOERR) {
      MCAM_LOGF_INFO("### MOD FRAME ### write result=%ld read result=%ld new frame: %d %d %d %d", result, result2, newROI.bottom,
          newROI.left, newROI.right, newROI.top);
    } else {
      MCAM_LOGF_ERROR(
          "### ERROR MOD FRAME ### write set-result=%ld  get-result2=%ld new frame: left=%d right=%d bottom=%d top=%d readback: left=%d right=%d bottom=%d top=%d",
          result, result2, newROI.left, newROI.right, newROI.bottom, newROI.top, currROI.left, currROI.right, currROI.bottom, currROI.top);
      if (result2 != NOERR)
        result = result2;
    }
    result = McammGetCurrentBinning(applicationPtr->getCameraIndex(), &binning);
    if (result != NOERR)
      MCAM_LOGF_ERROR("McammGetCurrentBinning failed");

    result = MCammHasParameter(applicationPtr->getCameraIndex(), mcammParmSubSampling, &hasSubsampling);
    if (result == NOERR && hasSubsampling) {
      subSampling = getRand(1,2);
    }

    // check validate frame
    result = McammValidateFrameSizeEx(applicationPtr->getCameraIndex(), &currROI, 1, subSampling);
    if (result != NOERR) {
      MCAM_LOGF_ERROR("McammValidateFrameSizeEx failed for subSampling=%d",subSampling);
    } else {
      MCAM_LOGF_INFO("McammValidateFrameSizeEx : bottom %d left %d right %d top %d subsampling=%d",
                    currROI.bottom,  currROI.left, currROI.right,  currROI.top, subSampling);
    }
  } else if (modifier == 3 && isTestEnabled(STRESSTEST_IPQUALITY)) {
    int binning = 1;
    BOOL hasBinning = FALSE;
    long width, height;
    eMcamScanMode sMode = mcamScanModeLowQuality;
    long currentResolutionIndex = McammGetCurrentResolution(applicationPtr->getCameraIndex());

    result = McammGetResolutionValues(applicationPtr->getCameraIndex(), currentResolutionIndex, &width, &height, &sMode);
    if (result != NOERR) {
      MCAM_LOGF_ERROR("### ERROR MOD BINNING ###, McammGetResolutionValues, result=%d", result);
    } else {
      BOOL isPiezoScan = sMode > mcamScanModeHighQuality;

      if (!isPiezoScan) {
        binning = getRand(1, 5);
        result = McammHasBinning(applicationPtr->getCameraIndex(), binning, &hasBinning);
        if ((result == NOERR) && hasBinning) {
          result = McammSetBinning(applicationPtr->getCameraIndex(), binning);
          if (result == NOERR)
            MCAM_LOGF_INFO("### MOD BINNING ###  to %d, result=%d", binning, result);
          else
            MCAM_LOGF_ERROR("### ERROR MOD BINNING ###  to %d, result=%d", binning, result);
        } else {
          MCAM_LOGF_INFO("### MOD BINNING ###  %d not possible - ignore, result=%d", binning, result);
        }
      }
    }
  } else if (modifier == 4 && isTestEnabled(STRESSTEST_EXPOSURE)) {
    int exposure = getRand(10000, 300000);
    result = McammSetExposure(applicationPtr->getCameraIndex(), exposure);
    if (result == NOERR)
      MCAM_LOGF_INFO("### MOD EXPOSURE ### to %d ms, result=%d", exposure / 1000, result);
    else
      MCAM_LOGF_ERROR("### ERROR MOD EXPOSURE ### to %d ms, result=%d", exposure / 1000, result);

  } else if (modifier == 5) {
    int bppSelector = getRand(1, 20);
    long bpp = 0;
    BOOL hasBpp = false;
    long cbpp = 0;

    if (bppSelector < 10) {
      // try color
      result = McammHasBitsPerPixel(applicationPtr->getCameraIndex(), 42, &hasBpp);
      if ((result == NOERR) && hasBpp) {
        result = McammSetBitsPerPixel(applicationPtr->getCameraIndex(), 42);
      } else {
        // try 14 bit
        result = McammHasBitsPerPixel(applicationPtr->getCameraIndex(), 14, &hasBpp);
        if ((result == NOERR) && hasBpp)
          result = McammSetBitsPerPixel(applicationPtr->getCameraIndex(), 14);
        else {
          // try 12 bit
          result = McammHasBitsPerPixel(applicationPtr->getCameraIndex(), 12, &hasBpp);
          if ((result == NOERR) && hasBpp)
            result = McammSetBitsPerPixel(applicationPtr->getCameraIndex(), 12);
        }
      }
    } else if (bppSelector < 13) {
      result = McammHasBitsPerPixel(applicationPtr->getCameraIndex(), 8, &hasBpp);
      if ((result == NOERR) && hasBpp)
        result = McammSetBitsPerPixel(applicationPtr->getCameraIndex(), 8);
    } else if (bppSelector < 16) {
      result = McammHasBitsPerPixel(applicationPtr->getCameraIndex(), 12, &hasBpp);
      if ((result == NOERR) && hasBpp)
        result = McammSetBitsPerPixel(applicationPtr->getCameraIndex(), 12);
    } else if (bppSelector < 18) {
      result = McammHasBitsPerPixel(applicationPtr->getCameraIndex(), 14, &hasBpp);
      if ((result == NOERR) && hasBpp)
        result = McammSetBitsPerPixel(applicationPtr->getCameraIndex(), 14);
    } else if (bppSelector < 19) {
      result = McammHasBitsPerPixel(applicationPtr->getCameraIndex(), 24, &hasBpp);
      if ((result == NOERR) && hasBpp)
        result = McammSetBitsPerPixel(applicationPtr->getCameraIndex(), 24);
    } else {
      result = McammHasBitsPerPixel(applicationPtr->getCameraIndex(), 36, &hasBpp);
      if ((result == NOERR) && hasBpp)
        result = McammSetBitsPerPixel(applicationPtr->getCameraIndex(), 36);
    }
    result = McammGetCurrentBitsPerPixelEx(applicationPtr->getCameraIndex(), &cbpp);
    MCAM_LOGF_INFO("### MOD BPP ###, bppSelector=%ld result=%ld", cbpp, result);
  } else if (modifier == 6 && (!contShotRunning) && isTestEnabled(STRESSTEST_SUBSAMPLE)) {
    // subsampling
    BOOL hasSubsampling = FALSE;
    int subSamplFactor = getRand(1, 10);
    BOOL bhasSubSamplingFactor = false;
    BOOL acqRunning = false;

    if (subSamplFactor < 8)
      subSamplFactor = 1;
    else
      subSamplFactor = 2;

    result = MCammHasParameter(applicationPtr->getCameraIndex(), mcammParmSubSampling, &hasSubsampling);
    if (result == NOERR) {
      result = McammIsAcquisitionRunning(applicationPtr->getCameraIndex(), &acqRunning);
    }
    if (result == NOERR && hasSubsampling && acqRunning == FALSE) {
      result = MCammHasSubsampling(applicationPtr->getCameraIndex(), subSamplFactor, &bhasSubSamplingFactor);
      if (result == NOERR && bhasSubSamplingFactor) {
        result = MCammSetSubsampling(applicationPtr->getCameraIndex(), subSamplFactor);
        if (result == NOERR) {
          MCAM_LOGF_INFO("### MOD SUBSAMPLE_FACTOR ### Set SubSampling Factor to %d, result=%d", subSamplFactor, result);
        }
        else {
          MCAM_LOGF_ERROR("contShotRunning=%d ### ERROR MOD SUBSAMPLE_FACTOR ### Set SubSampling Factor to %d failed, result=%d", contShotRunning, subSamplFactor,
              result);
        }
      }
    }
   } else if (modifier == 7 && (!contShotRunning) && isTestEnabled(STRESSTEST_HDR)) {
      // HDR
      BOOL hasHDR = FALSE;
      MCammColorMatrixOptimizationMode colorMatrixMode;
      int hdr = getRand(0, 1);

      result = MCammHasParameter(applicationPtr->getCameraIndex(), mcammParmHDR, &hasHDR);

      if (result == NOERR && hasHDR) {
        result = McammGetColorMatrixOptimizationMode(applicationPtr->getCameraIndex(), &colorMatrixMode);
        if (result == NOERR && colorMatrixMode > mcammNoOptimization) {
          result = McammSetHDRMode(applicationPtr->getCameraIndex(), hdr == 1);
          if (result == NOERR ) {
              MCAM_LOGF_INFO("### MOD HDR ### Set HDR to %d, result=%d", hdr, result);
          }
          else {
            MCAM_LOGF_ERROR("contShotRunning=%d ### ERROR MOD HDR ### Set HDR to %d failed, result=%d", hdr, result);
          }
        }
      }
    } else if (modifier == 8 && (!contShotRunning) && isTestEnabled(STRESSTEST_HIR)) {
       int quality = getRand(0, 1);
       long rQuality;

       result = McammSetResolution(applicationPtr->getCameraIndex(), quality);

       if (result == NOERR) {
         rQuality = McammGetCurrentResolution(applicationPtr->getCameraIndex());
         if (rQuality == quality) {
             MCAM_LOGF_INFO("### MOD QUAL ### Set Quality to %d", rQuality);
         }
       }
       if (result != NOERR || rQuality != quality) {
         result=PARAMERR;
         MCAM_LOGF_ERROR("contShotRunning=%d ### ERROR MOD QUAL ### Set Quality to %d != %d failed, result=%d",rQuality, quality);
       }
    } else if (modifier == 9 && (!contShotRunning)) {
      BOOL hasHighImageRateMode = false;
      BOOL hirEnabled;
      int hir = getRand(0, 1);

      result = MCammHasParameter(applicationPtr->getCameraIndex(), mcammParmHighImageRateMode, &hasHighImageRateMode);
      if (result == NOERR && hasHighImageRateMode) {
          result = McammEnableHighImageRateMode(applicationPtr->getCameraIndex(), hir == 1);

        if (result == NOERR) {
          long result = McammIsHighImageRateModeEnabled(applicationPtr->getCameraIndex(), &hirEnabled);
          if ((int) hirEnabled == hir)
            MCAM_LOGF_INFO("### MOD HIR ### Set HIR to %d", hir);
        }
        if (result != NOERR || (int) hirEnabled != hir) {
            result = PARAMERR;
            MCAM_LOGF_ERROR("contShotRunning=%d ### ERROR MOD HIR ### Set HIR %d != %d failed, result=%d", hirEnabled, hir, result);
        }
      }
    } else if (modifier == 10 && (!contShotRunning) && isTestEnabled(STRESSTEST_COLORMATRIX)) {
      MCammColorMatrixOptimizationMode newMode = (MCammColorMatrixOptimizationMode) getRand(0, 2);
      MCammColorMatrixOptimizationMode currentColorMatrixMode = applicationPtr->getCameraIF()->getColorMatrixMode(applicationPtr->getCameraIndex());
      BOOL currentHdr = false;

      result = McammGetHDRMode(applicationPtr->getCameraIndex(), &currentHdr);

      if (result == NOERR && (!(newMode == mcammNoOptimization && currentHdr))) {
        currentColorMatrixMode = applicationPtr->getCameraIF()->setColorMatrixMode(applicationPtr->getCameraIndex(), newMode);
        if (currentColorMatrixMode == newMode) {
          MCAM_LOGF_INFO("### MOD COLORMATRIX ### to %d  (hdr=%d)", currentColorMatrixMode, currentHdr);
        } else {
          result=WRITEERROR;
          MCAM_LOGF_INFO("### ERROR MOD COLORMATRIX ### to %d, result=%d", currentColorMatrixMode, result);
        }
      } // else no action!
    } else if (modifier == 11 && (!contShotRunning) && isTestEnabled(STRESSTEST_RESIMDEX)) {
     BOOL piezoSupported = false;
     long width, height;
     long noOfResolutions;
     long currentResolutionIndex;

     result = MCammHasParameter(applicationPtr->getCameraIndex(), mcammParmPiezoScan, &piezoSupported);

     if (result == NOERR && piezoSupported) {
       eMcamScanMode sMode = mcamScanModeLowQuality;
       int resolutionIndex = 0;

       noOfResolutions = McammGetNumberOfResolutions(applicationPtr->getCameraIndex());

       resolutionIndex = getRand(0, noOfResolutions);

       result = McammSetResolution(applicationPtr->getCameraIndex(), resolutionIndex);
       currentResolutionIndex = McammGetCurrentResolution(applicationPtr->getCameraIndex());
       if (result == NOERR) {
         if (resolutionIndex == currentResolutionIndex) {
           BOOL isPiezoScan;
           result = McammGetResolutionValues(applicationPtr->getCameraIndex(), currentResolutionIndex, &width, &height, &sMode);
           if (result == NOERR) {
             isPiezoScan = sMode > mcamScanModeHighQuality;
             MCAM_LOGF_INFO("### MOD RESOLUTION_INDEX ### to %d, isPiezoScan=%d result=%d", resolutionIndex, isPiezoScan, result);
           } else {

           }
         } else {
           result = PARAMERR;
           MCAM_LOGF_ERROR("could not set resolution index %d != %d, result=%d", currentResolutionIndex, resolutionIndex, result);
         }
       }
       if (result != NOERR)
         MCAM_LOGF_ERROR("### ERROR MOD RESOLUTION_INDEX ### to %d, current=%d, result=%d", resolutionIndex, currentResolutionIndex, result);
     }
   }

  return result;
}

void MCamTest::multiShotCompleted() {
  MCAM_LOG_INIT("MCamTest::multiShotCompleted")
  stressContShotRunning = 0;
  multiShotRunning = false;
  MCAM_LOGF_INFO("multiShotCompleted done");
}

// main() of stress test thread
void *MCamTest::stressProcMain(void *parm)
{
  MCAM_LOG_INIT("MCamTest::stressProcMain")
  int mode = 0;
  int modeSW = 0;
  long counter = 0;
  bool wait = true;
  bool mstarted = false;
  bool mHold = false;
  int loopCount = 0;
  bool axtriggerAvailable = false;
  int errorCounter = 0;
  long result = 0;
  long memBuffersSav = 0;
  long diskBuffersSav = 0;
  MCammBufferingType bufferType;

  BOOL piezoSupported = false;
  MCammColorMatrixOptimizationMode savedColorMatrixMode, currentColorMatrixMode;

  MCAM_LOGF_INFO("Started stress thread");
  stressContShotRunning = 0;

  MCAM_LOGF_STATUS("stressTestMask=%08x",applicationPtr->getCameraIF()->getMcamPropertyPtr()->stressTestMask);
  result = McammGetNumberOfPixelClocks(applicationPtr->getCameraIndex(), &numberOfPixelClocks);
  if (result != NOERR) {
    stressTestResult++;
  }
  MCAM_LOGF_INFO("McammGetNumberOfPixelClocks = %d", numberOfPixelClocks);

  savedColorMatrixMode= applicationPtr->getCameraIF()->getColorMatrixMode(applicationPtr->getCameraIndex());

  if (result != NOERR) {
    stressTestResult++;
  }
// set min. frame size
  minROI.bottom = 0;
  minROI.top = 0;
  minROI.left = 0;
  minROI.right = 0;
  result = McammSetFrameSize(applicationPtr->getCameraIndex(), &minROI);
  if (result != NOERR) {
    stressTestResult++;
  }
  result = McammGetCurrentFrameSize(applicationPtr->getCameraIndex(), &minROI);
  if (result != NOERR) {
    stressTestResult++;
  }
  MCAM_LOGF_INFO("McammGetCurrentFrameSize minROI: left=%d right=%d bottom=%d top=%d", minROI.left, minROI.right, minROI.bottom,
      minROI.top);
// set max. frame size
  result = McammSetFrameSize(applicationPtr->getCameraIndex(), NULL);
  if (result != NOERR) {
    stressTestResult++;
  }
  result = McammGetCurrentFrameSize(applicationPtr->getCameraIndex(), &maxROI);
  if (result != NOERR) {
    stressTestResult++;
  }

  result = MCammHasParameter(applicationPtr->getCameraIndex(), mcammParmPiezoScan, &piezoSupported);
  if (piezoSupported) {
    long resolutionIndex = 0;
    result = McammSetResolution(applicationPtr->getCameraIndex(), resolutionIndex);
    if (result != NOERR) {
      MCAM_LOGF_ERROR("McammSetResolution to %d failed, result=%d", resolutionIndex, result);
      stressTestResult++;
    }
  }
  MCAM_LOGF_INFO("McammGetCurrentFrameSize maxROI: left=%d right=%d bottom=%d top=%d", maxROI.left, maxROI.right, maxROI.bottom,
      maxROI.top);

  int images = applicationPtr->getCameraIF()->getMcamPropertyPtr()->numberOfImagesPerLoop;
  if (isTestEnabled(STRESSTEST_IMGDELAY)) {
      applicationPtr->thisMCamImagePtr->setSyncMode(true); // no overwrite: will process all images in mcam
      applicationPtr->thisMCamImagePtr->setSaveImagesToFileMode(applicationPtr->getCameraIF()->getMcamPropertyPtr()->bufferStessTestStoreImages);
      result = McammGetCurrentPreprocessingBuffers(applicationPtr->getCameraIndex(), &memBuffersSav, &diskBuffersSav);
      if (result != NOERR)
        stressTestResult++;
  }

  while (!stopStressProc) {
    mode = getRand(0, 12);
    modeSW = getRand(0, 100);
    wait = true;
    // MCAM_LOGF_INFO("mode=%d modeSW=%d", mode, modeSW);
    // special test case - if set only this testcase will bexecuted
    ///////////////////////////////////////////////////////////////////////////////////
    if (isTestEnabled(STRESSTEST_IMGDELAY)) {
      time_t dateTime;
      BOOL hwTriggerEnabled = false;
      time(&dateTime);
      int hold = applicationPtr->getCameraIF()->getMcamPropertyPtr()->hold;
      int bufferingType = applicationPtr->getCameraIF()->getMcamPropertyPtr()->bufferingType;
      int lthreads = applicationPtr->getCameraIF()->getMcamPropertyPtr()->numberOfloadThreads;
      // plausi check
      if (hold == 1 && bufferingType == 1) {
        if (images >  applicationPtr->getCameraIF()->getMcamPropertyPtr()->numberOfRawBuffers) {
          images =  applicationPtr->getCameraIF()->getMcamPropertyPtr()->numberOfRawBuffers;
          printf("**** Configuration ERROR (mcam.properties: correcting number of images to %d\n", images);
        }
      } else if (hold == 1 && bufferingType == 2) {
        if (images > applicationPtr->getCameraIF()->getMcamPropertyPtr()->numberOfRawDiskBuffers) {
          images = applicationPtr->getCameraIF()->getMcamPropertyPtr()->numberOfRawDiskBuffers;
          printf("**** Configuration ERROR (mcam.properties: reducing number of images to %d\n", images);
        }
      }
      if (!multiShotRunning && (!mstarted) && stressTestResult == 0) {
         result = McammSetPreprocessingBuffers(applicationPtr->getCameraIndex(),
                                  applicationPtr->getCameraIF()->getMcamPropertyPtr()->numberOfRawBuffers,
                                  applicationPtr->getCameraIF()->getMcamPropertyPtr()->numberOfRawDiskBuffers);
        if (result != NOERR) {
          MCAM_LOGF_ERROR("McammSetPreprocessingBuffers failed, result=%d", result);
          stressTestResult++;
          break;
        }
        loopCount++;
        printf("### %s loop %d start special testcase STRESSTEST_IMGDELAY with %d images and %d threads, memBufs=%d diskBufs=%d buffering=%d hold=%d #loadThr=%d (totErrors=%d)\n",
            ctime(&dateTime), loopCount,
            images,applicationPtr->getCameraIF()->getMcamPropertyPtr()->imageWorkerThreads,
            applicationPtr->getCameraIF()->getMcamPropertyPtr()->numberOfRawBuffers,
            applicationPtr->getCameraIF()->getMcamPropertyPtr()->numberOfRawDiskBuffers, bufferingType, hold, lthreads, errorCounter);
        MCAM_LOGF_INFO("start image delay testcase with %d images",images);

        if (applicationPtr->getCameraIF()->getMcamPropertyPtr()->bufferingType == 1)
          bufferType = mcammMemoryBuffering;
        else if (applicationPtr->getCameraIF()->getMcamPropertyPtr()->bufferingType == 2)
          bufferType = mcammDiskBuffering;
        else
          bufferType = mcammNoBuffering;
        result = McammSetHoldRawImageTransfer(applicationPtr->getCameraIndex(), bufferType,
                              applicationPtr->getCameraIF()->getMcamPropertyPtr()->hold);
        if (result == NOERR)
          mHold = TRUE;
        else {
          MCAM_LOGF_ERROR("McammSetHoldRawImageTransfer failed, result=%d", result);
        }
        holdActive=mHold;
        applicationPtr->getMcamImagePtr()->setErrorFlag(0);
        stressTestResult += applicationPtr->continuousShotStartStop(true, true, images);
        multiShotRunning = true;
        mstarted = true;
        stressContShotRunning = 1;
        result = McammIsHardwareTriggerEnabled(applicationPtr->getCameraIndex(), &hwTriggerEnabled);
        McammDebugIsAxTriggerAvailable(&axtriggerAvailable);

        if (hwTriggerEnabled && axtriggerAvailable) {
           long triggerPeriod = applicationPtr->getCameraIF()->getMcamPropertyPtr()->axTriggerSetPeriodTime;
           result = McammDebugSetAxTriggerParms(triggerPeriod, images);
           if (result != 0) {
             MCAM_LOGF_ERROR("McammDebugSetAxTriggerParms failed, result=%d", result);
             stressTestResult++;
           }
           else {
             MCAM_LOGF_INFO("McammDebugSetAxTriggerParms succeeded: period=%d count=%d", result, triggerPeriod, images);
           }
        } //hwTriggerEnabled
      } //!multiShotRunning
      if (hold) {
        if (mstarted && mHold) {
          unsigned long usbImages, delayUsbSum, maxUsbDelay, delayCameraSum, maxCameraDelay;
          static long numberOfImagesBufferedSav = 0;
          long numberOfImagesBuffered, numberOfDelayedImages, delaySumOfDelayedImages;

          if ((counter % 50) == 0) {
            McammGetHoldRawImageStatus(applicationPtr->getCameraIndex(), &numberOfImagesBuffered, &numberOfDelayedImages, &delaySumOfDelayedImages);
            if ((numberOfImagesBufferedSav != numberOfImagesBuffered) && (numberOfImagesBuffered > 0)) {
              printf("ImagesBuffered=%ld delayedImages=%ld delaySum %ld ms\n",numberOfImagesBuffered, numberOfDelayedImages, delaySumOfDelayedImages/1000);
            }
          }
          numberOfImagesBufferedSav = numberOfImagesBuffered;
          McammUSBGetStatistics(applicationPtr->getCameraIndex(), &usbImages,
                      &delayUsbSum, &maxUsbDelay, &delayCameraSum, &maxCameraDelay);
          if ((int) usbImages >= images) {
            McammSetHoldRawImageTransfer(applicationPtr->getCameraIndex(), mcammNoBuffering, FALSE);
            mHold = FALSE;
            holdActive=FALSE;
          }
        }
      }
      if (mstarted && (!multiShotRunning)) {
        unsigned long usbImages, delayUsbSum, maxUsbDelay, delayCameraSum, maxCameraDelay;
        McammUSBGetStatistics(applicationPtr->getCameraIndex(), &usbImages,
            &delayUsbSum, &maxUsbDelay, &delayCameraSum, &maxCameraDelay);
        printf("### %s loop %d ended special testcase STRESSTEST_IMGDELAY with:images = %ld maxUsbDelay=%ld us maxCameraDelay=%ld us (totErrors=%d)\n",
               ctime(&dateTime),loopCount, usbImages, maxUsbDelay, maxCameraDelay, errorCounter);
        MCAM_LOGF_INFO("### loop %d ended special testcase STRESSTEST_IMGDELAY stopped:images = %ld maxUsbDelay=%ld ms maxCameraDelay=%ld ms",
                loopCount, usbImages, maxUsbDelay, maxCameraDelay);

        if (maxUsbDelay > 100 || maxCameraDelay > 1500) {
          printf("### %s loop %d failed 100 us delay: maxUsbDelay=%ld us maxCameraDelay = %ld us (totErrors=%d)\n",
              ctime(&dateTime), loopCount, maxUsbDelay, maxCameraDelay, errorCounter);
          MCAM_LOGF_ERROR("loop %d special testcase STRESSTEST_IMGDELAY failed, more than 100 us delay; maxUsbDelay=%ld us maxCameraDelay = %ld us",
                loopCount, maxUsbDelay, maxCameraDelay);
          if (!applicationPtr->getCameraIF()->getMcamPropertyPtr()->continueOnError)
            stressTestResult++;
          errorCounter++;
        }

        if ((int)usbImages < images) {
          printf("### %s loop %d failed usbImages=%ld expected images=%d (totErrors=%d)\n",ctime(&dateTime), loopCount, usbImages, images, errorCounter);
          MCAM_LOGF_ERROR("loop %d special testcase STRESSTEST_IMGDELAY failed,  usbImages=%ld expected images=%ld",
                          loopCount, usbImages, images, errorCounter);
          stressTestResult++;
        } else if ((int)usbImages > images) {
          long waittime=10000;
          printf("### %s loop %d warning unexpected images usbImages=%ld expected images=%d .. waiting %lds (totErrors=%d)\n",
              ctime(&dateTime), loopCount, usbImages, images, waittime/1000, errorCounter);
          MCAM_LOGF_WARN("loop %d special testcase STRESSTEST_IMGDELAY failed,  usbImages=%ld expected images=%ld waiting %lds",
                                    loopCount, usbImages, images,waittime/1000);
            MCamUtil::sleep(waittime);
        }
        if (applicationPtr->getMcamImagePtr()->getErrorFlag()) {
            MCAM_LOGF_ERROR("Found MCammImage Error Flag: %d", applicationPtr->getMcamImagePtr()->getErrorFlag());
            printf("### %s loop %d failed. Found MCammImage Error Flag: %d!\n", ctime(&dateTime),
                loopCount, applicationPtr->getMcamImagePtr()->getErrorFlag());
            stressTestResult++;
        }
        mstarted=false;
        stressContShotRunning = 0;
      }
      MCamUtil::sleep(100);
      counter++;
    ///////////////////////////////////////////////////////////////////////////////////
    } else {
      // standard tests
      if (mode < 3 && stressContShotRunning == 0 && (counter % 20) == 0) {
        if (isTestEnabled(STRESSTEST_CONTSHOT) && (!multiShotRunning)) {
          MCAM_LOGF_INFO("start contShot");
          stressTestResult += applicationPtr->continuousShotStartStop(true);
          stressContShotRunning = 1;
        }

      } else if (mode < 5 && stressContShotRunning == 1 && (counter % 100) == 0) {
        if (!multiShotRunning) {
          MCAM_LOGF_INFO("stop contShot");
          stressTestResult += applicationPtr->continuousShotStartStop(false);
          stressContShotRunning = 0;
          if (applicationPtr->getHeaderVerificationErrorFlag()) {
            stressTestResult++;
            break;
          }
        }
      } else if (mode < 7 && stressContShotRunning == 0 && (counter % 50) == 0) {
        if (isTestEnabled(STRESSTEST_MULTISHOT)) {
          long images = getRand(10, 200);
          MCAM_LOGF_INFO("start contShot-multishot");
          stressTestResult += applicationPtr->continuousShotStartStop(true, true, images);
          stressContShotRunning = 1;
          multiShotRunning = true;
          if (applicationPtr->getHeaderVerificationErrorFlag()) {
            stressTestResult++;
            break;
          }
        }
      } else if (mode >= 9 && stressContShotRunning == 0) {
        if (isTestEnabled(STRESSTEST_SINGLESHOT)) {
          MCAM_LOGF_INFO("start SingleShot");
          stressTestResult += applicationPtr->singleShot();
          wait = false;
          counter++;
        }
        if (applicationPtr->getHeaderVerificationErrorFlag()) {
          stressTestResult++;
          break;
        }
      }

      if (modeSW == 1 && isTestEnabled(STRESSTEST_SWTRIGGER && (!multiShotRunning))) {
        // test SW trigger
        if (stressContShotRunning) {
          stressTestResult += applicationPtr->continuousShotStartStop(false);
        }
        MCAM_LOGF_STATUS("sw trigger stress starting");
        for (int i = 0; i < 10; i++) {
          long randSleep = getRand(10, 400);
          stressTestResult += applicationPtr->thisMCamImagePtr->setSoftwareTrigger(applicationPtr->getCameraIndex(), true);
          if (stressTestResult != NOERR)
            break;
          stressTestResult += applicationPtr->continuousShotStartStop(true);
          if (stressTestResult != NOERR)
            break;

          MCamUtil::sleep(randSleep);

          stressTestResult += applicationPtr->continuousShotStartStop(false);
          if (stressTestResult != NOERR)
            break;

          stressTestResult += applicationPtr->thisMCamImagePtr->setSoftwareTrigger(applicationPtr->getCameraIndex(), false);
          if (stressTestResult != NOERR)
            break;

          stressTestResult += applicationPtr->continuousShotStartStop(true);
          if (stressTestResult != NOERR)
          MCamUtil::sleep(randSleep);

          stressTestResult += applicationPtr->continuousShotStartStop(false);
          if (stressTestResult != NOERR)
            break;

          if (stopStressProc) {
              MCAM_LOGF_STATUS("stressTest stopped by user");
              break;
          }
        }
        if (stressTestResult > 0)
          MCAM_LOGF_ERROR("sw trigger stress test ended in error: %d", stressTestResult);
        else
          MCAM_LOGF_STATUS("sw trigger stress test done");

        if (stressContShotRunning) {
          stressTestResult += applicationPtr->continuousShotStartStop(true);
        }
      }

      if (wait) {
        MCamUtil::sleep(100);
        counter++;
      }
      if ((counter % 50) == 0) {
        stressTestResult += executeModifier(stressContShotRunning);
      }

      if (stressTestResult != NOERR) {
        break;
      }
      applicationPtr->executeUpdateGui(applicationPtr->getCameraIndex());
    } //  while (!stopStressProc)
  } // while
  if (stopStressProc) {
    MCAM_LOGF_STATUS("stressTest stopped by user, stressContShotRunning=%d", stressContShotRunning);
    applicationPtr->continuousShotStartStop(false);
  }
  if (stressContShotRunning) {
    if (multiShotRunning) {
      applicationPtr->thisMCamImagePtr->setSyncMode(false);
      applicationPtr->thisMCamImagePtr->emitStopContShot();
    } else
      applicationPtr->continuousShotStartStop(false);
  }
  multiShotRunning = false;
  // restore colormatrix mode

  // restore defaults
  applicationPtr->thisMCamImagePtr->setSyncMode(false);
  applicationPtr->thisMCamImagePtr->setSaveImagesToFileMode(false);
  if (isTestEnabled(STRESSTEST_IMGDELAY)) {
	if (applicationPtr->getCameraIF()->getMcamPropertyPtr()->hold || applicationPtr->getCameraIF()->getMcamPropertyPtr()->bufferingType >0) {
		McammSetHoldRawImageTransfer(applicationPtr->getCameraIndex(), mcammNoBuffering, FALSE);
	}
    result = McammSetPreprocessingBuffers(applicationPtr->getCameraIndex(),memBuffersSav, diskBuffersSav);
    if (result != NOERR)
      stressTestResult += result;
  }

  currentColorMatrixMode = applicationPtr->getCameraIF()->setColorMatrixMode(applicationPtr->getCameraIndex(), savedColorMatrixMode);
  if (currentColorMatrixMode != savedColorMatrixMode) {
    MCAM_LOGF_ERROR("Restoration of colormatrix mode failed");
    stressTestResult += result;
  }
  if (stressTestResult != NOERR) {
      MCAM_LOGF_ERROR("### Stress Test failed!");
  }
  MCAM_LOGF_INFO("Stopped stress thread");
  return NULL;
}

// start stress test
void MCamTest::startStressTest()
{
  MCAM_LOG_INIT("MCamTest::startStressTest")
  long result = 0;
  stopStressProc = false;
  QAbstractButton *clicked = NULL;
  int l;
  int err= 0;

  stressTestResult = 0;

  setvbuf(stdout, (char *) NULL, _IONBF, 0);

  if (applicationPtr->getCameraIndex() < 0) {
    MCAM_LOGF_ERROR("no camera available -> abort!");
    return;
  }
  if (applicationPtr->getMcamImagePtr()->isContShotRunning()) {
    MCAM_LOGF_ERROR("cont shot running -> abort!");
    return;
  }
  result = McammInfo(applicationPtr->getCameraIndex(), &(cameraInfo[applicationPtr->getCameraIndex()]));

  if (result != 0) {
    MCAM_LOGF_ERROR("camera cannot be accessed -> abort!");
    return;
  }
  if (pthread_create(&iStressTid, NULL, &::stress_proc_main, NULL) != 0) {
    MCAM_LOGF_ERROR("error creating stress_proc_main thread");
    return;
  }

  long numberOfloadThreads = applicationPtr->getCameraIF()->getMcamPropertyPtr()->numberOfloadThreads;

  if (numberOfloadThreads > 0) {
    MCAM_LOGF_INFO("creating %ld load test threads",numberOfloadThreads);
    printf("creating %ld load test threads ...\n",numberOfloadThreads);
    for (l=0; l < numberOfloadThreads; l++) {
      if (pthread_create(&iloadTid[l], NULL, &::load_proc_main, &iloadHelper[l]) != 0) {
        MCAM_LOGF_ERROR("error creating load_proc_main thread #%d", l);
        stressTestResult++;
        err++;
      }
    }
  }
  if (numberOfloadThreads > 0)
    MCAM_LOGF_INFO("created %d load test threads, err=%d",numberOfloadThreads, err);
  stressMsgBox = new QMessageBox(this);
  stressMsgBox->setButtonText(QMessageBox::Ok, "Stop");
  stressMsgBox->setWindowTitle(tr("MCam Stress Test"));
  stressMsgBox->setText(tr("Stress test running - press 'Stop' to end test!   "));
  stressMsgBox->show();
  do {
    QApplication::processEvents();
    MCamUtil::sleep(20);
    clicked = stressMsgBox->clickedButton();
  } while (clicked == NULL && stressTestResult == 0);
  if (clicked == NULL)
    stressMsgBox->close();
  delete stressMsgBox;

  stopStressProc = true;
  pthread_join(iStressTid, NULL);

  if (stressTestResult) {
    QMessageBox::warning(this, tr("Stress Test Error"), tr("<p>MCam Stress Test ended in Error!<br>For details see 'mcam.log' and 'axcam.log'.</p>"));
  }

  applicationPtr->executeUpdateGui(applicationPtr->getCameraIndex());

  for (l=0; l < numberOfloadThreads; l++) {
    MCAM_LOGF_INFO("joining load_proc thread #%d", l);
    pthread_join(iloadTid[l], NULL);
  }
}

#ifdef _WIN32
#define LOOP_FRAC 1
#define DUMMY_SIZE 16384*16
#define LSLEEP 15
#else
#define LOOP_FRAC 20000
#define DUMMY_SIZE 16384*32*16
#define LSLEEP 1
#endif

char buffer[16384*1000]; // 16 MB
int breakSignal = 0;

void MCamTest::initBuffer(char *buffer, int size) {
  int i= 0;

  for (i=0; i < size; i++) {
    buffer[i] = getRand(0, 255);
  }
}

int MCamTest::ioLoadTest(int index, char *basePath, int loops, int maxBlocks) {
  MCAM_LOG_INIT("MCamTest::ioLoadTest")
  int i, ret = 0;
  int err=0;
  int wait= 0;
  FILE *fp = NULL;
  float rate = 0;
  char testfile[2048];
  int block = 0;

  unsigned long startTime, stopTime, maxTime, minTime, diffTime, totalTime, averageTime;

  MCAM_LOGF_INFO("Init buffer of size %d MBytes, writing %d blocks loops=%d", sizeof(buffer) /1000 /1000, maxBlocks, loops);
  initBuffer(buffer, sizeof(buffer));

  memset(testfile,'\0', sizeof(testfile));
  sprintf(testfile,"%s/ioload%d.bin", basePath, index);

  fp=fopen(testfile, "w+");
  if (fp != NULL) {

    maxTime = 0;
    totalTime = 0;
    minTime = ULONG_MAX;
//    setvbuf(fp, NULL, _IONBF, 0);

    i= 0;
    block = 0;
    do {
      i++;
      block++;
      startTime = MCamUtil::getTimeMiroseconds();
      ret = (int) fwrite(buffer, sizeof(buffer), 1, fp);
      if (ret != 1) {
        printf("Error writing test data errno=%d\n", errno);
        err=1;
        break;
      }
      stopTime = MCamUtil::getTimeMiroseconds();
      diffTime = stopTime - startTime;

      totalTime += diffTime;

      if (diffTime > maxTime)
        maxTime = diffTime;
      if (diffTime < minTime)
        minTime = diffTime;
      if (i>9 && (i % INTERVALL) == 0) {
        averageTime = totalTime / i;
        rate = (INTERVALL * sizeof(buffer)) / totalTime;
        printf("(#%d i/o rate=%.0fMB/s)", index, rate);
        MCAM_LOGF_INFO("i/o load test: minTime = %ld ms, maxTime = %ld ms averageTime=%ld rate=%3.1f MByte/sec", minTime/1000, maxTime/1000, averageTime, rate);
        maxTime = 0;
        totalTime = 0;
        minTime = ULONG_MAX;
      }
      if (stopStressProc)
        break;
      if (block > maxBlocks) {
        if (index== 0)
          MCAM_LOGF_INFO("i/o load test: rewind after maxsize %ld  (%lu) MBytes", block, block * sizeof(buffer) / 1000000);
        fseek(fp, 0, SEEK_SET);
        block = 0;
      }
    } while (i < loops || loops == 0);

    fclose(fp);
    unlink(testfile);
  }
  return ret;
}

void *MCamTest::loadProcMain(void *parm) {
  long loop = 0;
  int *intp = (int*) parm;
  int index = *intp;
  long loadTypeMask = applicationPtr->getCameraIF()->getMcamPropertyPtr()->loadTypeMask;
  int doCpuTest= 0;
  int doDiskTest= 0;

  printf("index=%d LoadTypeMask=%lx\n", index, loadTypeMask);
  if (loadTypeMask == 3) {
    if (index != 0)
      doCpuTest=1;
    else
      doDiskTest=1;
  } else if (loadTypeMask == 1)
    doCpuTest=1;
  else if (loadTypeMask == 2)
    doDiskTest = 1;

  while (!stopStressProc) {
    // load tests

    if (doCpuTest) {
      int i;
      long dummy1[DUMMY_SIZE],  dummy2[DUMMY_SIZE],  dummy3[DUMMY_SIZE];

      if ((loop % LOOP_FRAC) == 0) {
        MCamUtil::sleep(LSLEEP);
      }
      if (holdActive) {
        for (i= 0; i < DUMMY_SIZE-1; i++) {
        try {
          dummy2[i] = dummy1[i] - dummy2[i+1];
          dummy1[i] = dummy1[i] + dummy3[i+1];
          dummy3[i] = dummy1[i] * dummy2[i/2];
        } catch(...) {
          ;
        }
          if (!holdActive)
            break;
        }
      } else {
        MCamUtil::sleep(100);
      }
      loop++;
    } else if (doDiskTest) {
      char*tmpStr = NULL;
      #ifdef _WIN32
        tmpStr=(char *) getenv("TEMP");
        if (tmpStr == 0) {
          printf("TEMP environment variable not set ->exit\n");
          return NULL;
        }
      #else
          tmpStr=(char *) getenv("TMPDIR");
          if (tmpStr == NULL)
            tmpStr= (char*) "/tmp";
      #endif
      ioLoadTest(index, tmpStr, 1000, 2000);
    } else
      MCamUtil::sleep(100);
  }
  return NULL;
}
