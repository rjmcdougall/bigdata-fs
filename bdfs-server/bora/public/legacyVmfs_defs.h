/* **************************************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **************************************************************************/

/*
 *  legacyVmfs_defs.h --
 *
 *      Legacy definitions for vmkernel filesystem structure
 */


#ifndef __LEGACYVMFS_DEFS_H__
#define __LEGACYVMFS_DEFS_H__

/* disk tail defines and typedef */

#define LEGACY_VMFS_TAIL_SIZE	512
#define LEGACY_VMFS_DISK_MAGIC 0x83563204
#define LEGACY_VMFS_DISK_LONG_MAGIC "This is a VMware ESX Server disk image."
#define LEGACY_VMFS_DISK_LONG_MAGIC_SIZE 40

typedef
#include "vmware_pack_begin.h"
struct LegacyVmfsTail {
   uint32 magic;
   char longMagic[LEGACY_VMFS_DISK_LONG_MAGIC_SIZE];
   uint64 fileSize;
   uint32 generation;
   uint32 cowFile;
   int toolsVersion;
   uint32 virtualHWVersion;
   char pad[LEGACY_VMFS_TAIL_SIZE - LEGACY_VMFS_DISK_LONG_MAGIC_SIZE
            - 3 * sizeof(uint32) - sizeof(uint64)
            - sizeof(int) - sizeof(uint32)];
}
#include "vmware_pack_end.h"
LegacyVmfsTail;

#endif /* __LEGACYVMFS_DEFS_H__ */
