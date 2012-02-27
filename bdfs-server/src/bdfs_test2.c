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
#include <bdfs_filter3_defs.h>

#define SECTOR_SIZE 512

#define SENSE_LEN 255
#define BLOCK_LEN 512

unsigned char senseBuffer[SENSE_LEN];
struct sg_io_hdr *p_hdr;
static int devFd;

typedef struct ObjectInfo {
   uint64         oid;
   BdfsObjectInfo info;
} ObjectInfo;

static struct sg_io_hdr * 
InitIOHdr() 
{
   struct sg_io_hdr * p_scsi_hdr = (struct sg_io_hdr *)malloc(sizeof(struct sg_io_hdr));
   memset(p_scsi_hdr, 0, sizeof(struct sg_io_hdr));
   p_scsi_hdr->interface_id = 'S'; /* this is the only choice we have! */
   p_scsi_hdr->flags = SG_FLAG_LUN_INHIBIT; 
   return p_scsi_hdr;
}

static void 
SetSenseData(struct sg_io_hdr *p_hdr, unsigned char *data, unsigned int length) 
{
   p_hdr->sbp = data;
   p_hdr->mx_sb_len = length;
}

#ifndef NON_ESX_TEST

int
IssueCommand(char *tag)
{
   char buf[100];
   int ret = ioctl(devFd, SG_IO, p_hdr);
   if (ret < 0) {
      fprintf(stderr, "%s ioctl failed: %s\n",
              tag, strerror_r(errno, buf, sizeof(buf)));
      return errno;
   }

   if (p_hdr->status == SDSTAT_GOOD) {
      return 0;
   }

   int error = EIO;
   if (p_hdr->status == SDSTAT_CHECK) {
      fprintf(stderr, "Check condition\n");
      SCSISenseData *sd = (SCSISenseData *)senseBuffer;
      switch (sd->key) {
      case SCSI_SENSE_KEY_ILLEGAL_REQUEST:
         fprintf(stderr, "SCSI_SENSE_KEY_ILLEGAL_REQUEST\n");
         error = EINVAL;
         break;
      case SCSI_SENSE_KEY_DATA_PROTECT:
         fprintf(stderr, "SCSI_SENSE_KEY_DATA_PROTECT\n");
         error = EACCES;
         break;
      case SCSI_SENSE_KEY_VENDOR_SPECIFIC: {
         fprintf(stderr, "SCSI_SENSE_KEY_VENDOR_SPECIFIC\n");
         BdfsStatus *retStatus = (BdfsStatus *) sd->additional;
         fprintf(stderr, "status 0x%x\n", *retStatus);
         switch (*retStatus) {
         case BDFS_NOT_FOUND:
            error = ENOENT;
            break;
         case BDFS_IO_ERROR:
            error = EIO;
            break;
         case BDFS_FAILURE:
            error = EIO;
            break;
         default:
            error = EIO;
            break;
         }
         break;
      }
      default:
         error = EIO;
         break;
      }
   }

   fprintf(stderr, "%s failed: %s\n", tag, strerror_r(error, buf, sizeof(buf)));
   return error;
}

#endif

static int
StatObject(uint64 oid, BdfsObjectInfo *info)
{
   struct BdfsStatObjectCDB cdb;
   cdb.command = SCSI_CMD_BDFS_STAT_OBJECT;
   cdb.oid = oid;

   p_hdr->dxfer_len = sizeof(*info);
   p_hdr->dxferp = info;
   p_hdr->dxfer_direction = SG_DXFER_FROM_DEV;
   p_hdr->cmdp = (char *)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   return IssueCommand("StatObject");
}

static int
OpenObject(char *objectName, ObjectInfo *obj)
{
   obj->oid = strtol(objectName, NULL, 0);

   int argsLen = sizeof(BdfsOpenCreateObjectArgs) + strlen(objectName) + 1;
   BdfsOpenCreateObjectArgs *args = (BdfsOpenCreateObjectArgs *)malloc(argsLen);
   args->oid = obj->oid;
   args->nameLen = strlen(objectName);
   strcpy(args->name, objectName);

   struct BdfsOpenObjectCDB cdb;
   cdb.command = SCSI_CMD_BDFS_OPEN_OBJECT;

   p_hdr->dxfer_len = argsLen;
   p_hdr->dxferp = args;
   p_hdr->dxfer_direction = SG_DXFER_TO_DEV;
   p_hdr->cmdp = (char *)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   int status = IssueCommand("OpenObject");
   if (status == 0) {
      status = StatObject(obj->oid, &obj->info);
   } else {
      fprintf(stderr, "Open failed\n");
   }

   return status;
}

