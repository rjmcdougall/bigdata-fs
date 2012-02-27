/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _SVGAMON_ESCAPES_H
#define _SVGAMON_ESCAPES_H

/*
 * SVGA Monitor --
 *
 * A module used to notify userlevel objects of interesting SVGA events.
 * We do this through the ExtEscape() mechanism.  (Operation summarized
 * in svgamon.c.)
 *
 * Changes in SVGAMON_ESCAPE_VERSION 0.11:
 *
 * - Added support for asyncrhonous flip requests (SVGAMON_ESCAPE_FLIP2), which
 *   use SVGAMonEscapeFlipRequest2, SVGAMonEscapeFlipResult2,
 *   SVGAMonFlipRequestId, and SVGADEVTAP_FLIP_FLAG_WAITFORCHANGE.
 *
 * Changes in SVGAMON_ESCAPE_VERSION 0.10:
 *
 * - Added SVGAMON_ESCAPE_GET_VERSION escape.
 * - Relaxed driver's version number check so it does not require an exact
 *   match for minor version, only for major version.  (Client's minor
 *   version must be less than or equal to driver's minor version.)
 *
 * Changes in SVGAMON_ESCAPE_VERSION 0.9:
 *
 * - Version bump to remove experimental commands (never used in a
 *   supported product)
 *
 * Changes in SVGAMON_ESCAPE_VERSION 0.8:
 *
 * - Added SVGADEVTAP_CAP_*
 *
 * Changes in SVGAMON_ESCAPE_VERSION 0.7:
 *
 * - Added bufferIds and converted to buffer-local coordinates for the
 *   the following commands:
 *   - SVGAMonCommandUpdate
 *   = SVGAMonCommandPresentOverlay;
 *   - SVGAMonCommandCopy
 *   - SVGAMonCommandFill
 *
 * Changes in SVGAMON_ESCAPE_VERSION 0.6:
 *
 * - Changed the enum for cursor types to include an invalid type.
 *
 * Changes in SVGAMON_ESCAPE_VERSION 0.5:
 *
 * - Added 64bit pointer padding to:
 *    1. SVGAMonEscapeFlipRequest.out
 *    2. SVGAMonEscapeFlipRequest.compareOut
 *    3. SVGAMonEscapeMapFrameBufferOut.fb
 *    4. SVGAMonEscapeUnMapFrameBufferIn.virtualAddress
 *
 * Changes in SVGAMON_ESCAPE_VERSION 0.4:
 *
 * - One bufferId is assigned to each head rather than to entire framebuffer
 * - The bufferId for individual heads is available as the first (new) entry
 *   in SVGAMonDisplayMode
 * - Coordinate system has not changed
 *   + A future update will use coordinates relative to head
 * - SVGADevTap_GetFrameBufferInfo() deprecated
 *
 *  -- mbaer
 *
 */

#include "vm_basic_types.h"
#include "vm_basic_defs.h"
#include "svgaclient_escapes.h"


/*
 * Type Declarations --
 */

typedef uint32 SVGAMonFlipFlags;
typedef uint32 SVGAMonFlipRequestId;

typedef enum {
   SVGAMON_QUEUEID_INVALID = 0,
} SVGAMonQueueId;

typedef enum {
   SVGAMON_BUFFERID_INVALID = 0,
} SVGAMonBufferId;

typedef void *SVGAMonBuffer;

/*
 * Version Declarations -- All escape commands start with this version or
 * we fail with UnsupportedVersion.  Drivers connect to clients with equal
 * MAJOR version number and <= the driver's MINOR version number.
 * Therefore, bumping the major version will cause older clients to be
 * unable to connect.  Do not make incompatible changes to existing escapes
 * without bumping the major version number.  (Add a new escape instead and
 * support both.)
 */
#define SVGAMON_MAGIC_NUMBER              'vmsc'

#define SVGAMON_ESCAPE_MAJOR_VERSION       0
#define SVGAMON_ESCAPE_MINOR_VERSION      11

