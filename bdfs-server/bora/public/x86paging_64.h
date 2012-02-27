/* **********************************************************
 * Copyright 1998-2010 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * x86paging_64.h --
 *
 *      Contains definitions for the x86 page table layout specific to
 *      long mode.
 */

#ifndef _X86PAGING_64_H_
#define _X86PAGING_64_H_

#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMMON
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_DISTRIBUTE
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"

#include "vm_basic_types.h"

#define LM_PTE_PFN_MASK      CONST64U(0xffffffffff000)
#define LM_PTE_PFN_SHIFT     12
#define LM_PTE_2_PFN(_pte)   (((_pte) & LM_PTE_PFN_MASK) >> LM_PTE_PFN_SHIFT)

#define LM_PDE_PFN_MASK      0xfffffffe00000LL

#define L1ES_PER_PGTBL       (PAGE_SIZE/sizeof(VM_L1E))

#define LM_2M_PAGE_SIZE       (L1ES_PER_PGTBL * PAGE_SIZE)
#define LM_2M_PAGE_MASK       (LM_2M_PAGE_SIZE - 1)

#define LM_L4OFF_MASK         LM_L1OFF_MASK
#define LM_L3OFF_MASK         LM_L1OFF_MASK
#define LM_L2OFF_MASK         LM_L1OFF_MASK
#define LM_L1OFF_MASK         0x1ff

#define LM_L4OFF_SHIFT       (39)
#define LM_L3OFF_SHIFT       (30)
#define LM_L2OFF_SHIFT       (21)
#define LM_L1OFF_SHIFT       (12)

#define LM_LA_2_L4OFF(_a)    (((_a) >> LM_L4OFF_SHIFT) & LM_L4OFF_MASK)
#define LM_LA_2_L3OFF(_a)    (((_a) >> LM_L3OFF_SHIFT) & LM_L3OFF_MASK)
#define LM_LA_2_L2OFF(_a)    (((_a) >> LM_L2OFF_SHIFT) & LM_L2OFF_MASK)
#define LM_LA_2_L1OFF(_a)    (((_a) >> LM_L1OFF_SHIFT) & LM_L1OFF_MASK)

#define LM_LPN_2_L4OFF(_a)   (((_a) >> (LM_L4OFF_SHIFT - LM_PTE_PFN_SHIFT)) & LM_L4OFF_MASK)
#define LM_LPN_2_L3OFF(_a)   (((_a) >> (LM_L3OFF_SHIFT - LM_PTE_PFN_SHIFT)) & LM_L3OFF_MASK)
#define LM_LPN_2_L2OFF(_a)   (((_a) >> (LM_L2OFF_SHIFT - LM_PTE_PFN_SHIFT)) & LM_L2OFF_MASK)
#define LM_LPN_2_L1OFF(_a)   (((_a) >> (LM_L1OFF_SHIFT - LM_PTE_PFN_SHIFT)) & LM_L1OFF_MASK)

/*
 * Macros for LM page table used by x86_64.
 */
#define LM_OFF_MASK       0x1ff

#define PFN_2_L4OFF(_a)   (((_a) >> 27) & LM_OFF_MASK)
#define PFN_2_L3OFF(_a)   (((_a) >> 18) & LM_OFF_MASK)
#define PFN_2_L2OFF(_a)   (((_a) >> 9) & LM_OFF_MASK)
#define PFN_2_L1OFF(_a)    ((_a) & LM_OFF_MASK)

#define LM_PTE_SHIFT          12
#define LM_AVAIL_SHIFT         9

#define LM_AVAIL_MASK         CONST64(0x7)
#define LM_FLAGS_MASK         CONST64(0x80000000000001ff)
#define LM_CR3_FLAGS_MASK     CONST64(0x18)
#define LM_L4_L3_RSVD_MASK    CONST64(0x180)

#define LM_MAKE_CR3(_mpfn, _flags) \
                   (((uint64)(_mpfn) << LM_PTE_SHIFT) | \
                   ((_flags) & LM_CR3_FLAGS_MASK))

#define LM_MAKE_PTE(_mpfn, _avail, _flags) \
                   (((uint64)(_mpfn) << LM_PTE_SHIFT) | \
                    (((_avail) & LM_AVAIL_MASK) << LM_AVAIL_SHIFT) | \
                    ((uint64)(_flags) & LM_FLAGS_MASK))

#define LM_MAKE_PDE(_pfn, _avail, _flags) LM_MAKE_PTE(_pfn, _avail, _flags)
#define LM_MAKE_L4E(_pfn, _avail, _flags) LM_MAKE_PTE(_pfn, _avail, _flags)
#define LM_MAKE_L3E(_pfn, _avail, _flags) LM_MAKE_PTE(_pfn, _avail, _flags)
#define LM_MAKE_L2E(_pfn, _avail, _flags) LM_MAKE_PTE(_pfn, _avail, _flags)
#define LM_MAKE_L1E(_pfn, _avail, _flags) LM_MAKE_PTE(_pfn, _avail, _flags)


/*
 * x86-64 architecture requires implementations supporting less than
 * full 64-bit VAs to ensure that all virtual addresses are in canonical
 * form. An address is in canonical form if the address bits from the
 * most significant implemented bit up to bit 63 are all ones or all
 * zeros. If this is not the case, the processor generates #GP/#SS. Our
 * VCPU implements 48 bits of virtual address space.
 */

#define VA64_IMPL_BITS             48
#define VA64_CANONICAL_MASK        ~((CONST64U(1) << (VA64_IMPL_BITS - 1)) - 1)
#define VA64_CANONICAL_HOLE_START   (CONST64U(1) << (VA64_IMPL_BITS - 1))
#define VA64_CANONICAL_HOLE_LEN  VA64_CANONICAL_MASK - VA64_CANONICAL_HOLE_START

#endif /* _X86PAGING_64_H_ */
