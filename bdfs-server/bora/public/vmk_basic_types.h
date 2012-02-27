/* **********************************************************
 * Copyright 2004 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * vmk_basic_types.h --
 *
 *      Type definitions for basic vmkernel types (i.e., just typedefs, no
 *      structs). 
 * 
 *      This is useful for the vmcore that doesn't want to include all
 *      the gory details.
 *     
 */

#ifndef _VMK_BASIC_TYPES_H
#define _VMK_BASIC_TYPES_H

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_MODULE

#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_DISTRIBUTE
#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_VMKDRIVERS
#include "includeCheck.h"

#include "vm_basic_types.h"

typedef World_ID World_GroupID;

typedef uint32 RPC_Connection;
typedef int RPC_Token;

typedef int ModuleID;

#define VMKMODULE_ID_INVALID (-1)
#define VMKMODULE_ID_VMKERNEL 0

/*
 * Struct attribute to be used for structs that are shared with 32bit
 * environments (Userworlds and 32-bit COS apps).
 */
#define _STRUCTATTR32_ __attribute__((packed, aligned(4)))

#endif // _VMK_BASIC_TYPES_H
