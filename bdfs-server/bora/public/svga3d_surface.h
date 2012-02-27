/* ************************************************************************* *
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential  *
 * ************************************************************************* */

/*
 * svga3d_surface.h --
 *
 *      Utility functions for SVGA3d.
 */

#ifndef _SVGA3D_SURFACE_H_
#define _SVGA3D_SURFACE_H_

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

#include "svga3d_reg.h"
#include "svga3d_surfacedefs.h"

EXTERN Bool SVGA3dSurface_ValidateSize(const SVGA3dSurfaceDesc *desc, const SVGA3dSize *size, uint32 pitch);
EXTERN void SVGA3dSurface_AllocSysMemImage(const SVGA3dSurfaceDesc *desc,
                                           const SVGA3dSize *size,
                                           SVGA3dSysMemImage *image);
EXTERN void *SVGA3dSurface_MapGuestImage(const SVGA3dSurfaceDesc *desc, const SVGA3dSize *size,
                                         SVGA3dCopyBoxList *boxList, SVGA3dGuestImage *image,
                                         SVGA3dTransferType transfer);
EXTERN const SVGA3dSurfaceDesc *SVGA3dSurface_BppToDesc(int bpp);

#endif   /* _SVGA3D_SURFACE_H_ */
