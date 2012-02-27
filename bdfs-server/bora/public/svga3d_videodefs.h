/* **********************************************************
 * Copyright 2010 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * svga3d_videodefs.h --
 *
 *       SVGA 3d video hardware structure definitions
 */

#ifndef _SVGA3D_VIDEODEFS_H_
#define _SVGA3D_VIDEODEFS_H_

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMCORE

#include "svga3d_video.h"

static const SVGA3dProcAmpRange g_SVGA3dProcAmpDefaults[] = {
   /* brightness: -100 to 100 in increments of 0.1 */
   {{{{59577, -100}}}, {{{5959, 99}}}, {{{0, 0}}}, {{{0x10000 / 10, 0}}}},

   /* contrast: 0 to 10 in increments of 0.01 */
   {{{{36, 0}}}, {{{331, 10}}}, {{{0, 1}}}, {{{0x10000 / 100, 0}}}},

   /* hue: -180 to 180 in increments of 0.1 */
   {{{{60063, -181}}}, {{{5473, 180}}}, {{{0, 0}}}, {{{0x10000 / 10, 0}}}},

   /* saturation: 0 to 10 in increments of 0.01 */
   {{{{36, 0}}}, {{{331, 10}}}, {{{0, 1}}}, {{{0x10000 / 100, 0}}}},
};

static const float g_SVGA3dNormalRangeConvert[4] = {0.0, -0.5, -0.5, 1.0};
static const float g_SVGA3dWideRangeConvert[4] = {
   -16.0 / 255.0,
   -0.5,
   -0.5,
   255.0 / (235.0 - 16.0)
};

static const float g_SVGA3dBt709TransferMatrix[3 * 3] = {
   1.0,       1.0,      1.0,
   0.0,      -0.187324, 1.855600,
   1.574800, -0.468124, 0.0
};

static const float g_SVGA3dBt601TransferMatrix[3 * 3] = {
   1.0,       1.0,      1.0,
   0.0,      -0.344136, 1.77200,
   1.40200,  -0.714136, 0.0
};

static const float g_SVGA3dSmpte240MTransferMatrix[3 * 3] = {
   1.0,       1.0,      1.0,
   0.0,      -0.227000, 1.826000,
   1.57600,  -0.477000, 0.0
};

static const float g_SVGA3dBt709InverseTransferMatrix[3 * 3] = {
   0.2126, -0.114572, 0.5,
   0.7152, -0.385428, -0.454153,
   0.07220, 0.5, -0.045847
};

static const float g_SVGA3dBt601InverseTransferMatrix[3 * 3] = {
   0.299, -0.168736,  0.5,
   0.587, -0.331264, -0.418688,
   0.114,  0.5,      -0.081312
};

#endif /* _SVGA3D_VIDEODEFS_H_ */
