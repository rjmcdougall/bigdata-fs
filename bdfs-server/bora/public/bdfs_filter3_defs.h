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

typedef uint32 BdfsBlockNumber;
typedef uint64 BdfsObjectId;

/*
 * The max file path name length that can be passed by any guest 
 * has been to set to be 64K.
 */
#define BDFS_PATH_LEN (4*1024)

#define BDFS_IO_BLOCK_SIZE          512
#define BDFS_IO_BLOCK_SIZE_SHIFT    9

/*
 * BDFS CDB Commands 
 */

typedef enum BdfsSCSICmd {
   SCSI_CMD_BDFS_OPEN_OBJECT = 0xd1,      // 0xd1
   SCSI_CMD_BDFS_CREATE_OBJECT,           // 0xd2
   SCSI_CMD_BDFS_READ_BLOCK,              // 0xd3
   SCSI_CMD_BDFS_WRITE_BLOCK,             // 0xd4
   SCSI_CMD_BDFS_ALLOC_BLOCK,             // 0xd5
   SCSI_CMD_BDFS_FREE_BLOCK ,             // 0xd6
   SCSI_CMD_BDFS_GET_BLOCK_LIST ,         // 0xd7
   SCSI_CMD_BDFS_GET_OBJECT_LIST,         // 0xd8
   SCSI_CMD_BDFS_STAT_OBJECT,             // 0xd9
   SCSI_CMD_BDFS_RAW_READ,                // 0xda
   SCSI_CMD_BDFS_REGISTER_SERVER,         // 0xdb
   SCSI_CMD_BDFS_READ_FILE,               // 0xdc
   SCSI_CMD_BDFS_WRITE_FILE,              // 0xdd
   SCSI_CMD_BDFS_WAIT_FOR_MSG,            // 0xde
   SCSI_CMD_BDFS_PUSH_REPLY,              // 0xdf
   SCSI_CMD_BDFS_PUSH_DATA,               // 0xe0
} BdfsSCSICmd;

typedef enum BdfsStatus {
   BDFS_OK,
   BDFS_FAILURE,
   BDFS_NOT_FOUND,
   BDFS_IO_ERROR
} BdfsStatus;

typedef struct BdfsObjectInfo {
   uint32 blockSize;
   uint32 numBlocks;
   uint32 freeBlocks;
   uint32 _pad;
   uint64 oid;
   char name[BDFS_PATH_LEN];
} BdfsObjectInfo;

typedef struct BdfsGetObjectListResult {
   uint32               objectListLength;
   uint32               nextObject;
   uint32               eof;
   uint32               _pad;
   BdfsObjectInfo       info[0];
} BdfsGetObjectListResult;

typedef struct BdfsBlockInfo {
   BdfsObjectId    oid;
   BdfsBlockNumber blockNum;
   uint32          blockSize;
} BdfsBlockInfo;

typedef struct BdfsGetBlockListResult {
   uint32               blockListLength;
   uint32               nextBlock;
   uint32               eof;
   uint32               _pad;
   BdfsBlockInfo        info[0];
} BdfsGetBlockListResult;

typedef struct BdfsOpenCreateObjectArgs {
   BdfsObjectId oid;
   uint32       nameLen;
   char         name[0];
} BdfsOpenCreateObjectArgs;

typedef struct BdfsMsgInfo {
   uint64 msgId;
   uint64 fileId;
   uint64 offset;
   uint64 length;
   Bool   isRead;
} BdfsMsgInfo;

typedef struct BdfsMsgReply {
   uint64 msgId;
   uint64 oid;
   uint64 blockNum;
   uint64 blockOffset;
   int    status;
} BdfsMsgReply;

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
 * command - SCSI_CMD_BDFS_OPEN_OBJECT
 */
typedef 
#include "vmware_pack_begin.h"
struct BdfsOpenObjectCDB {
   uint8 command;        // SCSI Command
   uint8 _pad;           // We need this pad because for some reason the 2nd byte
                         //  of the command gets bits zeroed on the way in.
}
#include "vmware_pack_end.h"
BdfsOpenObjectCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsCreateObjectCDB {
   uint8 command;        // SCSI Command
   uint8 _pad;
   uint32 blockSize;
   uint32 numBlocks;
}
#include "vmware_pack_end.h"
BdfsCreateObjectCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsRWBlockCDB {
   uint8 command;
   uint8 _pad;
   BdfsObjectId oid;
   uint32 vsn;
}
#include "vmware_pack_end.h"
BdfsRWBlockCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsRawReadCDB {
   uint8 command;
   uint8 _pad;
   BdfsObjectId oid;
   uint32 vsn;
}
#include "vmware_pack_end.h"
BdfsRawReadCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsAllocBlockCDB {
   uint8 command;
   uint8 _pad1;
   uint64 oid;   
}
#include "vmware_pack_end.h"
BdfsAllocBlockCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsFreeBlockCDB {
   uint8 command;
   uint8 _pad;
   BdfsObjectId    oid;
   BdfsBlockNumber blockNum;
}
#include "vmware_pack_end.h"
BdfsFreeBlockCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsGetBlockListCDB {
   uint8 command;
   uint8 _pad;
   uint64 oid;
   uint32 nextBlock;
}
#include "vmware_pack_end.h"
BdfsGetBlockListCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsGetObjectListCDB {
   uint8 command;
   uint8 _pad;
   uint32 nextObject;
}
#include "vmware_pack_end.h"
BdfsGetObjectListCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsStatObjectCDB {
   uint8 command;
   uint8 _pad;
   uint64 oid;
}
#include "vmware_pack_end.h"
BdfsStatObjectCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsRWFileCDB {
   uint8 command;
   uint8 _pad;
   uint64 fid;
   uint32 vsn;
}
#include "vmware_pack_end.h"
BdfsRWFileCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsWaitForMsgCDB {
   uint8 command;
   uint8 _pad;
}
#include "vmware_pack_end.h"
BdfsWaitForMsgCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsPushReplyCDB {
   uint8 command;
   uint8 _pad;
   uint64 msgId;
}
#include "vmware_pack_end.h"
BdfsPushReplyCDB;

typedef 
#include "vmware_pack_begin.h"
struct BdfsPushDataCDB {
   uint8 command;
   uint8 _pad;
   uint64 msgId;
   uint32 status;
}
#include "vmware_pack_end.h"
BdfsPushDataCDB;

MY_ASSERTS(BDFS_SIZE_ASSERTS,
   ASSERT_ON_COMPILE(sizeof(BdfsOpenObjectCDB) <= SCSI_MAX_CMD_LEN);
   ASSERT_ON_COMPILE(sizeof(BdfsCreateObjectCDB) <= SCSI_MAX_CMD_LEN);
   ASSERT_ON_COMPILE(sizeof(BdfsRWBlockCDB) <= SCSI_MAX_CMD_LEN);
   ASSERT_ON_COMPILE(sizeof(BdfsAllocBlockCDB) <= SCSI_MAX_CMD_LEN);
   ASSERT_ON_COMPILE(sizeof(BdfsFreeBlockCDB) <= SCSI_MAX_CMD_LEN);
   ASSERT_ON_COMPILE(sizeof(BdfsGetBlockListCDB) <= SCSI_MAX_CMD_LEN);
   ASSERT_ON_COMPILE(sizeof(BdfsGetObjectListCDB) <= SCSI_MAX_CMD_LEN);
   ASSERT_ON_COMPILE(sizeof(BdfsStatObjectCDB) <= SCSI_MAX_CMD_LEN);
)

#endif /* __BDFS_DEFS_H__ */

