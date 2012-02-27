/* **********************************************************
 * Copyright 2009 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _SVGA_UTIL_H_
#define _SVGA_UTIL_H_


 /*
  * svga_util.h --
  *
  *    Utility macros and inlines for dealing with data types defined in svga_reg.h.
  *
  */

#include "svga_reg.h"
#include "clamped.h"


/*
 *----------------------------------------------------------------------
 *
 * SVGAUtil_ValidateAndSizeGMRFBRect --
 *
 *     Validate a given GMRFB subrectangle, and calculate a pointer
 *     and size which can be used to map that subrectangle.
 *
 *     The GMRFB's image format must have already been validated.
 *
 * Results:
 *     On success, returns a nonzero size and fills in *gPtr.
 *     The size may be too large, but this will be determined
 *     when the caller tries to map the corresponding GMR range.
 *
 *     If the GMRFB or subrectangle are invalid, returns zero.
 *
 * Size effects:
 *     None.
 *
 *----------------------------------------------------------------------
 */

static INLINE uint32
SVGAUtil_ValidateAndSizeGMRFBRect(const SVGAFifoCmdDefineGMRFB *gmrFb,  // IN
                                  VMPoint *origin,                      // IN
                                  int32 width,                          // IN
                                  int32 height,                         // IN
                                  SVGAGuestPtr *gPtr)                   // OUT
{
   uint32 bytesPerLine = gmrFb->bytesPerLine;
   uint32 bitsPerPixel = gmrFb->format.bitsPerPixel;
   uint32 bytesPerPixel = bitsPerPixel >> 3;
   uint32 tmp;
   uint32 rangeBegin;
   uint32 rangeEnd;

   /*
    * Discard negative origin values right away.
    */

   if (origin->x < 0 || origin->y < 0) {
      return 0;
   }

   /*
    * Discard bad data sizes too. We assume we'll be mapping at least one byte.
    */

   ASSERT(bitsPerPixel >= 0);
   ASSERT(bitsPerPixel <= 32);
   ASSERT((bitsPerPixel & 0x7) == 0);

   if (width <= 0 || height <= 0 || bytesPerLine == 0) {
      return 0;
   }

   /*
    * Calculate the range of bytes we'll need from the source GMR, as
    * a half-open interval.  We have to be safe against integer
    * overflow here: If we just calculated (width * height), the
    * result could overflow and cause us to map too little memory,
    * which would lead to a crash or security vulnerability later on.
    */

   rangeBegin = gmrFb->ptr.offset;

   Clamped_UMul32(&tmp, origin->x, bytesPerPixel);    // X offset to origin
   Clamped_UAdd32(&rangeBegin, rangeBegin, tmp);

   Clamped_UMul32(&tmp, origin->y, bytesPerLine);     // Y offset to origin
   Clamped_UAdd32(&rangeBegin, rangeBegin, tmp);

   Clamped_UMul32(&tmp, height - 1, bytesPerLine);    // N-1 pitch-width lines
   Clamped_UAdd32(&rangeEnd, rangeBegin, tmp);

   Clamped_UMul32(&tmp, width, bytesPerPixel);        // One image-width line
   Clamped_UAdd32(&rangeEnd, rangeEnd, tmp);

   ASSERT(rangeEnd >= rangeBegin);
   if (rangeEnd == MAX_UINT32) {
      /*
       * If we had to clamp the upper range, that means (rangeEnd -
       * rangeBegin) is smaller than the actual size of the region we
       * need to map, and we must bail out now. Even if the mapping
       * succeeds, we wouldn't be getting as much memory as we need.
       */
      return 0;
   }

   gPtr->gmrId = gmrFb->ptr.gmrId;
   gPtr->offset = rangeBegin;

   return rangeEnd - rangeBegin;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGAUtil_GMRImageFormatIsValid --
 *
 *     Check whether a particular SVGAGMRImageFormat is valid and supported.
 *
 * Results:
 *     TRUE if the format is on our supported list, FALSE if not.
 *
 * Size effects:
 *     None.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
SVGAUtil_GMRImageFormatIsValid(SVGAGMRImageFormat format)  // IN
{
   int i;

   /*
    * Ordered from most common to least common, for efficiency.
    *
    * These are all the formats that lib/raster supports.  Please be
    * sure to keep this in sync with the documented list in
    * svga_reg.h, and be mindful of VM compatibility when modifying
    * this list.
    *
    * 8-bpp formats must *not* be in this table, since they are only
    * supported in pseudocolor mode. Pseudocolor is not supported by
    * the BLIT_GMR_TO_BASE message, and any pseudocolor emulation must
    * occur in the legacy SVGAGFB module.
    */
   static const SVGAGMRImageFormat rasterFormats[] = {
      {{{ 32, 24 }}},
      {{{ 16, 16 }}},
      {{{ 16, 15 }}},
      {{{ 24, 24 }}},
   };

   for (i = 0; i < ARRAYSIZE(rasterFormats); i++) {
      if (rasterFormats[i].value == format.value) {
         return TRUE;
      }
   }

   return FALSE;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGAUtil_GMRImageFormatIsBGRX --
 *
 *     Check whether a particular SVGAGMRImageFormat is 32-bit BGRX.
 *
 * Results:
 *     TRUE if the format is BGRX, FALSE if it's any other format.
 *
 * Size effects:
 *     None.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
SVGAUtil_GMRImageFormatIsBGRX(SVGAGMRImageFormat format)  // IN
{
   static const SVGAGMRImageFormat formatBGRX = {{{ 32, 24 }}};

   return formatBGRX.value == format.value;
}


#endif /* _SVGA_UTIL_H_ */