#define SVGAMON_MAKE_ESCAPE_VERSION(major, minor) (((major) << 16) | \
                                                   ((minor) & MASK(16)))
#define SVGAMON_ESCAPE_VERSION SVGAMON_MAKE_ESCAPE_VERSION(     \
                                  SVGAMON_ESCAPE_MAJOR_VERSION, \
                                  SVGAMON_ESCAPE_MINOR_VERSION)
// Turn 32-bit integer back into its component parts
#define SVGAMON_ESCAPE_VERSION_MAJOR(val)  ((val) >> 16)
#define SVGAMON_ESCAPE_VERSION_MINOR(val)  ((val) & MASK(16))

/*
 * Command Declarations --
 */

/*
 * User defined Escapes begin at 0x10000.  Send each SVGAMON_ESCAPE_*
 * with the corresponding SVGAMonEscape*In and SVGAMonEscape*Out
 * parameters.  See the structure definitions below for more details.
 */

#define SVGAMON_ESCAPE_BASE          0x20000
#define SVGAMON_ESCAPE_MAX           0x2FFFF

#define SVGAMON_ESCAPE_ATTACH             (SVGAMON_ESCAPE_BASE + 0)
#define SVGAMON_ESCAPE_DETACH             (SVGAMON_ESCAPE_BASE + 1)
#define SVGAMON_ESCAPE_RESET              (SVGAMON_ESCAPE_BASE + 2)
#define SVGAMON_ESCAPE_READ               (SVGAMON_ESCAPE_BASE + 3)
#define SVGAMON_ESCAPE_MAP_FRAMEBUFFER    (SVGAMON_ESCAPE_BASE + 4)
#define SVGAMON_ESCAPE_UNMAP_FRAMEBUFFER  (SVGAMON_ESCAPE_BASE + 5)
#define SVGAMON_ESCAPE_GET_DISPLAY_MODES  (SVGAMON_ESCAPE_BASE + 6)
#define SVGAMON_ESCAPE_GET_CURSOR_SHAPE   (SVGAMON_ESCAPE_BASE + 7)
#define SVGAMON_ESCAPE_FLIP               (SVGAMON_ESCAPE_BASE + 8)
// SVGAMON_ESCAPE_GET_FRAMEBUFFER_INFO (SVGAMON_ESCAPE_BASE + 9) deprecated
#define SVGAMON_ESCAPE_GET_OVERLAYBUFFER_INFO (SVGAMON_ESCAPE_BASE + 10)
#define SVGAMON_ESCAPE_BLANK_HOST_SCREEN  (SVGAMON_ESCAPE_BASE + 11)
#define SVGAMON_ESCAPE_GET_VERSION        (SVGAMON_ESCAPE_BASE + 12)
#define SVGAMON_ESCAPE_FLIP2              (SVGAMON_ESCAPE_BASE + 13)

/*
 * Error Declarations --
 * Mon errors start at 1000 and ICD client errors start at 2000.
 */

#define SVGAMON_ESCAPE_ERRORS                                  \
      _SMEE(NoMoreQueues,        1000,       "NoMoreQueues")   \
      _SMEE(NoSuchQueue,         1001,       "NoSuchQueue")    \
      _SMEE(BufferTooSmall,      1002,       "BufferTooSmall") \
      _SMEE(QueueOverflow,       1003,       "QueueOverflow")  \
      _SMEE(NoSuchBuffer,        1004,       "NoSuchBuffer")   \
      _SMEE(PitchTooNarrow,      1005,       "PitchTooNarrow") \
      _SMEE(BadMemory,           1006,       "BadMemory")      \
      _SMEE(UnknownCompareOp,    1007,       "UnknownCompareOp") \
      _SMEE(CompareBufferTooSmall,1008,      "CompareBufferTooSmall") \
      _SMEE(DestinationBufferTooSmall,1009,  "DestinationBufferTooSmall") \
      _SMEE(UnsupportedRequest,  1010,       "UnsupportedRequest")