static int
AllocateBlock(ObjectInfo *obj, BdfsBlockNumber *blockNum)
{
   struct BdfsAllocBlockCDB cdb;
   cdb.command = SCSI_CMD_BDFS_ALLOC_BLOCK;
   cdb.oid = obj->oid;

   p_hdr->dxfer_len = sizeof(*blockNum);
   p_hdr->dxferp = blockNum;
   p_hdr->dxfer_direction = SG_DXFER_FROM_DEV;
   p_hdr->cmdp = (char *)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   return IssueCommand("AllocateBlock");
}

static int
FreeBlock(ObjectInfo *obj, BdfsBlockNumber blockNum)
{
   struct BdfsFreeBlockCDB cdb;
   cdb.command = SCSI_CMD_BDFS_FREE_BLOCK;
   cdb.oid = obj->oid;
   cdb.blockNum = blockNum;

   p_hdr->dxfer_len = 0;
   p_hdr->dxferp = NULL;
   p_hdr->dxfer_direction = SG_DXFER_NONE;
   p_hdr->cmdp = (char *)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   return IssueCommand("FreeBlock");
}

static int
ReadBlock(ObjectInfo *obj, BdfsBlockNumber blockNum, 
          uint64 offset, void *data, int dataLen)
{
   if ((offset & (BDFS_IO_BLOCK_SIZE - 1)) != 0) {
      printf("Invalid offset\n");
      return 1;
   }

   BdfsRWBlockCDB cdb;
   cdb.command = SCSI_CMD_BDFS_READ_BLOCK;
   cdb.oid = obj->oid;
   cdb.vsn = (uint32)((blockNum * obj->info.blockSize + offset) >> BDFS_IO_BLOCK_SIZE_SHIFT);

   p_hdr->dxferp = data;
   p_hdr->dxfer_len = dataLen;
   p_hdr->dxfer_direction = SG_DXFER_FROM_DEV;
   p_hdr->cmdp = (char *)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   return IssueCommand("ReadBlock");
}

static int
WriteBlock(ObjectInfo *obj, BdfsBlockNumber blockNum, 
           uint64 offset, void *data, int dataLen)
{
   if ((offset & (BDFS_IO_BLOCK_SIZE - 1)) != 0) {
      printf("Invalid offset 0x%x\n", offset);
      return 1;
   }

   BdfsRWBlockCDB cdb;
   cdb.command = SCSI_CMD_BDFS_WRITE_BLOCK;
   cdb.oid = obj->oid;
   cdb.vsn = (uint32)((blockNum * obj->info.blockSize + offset) >> BDFS_IO_BLOCK_SIZE_SHIFT);

   p_hdr->dxferp = data;
   p_hdr->dxfer_len = dataLen;
   p_hdr->dxfer_direction = SG_DXFER_TO_DEV;
   p_hdr->cmdp = (char *)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   return IssueCommand("WriteBlock");
}

static void
CreateObject(int argc, char **argv)
{
   if (argc != 4) {
      fprintf(stderr, "create object-name block-size num-blocks\n");
      return;
   }

   char *objectName = argv[1];
   BdfsObjectId oid = strtol(objectName, NULL, 0);
   int blockSize = strtol(argv[2], NULL, 0);
   int numBlocks = strtol(argv[3], NULL, 0);

   int argsLen = sizeof(BdfsOpenCreateObjectArgs) + strlen(objectName) + 1;
   BdfsOpenCreateObjectArgs *args = (BdfsOpenCreateObjectArgs *)malloc(argsLen);
   args->oid = oid;
   args->nameLen = strlen(objectName);
   strcpy(args->name, objectName);

   struct BdfsCreateObjectCDB cdb;
   cdb.command = SCSI_CMD_BDFS_CREATE_OBJECT;
   cdb.blockSize = blockSize;
   cdb.numBlocks = numBlocks;

   p_hdr->dxfer_len = argsLen;
   p_hdr->dxferp = args;
   p_hdr->dxfer_direction = SG_DXFER_TO_DEV;
   p_hdr->cmdp = (char *)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   int status = IssueCommand("CreateObject");   
}


