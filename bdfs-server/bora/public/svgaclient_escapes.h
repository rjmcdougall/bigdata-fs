/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _SVGACLIENT_ESCAPES_H
#define _SVGACLIENT_ESCAPES_H

#include "vm_basic_types.h"


/*
 * Error Declarations --
 * Mon errors start at 1000 and ICD client errors start at 2000.
 */

#define SVGACLIENT_ESCAPE_ERRORS                                \
      _SCEE(Success,             0,       "Success")            \
      _SCEE(Failed,              1,       "Failed")             \
      _SCEE(InvalidParameter,    2,       "InvalidParameter")   \
      _SCEE(MemoryMapFailed,     3,       "MemoryMapFailed")    \
      _SCEE(MemoryUnmapFailed,   4,       "MemoryUnmapFailed")  \
      _SCEE(UnsupportedVersion,  5,       "UnsupportedVersion") \
      _SCEE(BadParameter,        6,       "BadParameter")

#define _SCEE(n, d, s)   SVGAClientEscapeError_##n = d,

typedef enum {
   SVGACLIENT_ESCAPE_ERRORS
} SVGAClientEscapeResult;

#undef _SCEE

/*
 * Command Declarations --
 */

typedef
#include "vmware_pack_begin.h"
struct SVGAClientEscapeHeader {
   uint32         magic;
   uint32         version;
}
#include "vmware_pack_end.h"
SVGAClientEscapeHeader;

typedef
#include "vmware_pack_begin.h"
union SVGAClientEscapeHandle {
   HANDLE         handle;
   uint64         padding;
}
#include "vmware_pack_end.h"
SVGAClientEscapeHandle;

#endif
