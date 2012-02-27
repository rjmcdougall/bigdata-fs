/* **********************************************************
 * Copyright 1998-2010 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * x86paging_32.h --
 *
 *      Contains definitions for the x86 page table layout specific to
 *      legacy mode.
 */

#ifndef _X86PAGING_32_H_
#define _X86PAGING_32_H_

#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMMON
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_DISTRIBUTE
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"

#include "vm_basic_types.h"

#define PTE_PAGE_TABLE  (PTE_P|PTE_RW|PTE_US|PTE_A|PTE_D) 

/*
 * This is usable for 4M or 2M pde's (both PAE and non-PAE). Use the PTE
 * macros for large pages.
 */ 
#define PDE_PAGE_TABLE  (PTE_P | PTE_RW | PTE_US | PTE_A) 

#define PTE_AVAIL_MASK       0xe00
#define PTE_AVAIL_SHIFT      9
#define PTE_PFN_MASK         0xfffff000
#define PTE_PFN_SHIFT        12
#define PAE_PTE_PFN_SHIFT    12
#define PTE_2_PFN(_pte)      (((_pte) & PTE_PFN_MASK) >> PTE_PFN_SHIFT)
#define PTE_AVAIL(_pte)      (((_pte) & PTE_AVAIL_MASK) >> PTE_AVAIL_SHIFT)

#define PDE_PFN_MASK         0xffc00000
#define PAE_PDE_LARGE_PFN_MASK     0xfffe00000LL

/* Use these only for 4M or 2M pde's, not the 4K ones. */

#define NUM_PAE_PDIRS        4
#define PDES_PER_PDIR        (PAGE_SIZE/sizeof(VM_PDE))
#define PTES_PER_PDIR        PDES_PER_PDIR
#define PAE_PDES_PER_PDIR    (PAGE_SIZE/sizeof(VM_PAE_PDE))
#define PTES_PER_PGTBL       (PAGE_SIZE/sizeof(VM_PTE))
#define PAE_PTES_PER_PGTBL   (PAGE_SIZE/sizeof(VM_PAE_PTE))

#define NONPAE_LARGE_PAGE      (PDES_PER_PDIR     * PAGE_SIZE)
#define NONPAE_LARGE_PAGE_MASK (NONPAE_LARGE_PAGE - 1)

#define PGOFF_MASK            0x3ff
#define PAE_PGOFF_MASK        0x1ff
#define PDOFF_MASK            0x3ff
#define PAE_PDOFF_MASK        0x1ff
#define PDPTOFF_MASK          0x3
#define PAE_RANGE_MASK        0x7ff

#define PDE_4M_RSVD_MASK      (1 << 21)
#define WIDE_PDE_2M_RSVD_MASK 0x1fe000

#define PFN_2_PDPTOFF(_a)     (((_a) >> 18) & PDPTOFF_MASK)
#define PFN_2_PDOFF(_a)       (((_a) >> 10) & PDOFF_MASK)
#define PAE_PFN_2_PDOFF(_a)   (((_a) >> 9) & PAE_PDOFF_MASK)
#define PFN_2_PGOFF(_a)       ((_a) & PGOFF_MASK)
#define PAE_PFN_2_PGOFF(_a)   ((_a) & PAE_PGOFF_MASK)
#define PFN_2_RANGE(_pfn)     PFN_2_PDOFF(_pfn)
#define PAE_PFN_2_RANGE(_pfn) (((_pfn) >> 9) & PAE_RANGE_MASK)

#define RANGE_2_LA(_r)        ((_r) << 22)
#define PAE_RANGE_2_LA(_r)    ((_r) << 21)
#define RANGE_2_PDPTOFF(_r)   (((_r) >> 9) & 0x3)
#define RANGE_2_PDOFF(_r)     ((_r))
#define PAE_RANGE_2_PDOFF(_r) ((_r) & 0x1ff)

#define LA_2_PDPTOFF(_a)      (((_a) >> 30) & PDPTOFF_MASK)
#define LA_2_PDOFF(_a)        (((_a) >> 22) & PDOFF_MASK)
#define PAE_LA_2_PDOFF(_a)    (((_a) >> 21) & PAE_PDOFF_MASK)
#define LA_2_PGOFF(_a)        (PFN_2_PGOFF(VA_2_VPN(_a)))
#define PAE_LA_2_PGOFF(_a)    (PAE_PFN_2_PGOFF(VA_2_VPN(_a)))
#define LA_2_RANGE(_a)        LA_2_PDOFF((_a))
#define PAE_LA_2_RANGE(_a)    (((_a) >> 21) & PAE_RANGE_MASK)
#define PAE_LA_2_PDPTOFF(_a)  (((_a) >> 30) & 0x3)

/* This following macro only work for flat model were VA==LA */
#define VA_2_PDOFF(_a)        ((_a) >> 22)
#define VA_2_PGOFF(_a)        (PFN_2_PGOFF(VA_2_VPN(_a)))

#define PTE_2_PA(_a)          (PPN_2_PA(PTE_2_PFN(_a)))

#define PDE_FLAGS(_pde)       ((_pde) & 0xfff)  
#define PAE_PDE_FLAGS(_pde)   ((_pde) & 0xfff)  
#define PAE_PDPTE_FLAGS_MASK  CONST64(0x80000000000001ff)

#define PDPTR_MBZ_MASK        CONST64(0x1e6)

/* 
 * XXX These definitions are misleading.  MAKE_PTE and MAKE_PDE won't work
 * for PAE with MPNs representing addresses with more than 32 bits.  MAKE_PDPTE
 * will.
 */
#define MAKE_PTE(_mpfn, _avail, _flags) \
                        (((_mpfn) << PTE_PFN_SHIFT) \
                         | (((_avail) << PTE_AVAIL_SHIFT) & PTE_AVAIL_MASK) \
                         | (_flags))
#define MAKE_PDE(_mpfn, _avail, _flags) MAKE_PTE(_mpfn, _avail, _flags)
#define MAKE_PDPTE(_mpfn, _avail, _flags)                               \
                   (((uint64)(_mpfn) << PAE_PTE_PFN_SHIFT) |            \
                    (((_avail) << PTE_AVAIL_SHIFT) & PTE_AVAIL_MASK) |  \
                    ((uint64)(_flags) & PAE_PDPTE_FLAGS_MASK))
#define PDPTE_FLAGS (PTE_P)

#endif /* _X86PAGING_32_H_ */
