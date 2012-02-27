/* **********************************************************
 * Copyright 2010 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * numavm_defs.h --
 *
 *	Definitions and types for NUMA topology exposed to guest.
 *	Used for vmx/vmm/vmkernel communication of what is * the
 *	preferred virtual NUMA topology used by a VM.
 *
 *	See numasched_defs.h for physical mappings.
 *
 */

#ifndef NUMAVM_DEFS_H
#define NUMAVM_DEFS_H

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

/*
 * Typedefs
 */

/*
 * Virtual NUMA proximity domains (VPDs) are exposed to guests.  These
 * may not be based on the actual host NUMA topology and are mapped
 * 1:n to NUMASched_PhysicalDomain's.
 */
typedef uint8    NUMAVM_VirtualDomain;


/*
 * Constants
 */

/* Virtual Proximity Domains (VPDs) */
#define NUMAVM_MAX_VPDS       MAX_VCPUS

// First virtual proximity domain
#define NUMAVM_VPD_0       ((NUMAVM_VirtualDomain)   0)

// Used as a marker to allow any VPD
#define NUMAVM_VPD_ANY     ((NUMAVM_VirtualDomain)0xFF)
#define NUMAVM_INVALID_VPD ((NUMAVM_VirtualDomain)0xFE)


/*
 * Structures
 */


#endif
