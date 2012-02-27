/* **********************************************************
 * Copyright (C) 2007 VMware, Inc.
 * All Rights Reserved
 * **********************************************************/

/*
 * mksHostOpsTypes.h --
 *
 *      Public types used by MKS hostOps.
 */

#ifndef _MKSHOSTOPSTYPES_H_
#define _MKSHOSTOPSTYPES_H_

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

/*
 * When CHAINED_CAP_CURSOR_AUTOERASE is set, the backend will erase
 * the previous cursor before every ShowCursor().
 *
 * When CHAINED_CAP_ROP_COPY_CURSOR_AUTOERASE is set, the backend
 * will erase the pervious cursor after every ROP Copy operation
 * so that the cursor image is not copied.
 */

#define CHAINED_CAP_DEPTH_CONVERSION               (1 << 0)
#define CHAINED_CAP_CURSOR_AUTOERASE               (1 << 1)
#define CHAINED_CAP_SCALING                        (1 << 2)
#define CHAINED_CAP_PSEUDOCOLOR                    (1 << 3)
#define CHAINED_CAP_ROP_COPY_CURSOR_AUTOERASE      (1 << 4)

#define CHAINED_CAP_ALL (CHAINED_CAP_DEPTH_CONVERSION | \
                         CHAINED_CAP_CURSOR_AUTOERASE | \
                         CHAINED_CAP_SCALING |          \
                         CHAINED_CAP_PSEUDOCOLOR |      \
                         CHAINED_CAP_ROP_COPY_CURSOR_AUTOERASE)       \

typedef enum {
   VHO_SCALEMODE_NONE = 0,
   VHO_SCALEMODE_SCALEFACTOR,
   VHO_SCALEMODE_TARGETWIDTH,
   VHO_SCALEMODE_TARGETHEIGHT
} VhoScaleMode;

typedef struct VhoScaleParams {
   VhoScaleMode      mode;
   union {
      double      factor;  /* iff mode == VHO_SCALEMODE_SCALEFACTOR */
      uint32      width;   /* iff mode == VHO_SCALEMODE_TARGETWIDTH */
      uint32      height;  /* iff mode == VHO_SCALEMODE_TARGETHEIGHT */  
   } value;
} VhoScaleParams;

typedef struct ChainedProperties {
   /*
    * OR'd flags describing this backend's capabilities.
    */
   uint32 caps;

   /*
    * Used if (caps & CHAINED_CAP_DEPTH_CONVERSION) == 0, or
    * if (caps & CHAINED_CAP_PSEUDOCOLOR) == 0 and we're in a
    * PseudoColor mode.
    */
   uint32 depth;
   uint32 bpp;
   Bool   pseudoColor;

   /*
    * Used if (caps & CHAINED_CAP_SCALING) == 0.
    */
   VhoScaleParams scale;

   /*
    * emulateOverlays:
    *
    *   When set, hostOps will insert a convert filter to convert VideoFlush()
    *   commands into 2D updates.
    *
    *   - If a backend implements videoFlush(), it should set this bit to
    *     indicate if it wants hostOps to perform overlay emulation.
    *
    *   - If a backend does not implement videoFlush(), hostOps will set
    *     this bit on behalf of the backend and proceed to emulate all
    *     overlays.
    */
   Bool emulateOverlays;
} ChainedProperties;

#endif /* _MKSHOSTOPSTYPES_H_ */
