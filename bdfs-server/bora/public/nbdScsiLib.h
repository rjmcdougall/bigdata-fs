/************************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 *
 *  nbdScsiLib.h  --
 *
 *   Public header file for nbdScsiLib, an implementation
 *   of the scsiLib interface. The only exported function
 *   is one that returns a pointer to the interface table.
 *
 ************************************************************/

#ifndef _NBDSCSILIB_H_
#define _NBDSCSILIB_H_

#include "scsiLib.h"
#include "vm_device_version.h"

#define NBDSCSILIB_MAX_DEVICES SCSI_MAX_CONTROLLERS // from vm_device_version.h

ScsiLibInterface *NbdScsiLib_GetInterface(void);
void NbdScsiLib_SetLogger(LPVMOUNT_LOG_FN  pFn, int logLevel);

// call to set read and write timeouts before calling ClientOpen. Values in seconds
void NbdScsiLib_SetReadTimeout(long tRead);
void NbdScsiLib_SetWriteTimeout(long tWrite);

#endif

