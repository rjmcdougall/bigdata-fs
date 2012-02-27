/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * x86mce.h --
 *
 *      Architecture-defined constants for machine check exceptions.
 *      See Intel Software Developer's Manual,
 *      Volume 3A (Jun '06): Chapter 15 Machine-Check Architecture
 */

#ifndef _X86MCE_H_
#define _X86MCE_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMX

#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_VMMON
#include "includeCheck.h"


/*
 * MCE-related MSR constants
 */


/*
 * IA32_MCG_CAP Register: Global Capabilities
 * See SDM Vol 3A (Jun '09) Ch 15.3.1.1: IA32_MCG_CAP MSR
 */
// "Count field"- number of hardware unit error-reporting banks available.
#define MCG_CNT                     0xFF
// "control MSR present" flag
#define MCG_CTL_P                   (1<<8)


/*
 * IA32_MCG_STATUS Register: Global status
 * See SDM Vol 3A (Jun '09) Ch 15.3.1.2: IA32_MCG_STATUS MSR
 */
// "restart IP valid" flag
#define MCG_RIPV                    (1<<0)
// "error IP valid" flag
#define MCG_EIPV                    (1<<1)
// "machine check in progress" flag
#define MCG_MCIP                    (1<<2)


/*
 * MSR_MCi_STATUS
 * See SDM Vol 3A (Jun '09) Ch 15.3.2.2 IA32_MCi_STATUS MSRs
 */
#define MCi_STATUS_ERROR_MASK       0x0000FFFF
#define MCi_STATUS_MODEL_ERROR_MASK 0xFFFF0000
#define MCi_STATUS_OTHER_INFO_MASK  (CONST64U(0x1FFFFFF) << 32)

// "processor context corrupt" flag
#define MCi_STATUS_PCC              (CONST64U(1) << 57)
// "IA32_MCi_ADDR register valid" flag
#define MCi_STATUS_ADDRV            (CONST64U(1) << 58)
// "IA32_MCi_MISC register valid" flag
#define MCi_STATUS_MISCV            (CONST64U(1) << 59)
// "error enabled" flag
#define MCi_STATUS_EN               (CONST64U(1) << 60)
// "error uncorrected" flag
#define MCi_STATUS_UC               (CONST64U(1) << 61)
// "machine check overflow" flag
#define MCi_STATUS_OVER             (CONST64U(1) << 62)
// "IA32_MCi_STATUS register valid" flag
#define MCi_STATUS_VAL              (CONST64U(1) << 63)

//Level Encoding
#define MCi_STATUS_LL_MASK          0x003
#define MCi_STATUS_LL_L0            0x000
#define MCi_STATUS_LL_L1            0x001
#define MCi_STATUS_LL_L2            0x002
#define MCi_STATUS_LL_LG            0x003

//Transaction types
#define MCi_STATUS_TT_MASK          0x0C
#define MCi_STATUS_TT_INSTRUCTION   0x00
#define MCi_STATUS_TT_DATA          0x04
#define MCi_STATUS_TT_GENERIC       0x08

//Encoding of Request
#define MCi_STATUS_RRRR_MASK        0x0F0
#define MCi_STATUS_RRRR_GEN         0x000
#define MCi_STATUS_RRRR_RD          0x010
#define MCi_STATUS_RRRR_WR          0x020
#define MCi_STATUS_RRRR_DRD         0x030
#define MCi_STATUS_RRRR_DWR         0x040
#define MCi_STATUS_RRRR_IRD         0x050
#define MCi_STATUS_RRRR_PREFETCH    0x060
#define MCi_STATUS_RRRR_EVICT       0x070
#define MCi_STATUS_RRRR_SNOOP       0x080

//Participation type
#define MCi_STATUS_PP_MASK          0x600
#define MCi_STATUS_PP_SRC           0x000
#define MCi_STATUS_PP_RES           0x200
#define MCi_STATUS_PP_OBS           0x400
#define MCi_STATUS_PP_GEN           0x600

// Transaction timeout
#define MCi_STATUS_T_TIMEOUT        0x100

// Mem or IO encoding
#define MCi_STATUS_II_MASK          0x0C
#define MCi_STATUS_II_MEM           0x00
#define MCi_STATUS_II_RES           0x04
#define MCi_STATUS_II_IO            0x08
#define MCi_STATUS_II_OTHER         0x0C


#endif // _X86MCE_H_
