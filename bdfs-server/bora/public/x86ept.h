/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * x86ept.h --
 *
 *      Contains definitions for x86 extended page tables.
 */

#ifndef _X86EPT_H_
#define _X86EPT_H_

#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMMON
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_DISTRIBUTE
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"

#include "community_source.h"

#define EPTP_EMT_MASK          0x00000007
#define EPTP_EMT_SHIFT         0
#define EPTP_EMT(_eptp)        (((_eptp) & EPTP_EMT_MASK) >> EPTP_EMT_SHIFT)

#define EPTP_GAW_MASK          0x00000038
#define EPTP_GAW_SHIFT         3
#define EPTP_GAW(_eptp)        (((_eptp) & EPTP_GAW_MASK) >> EPTP_GAW_SHIFT)

#define EPTP_RSVD_MASK         0x00000fc0
#define EPTP_RSVD_SHIFT        6
#define EPTP_RSVD(_eptp)       (((_eptp) & EPTP_RSVD_MASK) >> EPTP_RSVD_SHIFT)

#define EPTP_PFN_MASK          CONST64U(0x000ffffffffff000)
#define EPTP_PFN_SHIFT         12
#define EPTP_2_PFN(_eptp)      (((_eptp) & EPTP_PFN_MASK) >> EPTP_PFN_SHIFT)
#define EPTP_2_PA(_eptp)       PPN_2_PA(EPTP_2_PFN(_eptp))

#define EPTP_RSVD2_MASK        CONST64U(0xfff0000000000000)
#define EPTP_RSVD2_SHIFT       52
#define EPTP_RSVD2(_eptp)      (((_eptp) & EPTP_RSVD2_MASK) >> EPTP_RSVD2_SHIFT)

#ifdef COMMUNITY_SOURCE_INTEL_SECRET /* { */
#define EPTP_GAW_21            0
#define EPTP_GAW_30            1
#define EPTP_GAW_39            2
#endif /* } COMMUNITY_SOURCE_INTEL_SECRET */
#define EPTP_GAW_48            3
#ifdef COMMUNITY_SOURCE_INTEL_SECRET /* { */
#define EPTP_GAW_57            4
#endif /* } COMMUNITY_SOURCE_INTEL_SECRET */

#define MAKE_EPTP(_pfn, _gaw, _mt)                                   \
                               (((uint64)(_pfn) << EPTP_PFN_SHIFT) | \
                                ((uint64)(_gaw) << EPTP_GAW_SHIFT) | \
                                ((uint64)(_mt) << EPTP_EMT_SHIFT))

#define EPTE_R                 0x00000001
#define EPTE_W                 0x00000002
#define EPTE_X                 0x00000004
#define EPTE_PROT_MASK         (EPTE_R | EPTE_W | EPTE_X)
#define EPTE_PROT_SHIFT        0

#define EPTE_EMT_MASK          0x00000038
#define EPTE_EMT_SHIFT         3
#define EPTE_EMT(_epte)        (((_epte) & EPTE_EMT_MASK) >> EPTE_EMT_SHIFT)

#define EPTE_IGMT_MASK         0x00000040
#define EPTE_IGMT_SHIFT        6
#define EPTE_IGMT(_epte)       (((_epte) & EPTE_IGMT_MASK) >> EPTE_IGMT_SHIFT)

#define EPTE_SP_MASK           0x00000080
#define EPTE_SP_SHIFT          7
#define EPTE_SP(_epte)         (((_epte) & EPTE_SP_MASK) >> EPTE_SP_SHIFT)

#define EPTE_AVL1_MASK         0x00000f00
#define EPTE_AVL1_SHIFT        8
#define EPTE_AVL1(_epte)       (((_epte) & EPTE_AVL1_MASK) >> EPTE_AVL1_SHIFT)

#define EPTE_PFN_MASK          CONST64U(0x000ffffffffff000)
#define EPTE_PFN_SHIFT         12
#define EPTE_2_PFN(_epte)      (((_epte) & EPTE_PFN_MASK) >> EPTE_PFN_SHIFT)
#define EPTE_2_PA(_epte)       PPN_2_PA(EPTE_2_PFN(_epte))

#define EPTE_AVL2_MASK         CONST64U(0xfff0000000000000)
#define EPTE_AVL2_SHIFT        52
#define EPTE_AVL2(_epte)       (((_epte) & EPTE_AVL2_MASK) >> EPTE_AVL2_SHIFT)

#define EPTE_PRESENT(_epte)    (((_epte) & EPTE_PROT_MASK) != 0)
#define EPTE_READABLE(_epte)   (((_epte) & EPTE_R) != 0)
#define EPTE_WRITEABLE(_epte)  (((_epte) & EPTE_W) != 0)
#define EPTE_EXECUTABLE(_epte) (((_epte) & EPTE_X) != 0)
#define EPTE_LARGEPAGE(_epte)  (((_epte) & EPTE_SP_MASK) != 0)

#define EPT_LVL_SHIFT          9
#define EPTES_PER_PAGE         (PAGE_SIZE / sizeof(VM_EPTE))
#define EPT_OFFSET_MASK        (EPTES_PER_PAGE - 1)

#define PFN_2_EPTL1OFF(_p)     ((_p) & EPT_OFFSET_MASK)
#define PFN_2_EPTL2OFF(_p)     (((_p) >> EPT_LVL_SHIFT) & EPT_OFFSET_MASK)
#define PFN_2_EPTL3OFF(_p)     (((_p) >> (2 * EPT_LVL_SHIFT)) & EPT_OFFSET_MASK)
#define PFN_2_EPTL4OFF(_p)     (((_p) >> (3 * EPT_LVL_SHIFT)) & EPT_OFFSET_MASK)
#define PFN_2_EPTL5OFF(_p)     (((_p) >> (4 * EPT_LVL_SHIFT)) & EPT_OFFSET_MASK)

#define PA_2_EPTL1OFF(_a)      PFN_2_EPTL1OFF(PA_2_PPN(_a))
#define PA_2_EPTL2OFF(_a)      PFN_2_EPTL2OFF(PA_2_PPN(_a))
#define PA_2_EPTL3OFF(_a)      PFN_2_EPTL3OFF(PA_2_PPN(_a))
#define PA_2_EPTL4OFF(_a)      PFN_2_EPTL4OFF(PA_2_PPN(_a))
#define PA_2_EPTL5OFF(_a)      PFN_2_EPTL5OFF(PA_2_PPN(_a))

/*
 * MAKE_EPTE:
 *    _a1 -- 4 bits available to software.
 *    _a2 -- 12 bits available to software.
 *    _sp -- SuperPage bit at >= L2; 1 bit available to software at L1.
 *    _mt -- Memory type at leaf; MBZ at non-leaf.
 *    _ig -- Ignore guest memory type at leaf; MBZ at non-leaf.
 *    _prot -- Protection bits (ANDed together during walk).
 */
#define MAKE_EPTE(_pfn, _a1, _a2, _sp, _mt, _ig, _prot)              \
                               (((uint64)(_a2) << EPTE_AVL2_SHIFT) | \
                                ((uint64)(_pfn) << EPTE_PFN_SHIFT) | \
                                ((uint64)(_a1) << EPTE_AVL1_SHIFT) | \
                                ((uint64)(_sp) << EPTE_SP_SHIFT)   | \
                                ((uint64)(_ig) << EPTE_IGMT_SHIFT) | \
                                ((uint64)(_mt) << EPTE_EMT_SHIFT)  | \
                                ((uint64)(_prot) << EPTE_PROT_SHIFT))
                                
#endif /* _X86EPT_H_ */
