/*******************************************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 *
 ******************************************************************************/

/*
 * bdfs_object.c
 *    Implements the bdfs  host filter as a vscsi filter. For design details
 *    please refer to the wiki https://wiki.eng.vmware.com/ParaFSHostDesign
 */

#include "bdfs_filter3_int.h"
#include "scattergather.h"

VMK_ReturnStatus
WriteBitmap(BdfsObject *obj)
{
   VMK_ReturnStatus status;
   status = BdfsRWFile(obj->fid, SECTOR_SIZE, 
                       obj->bitmap, obj->bitmap->onDiskSize, BDFS_FILE_WRITE);
   if (status != VMK_OK) {
      Warning("WriteBitmap %s failed - %s", 
              obj->objectName, VMK_ReturnStatusToString(status));
   }
   return status;
}

static int
NameIndex(char *name)
{
   int hash = 0;
   char *p = name;
   while (*p != 0) {
      hash += *p;
      p++;
   }

   return hash & (BDFS_HASH_TABLE_SIZE - 1);
}

static int
OidIndex(BdfsObjectId oid)
{
   return oid & (BDFS_HASH_TABLE_SIZE - 1);
}

Bool
FindObjectByNameInt(char *name, BdfsObject **obj)
{
   BdfsObject *entry;
   int index = NameIndex(name);
   for (entry = objectTable.nameHashTable[index];
        entry != NULL && strcmp(entry->objectName, name) != 0;
        entry = entry->nextName) {
   }
   if (entry == NULL) {
      return FALSE;
   } else {
      *obj = entry;
      entry->refCount++;
      Log("FindObjectByName(%s): %d", name, entry->refCount);
      return TRUE;
   }
}

Bool
FindObjectByName(char *name, BdfsObject **obj)
{
   Bool ret;
   SP_Lock(&bdfsLock);   
   ret = FindObjectByNameInt(name, obj);
   SP_Unlock(&bdfsLock);

   return ret;
}

Bool
FindObjectByOidInt(uint64 oid, BdfsObject **obj)
{
   BdfsObject *entry;
   int index = OidIndex(oid);
   for (entry = objectTable.oidHashTable[index];
        entry != NULL && entry->oid != oid;
        entry = entry->nextOid) {
   }
   if (entry == NULL) {
      return FALSE;
   } else {
      *obj = entry;
      entry->refCount++;
      return TRUE;
   }
}

Bool
FindObjectByOid(uint64 oid, BdfsObject **obj)
{
   Bool ret;
   SP_Lock(&bdfsLock);   
   ret = FindObjectByOidInt(oid, obj);
   SP_Unlock(&bdfsLock);

   return ret;
}

void
FreeObject(BdfsObject *obj)
{
   if (obj->objectName != NULL) {
      Bdfs_Free(obj->objectName);
   }
   if (obj->fid != 0) {
      FSS_CloseFile(obj->fid);
   }
   Semaphore_Cleanup(&obj->allocSema);
   BitmapFree(obj->bitmap);

   Bdfs_Free(obj);
}

void
ReleaseObject(BdfsObject *obj)
{
   ASSERT(obj->refCount > 0);
   SP_Lock(&bdfsLock);
   obj->refCount--;
   if (obj->refCount == 0) {
      BdfsObject *cur, *prev;
      int index = NameIndex(obj->objectName);
      for (prev = NULL, cur = objectTable.nameHashTable[index];
           cur != NULL && cur != obj;
           prev = cur, cur = cur->nextName) {
      }
      ASSERT(cur != NULL);
      if (prev == NULL) {
         objectTable.nameHashTable[index] = cur->nextName;
      } else {
         prev->nextName = cur->nextName;
      }

      index = OidIndex(obj->oid);
      for (prev = NULL, cur = objectTable.oidHashTable[index];
           cur != NULL && cur != obj;
           prev = cur, cur = cur->nextOid) {
      }
      ASSERT(cur != NULL);
      if (prev == NULL) {
         objectTable.oidHashTable[index] = cur->nextOid;
      } else {
         prev->nextOid = cur->nextOid;
      }

      ASSERT(objectTable.table[obj->tableIndex] == obj);
      objectTable.table[obj->tableIndex] = NULL;
   }
   SP_Unlock(&bdfsLock);

   if (obj->refCount == 0) {
      FreeObject(obj);
   }
}