#define _SMEE(n, d, s)   SVGAMonEscapeError_##n = d,
#define _SCEE(n, d, s)   SVGAMonEscapeError_##n = d,

typedef enum {
   SVGACLIENT_ESCAPE_ERRORS
   SVGAMON_ESCAPE_ERRORS
} SVGAMonEscapeResult;

#undef _SCEE
#undef _SMEE

/*
 * Helper Macros! --
 *
 *   SVGAMON_VERSION_CHECK(in, out) --
 *      Assures compatibility between driver's SVGAMON_ESCAPE_VERSION
 *      and client's (in->header.version).  Compatibility is assumed if
 *      (A) client provided correct magic number (in.header.magic), and
 *      (B) driver's major number == client's major number, and
 *      (C) driver's minor number >= client's minor number,
 *      so client cannot ask for an escape that driver does not recognize.
 *
 *   Results:
 *      Invokes return(TRUE) in case of a magic number or version mismatch.
 *      TRUE indicates only that the Escape got to the server;
 *      (out)->result indicates whether the server could process the
 *      SVGAMON_ESCAPE function.
 */

#define SVGAMON_VERSION_CHECK(in, out)                               \
   SVGAMON_MAGIC_NUMBER_CHECK(in, out);                              \
   if ( (SVGAMON_ESCAPE_VERSION_MAJOR((in)->header.version)          \
         != SVGAMON_ESCAPE_MAJOR_VERSION)  ||                        \
        (SVGAMON_ESCAPE_MINOR_VERSION                                \
         < SVGAMON_ESCAPE_VERSION_MINOR((in)->header.version)) ) {   \
      (out)->result = SVGAClientEscapeError_UnsupportedVersion;      \
      return TRUE;                                                   \
   }

#define SVGAMON_MAGIC_NUMBER_CHECK(in,out)                           \
   if ((in)->header.magic != SVGAMON_MAGIC_NUMBER) {                 \
      (out)->result = SVGAClientEscapeError_UnsupportedVersion;      \
      return TRUE;                                                   \
   }

/*
 *----------------------------------------------------------------------
 *
 * SVGAMON_ESCAPE Parameters --
 *
 * All escape arguments must start with a SVGAClientEscapeHeader.  All
 * escape responses must start with a SVGAClientEscapeResult.
 *
 *----------------------------------------------------------------------
 */

/*
 * SVGAMON_ESCAPE_ATTACH Parameters --
 */
typedef uint32 SVGADevTapCaps;

/*
 * Ask SVGADevTap to convert YUV overlays to RGB and make them part of
 * the normal display buffer.  Note that setting this bit does not
 * always mean clients will stop seeing SVGAMON_COMMAND_PRESENT_OVERLAY
 * commands on the devtap queue.  However, it is a guarantee that even
 * though an overlay was presented, the RGB pixels are part of the
 * display buffer.
 */
#define SVGADEVTAP_CAP_OVERLAY 0x1

/*
 * SVGADevTap clients must always support 32bpp display modes.  These
 * caps indicate the client has support for more depths.
 */
#define SVGADEVTAP_CAP_16BPP   0x2
#define SVGADEVTAP_CAP_24BPP   0x4

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeAttachIn {
   SVGAClientEscapeHeader  header;
   SVGAClientEscapeHandle  hEvent;
   SVGADevTapCaps          caps;
}
#include "vmware_pack_end.h"
SVGAMonEscapeAttachIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeAttachOut {
   SVGAClientEscapeResult  result;
   SVGAMonQueueId          queue;
}
#include "vmware_pack_end.h"
SVGAMonEscapeAttachOut;