static void
ReadBlocks(ObjectInfo *obj, uint32 fileSize, int fd, 
           uint32 bufSize, char *blocks[], int numBlocks,
           Bool verbose, int *bytesRead)
{
   int bytesWritten = 0;

   bufSize = ((bufSize + PAGE_SIZE - 1) / PAGE_SIZE) * PAGE_SIZE;
   if (bufSize > obj->info.blockSize) {
      bufSize = obj->info.blockSize;
   }

   if (verbose) {
      printf("Using bufSize %d\n", bufSize);   
   }

   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufSize) < 0) {
      char buf[100];
      fprintf(stderr, "cpout: posix_memalign failed: %s",
              strerror_r(errno, buf, sizeof(buf)));
      return;
   }

   *bytesRead = 0;
   BdfsBlockNumber blockNum;
   int blockIndex = 0;
   uint64 offset = 0;
   while (*bytesRead < fileSize) {
      if (offset == 0) {
         if (blockIndex == numBlocks) {
            break;
         }
         blockNum = strtoll(blocks[blockIndex], NULL, 0);
         blockIndex++;
      }

      int toRead;
      if (*bytesRead + bufSize > fileSize) {
         toRead = fileSize - *bytesRead;
         toRead = ((toRead + SECTOR_SIZE - 1) / SECTOR_SIZE) * SECTOR_SIZE;
         ASSERT((toRead & (SECTOR_SIZE - 1)) == 0);
      } else {
         toRead = bufSize;
      }

      if (ReadBlock(obj, blockNum, offset, buf, toRead) != 0) {
         fprintf(stderr, "cpout: ReadBlock failed");
         return;
      }

      *bytesRead += toRead;
      if (fd != -1) {
         int toWrite;
         if (bytesWritten + toRead > fileSize) {
            toWrite = fileSize - bytesWritten;
         } else {
            toWrite = toRead;
         }
         int len = write(fd, buf, toWrite);
         if (len < 0) {
            char buf[100];
            fprintf(stderr, "cpout: write failed: %s",
                    strerror_r(errno, buf, sizeof(buf)));
            return;
         } else if (len != toWrite) {
            fprintf(stderr, "cpout: Short write");
            return;
         }
         bytesWritten += toWrite;
      }

      offset += toRead;
      if (offset == obj->info.blockSize) {
         offset = 0;
      }
   }
}

static void
RemoveBlocks(int argc, char **argv)
{
   if (argc < 3) {
      fprintf(stderr, "rmblocks object block-id [block-id ...]\n");
      return;
   }

   ObjectInfo obj;
   if (OpenObject(argv[1], &obj) != 0) {
      return;
   }

   int i;
   for (i = 2; i < argc; i++) {
      BdfsBlockNumber blockNum = strtoll(argv[i], NULL, 0);
      printf("Freeing block %d\n", blockNum);
      if (FreeBlock(&obj, blockNum) != 0) {
         fprintf(stderr, "FreeBlock failed\n");
         return;
      }
   }
}

static void
CopyOut(int argc, char **argv)
{
   if (argc < 6) {
      fprintf(stderr, "cpout src-obj src-file-size dest-file bufsize block-id [block-id ...]\n");
      return;
   }

   char *srcObj = argv[1];
   int srcFileSize = strtol(argv[2], NULL, 0);
   char *dstFile = argv[3];
   int bufSize;
   bufSize = strtol(argv[4], NULL, 0);

   ObjectInfo obj;
   if (OpenObject(argv[1], &obj) != 0) {
      return;
   }

   int fd = open(dstFile, O_CREAT | O_WRONLY | O_TRUNC, 0666);
   if (fd < 0) {
      perror(dstFile);
      return;
   }

   int bytesRead;
   ReadBlocks(&obj, srcFileSize, fd, bufSize, argv + 5, argc - 5, TRUE, &bytesRead);
}

typedef struct BlockListEntry {
   struct BlockListEntry *next;
   BdfsBlockNumber blockNum;
} BlockListEntry;

