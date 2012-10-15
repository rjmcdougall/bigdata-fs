#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <dlfcn.h>
#include <unistd.h>

#include "vm_basic_types.h"
#include "vm_basic_asm.h"

#include "bdfs_filter3_int.h"
#include "bdfs_bitmap.h"
#include "bdfs_object.h"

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

char *
Bdfs_StrDup(const char *str)
{
   char *result = Bdfs_Alloc(strlen(str) + 1);
   strcpy(result, str);
   return result;
}

void *
Bdfs_Alloc(int size) 
{
   void *ptr = malloc(size);

   return ptr;
}

void
Bdfs_Free(void *ptr) 
{
   free(ptr);
}


VMK_ReturnStatus
FSS_CloseFile(uint64 fd)
{
   printf("FSS_CloseFile %d\n", fd);
   close((int)fd);
   return VMK_OK;
}

VMK_ReturnStatus
FSS_CreateFilePath(const char *filePath, uint32 createFlags,
                   FS_FileAttributes *attrs, void *data, FSS_ObjectID *oid)
{
   int fd = open(filePath, O_CREAT | O_RDWR | O_TRUNC, 0666);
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

VMK_ReturnStatus
FSS_OpenFilePath(const char *filePath, uint32 flags, FS_FileHandleID *fileHandleID)
{
   int openFlags = 0;
   if ((flags & (FILEOPEN_READ | FILEOPEN_WRITE)) == (FILEOPEN_READ | FILEOPEN_WRITE)) {
      openFlags = O_RDWR;
   } else if (flags & FILEOPEN_WRITE) {
      openFlags = O_WRONLY;
   } else if (flags & FILEOPEN_READ) {
      openFlags = O_RDONLY;
   }

   int fd = open(filePath, openFlags);
   if (fd < 0) {
      if (errno == ENOENT) {
         return VMK_NOT_FOUND;
      } else {
         return VMK_BAD_PARAM;
      }
   } else {
      *fileHandleID = fd;
      return VMK_OK;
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
   lseek(fhid, offset, SEEK_SET);
   if (flags & BDFS_FILE_READ) {
      int len = read(fhid, data, length);
      if (len < 0) {
         perror("read");
         return VMK_BAD_PARAM;
      } else if (len != length) {
         fprintf(stderr, "Short read\n");
         return VMK_BAD_PARAM;
      }
      return VMK_OK;
   } else {
      int len = write(fhid, data, length);
      if (len < 0) {
         perror("write");
         return VMK_BAD_PARAM;
      } else if (len != length) {
         fprintf(stderr, "Short write\n");
         return VMK_BAD_PARAM;
      }
      return VMK_OK;
   }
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

VMK_ReturnStatus
FSS_SetFileAttributesByFH(FS_FileHandleID fileHandleID,
                          uint16 opFlags,
                          const FS_FileAttributes *attrs)
{
   return VMK_OK;
}

void
StubInit(void)
{
   pthread_mutex_init(&bdfsLock.mutex, NULL);
}

#ifdef notdef

static void *freeBrk;
static int inFreeMalloc;

void *malloc(size_t size)
{
   static void *(*real_malloc)(size_t);
   if (real_malloc == NULL) {
      static int fetchingMalloc = 0;
      if (fetchingMalloc) {
         return sbrk(size);
      }

      fetchingMalloc = 1;

      real_malloc = dlsym(RTLD_NEXT, "malloc");

      fetchingMalloc = 0;

      // freeBrk = sbrk(0);
      // printf("freeBrk: %p\n", freeBrk);
   }

   void *result = real_malloc(size);
   if (!inFreeMalloc) {
      inFreeMalloc = 1;
      printf("malloc(%d) => %p\n", size, result);
      inFreeMalloc = 0;
   }
   return result;
}

void free(void *ptr)
{
   static void (*real_free)(void *);
   if (real_free == NULL) {
      static int fetchingFree;
      if (fetchingFree) {
         write(1, "G\n", 2);
         return;
      }

      write(1, "F\n", 2);
      fetchingFree = 1;

      real_free = dlsym(RTLD_NEXT, "free");

      fetchingFree = 0;
   }

   if (ptr != NULL && !inFreeMalloc) {
      inFreeMalloc = 1;
      printf("free(%p)\n", ptr);
      inFreeMalloc = 0;
   }
   real_free(ptr);
}

#endif
