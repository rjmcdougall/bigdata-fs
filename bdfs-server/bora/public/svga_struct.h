/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _SVGA_STRUCT_H_
#define _SVGA_STRUCT_H_

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

 /*
  * Offscreen memory surface structure
  *
  */

enum SVGASurfaceVersion {
   SVGA_SURFACE_VERSION_1 = 1,  /* Initial version... */
};

typedef struct _SVGASurface {
   uint32   size;             /* Size of the structure */
   uint32   version;          /* Version of this surface structure.  */
   uint32   bpp;              /* Format of the surface */
   uint32   width;            /* Width of the surface */
   uint32   height;           /* Height of the surface */
   uint32   pitch;            /* Pitch of the surface */
   uint32   numQueued;        /* Number of times this bitmap has been queued */
   uint32   numDequeued;      /* Number of times this bitmap has been dequeued */
   uint32   userData;         /* Driver defined data */
   uint32   dataOffset;       /* Offset to the data */
} SVGASurface;

typedef struct SVGAPoint {
    int16 x;
    int16 y;
} SVGAPoint;


/*
 * Guest Memory Region access flags. These are ultimately consumed by
 * SVGAGMR_MapGuestPtr() from svgaGMR.h, but the MKS also needs them.
 */

#define SVGAGMR_MAP_READONLY    (1 << 0)
#define SVGAGMR_MAP_WRITEONLY   (1 << 1)
#define SVGAGMR_MAP_READWRITE   (SVGAGMR_MAP_READONLY | SVGAGMR_MAP_WRITEONLY)


#endif