static VMK_ReturnStatus
AddObject(BdfsObject *obj)
{
   VMK_ReturnStatus status = VMK_OK;
   int i;
   int index;
   BdfsObject *tObj;

   SP_Lock(&bdfsLock);

   if (FindObjectByOidInt(obj->oid, &tObj)) {
      Warning("Object with oid %"FMT64"d already exists", obj->oid);
      SP_Unlock(&bdfsLock);
      ReleaseObject(tObj);
      return VMK_BAD_PARAM;
   }

   for (i = 0; i < BDFS_MAX_OBJECTS; i++) {
      if (objectTable.table[i] == NULL) {
         break;
      }
   }

   if (i == BDFS_MAX_OBJECTS) {
      Log("Out of slots\n");   
      status = VMK_BAD_PARAM;
      goto out;
   }

   obj->refCount++;
   obj->tableIndex = i;
   objectTable.table[i] = obj;

#ifdef notdef
   Log("Added object %s with id  %"FMT64"d in slot %d",
       obj->objectName, obj->oid, i);   
#endif

   index = OidIndex(obj->oid);
   obj->nextOid = objectTable.oidHashTable[index];
   objectTable.oidHashTable[index] = obj;

   index = NameIndex(obj->objectName);
   obj->nextName = objectTable.nameHashTable[index];
   objectTable.nameHashTable[index] = obj;

out:      

   SP_Unlock(&bdfsLock);
   return status;
}

BdfsObject *
NewObject(const char *path, BdfsObjectId oid,
          FS_FileHandleID fid, uint64 blockSize, uint64 numBlocks,
          uint32 blockDataStartOffset)
{
   BdfsObject *obj = (BdfsObject *)Bdfs_Alloc(sizeof(BdfsObject));
   if (obj == NULL) {
      return NULL;
   }
   memset(obj, 0, sizeof(*obj));
   Semaphore_Init("allocSema", &obj->allocSema, 1, SEMA_RANK_LEAF);
   obj->refCount = 1;
   obj->blockSize = blockSize;
   obj->fid = fid;
   obj->objectName = Bdfs_StrDup(path);
   obj->numBlocks = numBlocks;
   obj->freeBlocks = numBlocks;
   obj->bitmap = BitmapAlloc(numBlocks);
   if (obj->bitmap == NULL) {
      FreeObject(obj);
      return NULL;
   }   
   obj->blockDataStartOffset = blockDataStartOffset;
   obj->oid = oid;

   return obj;
}


