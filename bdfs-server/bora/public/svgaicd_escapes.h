/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _SVGAICD_ESCAPES_H
#define _SVGAICD_ESCAPES_H

#include "vm_basic_types.h"
#include "svga_reg.h"
#include "svga3d_reg.h"
#include "svgaclient_escapes.h"
#include "svgaicd_types.h"


/*
 * Version Declarations --
 * All ExtEscape() commands start with this version or we fail
 * with UnsupportedVersion.
 */
#define SVGAICD_MAGIC_NUMBER              'vmsc'

#define SVGAICD_ESCAPE_MAJOR_VERSION      0
#define SVGAICD_ESCAPE_MINOR_VERSION      1

#define SVGAICD_ESCAPE_VERSION   ((SVGAICD_ESCAPE_MAJOR_VERSION << 16) | \
                                  (SVGAICD_ESCAPE_MINOR_VERSION))

/*
 * Command Declarations --
 */

/*
 * User defined Escapes begin at 0x10000.  Send each SVGAICD_ESCAPE_*
 * with the corresponding SVGAICDEscape*In and SVGAICDEscape*Out
 * parameters.  See the structure definitions below for more details.
 */
#define SVGAICD_ESCAPE_BASE          0x30000
#define SVGAICD_ESCAPE_MAX           0x3FFFF

#define SVGAICD_ESCAPE_CREATE             (SVGAICD_ESCAPE_BASE + 0)
#define SVGAICD_ESCAPE_DESTROY            (SVGAICD_ESCAPE_BASE + 1)
#define SVGAICD_ESCAPE_MAPFIFO            (SVGAICD_ESCAPE_BASE + 2)
#define SVGAICD_ESCAPE_UNMAPFIFO          (SVGAICD_ESCAPE_BASE + 3)
#define SVGAICD_ESCAPE_CMDBUF             (SVGAICD_ESCAPE_BASE + 4)
#define SVGAICD_ESCAPE_ALLOCGMR           (SVGAICD_ESCAPE_BASE + 5)
#define SVGAICD_ESCAPE_FREEGMR            (SVGAICD_ESCAPE_BASE + 6)
#define SVGAICD_ESCAPE_MAPGMR             (SVGAICD_ESCAPE_BASE + 7)
#define SVGAICD_ESCAPE_UNMAPGMR           (SVGAICD_ESCAPE_BASE + 8)
#define SVGAICD_ESCAPE_SYNCTOFENCE        (SVGAICD_ESCAPE_BASE + 9)
#define SVGAICD_ESCAPE_STATS              (SVGAICD_ESCAPE_BASE + 10)

/*
 * Error Declarations --
 * Mon errors start at 1000 and ICD client errors start at 2000.
 */

#define SVGAICD_ESCAPE_ERRORS                                \
      _SIEE(InvalidClientID,  2000,       "InvalidClientID") \
      _SIEE(InvalidCmdBuf,    2001,       "InvalidCmdBuf")   \
      _SIEE(OutOfMemory,      2002,       "OutOfMemory")     \
      _SIEE(InvalidGmrID,     2003,       "InvalidGmrID")    \
      _SIEE(Unavailable,      2004,       "Unavailable")

#define _SIEE(n, d, s)   SVGAICDEscapeError_##n = d,

typedef enum {
   SVGAICD_ESCAPE_ERRORS
} SVGAICDEscapeResult;

#undef _SIEE


/*
 * Helper Macros! --
 */

#define SVGAICD_VERSION_CHECK(in, out)                               \
   SVGAICD_MAGIC_NUMBER_CHECK(in);                                   \
   if ((in)->header.version != SVGAICD_ESCAPE_VERSION) {             \
      (out)->result = SVGAClientEscapeError_UnsupportedVersion;      \
      BLOG_END();                                                    \
      return TRUE;                                                   \
   }

#define SVGAICD_MAGIC_NUMBER_CHECK(in)                               \
   if ((in)->header.magic != SVGAICD_MAGIC_NUMBER) {                 \
      (out)->result = SVGAClientEscapeError_UnsupportedVersion;      \
      BLOG_END();                                                    \
      return TRUE;                                                   \
   }

#define SVGAICD_SIZE_CHECK(inSize, in, outSize, out)                 \
   if (inSize < sizeof *in || outSize < sizeof *out) {               \
      (out)->result = SVGAClientEscapeError_BadParameter;            \
      BLOG_END();                                                    \
      return FALSE;                                                  \
   }

