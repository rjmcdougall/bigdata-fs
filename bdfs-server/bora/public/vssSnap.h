/************************************************************
 * Copyright 2005 VMware, Inc.  All rights reserved. -- VMware Confidential
 *
 *  vssSnap.h  --
 *
 *   Public header file for vssSnapXP & vssSnap2003 libraries,
 *   which implement interface to Volume Shadow Servcie
 *
 ************************************************************/

#ifndef _VMXSCSILIB_H_
#define _VMXSCSILIB_H_

typedef void (*externalLogger)(const char *fmt, ...);

DWORD vssSnap_CreateSnapshot(PWSTR volumeName,    // IN
                             void** snapshot);    // OUT

DWORD vssSnap_GetDeviceName(void* snapshot,        // IN
                            char* deviceName,      // OUT
                            int*  deviceNameSize); // IN/OUT

DWORD vssSnap_DeleteSnapshot(void* snapshot);    // IN

void vssSnap_SetLogger(externalLogger logger); // IN

#endif // #ifndef _VMXSCSILIB_H_
