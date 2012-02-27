/* **********************************************************
 * Copyright (C) 2006 VMware, Inc. All Rights Reserved.
 * -- VMware Confidential.
 * **********************************************************/


/*
 * netsched_def.h -
 *
 *    Public namespace for network resource pools.
 */

#ifndef _NETSCHED_DEF_H_
#define _NETSCHED_DEF_H_

#include "vmkapi.h"

#define NETSCHED_RESPOOL_LIMIT_INFINITE       VMK_PORTSET_RESPOOL_LIMIT_INFINITE
#define NETSCHED_RESPOOL_DEFAULT_QUEUE_DEPTH  VMK_PORTSET_RESPOOL_DEFAULT_QUEUE_DEPTH

#define NETSCHED_VMOTION_RESPOOL_ID VMK_PORTSET_VMOTION_RESPOOL_ID // vmotion predefined resource pool
#define NETSCHED_ISCSI_RESPOOL_ID   VMK_PORTSET_ISCSI_RESPOOL_ID   // iscsi predefined resource pool
#define NETSCHED_NFS_RESPOOL_ID     VMK_PORTSET_NFS_RESPOOL_ID     // nfs predefined resource pool
#define NETSCHED_FT_RESPOOL_ID      VMK_PORTSET_FT_RESPOOL_ID      // ft predefined resource pool
#define NETSCHED_VM_RESPOOL_ID      VMK_PORTSET_VM_RESPOOL_ID      // vm predefined resource pool
#define NETSCHED_MGMT_RESPOOL_ID    VMK_PORTSET_MGMT_RESPOOL_ID    // management predefined resource pool
#define NETSCHED_FCOE_RESPOOL_ID    VMK_PORTSET_FCOE_RESPOOL_ID    // fcoe predefined resource pool
#define NETSCHED_HBR_RESPOOL_ID    VMK_PORTSET_HBR_RESPOOL_ID    // hbr predefined resource pool

// the resource pools below are private and thereby not exposed to vmkapi

#define NETSCHED_DEFAULT_RESPOOL_ID "netsched.pools.persist.default" // default predefined resource pool
#define NETSCHED_HOL_RESPOOL_ID     "netsched.pools.persist.hol"     // head-of-line predefined resource pool

#endif // _NETSCHED_DEF_H_
