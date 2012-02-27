/* **********************************************************
 * Copyright 2010 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * build_types.h
 *
 *	For keeping track of build types.
 */

#ifndef _BUILD_TYPES_H_
#define _BUILD_TYPES_H_

#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"

#include "vm_basic_defs.h"

typedef enum {
   BUILDTYPE_UNKNOWN = 0,
   BUILDTYPE_RELEASE,
   BUILDTYPE_BETA,
   BUILDTYPE_STATS,
   BUILDTYPE_OPT,
   BUILDTYPE_OBJ
} BuildType;

static INLINE Bool
BuildType_IsStats(BuildType b)
{
   return b == BUILDTYPE_STATS || b == BUILDTYPE_OPT || b == BUILDTYPE_OBJ;
}

static INLINE BuildType
MyBuildType(void)
{
   /*
    * This will compile down to almost nothing, since these are all
    * compile-time constants.
    */
   if (!vmx86_devel && !vmx86_debug && !vmx86_stats) {
      return BUILDTYPE_RELEASE;
   } else if (!vmx86_devel && vmx86_debug && !vmx86_stats) {
      return BUILDTYPE_BETA;
   } else if (!vmx86_devel && !vmx86_debug && vmx86_stats) {
      return BUILDTYPE_STATS;
   } else if (vmx86_devel && !vmx86_debug && vmx86_stats) {
      return BUILDTYPE_OPT;
   } else if (vmx86_devel && vmx86_debug && vmx86_stats) {
      return BUILDTYPE_OBJ;
   } else {
      return BUILDTYPE_UNKNOWN;
   }
}

#endif
