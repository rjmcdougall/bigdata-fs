/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _X86MSR_AMD_H_
#define _X86MSR_AMD_H_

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

#define MSR_AMD_CPUID_FEATURE_MASK     0xc0011004
#define MSR_AMD_CPUID_EXTFEATURE_MASK  0xc0011005
#define MSR_AMD_CPUID_PASSWORD         0x9c5a203a
#define MSR_AMD_PROBE_FILTER           0xc001102a

#endif