/*
 * SVGAICD_ESCAPE_CREATE Parameters --
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeCreateIn {
   SVGAClientEscapeHeader  header;
}
#include "vmware_pack_end.h"
SVGAICDEscapeCreateIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeCreateOut {
   SVGAClientEscapeResult  result;
   SVGAICDClientId         id;
}
#include "vmware_pack_end.h"
SVGAICDEscapeCreateOut;


/*
 * SVGAICD_ESCAPE_DESTROY Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeDestroyIn{
   SVGAClientEscapeHeader  header;
   SVGAICDClientId         id;
}
#include "vmware_pack_end.h"
SVGAICDEscapeDestroyIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeDestroyOut {
   SVGAClientEscapeResult  result;
}
#include "vmware_pack_end.h"
SVGAICDEscapeDestroyOut;


/*
 * SVGAICD_ESCAPE_MAPFIFO Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeMapFifoIn{
   SVGAClientEscapeHeader  header;
   SVGAICDClientId         id;
   SVGAClientEscapeHandle  ProcessHandle;
}
#include "vmware_pack_end.h"
SVGAICDEscapeMapFifoIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeMapFifoOut {
   SVGAClientEscapeResult  result;
   SVGAClientEscapeHandle  fifoMem;
}
#include "vmware_pack_end.h"
SVGAICDEscapeMapFifoOut;


/*
 * SVGAICD_ESCAPE_UNMAPFIFO Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeUnmapFifoIn{
   SVGAClientEscapeHeader  header;
   SVGAICDClientId         id;
   SVGAClientEscapeHandle  ProcessHandle;
   SVGAClientEscapeHandle  fifoMem;
}
#include "vmware_pack_end.h"
SVGAICDEscapeUnmapFifoIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeUnmapFifoOut {
   SVGAClientEscapeResult  result;
}
#include "vmware_pack_end.h"
SVGAICDEscapeUnmapFifoOut;


/*
 * SVGAICD_ESCAPE_CMDBUF Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeCmdBufIn {
   SVGAClientEscapeHeader  header;
   SVGAICDClientId         id;
   SVGAClientEscapeHandle  cmdBuf; /* SVGA command buffer */
   DWORD                   start;  /* cmdBuf[start] is first SVGA command */
   DWORD                   end;    /* cmdBuf[end] is one DWORD past last command. */
}
#include "vmware_pack_end.h"
SVGAICDEscapeCmdBufIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeCmdBufOut {
   SVGAClientEscapeResult  result;
}
#include "vmware_pack_end.h"
SVGAICDEscapeCmdBufOut;

/*
 * SVGACLIENT_ESCAPE_ALLOCGMR Parameters --
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeAllocGmrIn {
   SVGAClientEscapeHeader  header;
   SVGAICDClientId         id;
   uint32                  requestedSize;
}
#include "vmware_pack_end.h"
SVGAICDEscapeAllocGmrIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeAllocGmrOut {
   SVGAClientEscapeResult  result;
   SVGAICDGmrInfo          gmrInfo;
}
#include "vmware_pack_end.h"
SVGAICDEscapeAllocGmrOut;


/*
 * SVGAICD_ESCAPE_FREEGMR Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeFreeGmrIn {
   SVGAClientEscapeHeader  header;
   SVGAICDClientId         id;
   SVGAICDGmrInfo          gmrInfo;
}
#include "vmware_pack_end.h"
SVGAICDEscapeFreeGmrIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeFreeGmrOut {
   SVGAClientEscapeResult  result;
}
#include "vmware_pack_end.h"
SVGAICDEscapeFreeGmrOut;

/*
 * SVGAICD_ESCAPE_MAPGMR Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeMapGmrIn {
   SVGAClientEscapeHeader  header;
   SVGAICDClientId         id;
   SVGAClientEscapeHandle  ProcessHandle;
   SVGAICDGmrInfo          gmrInfo;
}
#include "vmware_pack_end.h"
SVGAICDEscapeMapGmrIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeMapGmrOut {
   SVGAClientEscapeResult  result;
   SVGAClientEscapeHandle  gmrMem;
   uint32                  mapSize;
}
#include "vmware_pack_end.h"
SVGAICDEscapeMapGmrOut;

/*
 * SVGAICD_ESCAPE_UNMAPGMR Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeUnmapGmrIn {
   SVGAClientEscapeHeader  header;
   SVGAICDClientId         id;
   SVGAClientEscapeHandle  ProcessHandle;
   SVGAICDGmrId            gmrId;
   SVGAClientEscapeHandle  gmrMem;
}
#include "vmware_pack_end.h"
SVGAICDEscapeUnmapGmrIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeUnmapGmrOut {
   SVGAClientEscapeResult  result;
}
#include "vmware_pack_end.h"
SVGAICDEscapeUnmapGmrOut;

/*
 * SVGAICD_ESCAPE_SYNCTOFENCE Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeSyncToFenceIn {
   SVGAClientEscapeHeader  header;
   SVGAICDClientId         id;
   uint32                  useLastFence;
   uint32                  fence;
}
#include "vmware_pack_end.h"
SVGAICDEscapeSyncToFenceIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeSyncToFenceOut {
   SVGAClientEscapeResult  result;
   uint32                  fence;
}
#include "vmware_pack_end.h"
SVGAICDEscapeSyncToFenceOut;


/*
 * WNDOBJ_SETUP Parameters -
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeSetWindowIn {
   SVGAClientEscapeHeader  header;
   SVGAICDClientId         id;
   union {
      HWND                 hWnd;   /* Used in EngCreateWnd() function. */
      uint64               padded; /* For 32/64 bit correctness. */
   };
   uint32                  sid;
   uint32                  numRects;
   SVGA3dCopyRect          rects[1];
}
#include "vmware_pack_end.h"
SVGAICDEscapeSetWindowIn;

typedef
#include "vmware_pack_begin.h"
struct SVGAICDEscapeSetWindowOut {
   SVGAClientEscapeResult  result;
   uint32                  fence;
}
#include "vmware_pack_end.h"
SVGAICDEscapeSetWindowOut;

#endif
