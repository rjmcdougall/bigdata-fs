/* **********************************************************
 * Copyright 2010 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * pagelist.h -- 
 *
 *      Definitions of constants/structs used in communicating 
 *	page info. between VMKernel/VMMon and VMM.
 */

#ifndef	_PAGELIST_H
#define	_PAGELIST_H

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_VMMON
#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_MODULE
#include "includeCheck.h"

#include "vm_assert.h"

/*
 * PageList is used for communicating sets of BPNs/MPNs between the monitor
 * and platform.  The most common use is for passing sets of pages to be 
 * shared, remapped, or swapped.
 *
 * The upper two bits of each (tagged) BPN are used to encode specific state 
 * about each page:
 *
 *     bit 31: the entry has been voided/rejected
 *     bit 30: status bit (available for use by each service)
 *
 * The page-list structure is sized so that it fits in a 4KB page.
 */

#define PAGELIST_MAX     (PAGE_SIZE / (sizeof(BPN) + sizeof(MPN)))
#define PAGELIST_VOID    (1 << 31)
#define PAGELIST_MARK    (1 << 30)

typedef struct PageList {
   BPN bpnList[PAGELIST_MAX];
   MPN mpnList[PAGELIST_MAX];
} PageList;

MY_ASSERTS(PAGELISTDEFS, 
           ASSERT_ON_COMPILE(sizeof(PageList) <= PAGE_SIZE);)

static INLINE BPN
PageList_TagBPN(BPN bpn, unsigned mask) 
{
   ASSERT((mask & ~(PAGELIST_VOID | PAGELIST_MARK)) == 0);
   return bpn | mask;
}

static INLINE BPN
PageList_UntagBPN(BPN taggedBPN, unsigned mask)
{
   ASSERT((mask & ~(PAGELIST_VOID | PAGELIST_MARK)) == 0);
   return taggedBPN & ~mask;
}

static INLINE BPN
PageList_BPN(BPN taggedBPN)
{
   return PageList_UntagBPN(taggedBPN, PAGELIST_VOID | PAGELIST_MARK);
}

static INLINE unsigned
PageList_Tag(BPN taggedBPN)
{
   return taggedBPN & (PAGELIST_VOID | PAGELIST_MARK);
}

static INLINE Bool
PageList_IsVoid(BPN taggedBPN)
{
   return (taggedBPN & PAGELIST_VOID) != 0;
}

static INLINE Bool
PageList_IsMarked(BPN taggedBPN)
{
   return PageList_Tag(taggedBPN) == PAGELIST_MARK;
}

#endif
