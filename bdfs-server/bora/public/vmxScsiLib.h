/************************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 *
 *  vmxScsiLib.h  --
 *
 *   Public header file for vmxScsiLib, an implementation
 *   of the scsiLib interface. The only exported function
 *   is one that returns a pointer to the interface table.
 *
 ************************************************************/

#ifndef _VMXSCSILIB_H_
#define _VMXSCSILIB_H_

#include "scsiLib.h"
#include "vmountLog.h"

/*
 * Maximum number of simultaneous devices per interface.
 * Arbitrary, but in practice, on Windows platforms, this
 * should be less than MAXIMUM_WAIT_OBJECTS-1 because of
 * a limitation the MsgWaitForMultipleObjects() used to
 * detect thread terminations.
 */
#define VMXSCSILIB_MAX_DEVICES 60

#define VMXSCSILIB_PANIC_EXCEPTION  0xabcdef

ScsiLibInterface *VmxScsiLib_GetInterface(void);

void VmxScsiLib_SetLogger(LPVMOUNT_LOG_FN pFn, int logLevel, int mask);
void VmxScsiLib_InitNfc(int logLevel);  // IN

// call to set read and write timeouts before calling NBD_ClientOpen. Values in seconds
void VmxScsiLib_SetNbdReadTimeout(long tRead);
void VmxScsiLib_SetNbdWriteTimeout(long tWrite);

// function that removes sensitive information from file name
char* VmxScsiLib_CpySanitizePath(const char *path, const int bufSize, char *buf);

#endif