static void
WriteBlocks(ObjectInfo *obj, int fd, uint64 fileSize, uint32 bufSize, Bool verbose,
            BlockListEntry **blockList)
{
   *blockList = NULL;
   bufSize = ((bufSize + PAGE_SIZE - 1) / PAGE_SIZE) * PAGE_SIZE;
   if (bufSize > obj->info.blockSize) {
      bufSize = obj->info.blockSize;
   }
   if (verbose) {
      printf("Using bufSize %d\n", bufSize);   
   }

   if (obj->info.blockSize % bufSize != 0) {
      fprintf(stderr, "Block size %d is not a multiple of buf size %d\n",
              obj->info.blockSize, bufSize);
      return;
   }

   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufSize) < 0) {
      char buf[100];
      fprintf(stderr, "cpin: posix_memalign failed: %s",
              strerror_r(errno, buf, sizeof(buf)));
      goto error;
   }

   uint64 bytesWritten = 0;
   uint64 offset = 0;
   BdfsBlockNumber blockNum;
   while (1) {
      if (offset == 0) {
         if (AllocateBlock(obj, &blockNum) != 0) {
            fprintf(stderr, "CopyIn(%s) allocate block failed\n", obj->info.name);
            return;
         }
         if (verbose) {
            printf("Allocated block %lld\n", blockNum);
         }

         BlockListEntry *ptr = (BlockListEntry *)malloc(sizeof(BlockListEntry));
         ptr->blockNum = blockNum;
         ptr->next = *blockList;
         *blockList = ptr;
      }

      int len;
      int readLen = bufSize;
      if (fd >= 0) {
         len = read(fd, buf, bufSize);
         if (len < 0) {
            perror("read");
            goto error;
         } else if (len == 0) {
            break;
         }
         readLen = len;

         if (len < bufSize) {
            len = ((len + SECTOR_SIZE - 1) / SECTOR_SIZE) * SECTOR_SIZE;
         }
      } else {
         len = bufSize;
      }

      if (WriteBlock(obj, blockNum, offset, buf, len) != 0) {
         fprintf(stderr, "cpin: Write failed\n");
         goto error;
      }

      if (readLen < bufSize) {
         offset += readLen;
         break;
      }

      offset += len;
      bytesWritten += len;

      if (offset == obj->info.blockSize) {
         offset = 0;
      }

      if (fd < 0 && bytesWritten == fileSize) {
         break;
      }
   }

   return;

error:
   while (*blockList != NULL) {
      printf("Freeing block %d\n", (*blockList)->blockNum);
      FreeBlock(obj, (*blockList)->blockNum);
      *blockList = (*blockList)->next;
   }
}

static void
CopyIn(int argc, char **argv)
{
   BlockListEntry *blockList;
   if (argc != 4) {
      fprintf(stderr, "cpin src-file dest-obj bufsize\n");
      return;
   }

   char *srcFile = argv[1];
   char *dstObj = argv[2];

   int fd = open(srcFile, O_RDONLY);
   if (fd < 0) {
      perror(srcFile);
      return;
   }

   ObjectInfo obj;
   if (OpenObject(dstObj, &obj) != 0) {
      return;
   }

   WriteBlocks(&obj, fd, 0, strtol(argv[3], NULL, 0), TRUE, &blockList);
}

static void
ReadPerf(int argc, char **argv)
{
   if (argc < 4) {
      fprintf(stderr, "rdperf src-obj bufsize src-block [src-block ...]\n");
      return;
   }

   char *srcObj = argv[1];

   int bufSize = strtol(argv[2], NULL, 0);
   ObjectInfo obj;
   if (OpenObject(srcObj, &obj) != 0) {
      return;
   }

   struct timeval tv;
   gettimeofday(&tv, NULL);
   double startTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   int numBlocks = argc - 3;
   int bytesRead;
   ReadBlocks(&obj, numBlocks * obj.info.blockSize, 
              -1, bufSize, argv + 3, numBlocks, FALSE, &bytesRead);

   gettimeofday(&tv, NULL);
   double endTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   printf("%0.2f seconds to read %d bytes\n", (endTime - startTime) / 1000000, 
          bytesRead);
}

