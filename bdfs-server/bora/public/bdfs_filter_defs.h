/* ************************************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * ************************************************************************/

/*
 * bdfs_filter_defs.h
 *
 *    This file is included from the VSCSI filter (bora/modules/vmkernel/bdfs)
 *    and the guest drivers (bora-vmsoft/bdfs).
 */

#ifndef __BDFS_FILTER_DEFS_H__
#define __BDFS_FILTER_DEFS_H__

#include "vm_basic_types.h"
#include "vm_assert.h"

/*
 * The max file path name length that can be passed by any guest 
 * has been to set to be 64K.
 */
#define BDFS_PATH_LEN (64*1024)

/*
 * Open flags passed by the guest
 */
 
#define BDFS_OPEN_FILE_READ   0x01
#define BDFS_OPEN_FILE_WRITE  0x02
#define BDFS_OPEN_FILE_CREATE 0x04

/*
 * BDFS CDB Commands 
 */

typedef enum BdfsSCSICmd {
   SCSI_CMD_BDFS_IS_BDFS_ENABLED = 0xd1,  // 0xd1
   SCSI_CMD_BDFS_INIT_BDFS,               // 0xd2
   SCSI_CMD_BDFS_OPEN_FILE,               // 0xd3
   SCSI_CMD_BDFS_CLOSE_FILE,              // 0xd4
   SCSI_CMD_BDFS_STAT,                    // 0xd5
   SCSI_CMD_BDFS_READ_FILE,               // 0xd6
   SCSI_CMD_BDFS_WRITE_FILE,              // 0xd7
   SCSI_CMD_BDFS_DELETE_FILE,             // 0xd8
   SCSI_CMD_BDFS_RENAME_FILE,             // 0xd9
   SCSI_CMD_BDFS_READ_DIRECTORY,          // 0xda
   SCSI_CMD_BDFS_MAKE_DIRECTORY,          // 0xdb
   SCSI_CMD_BDFS_REMOVE_DIRECTORY,        // 0xdc
   SCSI_CMD_BDFS_SET_ATTRIBUTES,          // 0xdd
} BdfsSCSICmd;

typedef enum BdfsStatus {
   BDFS_OK,
   BDFS_FAILURE,
   BDFS_NOT_FOUND,
   BDFS_IO_ERROR
} BdfsStatus;

typedef enum BdfsFileType {
   BDFS_TYPE_REGULAR_FILE,
   BDFS_TYPE_DIRECTORY,
   BDFS_TYPE_OTHER,
   BDFS_TYPE_MAX
} BdfsFileType;

typedef struct BdfsFileAttributes {
   BdfsFileType fileType;
   uint64       length;
} BdfsFileAttributes;

/* 
 * The vendor specific SCSI CDBs that the host and the guest used to communicate
 */

/*
 * Init CDB shared between Bdfs guest and host.
 * This CDB is populated as follows:
 * command - SCSI_CMD_BDFS_INIT_BDFS
 */
typedef 
#include "vmware_pack_begin.h"
struct BdfsInitBdfsCDB {
   uint8 command;        // SCSI Command - 1 
}
#include "vmware_pack_end.h"
BdfsInitBdfsCDB;
 
/*
 * Open CDB shared between Bdfs guest and host.
 * This CDB is populated as follows:
 * command - SCSI_CMD_BDFS_OPEN_FILE
 * flags - Open flags
 * nameLen - The length of the guest filename to be read from the data buffer.
 * vfd - VFD to be used for this open request
 * Note: The data buffer contains the filename to be opened with the trailing 
 *       NULL character. The nameLen will not count the trailing NULL
 */
typedef 
#include "vmware_pack_begin.h"
struct BdfsOpenFileCDB {
   uint8 command;        // SCSI Command - 1 
   uint8 flags;          // Open flags for this open operation. - 1 2
   uint16 nameLen;       // Length to read from the data payload. - 2 4
   uint64 vfd;           // 64 bit vfd allocated by the guest. - 8 12
}
#include "vmware_pack_end.h"
BdfsOpenFileCDB;

/*
 * Read/ Write CDB shared between Bdfs guest and host.
 * This CDB is populated as follows:
 * command - SCSI_CMD_BDFS_READ_FILE, SCSI_CMD_BDFS_WRITE_FILE
 * vfd - VFD of the guest file
 * vsn - The virtual sector number inside the file where the I/O needs to be
 *       issued.
 * Note: The data pages (SG_Array contains the actual data to be issued. Also 
 *       the size of the I/O is determined by the size of the SG_Array 
 *       implicitly.
 */