/*
 * SVGAMON_ESCAPE_DETACH Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeDetachIn {
   SVGAClientEscapeHeader  header;
   SVGAMonQueueId          queue;
}
#include "vmware_pack_end.h"
SVGAMonEscapeDetachIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeDetachOut {
   SVGAClientEscapeResult  result;
}
#include "vmware_pack_end.h"
SVGAMonEscapeDetachOut;


/*
 * SVGAMON_ESCAPE_FLIP Parameters --
 */

/*
 * Used to indicate the client wants an incremental copy of the
 * requested buffer.  An incremental copy will avoid copying regions
 * that did not change since the last time the client performed a flip
 * on the requested buffer.  An incremental copy will never perform
 * worse than a full copy.
 */
#define SVGADEVTAP_FLIP_FLAG_INCREMENTAL     0x1

/*
 * Causes the SVGA driver to clear the X channel in the client
 * destination buffer when copying buffers in 32bpp formats.
 */
#define SVGADEVTAP_FLIP_FLAG_CLEAR_X_CHANNEL 0x2

/*
 * Asks the SVGA driver to rotate the buffer as it's flipped.
 */
#define SVGADEVTAP_FLIP_FLAG_ROTATE_0        0
#define SVGADEVTAP_FLIP_FLAG_ROTATE_90       0x4
#define SVGADEVTAP_FLIP_FLAG_ROTATE_180      0x8
#define SVGADEVTAP_FLIP_FLAG_ROTATE_270      (SVGADEVTAP_FLIP_FLAG_ROTATE_90 | \
                                              SVGADEVTAP_FLIP_FLAG_ROTATE_180)

/*
 * Asks the SVGA driver to only flip non-pixel data.  (compare and
 * driver-specific metadata.
 */
#define SVGADEVTAP_FLIP_FLAG_METADATA_ONLY   0x10

/*
 * For Flip2 requests, block until the screen changes.
 */
#define SVGADEVTAP_FLIP_FLAG_WAITFORCHANGE   0x20

typedef enum {
    SVGADEVTAP_COMPARE_NONE,
    SVGADEVTAP_COMPARE_BOOLEAN,
    SVGADEVTAP_COMPARE_BLOCK8,
} SVGAMonCompareOp;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonChangeMapBoolean {
   /*
    * TRUE if changed, FALSE otherwise.
    */
   Bool changed;
   /* No change data follows */
}
#include "vmware_pack_end.h"
SVGAMonChangeMapBoolean;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonChangeMapBlock8 {
   uint32                  width;  // in blocks
   uint32                  height; // in blocks
   uint32                  pitch;  // in bytes
   /*
    * Change data is a 1-bit-per-8x8-block vector of changed blocks.
    *
    * Left to right, top to bottom.
    *
    * For non-multiple-of-8 width or height, edges are padded to the
    * next 8x8 boundry.
    *
    * Pitch is the number of bytes per row of blocks.
    */
}
#include "vmware_pack_end.h"
SVGAMonChangeMapBlock8;
#define SVGADEVTAP_BLOCK8_INDEX(_bkp, _x, _y) ((_y) * (_bkp) + ((_x) >> 3))
#define SVGADEVTAP_BLOCK8_MASK(_bkp, _x, _y)  (1 << ((_x) & 0x7))


typedef
#include "vmware_pack_begin.h"
struct SVGAMonChangeMap {
   uint32                  changeLen;
   union {
      SVGAMonChangeMapBoolean boolean;
      SVGAMonChangeMapBlock8  block8;
   };
   /* Followed by changeLen bytes of change data */
}

#include "vmware_pack_end.h"
SVGAMonChangeMap;


