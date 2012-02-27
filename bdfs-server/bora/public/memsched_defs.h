/* **********************************************************
 * Copyright 2000 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * memsched_defs.h --
 *
 *	Definition of admission control structures
 */

#ifndef _MEMSCHED_DEFS_H
#define _MEMSCHED_DEFS_H

#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_VMX
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"

#define DEVWORLD_OVERHEAD_IN_MB           (1000)
#define DEVWORLD_OVERHEAD_IN_BYTES        ((DEVWORLD_OVERHEAD_IN_MB) * 1024 * 1024)
#define DEVWORLD_OVERHEAD_IN_PAGES        ((DEVWORLD_OVERHEAD_IN_BYTES) >> PAGE_SHIFT)

typedef struct MemSchedFakeSampleStats {
   Bool valid;
   Percent slowTouchedPct;
   Percent fastTouchedPct;
   Percent slowDirtiedPct;
   Percent fastDirtiedPct;
} MemSchedFakeSampleStats;

#define MEMSCHED_DEFAULT_TRIM_RATE             (30)
#define MEMSCHED_DEFAULT_IDLE_TAX_RATE         (75)
#define MEMSCHED_DEFAULT_MAX_TARGET_PAGES      (-1)
#define MEMSCHED_DEFAULT_MAX_LOCKED_PAGES      (-1)
#define MEMSCHED_DEFAULT_MIN_ACTIVE_PCT        (0)
#define MEMSCHED_DEFAULT_MIN_DIRTIED_PCT       (0)
#define MEMSCHED_DEFAULT_VM_TIMEOUT_DELTA      (10)
#define MEMSCHED_DEFAULT_BALLOON_TIMEOUT_DELTA (3)

#endif