VMK_ReturnStatus
CreateObject(char *path, BdfsObjectId oid,
             uint32 blockSize, uint32 numBlocks,
             BdfsObject **outObj)
{
   FS_FileHandleID fid;
   BdfsObject *obj = NULL;
   FSS_ObjectID foid;
   FS_FileAttributes attrs;
   BdfsObjectHeader hdr;
   VMK_ReturnStatus status;

   memset(&attrs, 0, sizeof(attrs));
   attrs.mode = 0666;
   attrs.type = FS_TYPE_REGULAR_FILE;
   status = FSS_CreateFilePath(path,
                               FS_CREATE_REGFILE,
                               &attrs, NULL, &foid);
   if (status == VMK_OK) {
      status = FSS_OpenFile(&foid, FILEOPEN_READ | FILEOPEN_WRITE, &fid);
   }

   if (status != VMK_OK) {
      return status;
   }

   obj = NewObject(path, oid, fid, blockSize, numBlocks, 0);
   if (obj == NULL) {
      status = VMK_BAD_PARAM;
      goto error;
   }
   obj->blockDataStartOffset = SECTOR_SIZE + obj->bitmap->onDiskSize;
   fid = 0;

   hdr.magic = BDFS_OBJECT_MAGIC;
   hdr.oid = oid;
   hdr.blockSize = blockSize;
   hdr.numBlocks = numBlocks;
   hdr.bitmapSize = obj->bitmap->onDiskSize;
   hdr.blockDataStartOffset = obj->blockDataStartOffset;

   Log("Writing header\n");
   status = BdfsRWFile(obj->fid, 0, &hdr, SECTOR_SIZE, 
                       BDFS_FILE_WRITE | BDFS_FILE_ZERO_OFFSET_WRITE_OK);
   Log("Wrote header\n");
   if (status != VMK_OK) {
      goto error;
   }

   Log("Writing bitmap\n");
   status = WriteBitmap(obj);
   Log("Wrote bitmap\n");
   if (status != VMK_OK) {
      goto error;
   }

   attrs.length = obj->blockDataStartOffset + ((uint64)numBlocks) * blockSize;
   Log("Setting file attributes length to %d\n", (int) attrs.length);
   status = FSS_SetFileAttributesByFH(obj->fid, 
                                      FILEATTR_SET_LENGTH | FILEATTR_UNSAFE_PREALLOCATE,
                                      &attrs);
   Log("Set file attributes\n");
   if (status != VMK_OK) {
      Warning("Failed to allocate file space: %s", VMK_ReturnStatusToString(status));
      status = VMK_BAD_PARAM;
      goto error;
   }

   status = AddObject(obj);
   if (status != VMK_OK) {
      goto error;
   }

   *outObj = obj;
   return VMK_OK;

error:
   FSS_UnlinkFilePath(path);

   if (fid != 0) {
      FSS_CloseFile(fid);
   }

   if (obj != NULL) {
      FreeObject(obj);
   }

   return status;
}


VMK_ReturnStatus
OpenObject(char *path, BdfsObject **outObj)
{
   int i;
   FS_FileHandleID fid = 0;
   uint8 buffer[SECTOR_SIZE];
   BdfsObjectHeader *hdr;
   BdfsObject *obj = NULL;
   VMK_ReturnStatus status;

   if (FindObjectByName(path, &obj)) {
      Log("Returning object with id  %"FMT64"d\n", obj->oid);         
      *outObj = obj;
      obj = NULL;
      status = VMK_OK;
      goto out;
   }

   status = FSS_OpenFilePath(path, FILEOPEN_READ | FILEOPEN_WRITE, &fid);
   if (status != VMK_OK) {
      Log("Open(%s) failed with %s", path, VMK_ReturnStatusToString(status));
      goto out;
   }

   status = BdfsRWFile(fid, 0, buffer, SECTOR_SIZE, BDFS_FILE_READ);
   if (status != VMK_OK) {
      goto out;
   }

   hdr = (BdfsObjectHeader *)buffer;

#ifdef notdef
   Log("object %s", path);
   Log("magic 0x%x oid %"FMT64"d blockSize %d numBlocks %d", 
       hdr->magic, hdr->oid,
       (int)hdr->blockSize, (int)hdr->numBlocks);
#endif

   obj = NewObject(path, hdr->oid, fid, hdr->blockSize, hdr->numBlocks,
                   hdr->blockDataStartOffset);
   if (obj == NULL) {
      status = VMK_BAD_PARAM;
      goto out;
   }
   fid = 0;

   if (hdr->bitmapSize != obj->bitmap->onDiskSize) { 
      Warning("Invalid bitmap size in header (%d != %d)",
              hdr->bitmapSize, obj->bitmap->onDiskSize);
      goto out;
   }

   status = BdfsRWFile(obj->fid, SECTOR_SIZE, obj->bitmap,
                       obj->bitmap->onDiskSize, BDFS_FILE_READ);
   if (status != VMK_OK) {
      goto out;
   }   
   obj->freeBlocks = 0;
   for (i = 0; i < obj->numBlocks; i++) {
      if (BitmapIsBitSet(obj->bitmap, i)) {
         obj->freeBlocks++;
      }
   }

   Log("object %s: blockSize %d numBlocks %d freeBlocks %d",
       path, (int)obj->blockSize, (int)obj->numBlocks, (int)obj->freeBlocks);

   status = AddObject(obj);
   if (status != VMK_OK) {
      goto out;
   }

   *outObj = obj;
   obj = NULL;

out:
   if (obj != NULL) {
      FreeObject(obj);
   }
   if (fid != 0) {
      FSS_CloseFile(fid);
   }

   return status;
}

