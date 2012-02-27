/* **********************************************************
 * Copyright 2008-2010 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * x86vmcb-amd.h --
 *
 *    This header file contains the layout of the SVM VMCB.
 */


#ifndef _X86VMCB_AMD_H_
#define _X86VMCB_AMD_H_

#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMMON
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_DISTRIBUTE
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"

#include "vm_basic_types.h"

/* Offsets and sizes of different areas in the VMCB */
#define SVM_VMCB_EXEC_CTL_BEGIN    0x0000

#define SVM_VMCB_EXEC_CTL_END      0x00E0
#define SVM_VMCB_STATE_AREA_BEGIN  0x0400
#define SVM_VMCB_STATE_AREA_END    0x0698
#define SVM_VMCB_SIZE              0x1000

/* Sizes of reserved areas in the VMCB */
#define SVM_VMCB_MBZ0_PAD          (0x3E - 0x14)
#define SVM_VMCB_MBZ1_PAD          (0x60 - 0x5D)
#define SVM_VMCB_MBZ2_PAD          (0xA8 - 0x98)
#define SVM_VMCB_MBZ3_PAD          (SVM_VMCB_STATE_AREA_BEGIN \
                                    - SVM_VMCB_EXEC_CTL_END)
#define SVM_VMCB_RSV0_PAD          (0xCB - 0xA0)
#define SVM_VMCB_RSV1_PAD          (0xD0 - 0xCC)
#define SVM_VMCB_RSV2_PAD          (0x148 - 0xD8)
#define SVM_VMCB_RSV3_PAD          (0x1D8 - 0x180)
#define SVM_VMCB_RSV4_PAD          (0x1F8 - 0x1E0)
#define SVM_VMCB_RSV5_PAD          (0x268 - 0x248)
#define SVM_VMCB_RSV6_PAD          (0xC00 - 0x298)

typedef struct {
   uint16 sel;
   uint16 attrib; // Not the same format as SMMSegState!
   uint32 limit;
   uint64 base;
} SVM_Segment;

typedef enum {
   SVM_VMCB_SEG_ES,
   SVM_VMCB_SEG_CS,
   SVM_VMCB_SEG_SS,
   SVM_VMCB_SEG_DS,
   SVM_VMCB_SEG_FS,
   SVM_VMCB_SEG_GS,
   SVM_VMCB_SEG_GDTR,
   SVM_VMCB_SEG_LDTR,
   SVM_VMCB_SEG_IDTR,
   SVM_VMCB_SEG_TR,
   SVM_VMCB_NUM_SEGS
} SVM_SegmentName;

/* Tables B-1 && B-2 */
typedef
#include "vmware_pack_begin.h"
struct {
   uint32 crCtl;
   uint32 drCtl;
   uint32 xcpCtl;
   uint64 execCtl;
   uint8 mbz0[SVM_VMCB_MBZ0_PAD];
   uint16 pauseCount;
   uint64 ioMapAddr;
   uint64 msrMapAddr;
   int64 tscOffset;
   uint32 asid;
   uint8 tlbCtl;
   uint8 mbz1[SVM_VMCB_MBZ1_PAD];
   uint64 vAPIC;
   uint64 intrState;
   uint64 exitCode;
   uint64 exitInfo1;
   uint64 exitInfo2;
   uint64 exitIntInfo;
   uint64 nptCtl;
   uint8 mbz2[SVM_VMCB_MBZ2_PAD];
   uint64 eventInj;
   uint64 hCr3;
   uint64 debugCtl;
   uint32 clean;
   uint32 sbz;
   uint64 nrip;
   uint8 ifetchCount;
   uint8 ifetchData[15];
   uint8 mbz3[SVM_VMCB_MBZ3_PAD];
   SVM_Segment segment[SVM_VMCB_NUM_SEGS];
   uint8 rsvd0[SVM_VMCB_RSV0_PAD];
   uint8 cpl;
   uint8 rsvd1[SVM_VMCB_RSV1_PAD];
   uint64 EFER;
   uint8 rsvd2[SVM_VMCB_RSV2_PAD];
   uint64 cr4;
   uint64 cr3;
   uint64 cr0;
   uint64 dr7;
   uint64 dr6;
   uint64 rflags;
   uint64 rip;
   uint8 rsvd3[SVM_VMCB_RSV3_PAD];
   uint64 rsp;
   uint8 rsvd4[SVM_VMCB_RSV4_PAD];
   uint64 rax;
   uint64 STAR;
   uint64 LSTAR;
   uint64 CSTAR;
   uint64 SFMASK;
   uint64 KERNELGSBASE;
   uint64 SYSENTER_CS;
   uint64 SYSENTER_ESP;
   uint64 SYSENTER_EIP;
   uint64 cr2;
   uint8 rsvd5[SVM_VMCB_RSV5_PAD];
   uint64 guestPAT;
   uint64 DEBUGCTL;
   uint64 LASTBRANCHFROMIP;
   uint64 LASTBRANCHTOIP;
   uint64 LASTINTFROMIP;
   uint64 LASTINTTOIP;
   uint8 rsvd6[SVM_VMCB_RSV6_PAD];
}
#include "vmware_pack_end.h"
VMCB;

#endif