static void
WritePerf(int argc, char **argv)
{
   BlockListEntry *blockList;

   if (argc != 4) {
      fprintf(stderr, "wrperf dest-obj filemb bufsize\n");
      return;
   }

   ObjectInfo obj;
   if (OpenObject(argv[1], &obj) != 0) {
      return;
   }

   struct timeval tv;
   gettimeofday(&tv, NULL);
   double startTime = tv.tv_sec * 1000000.0 + tv.tv_usec;
   uint32 fileSize = strtol(argv[2], NULL, 0) * 1024 * 1024;
   uint32 bufSize = strtol(argv[3], NULL, 0);
   WriteBlocks(&obj, -1, fileSize, bufSize, TRUE, &blockList);
   gettimeofday(&tv, NULL);
   double endTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   printf("%0.2f seconds to write %d bytes\n", (endTime - startTime) / 1000000, 
          fileSize);

   while (blockList != NULL) {
      FreeBlock(&obj, blockList->blockNum);
      blockList = blockList->next;
   }          
}

#define OBJ_ENTRIES_COUNT       2
static void
ListObjects(int argc, char **argv)
{
   int resultSize = 
      sizeof(BdfsGetObjectListResult) + OBJ_ENTRIES_COUNT * sizeof(BdfsObjectInfo);
   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, resultSize) < 0) {
      char buf[100];
      fprintf(stderr, "ListDirectory: posix_memalign failed: %s",
              strerror_r(errno, buf, sizeof(buf)));
      goto out;
   }
   BdfsGetObjectListResult *result = (BdfsGetObjectListResult *)buf;

   struct BdfsGetObjectListCDB cdb;
   cdb.command = SCSI_CMD_BDFS_GET_OBJECT_LIST;
   cdb.nextObject = 0;

   while (1) {
      p_hdr->dxferp = buf;
      p_hdr->dxfer_len = resultSize;
      p_hdr->dxfer_direction = SG_DXFER_FROM_DEV;
      p_hdr->cmdp = (char *)&cdb;
      p_hdr->cmd_len = sizeof(cdb);

      if (IssueCommand("ListObjects") < 0) {
         goto out;
      }

      if (p_hdr->status != 0) {
         fprintf(stderr, "ListObjects failed with status %d\n", p_hdr->status);   
         goto out;
      }

      int i;
      for (i = 0; i < result->objectListLength; i++) {
         printf("%-20s oid=%lld blockSize=%d numBlocks=%d freeBlocks=%d\n",
                result->info[i].name,
                result->info[i].oid,
                result->info[i].blockSize,
                result->info[i].numBlocks,
                result->info[i].freeBlocks);
      }

      if (result->eof) {
         break;
      }
      cdb.nextObject = result->nextObject;
   }

out:
   free(buf);
}

#define BLOCK_ENTRIES_COUNT       2
static void
DoListBlocks(BdfsObjectId oid)
{
   int resultSize = 
      sizeof(BdfsGetBlockListResult) + BLOCK_ENTRIES_COUNT * sizeof(BdfsBlockInfo);
   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, resultSize) < 0) {
      char buf[100];
      fprintf(stderr, "ListBlocks: posix_memalign failed: %s",
              strerror_r(errno, buf, sizeof(buf)));
      goto out;
   }
   BdfsGetBlockListResult *result = (BdfsGetBlockListResult *)buf;

   struct BdfsGetBlockListCDB cdb;
   cdb.command = SCSI_CMD_BDFS_GET_BLOCK_LIST;
   cdb.oid = oid;
   cdb.nextBlock = 0;

   while (1) {
      p_hdr->dxferp = buf;
      p_hdr->dxfer_len = resultSize;
      p_hdr->dxfer_direction = SG_DXFER_FROM_DEV;
      p_hdr->cmdp = (char *)&cdb;
      p_hdr->cmd_len = sizeof(cdb);

      if (IssueCommand("ListBlocks") < 0) {
         goto out;
      }

      if (p_hdr->status != 0) {
         fprintf(stderr, "ListObjects failed with status %d\n", p_hdr->status);   
         goto out;
      }

      int i;
      for (i = 0; i < result->blockListLength; i++) {
         printf("blockNum=%d blockSize=%d oid=%lld\n",
                result->info[i].blockNum,
                result->info[i].blockSize,
                result->info[i].oid);
      }

      if (result->eof) {
         break;
      }
      cdb.nextBlock = result->nextBlock;
   }

