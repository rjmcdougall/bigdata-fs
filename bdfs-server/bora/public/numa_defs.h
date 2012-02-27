/* **********************************************************
 * Copyright 2006 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * numa_defs.h --
 *	This is the internal header file for the NUMA module.
 */

#ifndef _NUMA_DEFS_H
#define _NUMA_DEFS_H

#define INCLUDE_ALLOW_VMX
#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_VMMON

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMKERNEL

#include "includeCheck.h"
#include "vm_basic_types.h"
#include "cpu_defs.h"

/* Machine NUMA nodes */
typedef uint8  NUMA_Node;
typedef uint32 NUMA_NodeMask;
typedef uint8  NUMA_MemRangeID;

/*
 * Constants
 */
#define NUMA_MAX_NODES              32
#define NUMA_MAX_CPUS_PER_NODE      (vmx86_server ? MAX_PCPUS : 32)
#define NUMA_MAX_MEM_RANGES         64
#define INVALID_NUMANODE            ((NUMA_Node)-1)
#define MAX_LAPIC_ID                256
#define NUMA_NODE_MASK_ANY          ((NUMA_NodeMask)-1)
#define NUMA_NODE_MASK_NONE         ((NUMA_NodeMask)0)


/*
 * Structures
 */
typedef struct {
   MPN          startMPN;
   MPN          endMPN;
   NUMA_Node    id;
} NUMA_MemRange;

typedef struct NUMA_MemRangesList {
   int           numMemRanges;
   NUMA_MemRange memRange[NUMA_MAX_MEM_RANGES];
} NUMA_MemRangesList;

/*
 * VMkernel's version of NUMA_NodeInfo is
 * defined in vmkernel/hardware/numa_int.h.
 */
#ifndef VMX86_SERVER
typedef struct {
   uint32        numPCPUs;
   uint32        numMemRanges;
   NUMA_Node     id;
   uint32        apicIDs[NUMA_MAX_CPUS_PER_NODE];
   NUMA_MemRange memRange[NUMA_MAX_MEM_RANGES];
} NUMA_NodeInfo;
#endif

#endif // _NUMA_DEFS_H
