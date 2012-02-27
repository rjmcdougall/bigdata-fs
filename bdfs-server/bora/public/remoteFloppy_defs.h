/* *************************************************************************
 * Copyright 2004 VMware, Inc.  All rights reserved. -- VMware Confidential
 * ************************************************************************/

#ifndef _REMOTE_FLOPPY_DEFS_H_
#define _REMOTE_FLOPPY_DEFS_H_

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

/*
 * If the type of RemoteFloppyMsg changes or the protocol changes,
 * bump the version numer.
 */

#define FLOPPY_REMOTE_VERSION 1

typedef enum {
   REMOTE_FLOPPY_ASYNC_READ,
   REMOTE_FLOPPY_ASYNC_WRITE,
   REMOTE_FLOPPY_PASSTHROUGH,
   REMOTE_FLOPPY_FORMAT,
   REMOTE_FLOPPY_DRIVE_DIR,
   REMOTE_FLOPPY_DRIVE_STATUS
} RemoteFloppyCommand;

typedef 
#include "vmware_pack_begin.h"
struct RemoteFloppyMsg {
   uint32         version;
   uint32         uid;
   RemoteFloppyCommand rfcmd;
   Bool           isTrueCmd;
   uint8          flags;
#define FLOPPY_REMOTE_DATARATE_VALID  0x01
   uint8          dataRate;  /* Server->Client only. */
   uint8          _pad0[1];
   int            retval;
   int            lastError;
   uint8          dirResult;
   uint8          _pad1[3];
   int            fcAsyncResult;
   AsyncParam     fcAsyncParam;
   uint8          param[FLOPPY_MAX_PARAM_BYTES];
   uint8          result[FLOPPY_MAX_RESULT_BYTES];
   int            fcCommandIdx;
   VmTimeType     debugTime;
   uint32         datalen;
   uint8          data[];
} 
#include "vmware_pack_end.h"
RemoteFloppyMsg;


#endif
