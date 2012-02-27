/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _SVGA3D_UTIL_H_
#define _SVGA3D_UTIL_H_


 /*
  * svga3d_util.h --
  *
  *    Utility macros and inlines for dealing with data types defined in svga3d_reg.h.
  *
  */

#include "svga3d_reg.h"
#include "svga3d_surfacedefs.h"
#include "svga3d_blt.h"

#ifdef VMX86_DEBUG
Bool SVGA3dUtil_DebugSometimes(void);
#else
#define SVGA3dUtil_DebugSometimes() FALSE
#endif

struct SVGA3dCopyBoxList {
   uint32 numBoxes;
   SVGA3dCopyBox *boxes;
};

typedef enum SVGA3dBufferedBoxFlags {
   SVGA3DBBOX_NONE                           = 0,
   SVGA3DBBOX_ALLOC_AND_USE_BOUNCE_BUFFER    = 1 << 0,
   SVGA3DBBOX_NOALLOC_AND_USE_BOUNCE_BUFFER  = 1 << 1,
   SVGA3DBBOX_NO_CLIP_TO_IMAGE_BOUNDARY      = 1 << 2,
} SVGA3dBufferedBoxFlags;

typedef struct SVGA3dUtilBufferedBox {
   SVGA3dBufferedBoxFlags flags;   // IN
   SVGA3dTransferType transfer;    // IN
   SVGA3dCopyBox clippedBox;       // IN
   SVGA3dSysMemImage fullImage;    // IN

   SVGA3dCopyBox blockCb;          // OUT
   SVGA3dCopyBox finalCb;          // OUT

   SVGA3dSysMemImage boxImage;     // OUT
   Bool usingBounceBuffer;         // OUT

   SVGA3dSize _boxSize;            // OUT (Private storage for boxImage.size)
} SVGA3dUtilBufferedBox;

typedef struct SVGA3dLinearTransferState {
   SVGA3dGuestImage        *guestImage;  // IN
   const SVGA3dSurfaceDesc *desc;        // IN
   SVGA3dSize              *hostSize;    // IN
   SVGA3dCopyBoxList       *boxList;     // IN

   uint32                   linearSize;  // OUT
   uint32                   guestOffset; // OUT
   uint32                   hostOffset;  // OUT

   Bool                     initialized;
   SVGA3dSize               sizeInBlocks;
   uint32                   hostPitch;
   SVGA3dCopyBox            cb;
   SVGA3dCopyBox            blockCb;
   uint32                   boxIndex;
   uint32                   y;
   uint32                   z;
} SVGA3dLinearTransferState;

EXTERN Bool SVGA3dUtil_ClipBox(const SVGA3dSize *size,
                               const SVGA3dBox *in, SVGA3dBox *out);
EXTERN Bool SVGA3dUtil_ClipCopyBox(const SVGA3dSize *srcSize, const SVGA3dSize *destSize,
                                   const SVGA3dCopyBox *in, SVGA3dCopyBox *out);
EXTERN void SVGA3dUtil_ClipCopyBoxes(const SVGA3dSize *srcSize,
                                     const SVGA3dSize *destSize,
                                     const SVGA3dCopyBoxList *pInCBList,
                                     SVGA3dCopyBoxList *pOutCBList);
EXTERN Bool SVGA3dUtil_ClipStretchBox(const SVGA3dSize *srcSize,
                                      const SVGA3dSize *destSize,
                                      const SVGA3dBox *src, const SVGA3dBox *dest,
                                      SVGA3dBox *srcOut, SVGA3dBox *destOut);
EXTERN void SVGA3dUtil_GetCopyBoxBounds(uint32 numBoxes, const SVGA3dCopyBox *boxes,
                                        SVGA3dSize *srcBounds, SVGA3dSize *destBounds);
EXTERN void SVGA3dUtil_RoundCopyBoxToBlocks(const SVGA3dSize *blockSize,
                                            const SVGA3dCopyBox *in,
                                            SVGA3dCopyBox *out);

