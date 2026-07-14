/*
 * mcam.h
 *
 *  Common header files fop mcam
 *
 *  Created on: 25.02.2015
 *      Author: ggraf
 *
 * Copyright CCD Videometrie GmbH 2015, All rights reserved.
 */

#ifndef MCAM_H_
#define MCAM_H_

#include <stdint.h>

#ifndef _WIN32
#include <unistd.h>
#include <sys/syscall.h>
#include <limits.h>
#define MAX_PATH PATH_MAX
#endif

extern "C" {
#include <pthread.h>
#include <semaphore.h>
#include "mcamlogger.h"
}

#include "mcam_zei.h"
#include "mcam_zei_ex.h"

#include <ui_mcam.h>

#define STRESSTEST_SINGLESHOT  0x00000001
#define STRESSTEST_CONTSHOT    0x00000002
#define STRESSTEST_SWTRIGGER   0x00000004
#define STRESSTEST_HWTRIGGER   0x00000008
#define STRESSTEST_PIXELFREQ   0x00000010
#define STRESSTEST_ROI         0x00000020
#define STRESSTEST_BINNING     0x00000040
#define STRESSTEST_EXPOSURE    0x00000080
#define STRESSTEST_BPP         0x00000100
#define STRESSTEST_SUBSAMPLE   0x00000200
#define STRESSTEST_HDR         0x00000400
#define STRESSTEST_IPQUALITY   0x00000800
#define STRESSTEST_HIR         0x00000800
#define STRESSTEST_COLORMATRIX 0x00001000
#define STRESSTEST_MULTISHOT   0x00002000
//
#define STRESSTEST_RESIMDEX    0x00010000

// special Testcases
#define STRESSTEST_IMGDELAY    0x80000000

#define MCAM_MAX_LOAD_THREADS 200

#endif /* MCAM_H_ */
