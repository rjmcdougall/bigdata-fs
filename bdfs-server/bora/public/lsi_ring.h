/* **********************************************************
 * Copyright 2005 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * lsi_ring.h --
 *
 *      vLSILogic shared ring definitions shared by everyone.
 */

#ifndef _LSI_RING_H_
#define _LSI_RING_H_

#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMKERNEL


#include "includeCheck.h"

#include "vm_basic_types.h"
#include "vm_basic_asm.h"

#include "lsi_defs.h"

/*
 * If the value of LSI_MAX_REQ_MPNS and LSI_MAX_CMP_MPNS ever changes, please
 * adjust the overhead memory we declare in lib/public/overheadmem_defs.h
 * accordingly.
 */
#define LSI_MAX_REQ_MPNS            4
#define LSI_MAX_CMP_MPNS            4

/*
 * The various entries can be owned by different contexts:
 *  - VMM:      the entry is owned by the vmm side,
 *  - VMK:      the entry is owned by the vmkernel (such request entries can be
 *              processed by a worldlet),
 *  - VMMSYNC:  the entry is owned by the synchronous context vmm->vmk (only
 *              used for struct LSIReqEntry that need to be dispatched
 *              synchronously).
 */
enum LSIRingOwner {
   LSI_RING_OWNER_VMM     = 1,
   LSI_RING_OWNER_VMK     = 2,
   LSI_RING_OWNER_VMMSYNC = 3,
};

/*
 * Has to be more than LSI_IOC_REPLY_QUEUE_DEPTH.
 *
 * PR 458201. LSI_REQ_RING_LENGTH has to be at least one more than
 * 128. Cf the details in the bug.
 */
#define LSI_REQ_RING_LENGTH             170

/*
 * Has to be at least LSI_REQ_RING_LENGTH.
 */
#define LSI_CMP_RING_LENGTH             170

/*
 * 60 to match sizeof(MSG_SCSI_IO_REQUEST). It is verified
 * in LSILogicOpenVMKHandle.
 */
#define LSI_MFA_SIZE                60

/*
 * Note that when:
 *   cmd != SCSI_QUEUE_COMMAND
 *
 * .. then the struct MSG_SCSI_IO_REQUEST contained within mfaData has
 * TargetID and MsgContext field initialized. Rest should not be used.
 */

typedef struct LSIReqEntry {
   PA                mfa;
   uint8             mfaData[LSI_MFA_SIZE];  // holds MSG_SCSI_IO_REQUEST
   uint8             ownership;
   uint8             postComplAction;
   uint8             cmd;
   uint8             vcpuInitiator;
   uint64            reqStartTime;
} LSIReqEntry;


/*
 * Note that when:
 *   cmd != SCSI_QUEUE_COMMAND
 *
 * .. then the struct MSG_SCSI_IO_REQUEST contained within mfaData has
 * only TargetID field initialized. Rest should not be used.
 */

typedef
#include "vmware_pack_begin.h"
struct LSICmpEntry {
   uint32   xferCount;

   uint16   iocStatus;
   uint8    scsiStatus;
   uint8    scsiState;

   uint8    ownership;
   uint8    cmd;
   uint8    senseCount;
   uint8    pad0;
   uint32   monitorActionStatus;
   PA       mfa;
   uint8    mfaData[LSI_MFA_SIZE];   // holds MSG_SCSI_IO_REQUEST
}
#include "vmware_pack_end.h"
LSICmpEntry;


static INLINE void
LSIIncRingIndex(uint32 *curPos,
                uint32 ringLength)
{
   if (*curPos < ringLength - 1) {
      (*curPos)++;
   } else {
      *curPos = 0;
   }
}


/*
 *----------------------------------------------------------------------
 *
 * LSILogicGetNextReqRingEntry --
 *
 *      Returns a pointer to entry 'curIdx' on the request ring.
 *
 * Results:
 *      A pointer to a struct LSIReqEntry.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------
 */

static INLINE LSIReqEntry *
LSILogicGetNextReqRingEntry(LSIReqEntry *e,    // IN
                            uint32 *curIdx)    // IN/OUT
{

   ASSERT(*curIdx < LSI_REQ_RING_LENGTH);

   e += *curIdx;
   LSIIncRingIndex(curIdx, LSI_REQ_RING_LENGTH);

   return e;
}


/*
 *----------------------------------------------------------------------
 *
 * LSILogicGetNextCmpRingEntry --
 *
 *      Returns a pointer to entry 'curIdx' on the cmp ring.
 *
 * Results:
 *      A pointer to a struct LSICmpEntry.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------
 */

static INLINE LSICmpEntry *
LSILogicGetNextCmpRingEntry(LSICmpEntry *e,     // IN
                            uint32 *curIdx)     // IN/OUT
{
   ASSERT(*curIdx < LSI_CMP_RING_LENGTH);

   e += *curIdx;
   LSIIncRingIndex(curIdx, LSI_CMP_RING_LENGTH);

   return e;
}


static INLINE void
LSISetReqEntryOwnership(LSIReqEntry *entry,
                        uint8 ownership)
{
   /*
    * Force writes to *entry to occur before we change the ownership of the
    * ring entry.
    */
   COMPILER_MEM_BARRIER();

   entry->ownership = ownership;
}

static INLINE void
LSISetCmpEntryOwnership(LSICmpEntry *entry,
                        uint8 ownership)
{
   /*
    * Force writes to *entry to occur before we change the ownership of the
    * ring entry.
    */
   COMPILER_MEM_BARRIER();

   entry->ownership = ownership;
}

#endif