EXTERN void SVGA3dUtil_BeginBufferedBoxTransfer(SVGA3dUtilBufferedBox *bbox);
EXTERN void SVGA3dUtil_EndBufferedBoxTransfer(SVGA3dUtilBufferedBox *bbox);

EXTERN Bool SVGA3dUtil_LinearTransferIterator(SVGA3dLinearTransferState *state);


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dUtil_SizeToBox --
 *
 *     Convert a SVGA3dSize to a SVGA3dBox.
 *
 *----------------------------------------------------------------------
 */

static INLINE void
SVGA3dUtil_SizeToBox(const SVGA3dSize *pSize,   // IN
                     SVGA3dBox *pBox)           // OUT
{
   pBox->x = pBox->y = pBox->z = 0;
   pBox->w = pSize->width;
   pBox->h = pSize->height;
   pBox->d = pSize->depth;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dUtil_CopyBoxEqualsSize --
 *
 *     Check whether the size in an SVGA3dCopyBox matches an
 *     SVGA3dSize.  If the copybox has been clipped, this can be used
 *     as a test for whether a copybox covers an entire surface.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
SVGA3dUtil_CopyBoxEqualsSize(const SVGA3dCopyBox *cb,  // IN
                             const SVGA3dSize *size)   // IN
{
   return cb->w == size->width && cb->h == size->height && cb->d == size->depth;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dUtil_RectsToCopyRect --
 *
 *     Convert a src/dest SVGA3dRect pair to an SVGA3dCopyRect.
 *
 *----------------------------------------------------------------------
 */

static INLINE void
SVGA3dUtil_RectsToCopyRect(const SVGA3dRect *src,     // IN
                           const SVGA3dRect *dest,    // IN
                           SVGA3dCopyRect *copyRect)  // OUT
{
   ASSERT(src && dest && copyRect);
   ASSERT(src->w == dest->w && src->h == dest->h);

   copyRect->x = dest->x;
   copyRect->y = dest->y;

   copyRect->w = dest->w;
   copyRect->h = dest->h;

   copyRect->srcx = src->x;
   copyRect->srcy = src->y;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dUtil_BoxesToCopyBox --
 *
 *     Convert a src/dest SVGA3dBox pair to an SVGA3dCopyBox.
 *
 *----------------------------------------------------------------------
 */

static INLINE void
SVGA3dUtil_BoxesToCopyBox(const SVGA3dBox *src,    // IN
                          const SVGA3dBox *dest,   // IN
                          SVGA3dCopyBox *copyBox)  // OUT
{
   ASSERT(src && dest && copyBox);
   ASSERT(src->w == dest->w && src->h == dest->h && src->d == dest->d);

   copyBox->x = dest->x;
   copyBox->y = dest->y;
   copyBox->z = dest->z;

   copyBox->w = dest->w;
   copyBox->h = dest->h;
   copyBox->d = dest->d;

   copyBox->srcx = src->x;
   copyBox->srcy = src->y;
   copyBox->srcz = src->z;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dUtil_CopyBoxToBoxes --
 *
 *     Convert an SVGA3dCopyBox to a src/dest SVGA3dBox pair.
 *
 *----------------------------------------------------------------------
 */

static INLINE void
SVGA3dUtil_CopyBoxToBoxes(const SVGA3dCopyBox *copyBox,  // IN
                          SVGA3dBox *src,                // OUT
                          SVGA3dBox *dest)               // OUT
{
   ASSERT(src && dest && copyBox);

   src->x = copyBox->srcx;
   src->y = copyBox->srcy;
   src->z = copyBox->srcz;

   src->w = copyBox->w;
   src->h = copyBox->h;
   src->d = copyBox->d;

   dest->x = copyBox->x;
   dest->y = copyBox->y;
   dest->z = copyBox->z;

   dest->w = copyBox->w;
   dest->h = copyBox->h;
   dest->d = copyBox->d;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dUtil_CopyRectToBox --
 *
 *     Convert a SVGA3dCopyRect to a SVGA3dCopyBox of depth 1.
 *
 *----------------------------------------------------------------------
 */

static INLINE void
SVGA3dUtil_CopyRectToBox(const SVGA3dCopyRect *in,  // IN
                         SVGA3dCopyBox *out)        // OUT
{
   ASSERT(in && out);

   out->x = in->x;
   out->y = in->y;
   out->z = 0;

   out->w = in->w;
   out->h = in->h;
   out->d = 1;

   out->srcx = in->srcx;
   out->srcy = in->srcy;
   out->srcz = 0;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dUtil_CopyBoxToRect --
 *
 *     Convert a SVGA3dCopyBox to a SVGA3dCopyRect, discarding the Z dimension.
 *
 *----------------------------------------------------------------------
 */

static INLINE void
SVGA3dUtil_CopyBoxToRect(const SVGA3dCopyBox *in,  // IN
                         SVGA3dCopyRect *out)      // OUT
{
   ASSERT(in && out);

   out->x = in->x;
   out->y = in->y;

   out->w = in->w;
   out->h = in->h;

   out->srcx = in->srcx;
   out->srcy = in->srcy;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dUtil_InvertCopyBox --
 *
 *     Swap the source and destination coordinates in an SVGA3dCopyBox.
 *
 *----------------------------------------------------------------------
 */

static INLINE void
SVGA3dUtil_InvertCopyBox(SVGA3dCopyBox *box)  // IN/OUT
{
   uint32 x, y, z;

   ASSERT(box);

   x = box->x;
   y = box->y;
   z = box->z;

   box->x = box->srcx;
   box->y = box->srcy;
   box->z = box->srcz;

   box->srcx = x;
   box->srcy = y;
   box->srcz = z;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dUtil_CopyBoxBlocksToPixels --
 *
 *     Converts an SVGA3dCopyBox from units of surface blocks to
 *     pixels, by multiplying each component with it corresponding
 *     block size.
 *
 *----------------------------------------------------------------------
 */

static INLINE void
SVGA3dUtil_CopyBoxBlocksToPixels(const SVGA3dSize *blockSize,  // IN
                                 const SVGA3dCopyBox *in,      // IN
                                 SVGA3dCopyBox *out)           // OUT
{
   out->x = in->x * blockSize->width;
   out->y = in->y * blockSize->height;
   out->z = in->z * blockSize->depth;

   out->srcx = in->srcx * blockSize->width;
   out->srcy = in->srcy * blockSize->height;
   out->srcz = in->srcz * blockSize->depth;

   out->w = in->w * blockSize->width;
   out->h = in->h * blockSize->height;
   out->d = in->d * blockSize->depth;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dUtil_GetBoxListForSize --
 *
 *     Converts a provided image size into a copy box and, optionally,
 *     an associated copy list.
 *
 *----------------------------------------------------------------------
 */

static INLINE void
SVGA3dUtil_GetBoxListForSize(const SVGA3dSize *size,              // IN
                             SVGA3dCopyBox *box,                  // OUT
                             struct SVGA3dCopyBoxList *boxList)   // OUT (optional)
{
   box->x = 0;
   box->y = 0;
   box->z = 0;

   box->srcx = 0;
   box->srcy = 0;
   box->srcz = 0;

   box->w = size->width;
   box->h = size->height;
   box->d = size->depth;

   if (boxList) {
      boxList->boxes = box;
      boxList->numBoxes = 1;
   }
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3DUTIL_BOXES_TO_RECTS --
 *
 *     Temporarily convert an array of SVGA3dCopyBoxes to SVGA3dCopyRects.
 *     This uses a small on-stack buffer if possible. Otherwise, it uses
 *     a malloc()'ed buffer.
 *
 *----------------------------------------------------------------------
 */

#define SVGA3DUTIL_BOXES_TO_RECTS(num, boxes, rects, stackBufSize)       \
      do {                                                               \
         SVGA3dCopyRect *rects;                                          \
         SVGA3dCopyRect _stackRects[stackBufSize];                       \
         uint32 _i;                                                      \
         if ((num) <= stackBufSize) {                                    \
            rects = _stackRects;                                         \
         } else {                                                        \
            rects = Util_SafeMalloc((num) * sizeof *rects);              \
         }                                                               \
         for (_i = 0; _i < (num); _i++) {                                \
            SVGA3dUtil_CopyBoxToRect(&boxes[_i], &rects[_i]);            \
         }

#define SVGA3DUTIL_BOXES_TO_RECTS_END(rects)                             \
         if (rects != _stackRects) {                                     \
            free(rects);                                                 \
         }                                                               \
      } while (0)


/*
 *----------------------------------------------------------------------
 *
 * SVGA3DUTIL_RECTS_TO_BOXES --
 *
 *     Temporarily convert an array of SVGA3dCopyRects to SVGA3dCopyBoxes.
 *     This uses a small on-stack buffer if possible. Otherwise, it uses
 *     a malloc()'ed buffer.
 *
 *----------------------------------------------------------------------
 */

#define SVGA3DUTIL_RECTS_TO_BOXES(num, rects, boxes, stackBufSize)       \
      do {                                                               \
         SVGA3dCopyBox *boxes;                                           \
         SVGA3dCopyBox _stackBoxes[stackBufSize];                        \
         uint32 _i;                                                      \
         if ((num) <= stackBufSize) {                                    \
            boxes = _stackBoxes;                                         \
         } else {                                                        \
            boxes = Util_SafeMalloc((num) * sizeof *rects);              \
         }                                                               \
         for (_i = 0; _i < (num); _i++) {                                \
            SVGA3dUtil_CopyRectToBox(&rects[_i], &boxes[_i]);            \
         }

#define SVGA3DUTIL_RECTS_TO_BOXES_END(boxes)                             \
         if (boxes != _stackBoxes) {                                     \
            free(boxes);                                                 \
         }                                                               \
      } while (0)


/*
 *----------------------------------------------------------------------
 *
 * SVGA3DUTIL_COPYBOXES_TO_BOXES --
 *
 *     Temporarily convert an array of SVGA3dCopyBoxes to pairs of
 *     SVGA3dBoxes.  This uses a small on-stack buffer if
 *     possible. Otherwise, it uses a malloc()'ed buffer.
 *
 *----------------------------------------------------------------------
 */

#define SVGA3DUTIL_COPYBOXES_TO_BOXES(num, copy, src, dest, stackBufSize) \
      do {                                                                \
         SVGA3dBox *src;                                                  \
         SVGA3dBox *dest;                                                 \
         SVGA3dBox _stackSrc[stackBufSize];                               \
         SVGA3dBox _stackDest[stackBufSize];                              \
         uint32 _i;                                                       \
         if ((num) <= stackBufSize) {                                     \
            src = _stackSrc;                                              \
            dest = _stackDest;                                            \
         } else {                                                         \
            src = Util_SafeMalloc((num) * sizeof *src);                   \
            dest = Util_SafeMalloc((num) * sizeof *dest);                 \
         }                                                                \
         for (_i = 0; _i < (num); _i++) {                                 \
            SVGA3dUtil_CopyBoxToBoxes(&copy[_i], &src[_i], &dest[_i]);    \
         }

#define SVGA3DUTIL_COPYBOXES_TO_BOXES_END(src, dest)                      \
         if (src != _stackSrc) {                                          \
            ASSERT(dest != _stackDest);                                   \
            free(src);                                                    \
            free(dest);                                                   \
         }                                                                \
      } while (0)


/*
 *----------------------------------------------------------------------
 *
 * SVGA3DUTIL_INV_COPYBOXLIST --
 *
 *     Temporarily invert a copy box list.  This uses a small
 *     on-stack buffer if possible. Otherwise, it uses a
 *     malloc()'ed buffer.
 *
 *----------------------------------------------------------------------
 */

#define SVGA3DUTIL_INV_COPYBOXLIST_BEGIN(pCopyBoxList,               \
                                         pInvCopyBoxList,            \
                                         stackBufSize)               \
      do {                                                           \
         uint32 i;                                                   \
         SVGA3dCopyBox _invCopyBoxes[stackBufSize];                  \
         *(pInvCopyBoxList) = *(pCopyBoxList);                       \
         if ((pCopyBoxList)->numBoxes < ARRAYSIZE(_invCopyBoxes)) {  \
            (pInvCopyBoxList)->boxes = _invCopyBoxes;                \
         } else {                                                    \
            (pInvCopyBoxList)->boxes =                               \
               Util_SafeMalloc((pCopyBoxList)->numBoxes *            \
                               sizeof (pInvCopyBoxList)->boxes[0]);  \
         }                                                           \
         for (i = 0; i < (pCopyBoxList)->numBoxes; ++i) {            \
            (pInvCopyBoxList)->boxes[i] = (pCopyBoxList)->boxes[i];  \
            SVGA3dUtil_InvertCopyBox(&(pInvCopyBoxList)->boxes[i]);  \
         }

#define SVGA3DUTIL_INV_COPYBOXLIST_END(pInvCopyBoxList)              \
         if ((pInvCopyBoxList)->boxes != _invCopyBoxes) {            \
            free((pInvCopyBoxList)->boxes);                          \
         }                                                           \
      } while (0);


/*
 * ----------------------------------------------------------------------------
 *
 * SVGA3dUtil_RectToBox --
 *
 *    Given a rectangle, fill in the box values, sets the depth to 1 and the z
 *    to 0.
 *
 * Results:
 *    The output box is returned in out.
 *
 * Side Effects:
 *    None.
 *
 * ----------------------------------------------------------------------------
 */

static INLINE void
SVGA3dUtil_RectToBox(const SVGA3dRect *in,   // IN
                     SVGA3dBox *out)         // OUT
{
   ASSERT(in);
   ASSERT(out);

   out->x = in->x;
   out->y = in->y;
   out->w = in->w;
   out->h = in->h;

   out->d = 1;
   out->z = 0;
}


static INLINE uint32
SVGA3dUtil_GetLOGOfTwo(uint32 x)
{
   uint32 num = 0;
   ASSERT(x);
   while (x > 1) {
      x >>= 1;
      num++;
   }
   return num;
}


static INLINE uint32
SVGA3dUtil_GetPowerOfTwo(uint32 number)
{
   uint32 power2 = 1;
   while (number > power2) {
      power2 = power2 << 1;
   }
   return power2;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dUtil_AYUV16ToARGB --
 *
 *      Converts an AYUV value to an ARGB value.
 *
 * Results:
 *      An array of floats in A, R, G, B order.
 *
 *----------------------------------------------------------------------
 */

static INLINE void
SVGA3dUtil_AYUV16ToARGB(SVGA3dAYUV16 *in, // IN
                        float *out)       // OUT
{
   float y = in->Y / 65535.0f * 255 - 16;
   float cb = in->Cb / 65535.0f * 255 - 128;
   float cr = in->Cr / 65535.0f * 255 - 128;

   out[0] = in->Alpha / 65535.0f;
   out[1] = y * 0.00456621f + cb * 0.00456621f;
   out[2] = y * 0.00456621f - cb * 0.00153632f - cr * 0.00318811f;
   out[3] = y * 0.00456621f + cr * 0.00625893f;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dUtil_Fixed32ToFloat --
 *
 *      Convert an SVGA3dFixed32 value to a float.
 *
 * Results:
 *      See above.
 *
 *----------------------------------------------------------------------
 */

static INLINE float
SVGA3dUtil_Fixed32ToFloat(SVGA3dFixed32 inVal)  // IN
{
   return inVal.intPart + inVal.fracPart * 1.0 / 0x10000;
}


#endif /* _SVGA3D_UTIL_H_ */