typedef 
#include "vmware_pack_begin.h"
struct BdfsRWFileCDB {
   uint8 command;           // SCSI Command - 1
   uint64 vfd;              // The vfd to operate on - 8 9
   uint32 vsn;              // Virtual sector number - 4 13
} 
#include "vmware_pack_end.h"
BdfsRWFileCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsStatCDB {
   uint8 command;           // SCSI Command - 1
   uint64 vfd;              // The vfd to operate on - 1 8
}
#include "vmware_pack_end.h"   
BdfsStatCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsSetAttributesCDB {
   uint8 command;           // SCSI Command - 1
   uint64 vfd;              // The vfd to operate on - 1 8
}
#include "vmware_pack_end.h"   
BdfsSetAttributesCDB;

/*
 * Close CDB shared between Bdfs guest and host.
 * This CDB is populated as follows:
 * command - SCSI_CMD_BDFS_CLOSE_FILE
 * vfd - VFD of the guest file
 * delete - set if the file needs to be deleted after closing it
 */

typedef 
#include "vmware_pack_begin.h"
struct BdfsCloseFileCDB {
   uint8 command;         // SCSI Command - 1
   uint64 vfd;            // The vfd to operate on - 8 9
   uint8 delete;          // Close on Delete flag - 1 10
} 
#include "vmware_pack_end.h"
BdfsCloseFileCDB;

/*
 * Delete CDB shared between Bdfs guest and host.
 * This CDB is populated as follows:
 * command - SCSI_CMD_BDFS_DELETE_FILE
 * vfd - VFD of the guest file
 */

typedef 
#include "vmware_pack_begin.h"
struct BdfsDeleteFileCDB {
   uint8 command;         // SCSI Command - 1
   uint16 nameLen;        // Length to read from data payload - 1 3
} 
#include "vmware_pack_end.h"
BdfsDeleteFileCDB;

/* 
 * Protocol structures for handling rename
 */
#define RENAME_TARGET_FILE      0x01
#define RENAME_TARGET_DIRECTORY 0x02

/*
 * Rename CDB shared between Bdfs guest and host.
 * This CDB is populated as follows:
 * command - SCSI_CMD_BDFS_RENAME_FILE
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
struct BdfsRenameFileCDB {
   uint8 command;         // SCSI command - 1
   uint8 targetType;      // Type of the dest file. (Dir/Stream) -  1 2
   uint16 oldNameLen;     // Length of the old file SZSTR  - 2 4
   uint16 newNameLen;     // Length of the new file SZSTR - 2 6
}
#include "vmware_pack_end.h"
BdfsRenameFileCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsMakeDirectoryCDB {
   uint8 command;      // SCSI command - 1
   uint16 nameLen;     // Length of data payload - 1 3
}
#include "vmware_pack_end.h"
BdfsMakeDirectoryCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsRemoveDirectoryCDB {
   uint8 command;      // SCSI command - 1
   uint16 nameLen;     // Length of data payload - 1 3
}
#include "vmware_pack_end.h"
BdfsRemoveDirectoryCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsReadDirectoryCDB {
   uint8 command;      // SCSI command - 1
   uint64 vfd;         // The vfd to operate on - 1 9
   uint32 maxDirEntries;
}
#include "vmware_pack_end.h"
BdfsReadDirectoryCDB;

#define BDFS_MAX_FILE_NAME_LENGTH       2048


typedef 
#include "vmware_pack_begin.h"
struct BdfsDirEntry {
   char         fileName[BDFS_MAX_FILE_NAME_LENGTH];
   BdfsFileType type;
}
#include "vmware_pack_end.h"   
BdfsDirEntry;

typedef 
#include "vmware_pack_begin.h"
struct BdfsReadDirResult {
   int64 offset;
   uint64 verifier;
   uint32 numDirEntries;
   BdfsDirEntry dirEntries[0];
}
#include "vmware_pack_end.h"   
BdfsReadDirResult;


MY_ASSERTS(BDFS_SIZE_ASSERTS,
   ASSERT_ON_COMPILE(sizeof(BdfsOpenFileCDB) <= SCSI_MAX_CMD_LEN);
   ASSERT_ON_COMPILE(sizeof(BdfsRWFileCDB) <= SCSI_MAX_CMD_LEN);
   ASSERT_ON_COMPILE(sizeof(BdfsCloseFileCDB) <= SCSI_MAX_CMD_LEN);
   ASSERT_ON_COMPILE(sizeof(BdfsRenameFileCDB) <= SCSI_MAX_CMD_LEN);
)

#endif /* __BDFS_DEFS_H__ */

