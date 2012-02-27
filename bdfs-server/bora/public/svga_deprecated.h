/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * svga_deprecated.h --
 *
 *    Deprecated SVGA device registers and commands are moved from
 *    svga_reg.h to this header. The SVGA device emulation still needs
 *    them, to at the very least be able to gracefully ignore them. No
 *    drivers, however, should use the definitions in this file.
 */

#ifndef _SVGA_DEPRECATED_H_
#define _SVGA_DEPRECATED_H_

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"


/*
 * Deprecated capabilities. These will never be reported by current hosts.
 *
 * These constants should not be needed by new hosts or new drivers,
 * they are here only for documentation purposes.
 */

#ifdef SVGA_DEPRECATED_CAPS

#define SVGA_CAP_RECT_FILL          0x00000001
#define SVGA_CAP_RECT_PAT_FILL      0x00000004
#define SVGA_CAP_LEGACY_OFFSCREEN   0x00000008
#define SVGA_CAP_RASTER_OP          0x00000010
#define SVGA_CAP_GLYPH              0x00000400
#define SVGA_CAP_GLYPH_CLIPPING     0x00000800
#define SVGA_CAP_OFFSCREEN_1        0x00001000
#define SVGA_CAP_ALPHA_BLEND        0x00002000

#endif // SVGA_DEPRECATED_CAPS


/*
 *  Raster op codes (same encoding as X) used by FIFO drivers.
 *
 *  Note that SVGA_ROP_COPY is still non-deprecated, since it's the
 *  only ROP code still supported by SVGA_CMD_FRONT_ROP_FILL.
 */

#define SVGA_ROP_CLEAR          0x00     /* 0 */
#define SVGA_ROP_AND            0x01     /* src AND dst */
#define SVGA_ROP_AND_REVERSE    0x02     /* src AND NOT dst */
#define SVGA_ROP_AND_INVERTED   0x04     /* NOT src AND dst */
#define SVGA_ROP_NOOP           0x05     /* dst */
#define SVGA_ROP_XOR            0x06     /* src XOR dst */
#define SVGA_ROP_OR             0x07     /* src OR dst */
#define SVGA_ROP_NOR            0x08     /* NOT src AND NOT dst */
#define SVGA_ROP_EQUIV          0x09     /* NOT src XOR dst */
#define SVGA_ROP_INVERT         0x0a     /* NOT dst */
#define SVGA_ROP_OR_REVERSE     0x0b     /* src OR NOT dst */
#define SVGA_ROP_COPY_INVERTED  0x0c     /* NOT src */
#define SVGA_ROP_OR_INVERTED    0x0d     /* NOT src OR dst */
#define SVGA_ROP_NAND           0x0e     /* NOT src OR NOT dst */
#define SVGA_ROP_SET            0x0f     /* 1 */
#define SVGA_ROP_UNSUPPORTED    0x10

#define SVGA_NUM_SUPPORTED_ROPS   16
#define SVGA_ROP_ALL            (MASK(SVGA_NUM_SUPPORTED_ROPS))
#define SVGA_IS_VALID_ROP(rop)  (rop < SVGA_NUM_SUPPORTED_ROPS)


/*
 *  Ops
 *  For each pixel, the four channels of the image are computed with:
 *
 *      C = Ca * Fa + Cb * Fb
 *
 *  where C, Ca, Cb are the values of the respective channels and Fa
 *  and Fb come from the following table:
 *
 *      BlendOp         Fa                      Fb
 *      ------------------------------------------
 *      Clear           0                       0
 *      Src             1                       0
 *      Dst             0                       1
 *      Over            1                       1-Aa
 *      OverReverse     1-Ab                    1
 *      In              Ab                      0
 *      InReverse       0                       Aa
 *      Out             1-Ab                    0
 *      OutReverse      0                       1-Aa
 *      Atop            Ab                      1-Aa
 *      AtopReverse     1-Ab                    Aa
 *      Xor             1-Ab                    1-Aa
 *      Add             1                       1
 *      Saturate        min(1,(1-Ab)/Aa)        1
 *
 *  Flags
 *  You can use the following flags to achieve additional affects:
 *
 *      Flag                    Effect
 *      ------------------------------------------
 *      ConstantSourceAlpha     Ca = Ca * Param0
 *      ConstantDestAlpha       Cb = Cb * Param1
 *
 *  Flag effects resolve before the op.  For example
 *  BlendOp == Add && Flags == ConstantSourceAlpha |
 *  ConstantDestAlpha results in:
 *
 *       C = (Ca * Param0) + (Cb * Param1)
 */

