/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * vmsafe_call_defs.h --
 *
 *      Definitions for XSA <-> VMX communication in VM CPU and memory
 *      inspection.
 */

#ifndef _VMSAFE_CALL_DEFS_H_
#define _VMSAFE_CALL_DEFS_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"

#include "vmsafe_defs.h"
#include "x86_basic_defs.h"
#include "vmci_defs.h" /* for VMCIId */

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof(x[0]))
#endif

#define VMSAFE_MAKE_VERSION(major, minor) \
               (((uint32)(major) << 16) | ((uint32)(minor) & 0xffff))

#define VMSAFE_VERSION_MAJOR(version)   ((uint32)(version) >> 16)
#define VMSAFE_VERSION_MINOR(version)   ((uint32)(version) & 0xffff)

#define VMSAFE_API_VERSION_MAJOR        1
#define VMSAFE_API_VERSION_MINOR        2
#define VMSAFE_API_VERSION                                                 \
   VMSAFE_MAKE_VERSION(VMSAFE_API_VERSION_MAJOR, VMSAFE_API_VERSION_MINOR)

#define VMSAFE_XSA_MSG_VERSION_MAJOR    1
#define VMSAFE_XSA_MSG_VERSION_MINOR    2
#define VMSAFE_XSA_MSG_VERSION                                             \
   VMSAFE_MAKE_VERSION(VMSAFE_XSA_MSG_VERSION_MAJOR,                       \
                       VMSAFE_XSA_MSG_VERSION_MINOR)

#define VMSAFE_CPUSTATE_INVALID_CPUID   (1ul << 0)
#define VMSAFE_CPUSTATE_NOT_UPTODATE    (1ul << 1)
#define VMSAFE_CPUSTATE_VCPU_IS_BLOCKED (1ul << 2)
#define VMSAFE_CPUSTATE_IMMUTABLE       (1ul << 3)

#define VMSAFE_TRANSLATE_ADDR_LA_2_PA   0

#define VMSAFE_NULL_CONTEXT             0

#define VMSAFE_VCPUID_INVALID           (~0U)

#define VMSAFE_VC_S_SELECTOR(vc,s) ((vc)->S[s].sel)
#define VMSAFE_VC_S_ATTRIB(vc,s)   ((vc)->S[s].attrib)
#define VMSAFE_VC_S_LIMIT(vc,s)    ((vc)->S[s].limit)
#define VMSAFE_VC_S_BASE(vc,s)     ((vc)->S[s].base)

#define VMSAFE_PROTECTED_MODE(cpuState)                                  \
               (((cpuState)->regs[VMSAFE_REG_CR0] & CR0_PE) != 0)
#define VMSAFE_REAL_MODE(cpuState)    (!VMSAFE_PROTECTED_MODE(cpuState))
#define VMSAFE_V8086_MODE(cpuState)                                      \
               (VMSAFE_PROTECTED_MODE(cpuState) &&                       \
                ((cpuState)->regs[VMSAFE_REG_EFLAGS] & EFLAGS_VM) != 0)


/*
 * VMsafe XSA <-> VMX message types.
 */
