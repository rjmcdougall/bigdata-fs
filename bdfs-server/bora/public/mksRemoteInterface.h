/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * mksRemoteInterface.h --
 *
 *      Interface to the vmware-remotemks binary.  Use
 *      MKSRemoteInterface_Create to launch a remote console binary
 *      and retreive an MKSInterface object to communicate with 
 *      it.
 *
 */


#ifndef _MKS_REMOTE_INTERFACE_H
#define _MKS_REMOTE_INTERFACE_H

#include "vmware.h"
#include "vm_basic_types.h"
#include "mksInterface.h"

/* Max number of remote display connections */
#define REMOTE_DISPLAY_MAX_CONNECTIONS 40

/*
 * Types --
 */
typedef void (*MKSLogFn)(const char *msg);

typedef struct {
   MKSLogFn    log;
   MKSLogFn    warning;
   MKSLogFn    panic;
} MKSRemoteInterfaceConfig;

/*
 * Functions --
 */
Bool MKSRemoteInterface_Init(MKSRemoteInterfaceConfig *config);

MKSInterface *MKSRemoteInterface_Create(MKSInterfaceNotifySink *sink,
                                        void *clientData, Bool debugMks,
                                        char *cmdline, uintptr_t *rmksPid);
Bool MKSRemoteInterface_Poll();
void MKSRemoteInterface_Destroy(MKSInterface *mksif);

void MKSRemoteInterface_Exit();


#endif // _MKS_REMOTE_INTERFACE_H
