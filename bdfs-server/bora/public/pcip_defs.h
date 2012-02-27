/* **********************************************************
 * Copyright 2009 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * pcip_defs.h --
 *
 *      PCI passthru definitions shared by the vmx, monitor, vmkernel, and
 *      vmmon. Not all PCI passthru definitions are found here: the shared
 *      bits mainly pertain to interrupt proxying.
 */

#ifndef _PCIP_DEFS_H
#define _PCIP_DEFS_H

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_VMMON
#include "includeCheck.h"

#include "monitorAction_exported.h"

#define MAX_INTERRUPT_VECTORS          256
#define PCIP_MAX_MSIX_VECTORS          32
#define PCIP_VALID_VECTOR_MASK         ((CONST64U(1) << \
 				       (PCIP_MAX_MSIX_VECTORS + 2)) - 1)

typedef enum PCIPassthruVectorIndex {
   PCIP_INDEX_IOAPIC,
   PCIP_INDEX_MSI,
   PCIP_INDEX_MSIXOFF,
   PCIP_INDEX_INVALID = PCIP_INDEX_MSIXOFF + PCIP_MAX_MSIX_VECTORS,
} PCIPassthruVectorIndex;

typedef enum PCIPassthru_IntrType {
   PCIPASSTHRU_INTR_NONE   = 0x00,
   PCIPASSTHRU_INTR_IOAPIC = 0x01,
   PCIPASSTHRU_INTR_MSI    = 0x02,
   PCIPASSTHRU_INTR_MSIX   = 0x04,
} PCIPassthru_IntrType;

typedef struct FPTIntrProxyInfo {
   uint32            adapterIndex;
   uint32            vectorIndex;
   MonitorIdemAction actionID;
   uint32 _pad0;

   /*
    * These addresses are only needed for hosted platforms, where our kernel
    * modules lack a SharedArea API.
    */
#ifndef VMX86_SERVER
   VA64              notifyUVA;
   VA64              vectorIndexUVA;
#endif
} FPTIntrProxyInfo;

typedef struct UPTIntrProxyInfo {
   uint32            adapterIndex;
   MonitorIdemAction actionID;
} UPTIntrProxyInfo;

typedef union PCIPassthru_IntrProxyInfo {
   FPTIntrProxyInfo fpt;
   UPTIntrProxyInfo upt;
} PCIPassthru_IntrProxyInfo;


#endif // _PCIP_DEFS_H