#define SVGA_BLENDOP_CLEAR                      0
#define SVGA_BLENDOP_SRC                        1
#define SVGA_BLENDOP_DST                        2
#define SVGA_BLENDOP_OVER                       3
#define SVGA_BLENDOP_OVER_REVERSE               4
#define SVGA_BLENDOP_IN                         5
#define SVGA_BLENDOP_IN_REVERSE                 6
#define SVGA_BLENDOP_OUT                        7
#define SVGA_BLENDOP_OUT_REVERSE                8
#define SVGA_BLENDOP_ATOP                       9
#define SVGA_BLENDOP_ATOP_REVERSE               10
#define SVGA_BLENDOP_XOR                        11
#define SVGA_BLENDOP_ADD                        12
#define SVGA_BLENDOP_SATURATE                   13

#define SVGA_NUM_BLENDOPS                       14
#define SVGA_IS_VALID_BLENDOP(op)               (op >= 0 && op < SVGA_NUM_BLENDOPS)

#define SVGA_BLENDFLAG_CONSTANT_SOURCE_ALPHA    0x01
#define SVGA_BLENDFLAG_CONSTANT_DEST_ALPHA      0x02
#define SVGA_NUM_BLENDFLAGS                     2
#define SVGA_BLENDFLAG_ALL                      (MASK(SVGA_NUM_BLENDFLAGS))
#define SVGA_IS_VALID_BLENDFLAG(flag)           ((flag & ~SVGA_BLENDFLAG_ALL) == 0)


/*
 * Deprecated FIFO commands. These commands are no longer supported by
 * the SVGA device, they'll just be ignored and a warning will be
 * logged.
 */

#define  SVGA_CMD_RECT_FILL                2

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 color;
   uint32 x;
   uint32 y;
   uint32 width;
   uint32 height;
}
#include "vmware_pack_end.h"
SVGAFifoCmdRectFill;

#define  SVGA_CMD_DEFINE_BITMAP            4

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 bitmapId;
   uint32 width;
   uint32 height;
   /* ... followed by scanline data. */
}
#include "vmware_pack_end.h"
SVGAFifoCmdDefineBitmap;

#define  SVGA_CMD_DEFINE_BITMAP_SCANLINE   5

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 bitmapId;
   uint32 width;
   uint32 height;
   uint32 lineNumber;
   /* ... followed by scanline data. */
}
#include "vmware_pack_end.h"
SVGAFifoCmdDefineBitmapScanline;

#define  SVGA_CMD_DEFINE_PIXMAP            6

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 pixmapId;
   uint32 width;
   uint32 height;
   uint32 depth;
   /* ... followed by scanline data. */
}
#include "vmware_pack_end.h"
SVGAFifoCmdDefinePixmap;

#define  SVGA_CMD_DEFINE_PIXMAP_SCANLINE   7

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 pixmapId;
   uint32 width;
   uint32 height;
   uint32 depth;
   uint32 lineNumber;
   /* ... followed by scanline data. */
}
#include "vmware_pack_end.h"
SVGAFifoCmdDefinePixmapScanline;

#define  SVGA_CMD_RECT_BITMAP_FILL         8

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 bitmapId;
   uint32 x;
   uint32 y;
   uint32 width;
   uint32 height;
   uint32 foreground;
   uint32 background;
}
#include "vmware_pack_end.h"
SVGAFifoCmdRectBitmapFill;

