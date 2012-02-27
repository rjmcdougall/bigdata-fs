/* **********************************************************
 * Copyright 2003 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * vmmem.h --
 *
 *	Definitions for the VM's memory
 */

#ifndef _VMMEM_H_
#define _VMMEM_H_

#define INCLUDE_ALLOW_VMX
#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_VMKERNEL
#include "includeCheck.h"


#ifdef VMX86_DEVEL
#define	VMMEM_MAX_SIZE_MB     (4 * 1024 * 1024)  /* 4TB.  Just random value. */
#else
#define	VMMEM_MAX_SIZE_MB     (1011 * 1024) /* Customers can do only 1011GB. */
#endif

#endif // ifndef _VMMEM_H_
