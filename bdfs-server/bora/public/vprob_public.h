/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef VPROB_PUBLIC_H
#define VPROB_PUBLIC_H

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

#include "vm_basic_types.h"
#include "vsiDefs.h"
#include "vsiTypeDefs.h"
#include "system_vsi.h"

typedef uint64 Vprob_Timestamp;

typedef struct VprobPickled {
   Vprob_Timestamp uptime;
   Vprob_Timestamp timeOfDayUTC;
   /*
    * VSI exports systemUUID as a UUID string.
    */
   SystemVsi_UuidStr hostUUID;

   // Put lengths up here in the fixed part of the struct
   uint32 totalLen;
   uint32 argCount;
   uint32 idLen;

   /*
    * The 'data' below should be
    * structured as:
    *  id string data
    *  MsgFmt_Arg args[argCount];
    */
   uint8 data[0];
} VprobPickled;

#endif
