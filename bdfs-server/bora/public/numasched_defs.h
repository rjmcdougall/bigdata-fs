/* **********************************************************
 * Copyright 2009 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * numasched_defs.h --
 *
 *	Definitions and types for 'physical' NUMA topology for a VM,
 *      and 'machine' NUMA topology of the host.
 *
 *	A VM 'physical' NUMA topology (whether guest exposed or not)
 *	is used for vmx/vmm/vmkernel communication of what is the
 *	physical NUMA topology used for VM scheduling purposes.
 *	Physical topology doesn't refer to particular machine NUMA nodes,
 *      such assignment is left to the NUMA scheduler.
 *
 *      Machine topology describes the host NUMA topology as used by
 *      vmx for physical mapping of virtual NUMA topology (exposed to
 *      guest).  It is also optionally used for automatic creation of
 *      a virtual topology most suitable for the current host.
 *
 * 	See numavm_defs.h for virtual topology exposed to guest.
 */

#ifndef NUMASCHED_DEFS_H
#define NUMASCHED_DEFS_H

#define INCLUDE_ALLOW_VMX
#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_VMMON

#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMNIXMOD
#define INCLUDE_ALLOW_VMMEXT


#include "includeCheck.h"
#include "vm_basic_types.h"

#include "numavm_defs.h"


/*
 * Typedefs
 */

/*
 * Physical NUMA proximity domains (PPDs) are exposed to VMM and VMX,
 * but do not necessarily match guest-visible virtual NUMA topology
 * (cf. NUMAVM_VirtualDomain).  Multiple physical domains may be
 * needed to map a single virtual domain onto multiple machine nodes
 * (NUMA_Node).  Physical domains are intended to be mapped to
 * distinct NUMASched clients which fit within machine NUMA nodes.
 * Physical domains may be sharing temporarily a machine NUMA node or
 * be spread across multple machine nodes as needed.
 */
typedef uint16 NUMASched_PhysicalDomain;

typedef uint8 NUMASched_Interleave;


/*
 * Constants
 */

/* Physical Proximity Domains (PPDs) */
#define NUMASCHED_MAX_PPDS        32

// First physical proximity domain
#define NUMASCHED_PPD_0       ((NUMASched_PhysicalDomain)     0)
// Used as a marker to allow any PPD
#define NUMASCHED_PPD_ANY     ((NUMASched_PhysicalDomain)0xFFFF)
#define NUMASCHED_INVALID_PPD ((NUMASched_PhysicalDomain)0xFFFE)


/*
 * Structures
 */


/*
 * A memory slice is a set of memory pages that should be on one NUMA
 * node, (not all memory covered needs to be present or valid).  One
 * region consecutive in physical address space may belong to multiple
 * slices.
 */
typedef struct NUMASched_MemorySlice {
   NUMASched_PhysicalDomain ppd; /* Physical proximity domain */

   /*
    * Memory region [startPPN, endPPN). Only main memory should be in a slice.
    */
   PPN startPPN;
   PPN endPPN;                    /* open ended region */

   /*
    * If a memory region is interleaved, 'interleaveWays' determines how
    * many PPDs are used to interleave the region's pages over.  We define
    * "page rank" as the offset modulo 'interleaveWays' of the PPN scramble
    * (same for a large or small page).
    * 
    */
   NUMASched_Interleave interleaveWays; 
   /*
    * An offset range describes which page ranks are associated with the
    * slice mapped to the given 'ppd', e.g. offset 0, or offsets 1..2.
    *
    * A range allows us to describe a 3:1 interleaving of memory
    * between PPDs, for example offset 0..2 on PPD_0 and offset 3 on
    * PPD_1.  We need such interleaving for a fair mapping of a 3
    * virtual nodes onto 4 PPDs.
    */
   NUMASched_Interleave startOffset;
   NUMASched_Interleave endOffset; /* open ended offset range */
} NUMASched_MemorySlice;

/*
 * Estimate of maximum number of slices needed to describe PPD memory:
 * We allow for one range of tightly packed present memory regions and
 * another set of potentially hot added memory.  We might reduce this
 * to one region per node.  As long as all guests support such
 * configuration we should be able to present one PPD region that
 * covers both present and hot-added memory.
 *
 * We should not need more slices than regions, if a region is interleaved instead
 * of partitioned over PPDs.
 */
#define NUMASCHED_MAX_MEMORY_REGIONS (NUMASCHED_MAX_PPDS * 2)


/*
 * NUMA PPD configuration information.  Keep in mind guest may not
 * necessarily have the same virtual NUMA configuration exposed.  PPDs
 * may describe only VCPUs or only memory mappings onto different
 * machine NUMA nodes, but in the common case a PPD should have both
 * VCPUs and memory regions.
 */
typedef struct NUMASched_PPDConfig {
   uint32 physicalDomains;

   /* Not all VCPUs described here may be active */
   uint16 numVCPUs;
   NUMASched_PhysicalDomain vcpuIdealPPD[MAX_VCPUS];

   uint16 numMemSlices;
   NUMASched_MemorySlice memSlice[NUMASCHED_MAX_MEMORY_REGIONS];

   /*
    * Helps track affinity between PPDs if VPDs have to be split into
    * multiple PPDs.  We similarly maintain PPD affinity when PPDs are
    * created for the degenerate proximity domains created by
    * cpuid.coresPerSocket instead of actual virtual NUMA topology.
    */
   uint16 virtualSockets;
   uint16 virtualNodes;
   uint16 ppdAffinity[NUMASCHED_MAX_PPDS];
} NUMASched_PPDConfig;


/* Host NUMA topology constraints */
typedef struct NUMASched_HostInfo {
   /* Machine topology constraints */
   uint32 numNodes;
   uint32 minCoresPerNode;
   uint32 minPcpusPerNode;
   uint32 totalCores;
   uint32 totalPcpus;

   /* Host level configuration overrides of .vmx configuration */
   Bool preferHT;               //  Numa.PreferHT
} NUMASched_HostInfo;

#endif

