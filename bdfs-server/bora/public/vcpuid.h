/* **********************************************************
 * Copyright 1998-2003 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 *
 * vcpuid.h --
 *
 *    Monitor's VCPU ID.
 */

#ifndef _VCPUID_H_
#define _VCPUID_H_

#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMMON
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_DISTRIBUTE
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"

#include "vm_basic_types.h"


typedef uint32 Vcpuid;			// VCPU number

#define VCPUID_INVALID	(~0U)

#define BOOT_VCPU_ID     0
#define IS_BOOT_VCPUID(vcpuid)  ((vcpuid) == BOOT_VCPU_ID)

#define MAX_VCPUS	32

#ifdef VMM
/* In VMM, CurVcpuid() is available everywhere. */
extern const Vcpuid curVcpuid;
#define CurVcpuid()             (curVcpuid)
#define IS_BOOT_VCPU()		IS_BOOT_VCPUID(CurVcpuid())
#endif

#endif // ifndef _VCPUID_H_