VMK_ReturnStatus
BlockIO(BdfsObject *obj, BdfsBlockNumber blockNum, 
        SG_Array *sgArr, uint64 blockOffset, Bool isRead,
        Async_Token *token)
{
   int i;
   VMK_ReturnStatus status;
   int bytes = 0;
   uint64 writeOffset;

   if (BitmapIsBitSet(obj->bitmap, blockNum)) {
      Log("Block %d isn't allocated", blockNum);
      return VMK_BAD_PARAM;
   }

   writeOffset = obj->blockDataStartOffset + blockNum * obj->blockSize + blockOffset;

   for (i = 0; i < sgArr->length; i++) {
      sgArr->sg[i].offset = writeOffset + bytes;
      bytes += sgArr->sg[i].length;
   }

   if (bytes % SECTOR_SIZE != 0) {
      Log("Invalid sg array length %d to read or write", bytes);
      return VMK_BAD_PARAM;
   } else if (bytes + blockOffset > obj->blockSize) {
      Log("IO past end of block\n");
      return VMK_BAD_PARAM;
   }

   status = FSS_AsyncFileIO(obj->fid, sgArr, token, 
                            isRead ? FS_READ_OP : FS_WRITE_OP);
   if (status != VMK_OK) {
      Warning("FSS_AsyncFileIO %s failed - %s", 
              obj->objectName, 
              VMK_ReturnStatusToString(status));
   }
   return status;
}

VMK_ReturnStatus
RawIO(BdfsObject *obj, SG_Array *sgArr, uint64 objOffset, Async_Token *token)
{
   int i;
   VMK_ReturnStatus status;
   int bytes = 0;

   for (i = 0; i < sgArr->length; i++) {
      sgArr->sg[i].offset = objOffset + bytes;
      bytes += sgArr->sg[i].length;
   }

   if (bytes % SECTOR_SIZE != 0) {
      Log("Invalid sg array length %d to read or write", bytes);
      return VMK_BAD_PARAM;
   }

   status = FSS_AsyncFileIO(obj->fid, sgArr, token, FS_READ_OP);
   if (status != VMK_OK) {
      Warning("FSS_AsyncFileIO %s failed - %s", 
              obj->objectName, 
              VMK_ReturnStatusToString(status));
   }
   return status;
}

VMK_ReturnStatus
AllocateBlock(BdfsObject *obj, BdfsBlockNumber *blockNum)
{
   int32 newBlockNum;
   VMK_ReturnStatus status = VMK_OK;

   Semaphore_Lock(&obj->allocSema);

   newBlockNum = BitmapFindSetBit(obj->bitmap);
   if (newBlockNum < 0) {
      Log("Out of space in object\n");
      status = VMK_BAD_PARAM;
      goto out;
   }

   if (!BitmapClearBit(obj->bitmap, newBlockNum)) {
      Warning("Failed to clear bit %d\n", newBlockNum);
      status = VMK_BAD_PARAM;
      goto out;
   }

   status = WriteBitmap(obj);

   if (status != VMK_OK) {
      Warning("Failed to write the bitmap");
      BitmapSetBit(obj->bitmap, newBlockNum);
      status = VMK_BAD_PARAM;
      goto out;
   }

   *blockNum = newBlockNum;
   obj->freeBlocks--;
   ASSERT(obj->freeBlocks >= 0);

out:

   Semaphore_Unlock(&obj->allocSema);

   return status;
}

VMK_ReturnStatus
StatObject(BdfsObject *obj, BdfsObjectInfo *info)
{
   info->blockSize = obj->blockSize;
   info->numBlocks = obj->numBlocks;
   info->freeBlocks = obj->freeBlocks;
   info->oid = obj->oid;
   strncpy(info->name, obj->objectName, sizeof(info->name) - 1);
   info->name[sizeof(info->name) - 1] = 0;
   return VMK_OK;
}

