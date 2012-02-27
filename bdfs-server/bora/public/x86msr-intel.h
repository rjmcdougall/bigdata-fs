/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _X86MSR_INTEL_H_
#define _X86MSR_INTEL_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMX

#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_VMMON
#include "includeCheck.h"

#ifdef COMMUNITY_SOURCE
#error "This file cannot be compiled for community source projects."
#endif

#define MSR_INTEL_PENRYN_CPUID_FEATURE_MASK     0x478

#define MSR_INTEL_NEHALEM_CPUID_FEATURE_MASK    0x130
#define MSR_INTEL_NEHALEM_CPUID_EXTFEATURE_MASK 0x131

#define MSR_INTEL_SANDYBRIDGE_CPUID_FEATURE_MASK    0x132
#define MSR_INTEL_SANDYBRIDGE_CPUID_EXTFEATURE_MASK 0x133
#define MSR_INTEL_SANDYBRIDGE_CPUID_LEVELD_MASK     0x134

#define MSR_MISC_THD_FEATURE_ENABLES            0x140

#define MSR_MISC_THD_FEATURE_ENABLES_CPUID_FAULTING 1

#endif