#define  SVGA_CMD_RECT_PIXMAP_FILL         9

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 pixmapId;
   uint32 x;
   uint32 y;
   uint32 width;
   uint32 height;
}
#include "vmware_pack_end.h"
SVGAFifoCmdRectPixmapFill;

#define  SVGA_CMD_RECT_BITMAP_COPY        10

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 bitmapId;
   uint32 srcX;
   uint32 srcY;
   uint32 destX;
   uint32 destY;
   uint32 width;
   uint32 height;
   uint32 foreground;
   uint32 background;
}
#include "vmware_pack_end.h"
SVGAFifoCmdRectBitmapCopy;

#define  SVGA_CMD_RECT_PIXMAP_COPY        11

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 pixmapId;
   uint32 srcX;
   uint32 srcY;
   uint32 destX;
   uint32 destY;
   uint32 width;
   uint32 height;
}
#include "vmware_pack_end.h"
SVGAFifoCmdRectPixmapCopy;

#define  SVGA_CMD_FREE_OBJECT             12

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 id; /* pixmap or bitmap */
}
#include "vmware_pack_end.h"
SVGAFifoCmdFreeObject;

#define  SVGA_CMD_RECT_ROP_FILL           13

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 color;
   uint32 x;
   uint32 y;
   uint32 width;
   uint32 height;
   uint32 rop;
}
#include "vmware_pack_end.h"
SVGAFifoCmdRectRopFill;

#define  SVGA_CMD_RECT_ROP_BITMAP_FILL    15

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 bitmapId;
   uint32 x;
   uint32 y;
   uint32 width;
   uint32 height;
   uint32 foreground;
   uint32 background;
   uint32 rop;
}
#include "vmware_pack_end.h"
SVGAFifoCmdRectRopBitmapFill;

#define  SVGA_CMD_RECT_ROP_PIXMAP_FILL    16

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 pixmapId;
   uint32 x;
   uint32 y;
   uint32 width;
   uint32 height;
   uint32 rop;
}
#include "vmware_pack_end.h"
SVGAFifoCmdRectRopPixmapFill;

#define  SVGA_CMD_RECT_ROP_BITMAP_COPY    17

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 bitmapId;
   uint32 srcX;
   uint32 srcY;
   uint32 destX;
   uint32 destY;
   uint32 width;
   uint32 height;
   uint32 foreground;
   uint32 background;
   uint32 rop;
}
#include "vmware_pack_end.h"
SVGAFifoCmdRectRopBitmapCopy;

#define  SVGA_CMD_RECT_ROP_PIXMAP_COPY    18

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 pixmapId;
   uint32 srcX;
   uint32 srcY;
   uint32 destX;
   uint32 destY;
   uint32 width;
   uint32 height;
   uint32 rop;
}
#include "vmware_pack_end.h"
SVGAFifoCmdRectRopPixmapCopy;

#define	SVGA_CMD_DISPLAY_CURSOR		  20

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 id;
   uint32 display; /* 1 for on, 0 for off */
}
#include "vmware_pack_end.h"
SVGAFifoCmdDisplayCursor;

#define	SVGA_CMD_MOVE_CURSOR		  21

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 x;
   uint32 y;
}
#include "vmware_pack_end.h"
SVGAFifoCmdMoveCursor;

#define SVGA_CMD_DRAW_GLYPH               23

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 x;
   uint32 y;
   uint32 w;
   uint32 h;
   uint32 fgColor;
   /* Followed by glyph data. */
}
#include "vmware_pack_end.h"
SVGAFifoCmdDrawGlyph;

#define SVGA_CMD_DRAW_GLYPH_CLIPPED       24

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 x;
   uint32 y;
   uint32 w;
   uint32 h;
   uint32 fgColor;
   uint32 bgColor;
   uint32 clipX;
   uint32 clipY;
   uint32 clipW;
   uint32 clipH;
   /* Followed by glyph data. */
}
#include "vmware_pack_end.h"
SVGAFifoCmdDrawGlyphClipped;

