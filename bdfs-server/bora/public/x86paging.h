/* **********************************************************
 * Copyright 1998-2010 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * x86paging.h --
 *
 *      Convenience header for getting all of the x86 paging defines,
 *      including legacy mode and long mode.
 */

#ifndef _X86PAGING_H_
#define _X86PAGING_H_

#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMMON
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_DISTRIBUTE
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"

#include "vm_basic_types.h"
#include "x86paging_common.h"
#include "x86paging_32.h"
#include "x86paging_64.h"

#endif /* _X86PAGING_H_ */
