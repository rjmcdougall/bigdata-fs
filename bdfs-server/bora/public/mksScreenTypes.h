/* **********************************************************
 * Copyright (C) 2003 VMware, Inc.
 * All Rights Reserved
 * **********************************************************/

/*
 * mksScreenTypes.h --
 *
 *      Various type definitions and structures for display-related stuff.
 */

#ifndef _MKS_SCREEN_TYPES_H_
#define _MKS_SCREEN_TYPES_H_

#define INCLUDE_ALLOW_USERLEVEL

#include "includeCheck.h"
#include "svga_reg.h"

#define MKS_DISPLAYCLASS_INVALID          0
#define MKS_DISPLAYCLASS_PSEUDOCOLOR      1
#define MKS_DISPLAYCLASS_TRUECOLOR        2
#define MKS_DISPLAYCLASS_OTHER          (-1)

typedef struct MKSDisplayMode {
   uint32 width, height;
   uint32 depth, bitsPerPixel;
   uint32 bytesPerLine;
   int displayClass;
   uint32 redMask, greenMask, blueMask;
   uint32 fbOffset;          /* Note 1 */
   uint32 xOffset, yOffset;  /* Note 1 */
   uint32 refresh;
} MKSDisplayMode;

/*
 * Notes:
 *
 *   1. fbOffset, xOffset, and yOffset are deprecated, but they are
 *      being preserved in order to avoid breaking compatibility with MKS
 *      plugins. These values are ignored by the MKS, and they should
 *      always be initialized to zero.
 */


#ifndef _WIN32
/*
 * Forward declare XCanvasBackingStore so we don't have to
 * include xcanvas.h in mksScreenTypes.h, which is a public
 * header.
 */
struct XCanvasBackingStore;
#endif

/*
 * Describes a framebuffer, with an optional host specific representation.
 */
typedef struct FBDesc {
   uint8 *ptr;
   uint32 size;

#ifndef _WIN32
#   if __APPLE__
   int fd;
#   else
   struct XCanvasBackingStore *canvas;
#   endif
   int shmid;  // -1 if we aren't SHM. Only used by X11 hosts.
   char *name; // Only used by Mac OS hosts.
#else
   HANDLE handle;
   char *name;
#endif
} FBDesc;


/*
 * MKSCursor types
 */
typedef enum {
   MKSCursorType_Color,
   MKSCursorType_Alpha,
} MKSCursorType;

typedef struct MKSCursor {
   MKSCursorType type;
   uint32     hotx;
   uint32     hoty;
   uint32     width;
   uint32     height;
} MKSCursor;

typedef struct MKSColorCursor {
   MKSCursor      cursor;
   uint32         depth;
   uint32         bpp;
   uint8          *andData;
   uint8          *xorData;
} MKSColorCursor;

typedef struct MKSAlphaCursor {
   MKSCursor   cursor;
   uint8       *alphaData;
} MKSAlphaCursor;

typedef struct {
   uint32      x;
   uint32      y;
   uint32      width;
   uint32      height;
   uint32      srcX;
   uint32      srcY;
} MKSCursorBox;

typedef struct {
   uint32      wmID;
   int32       x;
   int32       y;
   float       opacity;
   uint32      width;
   uint32      height;
   uint8       *rgbaData;
} MKSWatermark;
#define IS_WATERMARK_VISIBLE(wm) ((wm).rgbaData && ((wm).opacity > 0))

typedef struct {
   uint32      maxTextureUnits;
   uint32      maxLights;
} MKS3dConfigCaps;

typedef struct {
   uint32 streamId;
   uint8 *data;
   SVGAOverlayUnit *overlayUnit;
} MKSVideoData;

EXTERN int Raster_GetBPPDepth(uint32 depth, uint32 bpp);

/*
 * CompareMKSModeFormat --
 *
 * CopyMKSModeFormat --
 *
 *    Utility functions to manipulate color format of two MKS display modes.
 *
 *    XXX: In the format comparison function, we actually only compare the
 *         bppDepth(converted from the format's bpp and depth) and display
 *         class; color bit masks are ignored because our conversion library
 *         (Raster_Conv*) doesn't support the arbitrary src and dst format
 *         conversion anyway.
 */

static INLINE Bool
CompareMKSModeFormat(const MKSDisplayMode *mode1,  // IN
                     const MKSDisplayMode *mode2)  // IN
{
   uint32 bppDepth1 =
      Raster_GetBPPDepth(mode1->depth, mode1->bitsPerPixel);
   uint32 bppDepth2 =
      Raster_GetBPPDepth(mode2->depth, mode2->bitsPerPixel);

   Bool same =
      bppDepth1 == bppDepth2 &&
      mode1->displayClass == mode2->displayClass;

   return same;
}

static INLINE void
CopyMKSModeFormat(MKSDisplayMode *dstMode,         // IN
                  const MKSDisplayMode *srcMode)   // IN
{
   dstMode->bitsPerPixel = srcMode->bitsPerPixel;
   dstMode->redMask = srcMode->redMask;
   dstMode->greenMask = srcMode->greenMask;
   dstMode->blueMask = srcMode->blueMask;
   dstMode->depth = srcMode->depth;
   dstMode->displayClass = srcMode->displayClass;
}

#endif /* _MKS_SCREEN_TYPES_H_ */

