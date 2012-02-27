/* ************************************************************************* *
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential  *
 * ************************************************************************* */

/*
 * svga3d_blt.h --
 *
 *      Software blit functions for SVGA3d.
 */

#ifndef _SVGA3D_BLT_H_
#define _SVGA3D_BLT_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_MODULE
#include "includeCheck.h"

#include "svga3d_surfacedefs.h"
#include "svga3d_reg.h"

EXTERN void SVGA3dBlt_SoftwareBlitImages(SVGA3dSysMemImage *src,
                                         SVGA3dSysMemImage *dest,
                                         SVGA3dCopyBoxList *boxList);

#endif   /* _SVGA3D_BLT_H_ */