#define SVGA_CMD_SURFACE_FILL             26

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 color;
   uint32 dstSurfaceOffset;
   uint32 x;
   uint32 y;
   uint32 width;
   uint32 height;
   uint32 rop;
}
#include "vmware_pack_end.h"
SVGAFifoCmdSurfaceFill;

#define SVGA_CMD_SURFACE_COPY             27

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 srcSurfaceOffset;
   uint32 dstSurfaceOffset;
   uint32 srcX;
   uint32 srcY;
   uint32 destX;
   uint32 destY;
   uint32 width;
   uint32 height;
   uint32 rop;
}
#include "vmware_pack_end.h"
SVGAFifoCmdSurfaceCopy;

#define SVGA_CMD_SURFACE_ALPHA_BLEND      28

typedef
#include "vmware_pack_begin.h"
struct {
   uint32 srcSurfaceOffset;
   uint32 dstSurfaceOffset;
   uint32 srcX;
   uint32 srcY;
   uint32 destX;
   uint32 destY;
   uint32 width;
   uint32 height;
   uint32 blendOp;   /* SVGA_BLENDOP */
   uint32 flags;     /* SVGA_BLENDFLAGS */
   uint32 param1;
   uint32 param2;
}
#include "vmware_pack_end.h"
SVGAFifoCmdSurfaceAlphaBlend;

#define SVGA_CMD_VIDEO_PLAY_OBSOLETE      31

#define SVGA_CMD_VIDEO_END_OBSOLETE       32

/*
 * Deprecated legacy FB address: New drivers should use PCI BAR1 to
 * access the framebuffer, or (better yet) use GMRs instead.
 *
 * SVGA_FB_START is the default starting address of the SVGA frame
 * buffer in the guest's physical address space.
 * SVGA_FB_START_BIGMEM is the starting address of the SVGA frame
 * buffer for VMs that have a large amount of physical memory.
 *
 * The address of SVGA_FB_START is set to 2GB - (SVGA_FB_MAX_SIZE + SVGA_MEM_SIZE), 
 * thus the SVGA frame buffer sits at [SVGA_FB_START .. 2GB-1] in the
 * physical address space.  Our older SVGA drivers for NT treat the
 * address of the frame buffer as a signed integer.  For backwards
 * compatibility, we keep the default location of the frame buffer
 * at under 2GB in the address space.  This restricts VMs to have "only"
 * up to ~2031MB (i.e., up to SVGA_FB_START) of physical memory.
 *
 * For VMs that want more memory than the ~2031MB, we place the SVGA
 * frame buffer at SVGA_FB_START_BIGMEM.  This allows VMs to have up
 * to 3584MB, at least as far as the SVGA frame buffer is concerned
 * (note that there may be other issues that limit the VM memory
 * size).  PCI devices use high memory addresses, so we have to put
 * SVGA_FB_START_BIGMEM low enough so that it doesn't overlap with any
 * of these devices.  Placing SVGA_FB_START_BIGMEM at 0xE0000000
 * should leave plenty of room for the PCI devices.
 *
 * NOTE: All of that is only true for the 0710 chipset.  As of the 0405
 * chipset, the framebuffer start is determined solely based on the value
 * the guest BIOS or OS programs into the PCI base address registers.
 */
#define SVGA_FB_LEGACY_START            0x7EFC0000
#define SVGA_FB_LEGACY_START_BIGMEM     0xE0000000

/*
 * Legacy I/O port base address. New drivers should use BAR0 to
 * determine or configure this address.
 */
#define SVGA_LEGACY_BASE_PORT   0x4560

/* This port is deprecated, but retained because of old drivers. */
#define SVGA_LEGACY_ACCEL_PORT  0x3

/* More backwards compatibility, old location of color map: */
#define SVGA_OLD_PALETTE_BASE   17

/*
 * Drawing object ID's, in the range 0 to SVGA_MAX_ID
 */

#define SVGA_MAX_ID             499

/*
 * Transparent color for DRAW_GLYPH_CLIPPED
 */
#define SVGA_COLOR_TRANSPARENT (~0)


#endif  // _SVGA_DEPRECATED_H_
