/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * Common data structures used by the helper app that runs on the VM
 * and the user process.
 *
 * XXX: avoid including this file. Try to include the vmware/guestrpc
 * equivalent for your feature directly.
 */

#ifndef _VM_APP_H_
#define _VM_APP_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_MODULE
#include "includeCheck.h"

#include "vmware/guestrpc/powerops.h"
#include "vmware/guestrpc/tclodefs.h"
#include "vmware/guestrpc/timesync.h"

#endif
