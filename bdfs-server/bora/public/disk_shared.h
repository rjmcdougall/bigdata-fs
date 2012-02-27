/* **********************************************************
 * Copyright 2003 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * disk_shared.h --
 *
 *      Disk structures shared between userlevel and monitor, used both
 *      by cdromlib and vmx.
 */

#ifndef _DISK_SHARED_H_
#define _DISK_SHARED_H_

#define INCLUDE_ALLOW_USERLEVEL

#include "includeCheck.h"

/*
 * This structure communicates important ATAPI state between userlevel
 * and monitor.
 */

/*
 * Do not change the layout of this structure otherwise you're going to break
 * the protocol of our remote CDROMs. This structure is used by struct
 * RemoteCDROMMsg, defined in public/remoteCDROM_defs.h. --Maxime
 */

typedef struct ATAPIAction {
   uint8  sense_key;
   uint8  asc;
   uint8  ascq;
   uint16 num_bytes;
} ATAPIAction;

typedef enum DiskMode {
   DISK_MODE_PERSISTENT = 1,
   DISK_MODE_NONPERSISTENT,
   DISK_MODE_UNDOABLE,
   DISK_MODE_INDEPENDENT_PERSISTENT,
   DISK_MODE_INDEPENDENT_NONPERSISTENT,
   DISK_MODE_APPEND,
   /* Never use the following types.  They are only here for lib/vmxscsilib */
   DISK_MODE_CREATE_REDO,
   DISK_MODE_APPEND_REDO
} DiskMode;

#endif