typedef enum VMsafeXsaMsgId {
   /* Requests from XSA to VMX. */
   /* 1.0 */
   VMSAFE_XSA_REQUEST_VM_INFO = 5000,
   VMSAFE_XSA_REQUEST_GET_CPU_STATE,
   VMSAFE_XSA_REQUEST_SET_CPU_STATE,
   VMSAFE_XSA_REQUEST_INSTALL_PHYSICAL_PAGE_TRACE,
   VMSAFE_XSA_REQUEST_REMOVE_PHYSICAL_PAGE_TRACE,
   VMSAFE_XSA_REQUEST_CONTINUE,
   VMSAFE_XSA_REQUEST_TRANSLATE_ADDR,
   VMSAFE_XSA_REQUEST_READ_PHYSICAL_PAGE,
   VMSAFE_XSA_REQUEST_WRITE_PHYSICAL_PAGE,
   VMSAFE_XSA_REQUEST_SET_PERIODIC_TIMER,
   VMSAFE_XSA_REQUEST_GET_VMCIID,
   /* 1.1 */
   VMSAFE_XSA_REQUEST_SET_MSG_VERSION,
   VMSAFE_XSA_REQUEST_DETACH,
   VMSAFE_XSA_REQUEST_READ_LINEAR_PAGE,
   VMSAFE_XSA_REQUEST_WRITE_LINEAR_PAGE,
   VMSAFE_XSA_REQUEST_PAUSE_VM,
   VMSAFE_XSA_REQUEST_TRACK_EXEC_ON_PAGE,
   VMSAFE_XSA_REQUEST_STOP_TRACK_EXEC_ON_PAGE,
   VMSAFE_XSA_REQUEST_GET_PAGE_EXEC_MAP,
   VMSAFE_XSA_REQUEST_GET_ALL_TRACK_PAGES,
   VMSAFE_XSA_REQUEST_GET_ALL_CAPABILITIES,
   /* 1.2 */
   VMSAFE_XSA_REQUEST_GET_VC_UUID,

   /* Events from VMX to XSA. */
   /* 1.0 */
   VMSAFE_XSA_EVENT_POWERON = 25000,
   VMSAFE_XSA_EVENT_POWEROFF,
   VMSAFE_XSA_EVENT_CPU_START,
   VMSAFE_XSA_EVENT_PHYSICAL_PAGE_ACCESS,
   VMSAFE_XSA_EVENT_PERIODIC_TIMER,

   /* Replies from VMX to XSA. */
   /* 1.0 */
   VMSAFE_XSA_REPLY_VM_INFO = 45000,
   VMSAFE_XSA_REPLY_GET_CPU_STATE,
   VMSAFE_XSA_REPLY_TRANSLATE_ADDR,
   VMSAFE_XSA_REPLY_READ_PHYSICAL_PAGE,
   VMSAFE_XSA_REPLY_WRITE_PHYSICAL_PAGE,
   VMSAFE_XSA_REPLY_GET_VMCIID,
   /* 1.1 */
   VMSAFE_XSA_REPLY_SET_MSG_VERSION,
   VMSAFE_XSA_REPLY_READ_LINEAR_PAGE,
   VMSAFE_XSA_REPLY_WRITE_LINEAR_PAGE,
   VMSAFE_XSA_REPLY_PAUSE_VM,
   VMSAFE_XSA_REPLY_GET_PAGE_EXEC_MAP,
   VMSAFE_XSA_REPLY_GET_ALL_TRACK_PAGES,
   VMSAFE_XSA_REPLY_GET_ALL_CAPABILITIES,
   /* 1.2 */
   VMSAFE_XSA_REPLY_GET_VC_UUID,
} VMsafeXsaMsgID;


/* Capabilities. */

typedef enum VMsafeCapabilityID {
   /* 1.1 */
   VMSAFE_CAPABILITY_MAX_TRACK_PAGES             = 1,
   /* 1.2 */
   VMSAFE_CAPABILITY_MANIFEST                    = 2,
} VMsafeCapabilityId;

#define  VMSAFE_MANIFEST_GET_VC_UUID_SHIFT         1
#define  VMSAFE_MANIFEST_GET_VC_UUID               \
   (1ULL << VMSAFE_MANIFEST_GET_VC_UUID_SHIFT)

typedef
#include "vmware_pack_begin.h"
struct VMsafeCapability {
   uint64  capId;
   uint64  capVal;
}
#include "vmware_pack_end.h"
VMsafeCapability;


/*
 * Registers that we plan to support in VMsafeCpuState later.
 *
 * For backwards-compatibility, (VMSAFE_NUM_REGS + VMSAFE_NUM_RESERVED_REGS)
 * has to remain constant to keep VMsafeCpuState unchanged.
 */
typedef enum VMsafeReservedRegisterName {
   VMSAFE_RESERVED_REG_DR0 = 0,
   VMSAFE_RESERVED_REG_DR1,
   VMSAFE_RESERVED_REG_DR2,
   VMSAFE_RESERVED_REG_DR3,
   VMSAFE_RESERVED_REG_DR6,
   VMSAFE_RESERVED_REG_DR7,
   VMSAFE_RESERVED_REG_SMBASE,
   VMSAFE_RESERVED_REG_TSC,
   VMSAFE_RESERVED_REG_TSC_AUX,
   VMSAFE_RESERVED_REG_APIC_BASE,

   VMSAFE_NUM_RESERVED_REGS
} VMsafeReservedRegisterName;

typedef
#include "vmware_pack_begin.h"
struct VMsafeCpuState {
   VMsafeCpuId          cpuid;
   uint8                archType;
   uint8                stateFlags;
   VMsafeRegisterValue  regs[VMSAFE_NUM_REGS + VMSAFE_NUM_RESERVED_REGS];
   VMsafeSegmentState   S[VMSAFE_NUM_SEGS];
   VMsafeDTR            GDTR;
   VMsafeDTR            IDTR;
   uint8                CPL;
   uint8                inSMM;
   uint8                paraMode;
}
#include "vmware_pack_end.h"
VMsafeCpuState;

