/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _SVGAMON_COMMANDS_H
#define _SVGAMON_COMMANDS_H

#include "vm_basic_types.h"

/*
 * SVGA Monitor Commands --
 *
 * Defines all SVGA commands that are retrieved via the SVGAMON_ESCAPE_READ
 * escape.  For more information, see svgamon_escapes.h.
 */


/*
 * Common Types --
 */

typedef enum SVGAMonCommandType {
   SVGAMON_COMMAND_NOP               = 0,
   SVGAMON_COMMAND_UPDATE            = 1,
   SVGAMON_COMMAND_NEW_DISPLAY_MODES = 2,
   SVGAMON_COMMAND_NEW_CURSOR_SHAPE  = 3,
   SVGAMON_COMMAND_PRESENT_OVERLAY   = 4,
   SVGAMON_COMMAND_COPY		     = 5,
   SVGAMON_COMMAND_FILL		     = 6,
   SVGAMON_COMMAND_FLIP_COMPLETE     = 7,
} SVGAMonCommandType;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonCommandHeader {
   uint32   size;
   uint64   seqNum;
   uint32   command;    /* Of type SVGAMonCommandType */
}
#include "vmware_pack_end.h"
SVGAMonCommandHeader;

/*
 * The SVGAMonRect structure intentionally has the same layout as a
 * Windows RECT and RECTL.  Feel free to cast one to another.
 */
typedef
#include "vmware_pack_begin.h"
struct SVGAMonRect {
   int32    left;
   int32    top;
   int32    right;
   int32    bottom;
}
#include "vmware_pack_end.h"
SVGAMonRect;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonPosition {
   int32    x;
   int32    y;
}
#include "vmware_pack_end.h"
SVGAMonPosition;

typedef enum {
   SVGAMON_CURSORTYPE_INVALID = -1,
   SVGAMON_CURSORTYPE_ALPHA,
   SVGAMON_CURSORTYPE_COLOR,
} SVGAMonCursorType;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonCursorHeader {
   SVGAMonCursorType type;
   uint32            hotspotX;
   uint32            hotspotY;
   uint32            width;
   uint32            height;
   /* Followed by cursor data */
}
#include "vmware_pack_end.h"
SVGAMonCursorHeader;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonColorCursor {
   SVGAMonCursorHeader  header;
   uint32               andMaskDepth;
   uint32               xorMaskDepth;
   /* Followed by cursor data */
}
#include "vmware_pack_end.h"
SVGAMonColorCursor;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonAlphaCursor {
   SVGAMonCursorHeader  header;
   /* Followed by cursor data */
}
#include "vmware_pack_end.h"
SVGAMonAlphaCursor;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonDisplayMode {
   SVGAMonBufferId bufferId; // which display
   SVGAMonPosition position;
   int32           width;
   int32           height;
   int32           depth;
   int32           bpp;      // bits per pixel
   int32           pitch;    // bytes per line
}
#include "vmware_pack_end.h"
SVGAMonDisplayMode;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonCommandNop {
   SVGAMonCommandHeader   header;
}
#include "vmware_pack_end.h"
SVGAMonCommandNop;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonCommandUpdate {
   SVGAMonCommandHeader   header;
   SVGAMonBufferId        bufferId;
   uint32                 numRects;
   /* Followed by numRects SVGAMonRect's */
}
#include "vmware_pack_end.h"
SVGAMonCommandUpdate;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonCommandNewDisplayModes {
   SVGAMonCommandHeader   header;
   uint32                 numDisplays;
   /* Followed by numModes SVGAMonDisplayMode's */
}
#include "vmware_pack_end.h"
SVGAMonCommandNewDisplayModes;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonCommandNewCursorShape {
   SVGAMonCommandHeader   header;
   /* Followed by an SVGAMonAlphaCursor or SVGAMonColorCursor */
}
#include "vmware_pack_end.h"
SVGAMonCommandNewCursorShape;


