#ifndef _BDFS_OBJECT_H_
#define _BDFS_OBJECT_H_

#include "semaphore_ext.h"

#define BDFS_OBJECT_MAGIC 0xb1d9c2a8

typedef struct BdfsObjectHeader {
   uint32 magic;
   uint32 _pad;   
   uint64 oid;
   uint64 blockSize;
   uint64 numBlocks;
   uint32 bitmapSize;
   uint32 blockDataStartOffset;
} BdfsObjectHeader;

typedef struct BdfsObject {
   struct BdfsObject    *nextName;
   struct BdfsObject    *nextOid;
   Semaphore            allocSema;
   int                  refCount;
   uint64               oid;
   int                  tableIndex;
   int                  blockSize;
   int                  numBlocks; 
   uint32               blockDataStartOffset;
   int                  freeBlocks;
   char                 *objectName;
   FS_FileHandleID      fid;
   BdfsBitmap           *bitmap;
} BdfsObject;

#define BDFS_MAX_OBJECTS        128
#define BDFS_HASH_TABLE_SIZE    128

typedef struct BdfsObjectTable {
   BdfsObject *table[BDFS_MAX_OBJECTS];
   BdfsObject *nameHashTable[BDFS_HASH_TABLE_SIZE];
   BdfsObject *oidHashTable[BDFS_HASH_TABLE_SIZE];
} BdfsObjectTable;

void FreeObject(BdfsObject *obj);
VMK_ReturnStatus OpenObject(char *path, BdfsObject **obj);
VMK_ReturnStatus CreateObject(char *path,  BdfsObjectId oid,
                              uint32 blockSize, uint32 numBlocks,
                              BdfsObject **obj);
VMK_ReturnStatus StatObject(BdfsObject *obj, BdfsObjectInfo *info);                              
VMK_ReturnStatus AllocateBlock(BdfsObject *obj, BdfsBlockNumber *blockNumber);
VMK_ReturnStatus FreeBlock(BdfsObject *obj, BdfsBlockNumber blockNumber);
VMK_ReturnStatus StatBlock(BdfsObject *obj, BdfsBlockNumber blockNumber,
                           BdfsBlockInfo *info);
VMK_ReturnStatus GetObjectList(BdfsObjectInfo *objectList, int *objectListLength,
                               int *nextObject, uint32 *eof);
VMK_ReturnStatus GetBlockList(BdfsObject *obj, BdfsBlockInfo *blockList, 
                              int *blockListLength,
                              int *nextBlock, uint32 *eof);
void ReleaseObject(BdfsObject *obj);
Bool FindObjectByOid(uint64 oid, BdfsObject **obj);
Bool FindObjectByName(char *name, BdfsObject **obj);
VMK_ReturnStatus BlockIO(BdfsObject *obj, BdfsBlockNumber blockNumber,
                         SG_Array *sgArr, uint64 blockOffset, Bool isRead, 
                         Async_Token *token);
VMK_ReturnStatus RawIO(BdfsObject *obj, SG_Array *sgArr, uint64 objOffset,
                       Async_Token *token);
#endif
