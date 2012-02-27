/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * dvs_public.h  --
 *
 *    Fully public structs and enums for DVS.
 *
 *    This file is to be kept clean enough to include in hostd
 *    until some more formal mechanism is implemented.
 *
 *    XXX see the file lib/hostctl/include/network/Dvs.h
 *        for a good set of examples of the things that
 *        should be moved either here or somewhere else
 *        which is shared by vmkernel and hostd instead
 *        of being duplicated in both places.
 */

#ifndef _DVS_PUBLIC_H_
#define _DVS_PUBLIC_H_

#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

typedef enum {
   DVSPORT_TYPE_INVALID,
   DVSPORT_TYPE_ACTIVE,
   DVSPORT_TYPE_SHADOW,
   DVSPORT_TYPE_ZOMBIE
} DVSPortType;

typedef enum {
   DVS_STATUS_GREEN,
   DVS_STATUS_YELLOW,
   DVS_STATUS_RED
} DVSHostStatus;

struct DVPortStatus
{
   unsigned char inUse;
   unsigned char linkUp;
   unsigned char blocked;
   unsigned char passthru;
   uint32 portId;
   uint64 noPassthruReason;
};

typedef enum {
   CONFIG_PROP_TYPE   = 0x10,
   RUNTIME_PROP_TYPE  = 0x20,
   VOLATILE_PROP_TYPE = 0x04,
   POLICY_PROP_TYPE   = 0x08,
} DVSPortPropType;

typedef uint32 VDSVersion;
typedef enum {
   VDS_VERSION_4X = 0,
   VDS_VERSION_50
} VDSVersionNum;

#define VDS_VERSION_CURR VDS_VERSION_50

#endif // _DVS_PUBLIC_H_