typedef enum {
   SVGAMON_FOURCC_YV12 = 0x32315659, // 'Y' 'V' '1' '2'
   SVGAMON_FOURCC_YUY2 = 0x32595559, // 'Y' 'U' 'Y' '2'
   SVGAMON_FOURCC_UYVY = 0x59565955, // 'U' 'Y' 'V' 'Y'
} SVGAMonBufferFormat;

/*
 * Set when the overlay is using a color key for clipping.
 */
#define SVGAMON_OVERLAY_FLAG_COLORKEY 0x1

typedef
#include "vmware_pack_begin.h"
struct SVGAMonOverlayParameters {
   SVGAMonBufferId        bufferId;
   uint32                 enabled;
   SVGAMonBufferFormat    fourcc;
   uint32                 flags;
   uint32                 colorKey; // XRGB
   uint32                 width;
   uint32                 height;
   uint32                 srcX;
   uint32                 srcY;
   uint32                 srcWidth;
   uint32                 srcHeight;
   uint32                 dstX;
   uint32                 dstY;
   uint32                 dstWidth;
   uint32                 dstHeight;
}
#include "vmware_pack_end.h"
SVGAMonOverlayParameters;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonCommandPresentOverlay {
   SVGAMonCommandHeader     header;
   SVGAMonBufferId          bufferId;
   SVGAMonOverlayParameters overlay;
}
#include "vmware_pack_end.h"
SVGAMonCommandPresentOverlay;

typedef enum SVGAMonCopyROP {
   SVGAMON_ROP_CLEAR          = 0x00,     /* 0 */
   SVGAMON_ROP_AND            = 0x01,     /* src AND dst */
   SVGAMON_ROP_AND_REVERSE    = 0x02,     /* src AND NOT dst */
   SVGAMON_ROP_COPY           = 0x03,     /* src */
   SVGAMON_ROP_AND_INVERTED   = 0x04,     /* NOT src AND dst */
   SVGAMON_ROP_NOOP           = 0x05,     /* dst */
   SVGAMON_ROP_XOR            = 0x06,     /* src XOR dst */
   SVGAMON_ROP_OR             = 0x07,     /* src OR dst */
   SVGAMON_ROP_NOR            = 0x08,     /* NOT src AND NOT dst */
   SVGAMON_ROP_EQUIV          = 0x09,     /* NOT src XOR dst */
   SVGAMON_ROP_INVERT         = 0x0a,     /* NOT dst */
   SVGAMON_ROP_OR_REVERSE     = 0x0b,     /* src OR NOT dst */
   SVGAMON_ROP_COPY_INVERTED  = 0x0c,     /* NOT src */
   SVGAMON_ROP_OR_INVERTED    = 0x0d,     /* NOT src OR dst */
   SVGAMON_ROP_NAND           = 0x0e,     /* NOT src OR NOT dst */
   SVGAMON_ROP_SET            = 0x0f,     /* 1 */
   SVGAMON_ROP_UNKNOWN        = 0xff
} SVGAMonCopyROP;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonCommandCopy {
   SVGAMonCommandHeader   header;
   SVGAMonCopyROP	  rop;
   SVGAMonBufferId        bufferId;
   SVGAMonRect		  src;
   SVGAMonRect		  dst;
   uint32                 numRects;
   /* Followed by numRects SVGAMonRect's */
}
#include "vmware_pack_end.h"
SVGAMonCommandCopy;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonCommandFill {
   SVGAMonCommandHeader   header;
   SVGAMonBufferId        bufferId;
   SVGAMonCopyROP         rop;
   uint32		  color;
   uint32                 numRects;
   /* Followed by numRects SVGAMonRect's */
}
#include "vmware_pack_end.h"
SVGAMonCommandFill;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonCommandFlipComplete {
   SVGAMonCommandHeader   header;
   SVGAMonBufferId        bufferId;
   SVGAMonFlipRequestId   requestId;
}
#include "vmware_pack_end.h"
SVGAMonCommandFlipComplete;


