/* **********************************************************
 * Copyright 2009 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * pcivga_public.h --
 *
 *      PCI VGA resource access support - generic constant definitions.
 */

#ifndef _PCIVGA_PUBLIC_H_
#define _PCIVGA_PUBLIC_H_

#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_VMX

#define INCLUDE_ALLOW_VMCORE

#include "includeCheck.h"

#include "vmcore_types.h"

/*
 * VGA resource access types
 */
#define PCI_VGA_MEM_ACCESS (ACCESS_MODE_MASK + 1)
#define PCI_VGA_IO_ACCESS  ((ACCESS_MODE_MASK + 1) << 1)

/*
 * No idempotent VGA resource access (IO or MMIO) can be longer than this:
 */
#define PCI_VGA_ACCESS_MAX_LEN  8

#define PCI_VGA_IO_BASE		0x3c0
#define PCI_VGA_IO_LEN          0x20
#define PCI_VGA_MEM_BASE        0xa0000
#define PCI_VGA_MEM_LEN		0x20000


#endif // _PCIVGA_PUBLIC_H