typedef uint32 VMsafeVersion;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaPowerOnEvent {
   VMsafeVersion version;
}
#include "vmware_pack_end.h"
VMsafeXsaPowerOnEvent;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaPhysPageTraceRequest {
   VMsafePageAccessType  accessType;
   VMsafePhysicalAddress startAddr;
   VMsafePhysicalAddress endAddr;
}
#include "vmware_pack_end.h"
VMsafeXsaPhysPageTraceRequest;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaPhysPageAccessEvent {
   VMsafeCpuId           cpuid;
   VMsafePageAccessType  accessType;
   VMsafePhysicalAddress pAddr;
   uint32                len;
} 
#include "vmware_pack_end.h"
VMsafeXsaPhysPageAccessEvent;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaCopyPhysPageInfo {
   VMsafePhysicalAddress pageAddr;
   int16                 status;
   uint8                 pageContents[0];
}
#include "vmware_pack_end.h"
VMsafeXsaCopyPhysPageInfo;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaCopyLinearPageInfo {
   VMsafeCpuId              cpuid;   // VCPU on which to translate addr.
   VMsafeAddressTranslation aTrans;  // Addr info of the linear page to access
   int16                    status;  // Query status set by VMX.
   uint8                    pageContents[0]; // Page content on wire.
}
#include "vmware_pack_end.h"
VMsafeXsaCopyLinearPageInfo;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaTranslateAddrInfo {
   VMsafeCpuId              cpuid;
   uint8                    transType;
   VMsafeAddressTranslation aTrans;
}
#include "vmware_pack_end.h"
VMsafeXsaTranslateAddrInfo;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaPeriodicTimerInfo {
   uint32  interval;
}
#include "vmware_pack_end.h"
VMsafeXsaPeriodicTimerInfo;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaVersionInfo {
   VMsafeVersion version;
   int16         status;
}
#include "vmware_pack_end.h"
VMsafeXsaVersionInfo;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaPauseVmInfo {
   VMsafeCpuId  requestCpu;
   int16        status;
}
#include "vmware_pack_end.h"
VMsafeXsaPauseVmInfo;

typedef
#include "vmware_pack_begin.h"
struct VMsafeTrackPhysPageInfo {
   PPN     trackPPN;
   uint32  maxHits;
   uint32  hits;
   int16   status;
}
#include "vmware_pack_end.h"
VMsafeTrackPhysPageInfo;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaAllTrackPagesInfo {
   uint32  nrPages;
   int16   status;
   int16   _pad;
   PPN     trackPPNs[0];
}
#include "vmware_pack_end.h"
VMsafeXsaAllTrackPagesInfo;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaCapabilityInfo {
   uint32           nrEntries;
   int16            status;
   int16            _pad;
   VMsafeCapability capabilities[0];
}
#include "vmware_pack_end.h"
VMsafeXsaCapabilityInfo;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaVcUuidInfo {
   uint8  vcUuid[VMSAFE_UUID_SIZE];
   int16  status;
   int16  _pad;
}
#include "vmware_pack_end.h"
VMsafeXsaVcUuidInfo;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaEmptyMsgData { uint8 dummy[0]; }
#include "vmware_pack_end.h"
VMsafeXsaEmptyMsgData;

typedef
#include "vmware_pack_begin.h"
struct VMsafeXsaMsg {
   uint16 type;
   uint64 context;
   union {
      VMsafeXsaEmptyMsgData            emptyMessage;
      VMsafeCpuId                      cpuId;
      VMsafeVmInfo                     vmInfo;
      VMsafeCpuState                   cpuState;
      VMsafeXsaPhysPageTraceRequest    physPageTrace;
      VMsafeXsaTranslateAddrInfo       transAddr;
      VMsafeXsaCopyPhysPageInfo        copyPhysPage;
      VMsafeXsaCopyLinearPageInfo      copyLinearPage;
      VMsafeXsaPeriodicTimerInfo       periodicTimer;
      VMsafeXsaPowerOnEvent            powerOn;
      VMsafeXsaPhysPageAccessEvent     physPageAccess;
      VMsafeXsaVersionInfo             versionInfo;
      VMCIId                           vmciId;
      VMsafeXsaPauseVmInfo             pauseVm;
      VMsafeTrackPhysPageInfo          trackPhysPage;
      VMsafeXsaAllTrackPagesInfo       allTrackPages;
      VMsafeXsaCapabilityInfo          capabilityInfo;
      VMsafeXsaVcUuidInfo              vcUuidInfo;
   };
}
#include "vmware_pack_end.h"
VMsafeXsaMsg;

#endif  /* _VMSAFE_CALL_DEFS_H_ */