/*
 *----------------------------------------------------------------------
 *
 * SVGADevTap_ComputeDisplayBounds --
 *
 *      Used to find the bounding width and height of all the displays.
 *
 * Results:
 *      The lowest and rightmost pixel coordinate of all displays.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------
 */

static INLINE SVGAMonPosition
SVGADevTap_ComputeDisplayBounds(SVGAMonDisplayMode *displays, int numDisplays)
{
   SVGAMonPosition pMax = { 0 };
   int i;

   for (i = 0; i < numDisplays; i++) {
      SVGAMonDisplayMode *d = displays + i;
      pMax.x = MAX(pMax.x, d->position.x + d->width);
      pMax.y = MAX(pMax.y, d->position.y + d->height);
   }

   return pMax;
}

/*
 *----------------------------------------------------------------------
 *
 * SVGADevTap_ComputeCursorHeaderSize --
 *
 *      Used to find the size of cursor data without the image.
 *
 * Results:
 *      The size in bytes.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
SVGADevTap_ComputeCursorHeaderSize(SVGAMonCursorHeader *cursorHeader,
                                   uint32 *size)
{
   if (cursorHeader->type == SVGAMON_CURSORTYPE_ALPHA) {
      *size = sizeof(SVGAMonAlphaCursor);
      return TRUE;
   } else if (cursorHeader->type == SVGAMON_CURSORTYPE_COLOR) {
      *size = sizeof(SVGAMonColorCursor);
      return TRUE;
   }
   return FALSE;
}

/*
 *----------------------------------------------------------------------
 *
 * SVGADevTap_ComputeCursorImageSize --
 *
 *      Used to find the size of a plane of cursor data.
 *
 * Results:
 *      The size in bytes.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------
 */

static INLINE uint32
SVGADevTap_ComputeCursorImageSize(uint32 width, uint32 height, uint32 bpp)
{
   uint32 bitWidth, pitch;

   bitWidth = width * bpp;
   bitWidth += 31; // round up
   pitch = (bitWidth / 32) * 4; // 32bit aligned rows
   return pitch * height;
}

/*
 *----------------------------------------------------------------------
 *
 * SVGADevTap_ComputeCursorDataSize --
 *
 *      Used to find the size of all image data for a cursor.  For alpha
 *      cursors that's just the size of the cursor image.  For color
 *      cursors it's the size of the and and xor mask.
 *
 * Results:
 *      The size in bytes.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
SVGADevTap_ComputeCursorDataSize(SVGAMonCursorHeader *cursorHeader,
                                 uint32 *size)
{
   if (cursorHeader->type == SVGAMON_CURSORTYPE_ALPHA) {
      *size = SVGADevTap_ComputeCursorImageSize(cursorHeader->width,
                                                cursorHeader->height, 32);
      return TRUE;
   } else if (cursorHeader->type == SVGAMON_CURSORTYPE_COLOR) {
      SVGAMonColorCursor *color = (SVGAMonColorCursor *)cursorHeader;
      uint32 andSize, xorSize;
      andSize = SVGADevTap_ComputeCursorImageSize(cursorHeader->width,
                                                  cursorHeader->height,
                                                  color->andMaskDepth);
      xorSize = SVGADevTap_ComputeCursorImageSize(cursorHeader->width,
                                                  cursorHeader->height,
                                                  color->xorMaskDepth);
      *size = andSize + xorSize;
      return TRUE;
   }
   return FALSE;
}

/*
 *----------------------------------------------------------------------
 *
 * SVGADevTap_ComputeCursorSize --
 *
 *      Used to find the size of a cursor; header and data.
 *
 * Results:
 *      The size in bytes.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
SVGADevTap_ComputeCursorSize(SVGAMonCursorHeader *cursorHeader,
                             uint32 *size)
{
   uint32 header, data;
   if (!SVGADevTap_ComputeCursorHeaderSize(cursorHeader, &header)) {
      return FALSE;
   }
   if (!SVGADevTap_ComputeCursorDataSize(cursorHeader, &data)) {
      return FALSE;
   }
   *size = header + data;
   return TRUE;
}

#endif
