#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <scsi/sg.h>
#include <errno.h>

#include <scsi_defs.h>
#include <bdfs_filter3_defs.h>

#include "vm_basic_types.h"
#include "vm_basic_asm.h"

#include "bdfs_filter3_int.h"
#include "bdfs_bitmap.h"
#include "bdfs_object.h"

#define SECTOR_SIZE 512

#define SENSE_LEN 255
#define BLOCK_LEN 512

unsigned char senseBuffer[SENSE_LEN];
static struct sg_io_hdr *p_hdr;

static int devFd = -1;

VMK_ReturnStatus
FSS_CloseFile(uint64 fd)
{
   close((int)fd);
   return VMK_OK;
}

VMK_ReturnStatus
FSS_CreateFilePath(const char *filePath, uint32 createFlags,
                   FS_FileAttributes *attrs, void *data, FSS_ObjectID *oid)
{
   int fd = open(filePath, O_CREAT | O_WRONLY, 0666);
   if (fd < 0) {
      perror(filePath);
      return VMK_BAD_PARAM;
   }

   *oid = fd;

   return VMK_OK;
}

VMK_ReturnStatus
FSS_OpenFile(FSS_ObjectID *fileOID,
             uint32 openFlags,
             FS_FileHandleID *fileHandleID)
{
   *fileHandleID = *fileOID;
   return VMK_OK;
}


VMK_ReturnStatus
FSS_UnlinkFilePath(const char *filePath)
{
   if (unlink(filePath) < 0) {
      perror(filePath);
      return VMK_BAD_PARAM;
   } else {
      return VMK_OK;
   }
}

int
IssueCommand(char *tag)
{
   if (devFd == -1) {
      devFd = open("/dev/sdb", O_RDWR);
      if (devFd < 0) {
         perror("/dev/sdb");
         return 1;
      }
   }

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

VMK_ReturnStatus
FSS_OpenFilePath(const char *filePath, uint32 flags, FS_FileHandleID *fileHandleID)
{
   int nameLen = strlen(filePath);
   int argsLen = sizeof(BdfsOpenCreateObjectArgs) + nameLen + 1;
   BdfsOpenCreateObjectArgs* args = (BdfsOpenCreateObjectArgs *)Bdfs_Alloc(argsLen);
   args->nameLen = nameLen;
   strcpy(args->name, filePath);

   struct BdfsOpenObjectCDB openCDB;
   openCDB.command = SCSI_CMD_BDFS_OPEN_OBJECT;

   p_hdr->dxfer_len = argsLen;
   p_hdr->dxferp = args;
   p_hdr->dxfer_direction = SG_DXFER_TO_DEV;
   p_hdr->cmdp = (char *)&openCDB;
   p_hdr->cmd_len = sizeof(openCDB);

   int status = IssueCommand("OpenObject");
   if (status == 0) {
      const char *p = filePath + strlen(filePath) - 1;
      while (p != filePath && *p != '/') {
         p--;
      }
      if (*p == '/') {
         p++;
      }
      *fileHandleID = strtol(p, NULL, 0);
      printf("*fileHandleID = %d\n", *fileHandleID);
      return VMK_OK;
   } else {
      return VMK_FAILURE;
   }
}

char *mapTable[] = {
   "OK",
   "Failure",
   "Bad parameter",
   "Not found"
};

char *
VMK_ReturnStatusToString(VMK_ReturnStatus status)
{
   return mapTable[status];
}

VMK_ReturnStatus
BdfsRWFile(FS_FileHandleID fhid, uint64 offset, void *data, uint32 length, uint32 flags)
{
   if ((offset & (BDFS_IO_BLOCK_SIZE - 1)) != 0) {
      printf("Invalid offset\n");
      return VMK_FAILURE;
   } else if (!(flags & BDFS_FILE_READ)) {
      return VMK_FAILURE;
   }

   BdfsRawReadCDB cdb;
   cdb.command = SCSI_CMD_BDFS_RAW_READ;
   cdb.oid = fhid;
   cdb.vsn = (uint32)(offset >> BDFS_IO_BLOCK_SIZE_SHIFT);

   p_hdr->dxferp = data;
   p_hdr->dxfer_len = length;
   p_hdr->dxfer_direction = SG_DXFER_FROM_DEV;
   p_hdr->cmdp = (char *)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   return IssueCommand("ReadBlock");
}

VMK_ReturnStatus
FSS_AsyncFileIO(FS_FileHandleID fid, const SG_Array *sgArr,
                Async_Token *token, uint32 ioFlags)
{
   ASSERT(sgArr->length == 1);
   return BdfsRWFile(fid, 
                     sgArr->sg[0].offset, 
                     (void *)(sgArr->sg[0].addr),
                     sgArr->sg[0].length,
                     (ioFlags & FS_READ_OP) ? BDFS_FILE_READ : BDFS_FILE_WRITE);
}

static struct sg_io_hdr * 
InitIOHdr() 
{
   struct sg_io_hdr * p_scsi_hdr = (struct sg_io_hdr *)Bdfs_Alloc(sizeof(struct sg_io_hdr));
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

void
StubInit(void)
{
   p_hdr = InitIOHdr();
   SetSenseData(p_hdr, senseBuffer, SENSE_LEN);
}

VMK_ReturnStatus
FSS_SetFileAttributesByFH(FS_FileHandleID fileHandleID,
                          uint16 opFlags,
                          const FS_FileAttributes *attrs)
{
   return VMK_OK;
}

void *
Bdfs_Alloc(int size) 
{
   void *ptr = malloc(size);
   printf("Allocated %p of size %d\n", ptr, size);

   return ptr;
}

void
Bdfs_Free(void *ptr) 
{
   printf("Freed %p\n", ptr);
   free(ptr);
}

char *
Bdfs_StrDup(const char *str)
{
   char *result = Bdfs_Alloc(strlen(str) + 1);
   strcpy(result, str);
   return result;
}

BdfsObjectTable objectTable;
SP_SpinLock bdfsLock;

void
SP_Lock(SP_SpinLock *lock)
{
   pthread_mutex_lock(&lock->mutex);
}

void
SP_Unlock(SP_SpinLock *lock)
{
   pthread_mutex_unlock(&lock->mutex);
}

void Semaphore_Init(char *name, Semaphore *sema, int32 value, int rank)
{
   pthread_mutex_init(&sema->mutex, NULL);
}

void Semaphore_Cleanup(Semaphore *sema)
{
   pthread_mutex_destroy(&sema->mutex);
}

void
Semaphore_Lock(Semaphore *lock)
{
   pthread_mutex_lock(&lock->mutex);
}

void
Semaphore_Unlock(Semaphore *lock)
{
   pthread_mutex_unlock(&lock->mutex);
}