/*
 *----------------------------------------------------------------------
 *
 * SVGADevTap_ComputeChangeMapSize --
 *
 *      Given an op and dimensions compute the size of a change map.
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
SVGADevTap_ComputeChangeMapSize(SVGAMonCompareOp op, uint32 width, uint32 height)
{
   if (op == SVGADEVTAP_COMPARE_BLOCK8) {
      static const int blockSize = 8;
      int bkHeight = ROUNDUP(height, blockSize) / blockSize;
      int bkWidth  = ROUNDUP(width, blockSize) / blockSize;
      int bkPitch  = ROUNDUP(bkWidth, 8) / 8; // byte align rows
      return bkHeight * bkPitch;
   }

   return 0;
}

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeFlipRequest {
   SVGAMonQueueId          queue;
   SVGAMonBufferId         bufferId;
   SVGAMonFlipFlags        flags;
   union {
      uint8                *out;
      uint64               _pad0;
   };
   uint32                  len;
   uint32                  pitch;
   SVGAMonCompareOp        compareOp;
   union {
      SVGAMonChangeMap     *compareOut;
      uint64               _pad1;
   };
   uint32                  compareLen;
}
#include "vmware_pack_end.h"
SVGAMonEscapeFlipRequest;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeFlipRequest2 {
   SVGAMonQueueId          queue;
   SVGAMonBufferId         bufferId;
   SVGAMonFlipFlags        flags;
   union {
      SVGAMonBuffer        refBuffer;
      uint64               _pad0;
   };
   union {
      SVGAMonBuffer        destBuffer;
      uint64               _pad1;
   };
   SVGAMonCompareOp        compareOp;
   union {
      SVGAMonBuffer        cmpBuffer;
      uint64               _pad2;
   };
}
#include "vmware_pack_end.h"
SVGAMonEscapeFlipRequest2;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeFlipIn {
   SVGAClientEscapeHeader  header;
   uint32                  numFlipRequests;
   /*
    * Followed by numFlipRequests SVGAMonFlipRequests or
    * SVGAMonFlipRequests2
    */
}
#include "vmware_pack_end.h"
SVGAMonEscapeFlipIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeFlipResult {
   SVGAMonBufferId         bufferId;
   SVGAClientEscapeResult  result;
}
#include "vmware_pack_end.h"
SVGAMonEscapeFlipResult;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeFlipResult2 {
   SVGAMonBufferId         bufferId;
   SVGAMonFlipRequestId    requestId;
   SVGAClientEscapeResult  result;
}
#include "vmware_pack_end.h"
SVGAMonEscapeFlipResult2;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeFlipOut {
   SVGAClientEscapeResult  result;
   uint64                  lastSeqNum;
   uint32                  numFlipResults;
   /* Followed by numFlipResults SVGAMonEscapeFlipResult */
}
#include "vmware_pack_end.h"
SVGAMonEscapeFlipOut;


/*
 * SVGAMON_ESCAPE_READ Parameters --
 */

/*
 * A magic seqNum used to request the entire queue.  Since command
 * sequence numbers start at 1, this number will never be associated
 * with a specific command.
 */
#define SVGADEVTAP_READ_ALL 0

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeReadIn {
   SVGAClientEscapeHeader  header;
   SVGAMonQueueId          queue;
   uint64                  seqNum;
}
#include "vmware_pack_end.h"
SVGAMonEscapeReadIn;

/*
 * Used to indicate the requested seqNum is not represented in the read
 * output.  Typically this happens when the output buffer is too small
 * to hold all the commands up to the requested seqNum.
 */
#define SVGADEVTAP_READ_FLAG_INCOMPLETE 0x1

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeReadOut {
   SVGAClientEscapeResult  result;
   uint32                  flags;
   uint32                  len;
   uint32                  bytesRemaining;
   /* Followed by len bytes of SVGAMonCommands */
}
#include "vmware_pack_end.h"
SVGAMonEscapeReadOut;


