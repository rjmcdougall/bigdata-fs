/* ************************************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * ************************************************************************/

/*
 * pvfs_defs.h
 *
 *    This file is included from the VSCSI filter (bora/modules/vmkernel/pvfs)
 *    and the guest drivers (bora-vmsoft/pvfs).
 */

#ifndef __PVFS_DEFS_H__
#define __PVFS_DEFS_H__

#include "vm_basic_types.h"
#include "vm_assert.h"

/*
 * The max file path name length that can be passed by any guest 
 * has been to set to be 64K.
 */
#define PVFS_PATH_LEN (64*1024)

/*
 * Open flags passed by the guest
 */
 
#define PVFS_OPEN_FILE_READ   0x01
#define PVFS_OPEN_FILE_WRITE  0x02
#define PVFS_OPEN_FILE_CREATE 0x04

/*
 * PVFS CDB Commands 
 */

typedef enum PvfsSCSICmd {
   SCSI_CMD_PVFS_IS_PVFS_ENABLED = 0xd1,  // 0xd1
   SCSI_CMD_PVFS_INIT_PVFS,               // 0xd2
   SCSI_CMD_PVFS_OPEN_FILE,               // 0xd3
   SCSI_CMD_PVFS_CLOSE_FILE,              // 0xd4
   SCSI_CMD_PVFS_READ_FILE,               // 0xd5
   SCSI_CMD_PVFS_WRITE_FILE,              // 0xd6
   SCSI_CMD_PVFS_DELETE_FILE,             // 0xd7
   SCSI_CMD_PVFS_RENAME_FILE,             // 0xd8
   SCSI_CMD_PVFS_LINK_FILE,               // 0xd9
} PvfsSCSICmd;

/* 
 * The vendor specific SCSI CDBs that the host and the guest used to communicate
 */

/*
 * Init CDB shared between Pvfs guest and host.
 * This CDB is populated as follows:
 * command - SCSI_CMD_PVFS_INIT_PVFS
 */
typedef 
#include "vmware_pack_begin.h"
struct PvfsInitPvfsCDB {
   uint8 command;        // SCSI Command - 1 
}
#include "vmware_pack_end.h"
PvfsInitPvfsCDB;
 
/*
 * Open CDB shared between Pvfs guest and host.
 * This CDB is populated as follows:
 * command - SCSI_CMD_PVFS_OPEN_FILE
 * flags - Open flags
 * nameLen - The length of the guest filename to be read from the data buffer.
 * vfd - VFD to be used for this open request
 * Note: The data buffer contains the filename to be opened with the trailing 
 *       NULL character. The nameLen will not count the trailing NULL
 */
typedef 
#include "vmware_pack_begin.h"
struct PvfsOpenFileCDB {
   uint8 command;        // SCSI Command - 1 
   uint8 flags;          // Open flags for this open operation. - 1 2
   uint16 nameLen;       // Length to read from the data payload. - 2 4
   uint64 vfd;           // 64 bit vfd allocated by the guest. - 8 12
}
#include "vmware_pack_end.h"
PvfsOpenFileCDB;

/*
 * Read/ Write CDB shared between Pvfs guest and host.
 * This CDB is populated as follows:
 * command - SCSI_CMD_PVFS_READ_FILE, SCSI_CMD_PVFS_WRITE_FILE
 * vfd - VFD of the guest file
 * vsn - The virtual sector number inside the file where the I/O needs to be
 *       issued.
 * Note: The data pages (SG_Array contains the actual data to be issued. Also 
 *       the size of the I/O is determined by the size of the SG_Array 
 *       implicitly.
 */

typedef 
#include "vmware_pack_begin.h"
struct PvfsRWFileCDB {
   uint8 command;           // SCSI Command - 1
   uint64 vfd;              // The vfd to operate on - 8 9
   uint32 vsn;              // Virtual sector number - 4 13
} 
#include "vmware_pack_end.h"
PvfsRWFileCDB;

/*
 * Close CDB shared between Pvfs guest and host.
 * This CDB is populated as follows:
 * command - SCSI_CMD_PVFS_CLOSE_FILE
 * vfd - VFD of the guest file
 * delete - set if the file needs to be deleted after closing it
 */

typedef 
#include "vmware_pack_begin.h"
struct PvfsCloseFileCDB {
   uint8 command;         // SCSI Command - 1
   uint64 vfd;            // The vfd to operate on - 8 9
   uint8 delete;          // Close on Delete flag - 1 10
} 
#include "vmware_pack_end.h"
PvfsCloseFileCDB;

/*
 * Delete CDB shared between Pvfs guest and host.
 * This CDB is populated as follows:
 * command - SCSI_CMD_PVFS_DELETE_FILE
 * vfd - VFD of the guest file
 */

typedef 
#include "vmware_pack_begin.h"
struct PvfsDeleteFileCDB {
   uint8 command;         // SCSI Command - 1
   uint64 vfd;            // The vfd to operate on - 8 9
} 
#include "vmware_pack_end.h"
PvfsDeleteFileCDB;

/* 
 * Protocol structures for handling rename
 */
#define RENAME_TARGET_FILE      0x01
#define RENAME_TARGET_DIRECTORY 0x02

/*
 * Rename CDB shared between Pvfs guest and host.
 * This CDB is populated as follows:
 * command - SCSI_CMD_PVFS_RENAME_FILE
 * targetType - RENAME_TARGET_FILE, RENAME_TARGET_DIRECTORY
 * oldNameLen - Length of old filename without the trailing NULL
 * newNameLen - Length of new filename without the trailing NULL
 * vfd - VFD of the guest file
 * The data buffer contains the files in this format 
 * thisIsTheOldName\0andthisisthenewname\0. oldNameLen & newNameLen do not 
 * count the \0 and this case contain 16 each.
 */
typedef 
#include "vmware_pack_begin.h"
struct PvfsRenameFileCDB {
   uint8 command;         // SCSI command - 1
   uint8 targetType;      // Type of the dest file. (Dir/Stream) -  1 2
   uint16 oldNameLen;     // Length of the old file SZSTR  - 2 4
   uint16 newNameLen;     // Length of the new file SZSTR - 2 6
   uint64 vfd;            // The handle to operate on - 8 14
}
#include "vmware_pack_end.h"
PvfsRenameFileCDB;

MY_ASSERTS(PVFS_SIZE_ASSERTS,
   ASSERT_ON_COMPILE(sizeof(PvfsOpenFileCDB) <= SCSI_MAX_CMD_LEN);
   ASSERT_ON_COMPILE(sizeof(PvfsRWFileCDB) <= SCSI_MAX_CMD_LEN);
   ASSERT_ON_COMPILE(sizeof(PvfsCloseFileCDB) <= SCSI_MAX_CMD_LEN);
   ASSERT_ON_COMPILE(sizeof(PvfsRenameFileCDB) <= SCSI_MAX_CMD_LEN);
)

#endif /* __PVFS_DEFS_H__ */