VMK_ReturnStatus
StatBlock(BdfsObject *obj, BdfsBlockNumber blockNum, BdfsBlockInfo *info)
{
   info->blockNum = blockNum;
   info->blockSize = obj->blockSize;
   info->oid = obj->oid;

   return VMK_OK;
}

VMK_ReturnStatus 
FreeBlock(BdfsObject *obj, BdfsBlockNumber blockNum)
{
   VMK_ReturnStatus status = VMK_OK;
   Semaphore_Lock(&obj->allocSema);

   if (BitmapIsBitSet(obj->bitmap, blockNum)) {
      Warning("Block %d bit is set\n", blockNum);
      status = VMK_BAD_PARAM;
      goto out;
   }

   if (!BitmapSetBit(obj->bitmap, blockNum)) {
      Warning("Set bit failed\n");
      ASSERT(0);
      status = VMK_BAD_PARAM;
      goto out;
   }

   if (WriteBitmap(obj) != VMK_OK) {
      Warning("Failed to write bitmap");
      BitmapClearBit(obj->bitmap, blockNum);
      status = VMK_BAD_PARAM;
      goto out;
   }

   obj->freeBlocks++;
   ASSERT(obj->freeBlocks <= obj->numBlocks);

out:

   Semaphore_Unlock(&obj->allocSema);

   return status;
}

VMK_ReturnStatus
GetBlockList(BdfsObject *obj, 
             BdfsBlockInfo *blockList, int *blockListLength, 
             int *nextBlock, uint32 *eof)
{
   BdfsBlockInfo *infoPtr = blockList;
   int foundBlocks = 0;
   int i;
   if (*nextBlock >= obj->numBlocks) {
      Log("nextBlock %d > numBlocks %d\n", *nextBlock, obj->numBlocks);
      return VMK_BAD_PARAM;
   }

   Semaphore_Lock(&obj->allocSema);

   for (i = *nextBlock; i < obj->numBlocks; i++) {
      if (!BitmapIsBitSet(obj->bitmap, i)) {
         infoPtr->blockNum = i;
         infoPtr->blockSize = obj->blockSize;
         infoPtr->oid = obj->oid;
         infoPtr++;
         foundBlocks++;
         if (foundBlocks == *blockListLength) {
            if (i == obj->numBlocks - 1) {
               *eof = TRUE;
            } else {
               *eof = FALSE;
               *nextBlock = i + 1;
            }
            return VMK_OK;
         }
      }
   }

   Semaphore_Unlock(&obj->allocSema);

   *blockListLength = foundBlocks;
   *eof = TRUE;

   return VMK_OK;
}

VMK_ReturnStatus
GetObjectList(BdfsObjectInfo *objectList, int *objectListLength, 
              int *nextObject, uint32 *eof)
{
   BdfsObjectInfo *infoPtr = objectList;
   int foundObjects = 0;
   int i;
   if (*nextObject > BDFS_MAX_OBJECTS) {
      Log("nextObject %d > BDFS_MAX_OBJECTS %d\n", *nextObject, BDFS_MAX_OBJECTS);
      return VMK_BAD_PARAM;
   }

   SP_Lock(&bdfsLock);

   for (i = *nextObject; i < BDFS_MAX_OBJECTS; i++) {
      if (objectTable.table[i] != NULL) {
         strncpy(infoPtr->name, objectTable.table[i]->objectName, sizeof(infoPtr->name));
         infoPtr->name[sizeof(infoPtr->name) - 1] = 0;
         infoPtr->blockSize = objectTable.table[i]->blockSize;
         infoPtr->numBlocks = objectTable.table[i]->numBlocks;
         infoPtr->freeBlocks = objectTable.table[i]->freeBlocks;
         infoPtr->oid = objectTable.table[i]->oid;
         infoPtr++;         
         foundObjects++;
         if (foundObjects == *objectListLength) {
            if (i == BDFS_MAX_OBJECTS - 1) {
               *eof = TRUE;
            } else {
               *eof = FALSE;
               *nextObject = i + 1;
            }
            return VMK_OK;
         }
      }
   }

   SP_Unlock(&bdfsLock);

   *objectListLength = foundObjects;
   *eof = TRUE;

   return VMK_OK;
}