/*
 * SVGAMON_ESCAPE_RESET Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeResetIn {
   SVGAClientEscapeHeader  header;
   SVGAMonQueueId          queue;
}
#include "vmware_pack_end.h"
SVGAMonEscapeResetIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeResetOut {
   SVGAClientEscapeResult  result;
}
#include "vmware_pack_end.h"
SVGAMonEscapeResetOut;

/*
 * SVGAMON_ESCAPE_MAP_FRAMEBUFFER Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeMapFrameBufferIn {
   SVGAClientEscapeHeader  header;
   SVGAClientEscapeHandle  ProcessHandle;
}
#include "vmware_pack_end.h"
SVGAMonEscapeMapFrameBufferIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeMapFrameBufferOut {
   SVGAClientEscapeResult  result;
   union {
      PVOID                fb;
      uint64               _pad0;
   };
   ULONG                   fbSize;
}
#include "vmware_pack_end.h"
SVGAMonEscapeMapFrameBufferOut;

/*
 * SVGAMON_ESCAPE_UNMAP_FRAMEBUFFER Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeUnmapFrameBufferIn {
   SVGAClientEscapeHeader  header;
   SVGAClientEscapeHandle  ProcessHandle;
   union {
      PVOID                virtualAddress;
      uint64               _pad0;
   };
}
#include "vmware_pack_end.h"
SVGAMonEscapeUnmapFrameBufferIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeUnmapFrameBufferOut {
   SVGAClientEscapeResult  result;
}
#include "vmware_pack_end.h"
SVGAMonEscapeUnmapFrameBufferOut;

/*
 * SVGAMON_ESCAPE_GET_DISPLAYMODES Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeGetDisplayModesIn {
   SVGAClientEscapeHeader  header;
}
#include "vmware_pack_end.h"
SVGAMonEscapeGetDisplayModesIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeGetDisplayModesOut {
   SVGAClientEscapeResult  result;
   uint32                  numDisplays;
   uint32                  numDisplaysRetrieved;
   /* Followed by numDisplaysRetrieved SVGAMonDisplayMode's */
}
#include "vmware_pack_end.h"
SVGAMonEscapeGetDisplayModesOut;

/*
 * SVGAMON_ESCAPE_GET_OVERLAYBUFFER_INFO Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeGetOverlayBufferInfoIn {
   SVGAClientEscapeHeader  header;
}
#include "vmware_pack_end.h"
SVGAMonEscapeGetOverlayBufferInfoIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeGetOverlayBufferInfoOut {
   SVGAClientEscapeResult  result;
   uint32                  numOverlays;
   uint32                  numOverlaysRetrieved;
   /* Followed by numOverlaysRetrieved SVGAMonOverlayParameters */
}
#include "vmware_pack_end.h"
SVGAMonEscapeGetOverlayBufferInfoOut;

/*
 * SVGAMON_ESCAPE_GET_CURSOR_SHAPE Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeGetCursorShapeIn {
   SVGAClientEscapeHeader  header;
}
#include "vmware_pack_end.h"
SVGAMonEscapeGetCursorShapeIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeGetCursorShapeOut {
   SVGAClientEscapeResult  result;
   uint32                  cursorSize;
   /* Followed either a SVGAMonColorCursor or SVGAMonAlphaCursor*/
}
#include "vmware_pack_end.h"
SVGAMonEscapeGetCursorShapeOut;

/*
 * SVGAMON_ESCAPE_BLANK_HOST_SCREEN Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeBlankHostScreenIn {
   SVGAClientEscapeHeader  header;
   SVGAMonQueueId          queue;
   Bool                    blank;
}
#include "vmware_pack_end.h"
SVGAMonEscapeBlankHostScreenIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeBlankHostScreenOut {
   SVGAClientEscapeResult  result;
}
#include "vmware_pack_end.h"
SVGAMonEscapeBlankHostScreenOut;

/*
 * SVGAMON_ESCAPE_GET_VERSION Parameters -
 * (Input structure is simply SVGAClientEscapeHeader.)
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAMonEscapeGetVersionOut {
   SVGAClientEscapeResult  result;
   uint32                  version;     // contains driver's actual version
   uint32                  build;       // contains driver's build number
}
#include "vmware_pack_end.h"
SVGAMonEscapeGetVersionOut;

#endif /* _SVGAMON_ESCAPES_H */
