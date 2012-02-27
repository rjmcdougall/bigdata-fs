/* ************************************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * ************************************************************************/

/*
 * vmdebug_backdoor_def.h --
 *
 *      Define backdoor interface between the VMDebug driver
 *      and the debugStub.
 */

#ifndef _VMDEBUG_BACKDOOR_DEF_H_
#define _VMDEBUG_BACKDOOR_DEF_H_

#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_MODULE
#include "includeCheck.h"

#include "vm_basic_types.h"


/*
 * Constants
 */

/* Backdoor command numbers */
#define VMDEBUG_BKDR_CHECK_VERSION   0
#define VMDEBUG_BKDR_INIT_SHAREDMEM  1
#define VMDEBUG_BKDR_INIT_BREAKPOINT 2
#define VMDEBUG_BKDR_INIT_PROCLIST   3
#define VMDEBUG_BKDR_CLEAR_STATE     4
#define VMDEBUG_BKDR_READ_MEMORY     5
#define VMDEBUG_BKDR_INIT_HIGH_USERADDR 6
#define VMDEBUG_BKDR_ADDR_NTDLL      7
#define VMDEBUG_BKDR_ADDR_KERNEL32   8
/*
 * Pass the minimum timer resolution config from vmx to a Windows
 * guest. This is used to limit the clock interrupt frequency for
 * power efficiency in CVP.
 */
#define VMDEBUG_BKDR_SET_MINTIMER    9

/* Return codes */
#define VMDEBUG_SUCCESS              0
#define VMDEBUG_FAILURE              1
/*
 * We currently return VMDEBUG_FAILURE to most of our backdoor calls
 * when replaying a recording on WS without WinStub built. We should
 * return the same value when recording it on WS with WinStub, even
 * if it does not fail.
 */
#define VMDEBUG_INGORE_RET           VMDEBUG_FAILURE
#define VMDEBUG_VERSION_MISMATCH     2

/* Memory page-in result */
#define VMDEBUG_PAGEIN_SUCCESS       0
#define VMDEBUG_PAGEIN_ERROR         1

/* Maximum timer period, in microsecond */
#define VMDEBUG_MAX_TIMEPERIOD       15625

/*
 * Default minimum time period for CVP, in microsecond.
 * If setting to 8ms, the guest clock interrupt frequency
 * is no more than 64HZ; if setting to 4ms, it is no
 * more than 256HZ.
 */
#define VMDEBUG_MIN_TIMEPERIOD        8000


/*
 * Current version of VMDebug driver/WinStub interface. Should 
 * increase whenever the interface changes.
 */
#define VMDEBUG_VERSION              19
#define VMDEBUG_INVALID_VERSION      (uint32)(-1)

/*
 * To ensure compatibility between vmdebug driver and debugStub,
 * vmdebug driver can provide some capability specification, which
 * is then verified by the debugStub. Vmdebug driver sends a 32-bit
 * value to the debugStub containing a capability bitmap. The
 * format is as follows:
 *
 * Least significant byte: Epoch number/length of capability fields in bitmap;
 * Next three bytes (24 bits): Capability bitmap.
 * (See Nick Neely's compatibility notes for details)
 *
 * Currently we have no fine-grained capability, so we simply use an
 * 8-bit version number in the capability bitmap.
 */

#define VMDEBUG_CAP_BITMAP_LEN       8


/*
 * Version-specific offsets in Windows ETHREAD structure.
 */

typedef struct EThreadOffsets {
   uint32 threadList;         // Offset to ThreadList pointer in ETHREAD struct
   uint32 threadId;           // Offset to Thread Id from Thread List 
   uint32 threadAddress;      // Offset to Thread Address from Thread List 
   uint32 threadTebAddress;   // Offset to Thread Teb from Thread List 
} EThreadOffsets;

/*
 * Memory request packet to the vmdebug driver.
 */

typedef
#include "vmware_pack_begin.h"
struct MemReqPacket {
   uint64 process;            // a pointer to the attached process
   uint64 address;            // address of paged-out memory to read
   uint32 size;               // number of bytes to read
   int32  status;             // NTSTATUS of the read request 
}
#include "vmware_pack_end.h"
MemReqPacket;

/*
 * Shared data between WinStub and vmdebug driver. WinStub passes
 * data to vmdebug by writing to the shared memory.
 */

typedef struct VMDebugSharedData {
   Bool active;               // The vmdebug's activation flag.
   Bool offsValid;            // Whether offsets have been set by WinStub.
   uint8 pad[2];              // Pad bytes.
   EThreadOffsets winOffs;    // Offsets used by the vmdebug driver.
   MemReqPacket memReq;       // Memory request packet for paged-out memory. 
} VMDebugSharedData;

/*
 * VMDebugNtdllAddr is used by vmdebug driver to pass a few function
 * addresses in ntdll.dll.
 */

typedef struct VMDebugNtdllAddr {
   uint64 KiUserExceptionDispatcher;
   uint64 RtlRaiseException;
   uint64 DbgBreakPoint;
   uint64 NtUnmapViewOfSection;
} VMDebugNtdllAddr;


#endif  /* _VMDEBUG_BACKDOOR_DEF_H_ */