out:
   free(buf);
}

static void
ListBlocks(int argc, char **argv)
{
   if (argc != 2) {
      fprintf(stderr, "Usage: lsblocks object-name\n");
      return;
   }

   ObjectInfo obj;
   if (OpenObject(argv[1], &obj) != 0) {
      return;
   }

   DoListBlocks(obj.oid);
}

static void
ListAll(int argc, char **argv)
{
   int resultSize = 
      sizeof(BdfsGetObjectListResult) + OBJ_ENTRIES_COUNT * sizeof(BdfsObjectInfo);
   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, resultSize) < 0) {
      char buf[100];
      fprintf(stderr, "ListDirectory: posix_memalign failed: %s",
              strerror_r(errno, buf, sizeof(buf)));
      goto out;
   }
   BdfsGetObjectListResult *result = (BdfsGetObjectListResult *)buf;

   struct BdfsGetObjectListCDB cdb;
   cdb.command = SCSI_CMD_BDFS_GET_OBJECT_LIST;
   cdb.nextObject = 0;

   while (1) {
      p_hdr->dxferp = buf;
      p_hdr->dxfer_len = resultSize;
      p_hdr->dxfer_direction = SG_DXFER_FROM_DEV;
      p_hdr->cmdp = (char *)&cdb;
      p_hdr->cmd_len = sizeof(cdb);

      if (IssueCommand("ListAll") < 0) {
         fprintf(stderr, "ListObjects: ioctl failed: %s",
                 strerror_r(errno, buf, sizeof(buf)));
         goto out;
      }

      if (p_hdr->status != 0) {
         fprintf(stderr, "ListObjects failed with status %d\n", p_hdr->status);   
         goto out;
      }

      int i;
      for (i = 0; i < result->objectListLength; i++) {
         printf("%-20s oid=%lld blockSize=%d numBlocks=%d freeBlocks=%d\n",
                result->info[i].name,
                result->info[i].oid,
                result->info[i].blockSize,
                result->info[i].numBlocks,
                result->info[i].freeBlocks);
         DoListBlocks(result->info[i].oid);
      }

      if (result->eof) {
         break;
      }
      cdb.nextObject = result->nextObject;
   }

out:
   free(buf);
}

static void
Usage(void)
{
   fprintf(stderr, "Usage: bdfs_test device [create cpin cpout lsobj lsblock rdperf wrperf] args\n");
   exit(1);
}

int main(int argc, char **argv) {
   if (argc < 3) {
      Usage();
   }

#ifdef NON_ESX_TEST
   StubInit();
#endif

   p_hdr = InitIOHdr();
   SetSenseData(p_hdr, senseBuffer, SENSE_LEN);

#ifdef NON_ESX_TEST
   if (strcmp(argv[1], "none") != 0) {
      ObjectInfo obj;
      OpenObject(argv[1], &obj);
   }
#else
   devFd = open(argv[1], O_RDWR);
   if (devFd < 0) {
      perror(argv[1]);
      exit(1);    
   }
#endif

   int cmdArgc = argc - 2;
   char **cmdArgv = argv + 2;

   if (strcmp(argv[2], "cpout") == 0) {
      CopyOut(cmdArgc, cmdArgv);
   } else if (strcmp(argv[2], "cpin") == 0) {
      CopyIn(cmdArgc, cmdArgv);
   } else if (strcmp(argv[2], "lsobj") == 0) {
      ListObjects(cmdArgc, cmdArgv);
   } else if (strcmp(argv[2], "lsblock") == 0) {
      ListBlocks(cmdArgc, cmdArgv);
   } else if (strcmp(argv[2], "lsall") == 0) {
      ListAll(cmdArgc, cmdArgv);
   } else if (strcmp(argv[2], "rdperf") == 0) {
      ReadPerf(cmdArgc, cmdArgv);
   } else if (strcmp(argv[2], "wrperf") == 0) {
      WritePerf(cmdArgc, cmdArgv);
   } else if (strcmp(argv[2], "create") == 0) {
      CreateObject(cmdArgc, cmdArgv);
   } else if (strcmp(argv[2], "rmblocks") == 0) {
      RemoveBlocks(cmdArgc, cmdArgv);
   } else {
      Usage();
   }

   return 0;
}
