/* **********************************************************
 * Copyright 2009 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * cpu_defs.h --
 *
 *	CPU-related definitions shared between vmkernel and user-space.
 */

#ifndef CPU_DEFS_H
#define CPU_DEFS_H

#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_DISTRIBUTE
#define INCLUDE_ALLOW_VMKDRIVERS
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_VMMON

#define INCLUDE_ALLOW_VMX
#include "includeCheck.h"

typedef uint32 PCPU;
#define INVALID_PCPU		((PCPU) -1)

#define MAX_PCPUS       256
#define MAX_PCPUS_BITS  8  // MAX_PCPUS <= (1 << MAX_PCPUS_BITS)
#define MAX_PCPUS_MASK  ((1 << MAX_PCPUS_BITS) - 1)

#endif
