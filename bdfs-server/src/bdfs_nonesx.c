#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <scsi/sg.h>
#include <errno.h>

#include <scsi_defs.h>
#include "bdfs_filter3_int.h"
#include <bdfs_filter3_defs.h>
#include "bdfs_object.h"

#include "bdfs_scsi.h"

typedef union BdfsCdbUnion {
   uint8 cmd;
   BdfsOpenObjectCDB       open;
   BdfsCreateObjectCDB     create;
   BdfsRWBlockCDB          rw;
   BdfsAllocBlockCDB       alloc;
   BdfsFreeBlockCDB        free;
   BdfsStatObjectCDB       statObject;
   BdfsGetBlockListCDB     getBlockList;
   BdfsGetObjectListCDB    getObjectList;
} BdfsCdbUnion;

struct sg_io_hdr *
SCSIInit(const char *devName)
{
   struct sg_io_hdr * p_scsi_hdr = (struct sg_io_hdr *)malloc(sizeof(struct sg_io_hdr));
   memset(p_scsi_hdr, 0, sizeof(struct sg_io_hdr));

   StubInit();

   return p_scsi_hdr;
}

int
SCSIIssueCommand(struct sg_io_hdr *p_hdr, const char *tag)
{
   VMK_ReturnStatus status;
   BdfsObject *obj;
   BdfsCdbUnion *cdb = (BdfsCdbUnion *)p_hdr->cmdp;
   switch (cdb->cmd) {
   case SCSI_CMD_BDFS_OPEN_OBJECT: {
      BdfsOpenCreateObjectArgs *args = (BdfsOpenCreateObjectArgs *)p_hdr->dxferp;
      status = OpenObject(args->name, &obj);
      if (status == VMK_OK) {
         ReleaseObject(obj);
         return 0;
      } else {
         return 1;
      }
      break;
   }
   case SCSI_CMD_BDFS_CREATE_OBJECT: {
      BdfsOpenCreateObjectArgs *args = (BdfsOpenCreateObjectArgs *)p_hdr->dxferp;
      status = CreateObject(args->name, args->oid, 
                            cdb->create.blockSize, cdb->create.numBlocks, &obj);
      if (status == VMK_OK) {
         return 0;
      } else {
         return 1;
      }
   }
   case SCSI_CMD_BDFS_READ_BLOCK:
   case SCSI_CMD_BDFS_WRITE_BLOCK: {
      if (!FindObjectByOid(cdb->rw.oid, &obj)) {
         return 1;
      }

      uint32 ioOffset = cdb->rw.vsn << BDFS_IO_BLOCK_SIZE_SHIFT;
      Bool isRead = (cdb->cmd == SCSI_CMD_BDFS_READ_BLOCK);
      BdfsBlockNumber blockNum = ioOffset / obj->blockSize;
      uint32 blockOffset = ioOffset % obj->blockSize;

      int seekOffset = obj->blockDataStartOffset + blockNum * obj->blockSize + blockOffset;
      if (lseek(obj->fid, seekOffset, SEEK_SET) < 0) {
         perror("lseek");
         return -1;
      }
      int len;
      if (isRead) {
         len = read(obj->fid, p_hdr->dxferp, p_hdr->dxfer_len);
      } else {
         if (p_hdr->iovec_count != 0) {
            len = writev(obj->fid, (struct iovec *)p_hdr->dxferp, p_hdr->iovec_count);
         } else {
            len = write(obj->fid, p_hdr->dxferp, p_hdr->dxfer_len);
         }
      }

      ReleaseObject(obj);

      if (len < 0) {
         perror("read block");
         return -1;
      } else if (len != p_hdr->dxfer_len) {
         fprintf(stderr, "Short IO for block %d: %d != %d, curOffset %d\n", 
                 blockNum, len, p_hdr->dxfer_len, lseek(obj->fid, SEEK_CUR, 0)); 
         return -1;
      } else {
         return 0;
      }
   }
   case SCSI_CMD_BDFS_ALLOC_BLOCK: {
      BdfsBlockNumber blockNum;
      if (!FindObjectByOid(cdb->alloc.oid, &obj)) {
         return -1;
      }

      status = AllocateBlock(obj, &blockNum);
      ReleaseObject(obj);
      if (status == VMK_OK) {
         *((BdfsBlockNumber *)(p_hdr->dxferp)) = blockNum;
         return 0;
      } else {
         return -1;
      }
   }
   case SCSI_CMD_BDFS_FREE_BLOCK: {
      if (!FindObjectByOid(cdb->alloc.oid, &obj)) {
         return -1;
      }

      status = FreeBlock(obj, cdb->free.blockNum);
      ReleaseObject(obj);
      if (status == VMK_OK) {
         return 0;
      } else {
         return -1;
      }
   }
   case SCSI_CMD_BDFS_GET_BLOCK_LIST: {
      if (!FindObjectByOid(cdb->alloc.oid, &obj)) {
         return -1;
      }

      int blockInfoMaxLength =
         (p_hdr->dxfer_len - sizeof(BdfsGetBlockListResult)) / sizeof(BdfsBlockInfo);
      BdfsGetBlockListResult *result = (BdfsGetBlockListResult *)p_hdr->dxferp;

      result->blockListLength = blockInfoMaxLength;
      result->nextBlock = cdb->getBlockList.nextBlock;
      status = GetBlockList(obj, result->info, &result->blockListLength,
                            &result->nextBlock, &result->eof);
      ReleaseObject(obj);
      if (status == VMK_OK) {
         return 0;
      } else {
         return -1;
      }
   }
   case SCSI_CMD_BDFS_GET_OBJECT_LIST: {
      int objectInfoMaxLength =
         (p_hdr->dxfer_len - sizeof(BdfsGetObjectListResult)) / sizeof(BdfsObjectInfo);
      BdfsGetObjectListResult *result = (BdfsGetObjectListResult *)p_hdr->dxferp;
      result->objectListLength = objectInfoMaxLength;
      result->nextObject = cdb->getObjectList.nextObject;
      status = GetObjectList(result->info, &result->objectListLength,
                             &result->nextObject, &result->eof);
      if (status == VMK_OK) {
         return 0;
      } else {
         return -1;
      }
   }
   case SCSI_CMD_BDFS_STAT_OBJECT: {
      if (!FindObjectByOid(cdb->alloc.oid, &obj)) {
         return -1;
      }

      BdfsObjectInfo *info = (BdfsObjectInfo *)(p_hdr->dxferp);	
      info->blockSize = obj->blockSize;
      info->numBlocks = obj->numBlocks;
      info->freeBlocks = obj->freeBlocks;
      info->oid = obj->oid;
      strcpy(info->name, obj->objectName);
      ReleaseObject(obj);
      return 0;
   }
   case SCSI_CMD_BDFS_RAW_READ:
      fprintf(stderr, "RAW READ not implemented\n");
      ASSERT(0);
      return -1;
   }
}
