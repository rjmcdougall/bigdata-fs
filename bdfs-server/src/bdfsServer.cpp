#define FUSE_USE_VERSION 26

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <scsi/sg.h>
#include <errno.h>
#include <unistd.h>
#include <sys/time.h>
#include <pthread.h>

#include <scsi_defs.h>
#include <bdfs_filter3_defs.h>

#include "bdfsServer.h"
#include "bdfs_scsi.h"

#define SECTOR_SIZE 512

#define BLOCK_LEN 512

struct sg_io_hdr *p_hdr;
static int devFd;

const int BdfsServer::newFileBlockSize = 8192;

using namespace std;

static int64_t minBlockSize, maxBlockSize;
static map<BdfsObjectId, BdfsServer::ObjectInfo *> bdfsObjectOidMap;
static map<int64_t, vector<BdfsServer::ObjectInfo *> > bdfsObjectSizeMap;

static int64_t nextFileHandle = 1000;

static FILE *logFP;

static int
StatObject(uint64 oid, BdfsObjectInfo *info)
{
   struct BdfsStatObjectCDB cdb;
   cdb.command = SCSI_CMD_BDFS_STAT_OBJECT;
   cdb.oid = oid;

   p_hdr->dxfer_len = sizeof(*info);
   p_hdr->dxferp = info;
   p_hdr->dxfer_direction = SG_DXFER_FROM_DEV;
   p_hdr->cmdp = (unsigned char *)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   return SCSIIssueCommand(p_hdr, "StatObject");
}

static int
OpenObject(const string& objectName, uint64 oid, BdfsServer::ObjectInfo *obj)
{
   int argsLen = sizeof(BdfsOpenCreateObjectArgs) + objectName.length() + 1;
   BdfsOpenCreateObjectArgs *args = (BdfsOpenCreateObjectArgs *)malloc(argsLen);
   args->oid = oid;
   args->nameLen = objectName.length();
   strcpy(args->name, objectName.c_str());

   struct BdfsOpenObjectCDB cdb;
   cdb.command = SCSI_CMD_BDFS_OPEN_OBJECT;

   p_hdr->dxfer_len = argsLen;
   p_hdr->dxferp = args;
   p_hdr->dxfer_direction = SG_DXFER_TO_DEV;
   p_hdr->cmdp = (unsigned char *)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   int status = SCSIIssueCommand(p_hdr, "OpenObject");
   if (status == 0) {
      obj->oid = oid;
      status = StatObject(obj->oid, &obj->info);
      if (status == 0) {
         fprintf(logFP, "OpenObject: oid=%llx name=%s,%s numblocks=%d freeblocks=%d\n",
                 obj->info.oid, objectName.c_str(), obj->info.name, obj->info.numBlocks,
                 obj->info.freeBlocks);
      }
   } else {
      fprintf(stderr, "Open failed\n");
   }

   return status;
}

static int
AllocateBlock(BdfsServer::ObjectInfo *obj, BdfsBlockNumber *blockNum)
{
   struct BdfsAllocBlockCDB cdb;
   cdb.command = SCSI_CMD_BDFS_ALLOC_BLOCK;
   cdb.oid = obj->oid;

   p_hdr->dxfer_len = sizeof(*blockNum);
   p_hdr->dxferp = blockNum;
   p_hdr->dxfer_direction = SG_DXFER_FROM_DEV;
   p_hdr->cmdp = (unsigned char*)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   return SCSIIssueCommand(p_hdr, "AllocateBlock");
}

static int
FreeBlock(BdfsServer::ObjectInfo *obj, BdfsBlockNumber blockNum)
{
   struct BdfsFreeBlockCDB cdb;
   cdb.command = SCSI_CMD_BDFS_FREE_BLOCK;
   cdb.oid = obj->oid;
   cdb.blockNum = blockNum;

   p_hdr->dxfer_len = 0;
   p_hdr->dxferp = NULL;
   p_hdr->dxfer_direction = SG_DXFER_NONE;
   p_hdr->cmdp = (unsigned char*)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   return SCSIIssueCommand(p_hdr, "FreeBlock");
}

static int
ReadBlock(BdfsServer::ObjectInfo *obj, BdfsBlockNumber blockNum, 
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
   p_hdr->cmdp = (unsigned char*)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   return SCSIIssueCommand(p_hdr, "ReadBlock");
}

static int
WriteBlock(BdfsServer::ObjectInfo *obj, BdfsBlockNumber blockNum, 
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
   p_hdr->cmdp = (unsigned char*)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   return SCSIIssueCommand(p_hdr, "WriteBlock");
}

static int
WriteBlockSG(BdfsServer::ObjectInfo *obj, BdfsBlockNumber blockNum, 
             uint64 offset, int dataLen, sg_iovec *sg, int sgLen)
{
  //  printf("blockNum %d offset %d len %d\n", (int)blockNum, (int)offset, (int)dataLen);

   if ((offset & (BDFS_IO_BLOCK_SIZE - 1)) != 0) {
      printf("Invalid offset 0x%x\n", offset);
      return 1;
   }

   BdfsRWBlockCDB cdb;
   cdb.command = SCSI_CMD_BDFS_WRITE_BLOCK;
   cdb.oid = obj->oid;
   cdb.vsn = (uint32)((blockNum * obj->info.blockSize + offset) >> BDFS_IO_BLOCK_SIZE_SHIFT);

   p_hdr->dxferp = sg;
   p_hdr->dxfer_len = dataLen;
   p_hdr->iovec_count = sgLen;
   p_hdr->dxfer_direction = SG_DXFER_TO_DEV;
   p_hdr->cmdp = (unsigned char*)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   int status = SCSIIssueCommand(p_hdr, "WriteBlock");
   p_hdr->iovec_count = 0;
   return status;
}

void
BdfsServer::BuildObjectList()
{
   bdfsDB->GetObjectList(bdfsObjectList);
   for (int i = 0; i < bdfsObjectList.size(); i++) {
      AddObject(bdfsObjectList[i]->name, bdfsObjectList[i]->oid);
   }
}

void
BdfsServer::AddObject(const string& name, BdfsObjectId oid)
{
   BdfsServer::ObjectInfo *obj = new ObjectInfo;
   if (OpenObject(name, oid, obj) != 0) {
      printf("Failed to open object %s, %lld\n", name.c_str(), oid);
      delete obj;
   } else if (obj->info.blockSize < newFileBlockSize) {
      fprintf(logFP, "BuildObjectList: obj block size too small\n");
      delete obj;
      return;
   } else {
      bdfsObjectOidMap[oid] = obj;
      if (obj->info.blockSize > maxBlockSize) {
         maxBlockSize = obj->info.blockSize;
      } 
      if (minBlockSize == 0 || obj->info.blockSize < minBlockSize) {
         minBlockSize = obj->info.blockSize;
      }

      map<int64_t, vector<ObjectInfo *> >::iterator it = 
         bdfsObjectSizeMap.find(obj->info.blockSize);
      if (it == bdfsObjectSizeMap.end()) {
         vector<ObjectInfo *> vec;
         vec.push_back(obj);
         bdfsObjectSizeMap[obj->info.blockSize] = vec;
      } else {
         it->second.push_back(obj);
      }
   }
}

BdfsServer::Status
BdfsServer::CreateObject(const string& objectName, int64_t blockSize, int64_t numBlocks)
{
   struct timeval tv;
   gettimeofday(&tv, NULL);
   BdfsObjectId oid = (uint64)(tv.tv_sec) * 1000000 + tv.tv_usec;

   int argsLen = sizeof(BdfsOpenCreateObjectArgs) + objectName.length() + 1;
   BdfsOpenCreateObjectArgs *args = (BdfsOpenCreateObjectArgs *)malloc(argsLen);
   args->oid = oid;
   args->nameLen = objectName.length();
   strcpy(args->name, objectName.c_str());

   struct BdfsCreateObjectCDB cdb;
   cdb.command = SCSI_CMD_BDFS_CREATE_OBJECT;
   cdb.blockSize = blockSize;
   cdb.numBlocks = numBlocks;

   p_hdr->dxfer_len = argsLen;
   p_hdr->dxferp = args;
   p_hdr->dxfer_direction = SG_DXFER_TO_DEV;
   p_hdr->cmdp = (unsigned char *)&cdb;
   p_hdr->cmd_len = sizeof(cdb);

   int status = SCSIIssueCommand(p_hdr, "CreateObject");   
   if (status == 0) {
      bdfsDB->AddObjectMapping(objectName, oid);
      AddObject(objectName, oid);
      return SUCCESS;
   } else {
      return FAILURE;
   }
}

BdfsServer::Status 
BdfsServer::CreateFile(const string& path, FsPermission permission,
                       bool overwrite, int replication,
                       int64_t blockSize, FileHandle& handle)
{
#ifdef DEBUG
   fprintf(logFP, "BdfsServer::Create: %s\n", path.c_str()); fflush(logFP);
#endif

   try {
      BdfsDB::FileDescriptor desc;
      bdfsDB->GetFile(path, desc);
      return EXISTS;
   } catch (exception& ex) {
   }

   if (bdfsObjectSizeMap.find(blockSize) == bdfsObjectSizeMap.end()) {
      fprintf(logFP, "BdfsServer::createFile: No object with block size %lld\n", 
              blockSize);
      return FAILURE;
   }

   int lastSlash = path.find_last_of('/');
   string dirPath = path.substr(0, lastSlash);

#ifdef DEBUG
   fprintf(logFP, "BdfsServer::create index %d dirPath %s\n", lastSlash, dirPath.c_str());
#endif

   if (dirPath.length() != 1) {
      try {
         BdfsDB::FileDescriptor desc;
         bdfsDB->GetFile(dirPath, desc);
         if (!desc.isDirectory) {
            return NOT_DIRECTORY;
         }
      } catch (exception& ex) {
         return NOT_FOUND;   
      }
   }

   handle = nextFileHandle++;
   FileInfo *fi = new FileInfo(path, handle, NULL, blockSize, true);
   nameMap[path] = fi;
   handleMap[handle] = fi;

   return SUCCESS;
}

BdfsServer::Status 
BdfsServer::Open(const string& path, FileHandle& handle)
{
   map<string, FileInfo *>::iterator it;
   handle = NULL;

   it = nameMap.find(path);
   if (it != nameMap.end()) {
      handle = it->second->handle;
      if (it->second->desc != NULL) {
         it->second->refCount++;
#ifdef DEBUG
         fprintf(logFP, "BdfsServer::Open found a fileinfo in memory: size %d blockSize %d\n",
               (int)it->second->desc->size, (int)it->second->desc->blockSize);
#endif
         return SUCCESS;
      }
      else {
        fprintf(logFP, "BdfsServer::Open: null desc in fi\n");
      }
   }

   BdfsDB::FileDescriptor *desc = new BdfsDB::FileDescriptor();
   try {
      bdfsDB->GetFile(string(path), *desc);
#ifdef DEBUG
      fprintf(logFP, "BdfsServer::Open: size %d blockSize %d\n",
            (int)desc->size, (int)desc->blockSize);
#endif
      if (handle == NULL) {
        handle = nextFileHandle++;
      }
      FileInfo *fi = new FileInfo(path, handle, desc, desc->blockSize, false);
      nameMap[path] = fi;
      handleMap[handle] = fi;
      return SUCCESS;
   } catch (exception& ex) {
      delete desc;
      return NOT_FOUND;
   }
}

   BdfsServer::Status 
BdfsServer::Flush(FileHandle handle)
{
   int status = 0;

#ifdef DEBUG
   fprintf(logFP, "BdfsServer::Flush: %lld\n", handle);
#endif

   map<int64_t, FileInfo *>::iterator it = handleMap.find(handle);
   if (it == handleMap.end()) {
      fprintf(logFP, "BdsServer::Flush: Couldn't find handle %lld\n", handle);
      return INVALID_HANDLE;
   }
   FileInfo *fi = it->second;

   if (fi->desc == 0 || fi->desc->size == 0) {
      return NewFile(fi);
   } else {
      return AppendFile(fi);
   }
}

   BdfsServer::Status 
BdfsServer::NewFile(FileInfo *fi)
{
   if (fi->appendBlockIds.size() == 0 && fi->appendOffset <= minBlockSize / 2) {
      NewFileInDB(fi);
   } else {
      NewFileOnDisk(fi);
   }
}

   BdfsServer::Status
BdfsServer::NewFileInDB(FileInfo *fi)
{
   try {
      bdfsDB->AddFile(fi->path, fi->appendOffset, fi->blockSize, fi->appendBlocks);
      return SUCCESS;
   } catch (exception& ex) {
      fprintf(logFP, "AddFile failed\n");
      return FAILURE;
   }

}

   void
BdfsServer::FreeBlockIds(vector<BdfsDB::BlockId> &blockIds)
{
   for (int i = 0; i < blockIds.size(); i++) {
      map<BdfsObjectId, ObjectInfo *>::iterator iter = 
         bdfsObjectOidMap.find(blockIds[i].oid);
      FreeBlock(iter->second, blockIds[i].blockNum);
      iter->second->info.freeBlocks++;
   }
   blockIds.clear();
}

   BdfsServer::Status
BdfsServer::NewFileOnDisk(FileInfo *fi)
{
   BdfsServer::Status status = SUCCESS;

   if (fi->lastWrittenBlockOffset < fi->appendOffset) {
      status = WriteNextBlock(fi);
      if (status != SUCCESS) {
         fprintf(logFP, "NewFileOnDisk: Failed to write final block\n");
      }
   }

   if (status == SUCCESS) {
      try {
         bdfsDB->AddFile(fi->path, fi->appendOffset, 
               fi->blockSize, fi->appendBlockIds);
         fi->appendBlockIds.clear();
      } catch (exception& ex) {
         fprintf(logFP, "AddFile failed\n");
         status = FAILURE;
      }
   }

   return status;
}

   BdfsServer::Status 
BdfsServer::AppendFile(FileInfo *fi)
{
   return FAILURE;
}

   BdfsServer::Status 
BdfsServer::Write(FileHandle handle, const void *buf, int64_t size, int64_t offset)
{
#ifdef DEBUG
   fprintf(logFP, "BdfsServer::Write: %lld %d @ %d\n", handle, (int)size, (int)offset);
#endif
   Status status;

   map<int64_t, FileInfo *>::iterator it = handleMap.find(handle);
   if (it == handleMap.end()) {
      fprintf(logFP, "BdsServer::Write: Couldn't find handle %lld\n", handle);
      return INVALID_HANDLE;
   }

   FileInfo *fi = it->second;
   if (!fi->appending) {
      fprintf(logFP, "BdfsServer::Write: File not open for appending\n");
      return PERMISSION_DENIED;
   } else if (offset != fi->appendOffset) {
      fprintf(logFP, "BdfsServer::Write: Not appending at last offset\n");
      return INVALID_ARGUMENT;
   }

   while(size > 0) {
      if (fi->appendBlockOffset == 0) {
         if (fi->appendBlocks.size() == fi->appendBlockIndex) {
            void *alignedData;
            posix_memalign(&alignedData, PAGE_SIZE, newFileBlockSize);
            BdfsDB::ByteArray *bytes = 
               new BdfsDB::ByteArray((unsigned char *)alignedData, newFileBlockSize);
            fi->appendBlocks.push_back(bytes);
         }
      }
      BdfsDB::ByteArray *data = fi->appendBlocks[fi->appendBlockIndex];
      int toCopy;
      if (fi->appendBlockOffset + size > data->length) {
         toCopy = data->length - fi->appendBlockOffset;
      } else {
         toCopy = size;
      }

      memcpy(data->bytes + fi->appendBlockOffset, buf, toCopy);

      buf = (char *)buf + toCopy;
      fi->appendOffset += toCopy;
      fi->appendBlockOffset += toCopy;
      if (fi->appendBlockOffset == data->length) {
         fi->appendBlockOffset = 0;
         if (fi->appendOffset - fi->lastWrittenBlockOffset == fi->blockSize) {
            status = WriteNextBlock(fi);
            if (status != SUCCESS) {
               return status;
            }
            fi->appendBlockIndex = 0;
         } else {
            fi->appendBlockIndex++;         
         }
      }
      size -= toCopy;
   }

   return SUCCESS;
}

   BdfsServer::ObjectInfo *
BdfsServer::SelectAllocationObject(int64_t blockSize)
{
   map<int64_t, vector<ObjectInfo *> >::iterator it = bdfsObjectSizeMap.find(blockSize);
   if (it == bdfsObjectSizeMap.end()) {
      fprintf(logFP, "BdfsServer::SelectAllocationObject: No object with size %lld\n", 
            blockSize);
      return NULL;
   }
   for (int i = 0; i < it->second.size(); i++) {
      if (it->second[i]->info.freeBlocks > 0) {
         return it->second[i];
      }
   }

   fprintf(logFP, "BdfsServer::SelectAllocationObject: No objects with free space\n");
   return NULL;
}

   void
BdfsServer::ReportAllocationError(ObjectInfo *obj)
{
}

   BdfsServer::Status
BdfsServer::AllocateBlock(FileInfo *fi, ObjectInfo*& obj, BdfsBlockNumber& blockNum)
{
   while (true) {
      obj = SelectAllocationObject(fi->blockSize);
      if (obj == NULL) {
         fprintf(logFP, "No objects of size %d with free space\n", fi->blockSize);
         return FAILURE;
      }
      if (::AllocateBlock(obj, &blockNum) != 0) {
         ReportAllocationError(obj);
         continue;
      }
      obj->info.freeBlocks--;
      fi->appendBlockIds.push_back(BdfsDB::BlockId(obj->oid, blockNum));
      return SUCCESS;
   }
}

   BdfsServer::Status
BdfsServer::WriteNextBlock(FileInfo *fi)
{
   // fprintf(logFP, "WriteNextBlock: Writing block @ %d\n", fi->appendOffset);

   int appendBlockCount = fi->appendBlockIndex + 1;
   if (appendBlockCount * newFileBlockSize > fi->blockSize) {
      fprintf(logFP, "WriteNextBlock: Too much data\n");
      abort();
      return FAILURE;
   }

   BdfsBlockNumber blockNum;
   ObjectInfo *obj;
   Status status = AllocateBlock(fi, obj, blockNum);
   if (status != SUCCESS) {
      return status;
   }

#define MAX_SG_PAGES 128

   int sgLen;
   int maxEntries = MAX_SG_PAGES / (newFileBlockSize / PAGE_SIZE);
   if (appendBlockCount > maxEntries) {
      sgLen = maxEntries;
   } else {
      sgLen = appendBlockCount;
   }
   sg_iovec sg[sgLen];

   int blockOffset = 0;
   int sgIndex = 0;
   int sgDataLen = 0;
   for (int i = 0; i < appendBlockCount; i++) {
      BdfsDB::ByteArray *data = fi->appendBlocks[i];
      sg[sgIndex].iov_base = data->bytes;
      sg[sgIndex].iov_len = data->length;
      sgIndex++;
      sgDataLen += data->length;
      if (sgIndex == sgLen) {
         if (WriteBlockSG(obj, blockNum, blockOffset, sgDataLen, sg, sgLen) != 0) {
            fprintf(logFP, "BdfsServer::WriteNewBlock: Failed to write block\n");
            if (WriteBlockSG(obj, blockNum, blockOffset, sgDataLen, sg, sgLen) != 0) {
               fprintf(logFP, "BdfsServer::WriteNewBlock: Failed to write block again\n");
               return FAILURE;
            } else {
               fprintf(logFP, "BdfsServer::WriteNewBlock: 2nd write worked\n");
            }
         }
         blockOffset += sgDataLen;
         sgIndex = 0;
         sgDataLen = 0;
      }
   }
   // fprintf(logFP, "sgIndex=%d sgLen=%d\n", sgIndex, sgLen);

   if (sgIndex != 0) {
      if (WriteBlockSG(obj, blockNum, blockOffset, sgDataLen, sg, sgIndex)) {
         fprintf(logFP, "BdfsServer::WriteNewBlock: Failed to write block\n");
         if (WriteBlockSG(obj, blockNum, blockOffset, sgDataLen, sg, sgIndex) != 0) {
            fprintf(logFP, "BdfsServer::WriteNewBlock: Failed to write block again\n");
            return FAILURE;
         }
      }
   }

   ASSERT(blockOffset == fi->blockSize);
   fi->lastWrittenBlockOffset += fi->blockSize;

   return SUCCESS;
}

   BdfsServer::Status
BdfsServer::Read(FileHandle handle, void *buf, int64_t size, int64_t offset,
      int64_t& bytesRead)
{
#ifdef DEBUG
   fprintf(logFP, "BdfsServer::Read: %lld %d %d\n", 
         handle, (int)size, (int)offset); fflush(logFP);
#endif

   map<int64_t, FileInfo *>::iterator it = handleMap.find(handle);
   if (it == handleMap.end()) {
      fprintf(logFP, "BdsServer::Read: Couldn't find handle %lld\n", handle);
      return INVALID_HANDLE;
   }

   FileInfo *fi = it->second;

   bytesRead = 0;
   if (offset >= fi->desc->size) {
      return SUCCESS;
   }

   if (offset + size > fi->desc->size) {
      size = fi->desc->size - offset;
   }

   if (fi->desc->blocks.size() != 0) {
      return ReadFromDB(fi, buf, size, offset, bytesRead);
   } else {
      return ReadFromDisk(fi, buf, size, offset, bytesRead);
   }
}

   BdfsServer::Status
BdfsServer::ReadFromDB(FileInfo *fi, void *buf, int64_t size, int64_t offset,
      int64_t& bytesRead)
{
   ASSERT(offset + size <= fi->desc->size);
   if (fi->desc->size == fi->desc->blocks[0]->length) {
      /*
       * This file lives in the first block.
       */
      memcpy(buf, fi->desc->blocks[0]->bytes + offset, size);
      bytesRead = size;
      return SUCCESS;
   }

   int blockSize = fi->desc->blocks[0]->length;
   int blockIndex = offset / blockSize;
   int blockOffset = offset % blockSize;
   while (bytesRead < size) {
      ASSERT(blockIndex < fi->desc->blocks.size());
      ASSERT(fi->desc->blocks[blockIndex]->length == blockSize);
      int toCopy;
      if (blockOffset + (size - bytesRead) > blockSize) {
         toCopy = blockSize - blockOffset;
      } else {
         toCopy = size - bytesRead;
      }

      memcpy((char *)buf + bytesRead, fi->desc->blocks[blockIndex]->bytes + blockOffset, 
            toCopy);
      bytesRead += toCopy;
      blockOffset += toCopy;
      if (blockOffset == blockSize) {
         blockOffset = 0;
         blockIndex++;
      }
   }

   return SUCCESS;
}

   BdfsServer::Status
BdfsServer::ReadFromDisk(FileInfo *fi, void *buf, int64_t size, int64_t offset,
      int64_t& bytesRead)
{
   int bufSize = 65536;
   void *tbuf;
   if (posix_memalign(&tbuf, PAGE_SIZE, bufSize) < 0) {
      char buf[100];
      fprintf(logFP, "read: posix_memalign failed: %s",
            strerror_r(errno, buf, sizeof(buf)));
      return INVALID_ARGUMENT;
   }

   ObjectInfo *obj = NULL;
   int blockIndex = offset / fi->desc->blockSize;
   int blockOffset = offset % fi->desc->blockSize;
   int blockNum;
   while (bytesRead < size) {
      if (blockOffset == 0 || bytesRead == 0) {
         if (blockIndex == fi->desc->blockIds.size()) {
            break;
         }
         blockNum = fi->desc->blockIds[blockIndex].blockNum;
         map<BdfsObjectId, ObjectInfo *>::iterator iter = 
            bdfsObjectOidMap.find(fi->desc->blockIds[blockIndex].oid);
         if (iter == bdfsObjectOidMap.end()) {
            fprintf(logFP, "Failed to lookup object %lld\n", 
                  fi->desc->blockIds[blockIndex].oid);
            return INVALID_ARGUMENT;
         }
         obj = iter->second;
         if (bufSize > obj->info.blockSize) {
            bufSize = obj->info.blockSize;
         }
         blockIndex++;
      }

      int toRead;
      if (offset + bufSize > fi->desc->size) {
         toRead = fi->desc->size - offset;
         toRead = ((toRead + SECTOR_SIZE - 1) / SECTOR_SIZE) * SECTOR_SIZE;
         ASSERT((toRead & (SECTOR_SIZE - 1)) == 0);
      } else {
         toRead = bufSize;
      }

      if (ReadBlock(obj, blockNum, blockOffset, tbuf, toRead) != 0) {
         fprintf(logFP, "cpout: ReadBlock failed");
         return INVALID_ARGUMENT;
      }

      if (offset + toRead > fi->desc->size) {
         toRead = fi->desc->size - offset;      
      }
      memcpy((char *)buf + bytesRead, tbuf, toRead);
      bytesRead += toRead;
      blockOffset += toRead;
      if (blockOffset == fi->desc->blockSize) {
         blockOffset = 0;
      }
      offset += toRead;
   }

   return SUCCESS;
}

   BdfsServer::Status
BdfsServer::Close(FileHandle handle)
{
   map<int64_t, FileInfo *>::iterator it = handleMap.find(handle);
   if (it == handleMap.end()) {
      fprintf(logFP, "BdsServer::Close: Couldn't find handle %lld\n", handle);
      return INVALID_HANDLE;
   }

   FileInfo *fi = it->second;
#ifdef DEBUG
   fprintf(logFP, "BdfsServer::Close refcount %d Path %s\n", fi->refCount, fi->path.c_str());
#endif
   fi->refCount--;
   if (fi->refCount == 0) {
      handleMap.erase(it);
      nameMap.erase(fi->path);
      FreeBlockIds(fi->appendBlockIds);
      delete fi;
   }

   return SUCCESS;
}

   BdfsServer::Status 
BdfsServer::Mkdir(const string& path, FsPermission permission)
{
   try {
      BdfsDB::FileDescriptor desc;
      bdfsDB->GetFile(string(path), desc);
      return EXISTS;
   } catch (exception& ex) {
   }

   int lastSlash = path.find_last_of('/');
   string dirPath = path.substr(0, lastSlash);
#ifdef DEBUG
   fprintf(logFP, "BdfsServer::Mkdir index %d dirPath %s\n", lastSlash, dirPath.c_str());
#endif
   if (dirPath.length() != 0) {
      try {
         BdfsDB::FileDescriptor desc;
         bdfsDB->GetFile(dirPath, desc);
         if (!desc.isDirectory) {
            return NOT_DIRECTORY;
         }
      } catch (exception& ex) {
         return NOT_FOUND;   
      }
   }

   try {
      bdfsDB->AddDirectory(path);
      return SUCCESS;      
   } catch (exception &ex) {
      fprintf(logFP, "BdfsServer::Mkdir AddDirectory failed\n");
      return FAILURE;
   }
}

   BdfsServer::Status 
BdfsServer::ListStatus(const string& path, ListStatusResult& result)
{
   if (path != "/") {
      try {
         BdfsDB::FileDescriptor desc;
         bdfsDB->GetFile(path, desc);
         if (!desc.isDirectory) {
            return NOT_DIRECTORY;
         }
      } catch (exception& ex) {
         return NOT_FOUND;   
      }
   }

   // fprintf(logFP, "listStatus(%s)\n", path.c_str());
   vector<string> fileList;
   try {
      bdfsDB->GetFileList(fileList);
   } catch (exception& ex) {
      fprintf(logFP, "Failed to get file list\n");
      return FAILURE;
   }

   map<string, FileStatus> statusMap;
   for (int i = 0; i < fileList.size(); i++) {
      if (fileList[i] == path) {
         continue;
      }
      string pathSlash;
      if (path != "/") {
         pathSlash = path + "/";
      } else {
         pathSlash = path;
      }
      if (fileList[i].compare(0, pathSlash.length(), pathSlash) == 0) {
         string tail = fileList[i].substr(pathSlash.length());
         if (tail.find_first_of('/') != string::npos) {
            continue;
         }

         try {
            BdfsDB::FileDescriptor desc;
            bdfsDB->GetFile(fileList[i], desc);
#ifdef DEBUG
            fprintf(logFP, "BdfsServer::ListStatus: %s %ssize %d blockSize %lld\n",
                  fileList[i].c_str(), desc.isDirectory ? "DIR " : "", 
                  (int)desc.size, desc.blockSize);
#endif
            FileStatus *status = new FileStatus();
            status->name = tail;                    
            status->isDirectory = desc.isDirectory;
            status->size = desc.size;
            status->blockSize = desc.blockSize;
            result.list.push_back(status);
         } catch (exception& ex) {
            fprintf(logFP, "BdfsServer::ListStatus: Failed to GetFile(%s): %s\n",
                  fileList[i].c_str(), ex.what());
            return FAILURE;
         }
      }
   }

   return SUCCESS;
}

   BdfsServer::Status 
BdfsServer::GetFileStatus(const string& path, FileStatus& fileStatus)
{

   bool transient = false;

   //rmc
   map<string, FileInfo *>::iterator it;
   it = nameMap.find(path);
   if (it != nameMap.end()) {
      transient = true; 
   }

   BdfsDB::FileDescriptor desc;
   try {
      bdfsDB->GetFile(path, desc);
   } catch (exception& ex) {
      //fprintf(logFP, "getFileStatus: GetFile(%s) failed\n", path.c_str());
      if (transient == true) {
         fileStatus.size = 0;
         fileStatus.isDirectory = false;
         return SUCCESS;
      } else 
         return FAILURE;
   }
   fileStatus.isDirectory= desc.isDirectory;
   fileStatus.size = desc.size;
   fileStatus.blockSize = desc.blockSize;
   return SUCCESS;
}

   BdfsServer::Status 
BdfsServer::GetFileStatus(FileHandle handle, FileStatus& fileStatus)
{
   map<int64_t, FileInfo *>::iterator it = handleMap.find(handle);
   if (it == handleMap.end()) {
      fprintf(logFP, "BdsServer::GetFileStatus: Couldn't find handle %lld\n", handle);
      return INVALID_HANDLE;
   }

   FileInfo *fi = it->second;

   try {
      BdfsDB::FileDescriptor desc;
      bdfsDB->GetFile(fi->path, desc);
      fileStatus.isDirectory= desc.isDirectory;
      fileStatus.size = desc.size;
      fileStatus.blockSize = desc.blockSize;
   } catch (exception& ex) {
      fprintf(logFP, "getFileStatus: GetFile(%s) failed\n", fi->path.c_str());
      return FAILURE;
   }
}

   BdfsServer::Status
BdfsServer::GetObjectList(vector<ObjectInfo>& objectList)
{
   map<BdfsObjectId, BdfsServer::ObjectInfo *>::iterator iter;
   for (iter = bdfsObjectOidMap.begin();
         iter != bdfsObjectOidMap.end();
         iter++) {
      objectList.push_back(*(iter->second));
   }
   return SUCCESS;
}

   BdfsServer::Status 
BdfsServer::Rename(const string& srcPath, const string& dstPath)
{
   return FAILURE;
}

   BdfsServer::Status 
BdfsServer::DeleteFile(const string& path)
{
   BdfsDB::FileDescriptor desc;
   try {
      bdfsDB->GetFile(path, desc);
   } catch (exception& ex) {
      fprintf(logFP, "BdfsServer::DeleteFile: %s not found\n", path.c_str());
      return NOT_FOUND;
   }

   for (int i = 0; i < desc.blockIds.size(); i++) {
      map<BdfsObjectId, ObjectInfo *>::iterator iter = 
         bdfsObjectOidMap.find(desc.blockIds[i].oid);
      if (iter == bdfsObjectOidMap.end()) {
         printf("DeleteFile: Can't find object %lld\n", desc.blockIds[i].oid);
      } else {
         FreeBlock(iter->second, desc.blockIds[i].blockNum);
         iter->second->info.freeBlocks++;
         printf("DeleteFile: freeBlocks %d\n", iter->second->info.freeBlocks);
      }
   }

   try {
      bdfsDB->DeleteFile(path);
   } catch (exception& ex) {
      fprintf(logFP, "BdfsServer::DeleteFile: failed to delete file\n");
      return FAILURE;
   }

   return SUCCESS;
}

   BdfsServer::Status
BdfsServer::GetFileBlockLocations(const string& path, int64_t start, int64_t len,
      vector<BlockLocation>& locations)
{
   return FAILURE;
}

void *SCSIMsgThread(void *arg)
{
   BdfsServer *bdfsServer = (BdfsServer *)arg;
   bdfsServer->ProcessSCSIMsgs();
}

   void 
BdfsServer::Run(BdfsDB *cf, const char *devName, bool fastIO)
{
   logFP = stdout;
   bdfsDB = cf;
   p_hdr = SCSIInit(devName);
   if (p_hdr == NULL) {
      fprintf(stderr, "SCSIInit failed\n");
      return;
   }
   BuildObjectList();

   /*
    * The ESX version sets up the sense buffer pointer and the emulated 
    * version doesn't.  So be checking p_hdr->sbp I can tell which version I'm 
    * running.
    */
   if (fastIO && p_hdr->sbp != NULL) {
      printf("Creating thread for scsi messages\n"); fflush(stdout);
      pthread_t th;
      pthread_create(&th, NULL, SCSIMsgThread, this);
   }
}

   void
BdfsServer::HandleMsg(BdfsMsgInfo& msgInfo)
{
   BdfsMsgReply reply;
   reply.msgId = msgInfo.msgId;
   reply.status = 1;

   map<int64_t, FileInfo *>::iterator it = handleMap.find(msgInfo.fileId);
   if (it == handleMap.end()) {
      fprintf(logFP, "BdsServer::HandleMsg: Couldn't find handle %lld\n", 
            msgInfo.fileId);
   } else {
      FileInfo *fi = it->second;

      reply.blockOffset = msgInfo.offset % fi->blockSize;   
      int firstBlock = msgInfo.offset / fi->blockSize;
      int lastBlock = (msgInfo.offset + msgInfo.length - 1) / fi->blockSize;
      if (firstBlock != lastBlock) {
         fprintf(logFP, "HandleMsg: IO crosses blocks\n");
      } else if (msgInfo.isRead) {
         if (fi->desc->blocks.size() != 0) {
            fprintf(logFP, "BdfsServer::HandleMsg: File is in DB\n");
         } else if (msgInfo.offset >= fi->desc->size) {
            fprintf(logFP, "BdsServer::HandleMsg: Read past EOF\n");
         } else if (firstBlock >= fi->desc->blockIds.size()) {
            fprintf(logFP, "Block %d past last block %d\n", 
                  firstBlock, fi->desc->blockIds.size());
         } else {
            reply.status = 0;
            reply.oid = fi->desc->blockIds[firstBlock].oid;
            reply.blockNum = fi->desc->blockIds[firstBlock].blockNum;  
         }
      } else {
         if (!fi->appending) {
            fprintf(logFP, "BdfsServer::Handle: File not open for appending\n");
         } else if (msgInfo.offset != fi->appendOffset) {
            fprintf(logFP, "BdfsServer::Handle: Not appending at last offset: %lld != %lld\n",
                  msgInfo.offset, fi->appendOffset);
         } else if (firstBlock >= fi->appendBlockIds.size()) {
            BdfsBlockNumber blockNum;
            ObjectInfo *obj;
            ASSERT(firstBlock == fi->appendBlockIds.size());
            Status status = AllocateBlock(fi, obj, blockNum);
            if (status == SUCCESS) {
               reply.status = 0;
            } else {
               ASSERT(firstBlock == fi->appendBlockIds.size() - 1);
            }
         } else {
            reply.status = 0;
         }

         if (reply.status == 0) {
            reply.oid = fi->appendBlockIds[firstBlock].oid;
            reply.blockNum = fi->appendBlockIds[firstBlock].blockNum;               
            fi->appendOffset += msgInfo.length;
            fi->lastWrittenBlockOffset = fi->appendOffset;
         }
      }
   }

   struct BdfsPushReplyCDB cdb;
   cdb.command = SCSI_CMD_BDFS_PUSH_REPLY;
   cdb.msgId = msgInfo.msgId;

   p_hdr->dxfer_len = sizeof(reply);
   p_hdr->dxferp = &reply;
   p_hdr->dxfer_direction = SG_DXFER_TO_DEV;
   p_hdr->cmdp = (unsigned char *)&cdb;
   p_hdr->cmd_len = sizeof(cdb);
   int status = SCSIIssueCommand(p_hdr, "PushReply");
   if (status != 0) {
      fprintf(logFP, "Couldn't push reply\n");
   } else {
      // fprintf(logFP, "Pushed reply\n");
   }
}

   void
BdfsServer::ProcessSCSIMsgs()
{
   struct BdfsWaitForMsgCDB cdb;
   cdb.command = SCSI_CMD_BDFS_REGISTER_SERVER;

   p_hdr->dxfer_len = 0;
   p_hdr->dxferp = NULL;
   p_hdr->dxfer_direction = SG_DXFER_NONE;
   p_hdr->cmdp = (unsigned char *)&cdb;
   p_hdr->cmd_len = sizeof(cdb);
   int status = SCSIIssueCommand(p_hdr, "RegisterServer");
   if (status != 0) {
      fprintf(stderr, "Couldn't register as server\n");
      pthread_exit(0);
   }

   struct timeval tv;
   gettimeofday(&tv, NULL);
   double baseTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   int pollCount = 0;
   while (1) {
      BdfsMsgInfo msgInfo;
      cdb.command = SCSI_CMD_BDFS_WAIT_FOR_MSG;

      p_hdr->dxfer_len = sizeof(msgInfo);
      p_hdr->dxferp = &msgInfo;
      p_hdr->dxfer_direction = SG_DXFER_FROM_DEV;
      p_hdr->cmdp = (unsigned char *)&cdb;
      p_hdr->cmd_len = sizeof(cdb);

      int status = SCSIIssueCommand(p_hdr, NULL);
      if (status == 0) {
#ifdef notdef
         fprintf(stderr, "WaitForMsg returned msgId %lld fid %lld offset %lld length %lld\n", 
               msgInfo.msgId, msgInfo.fileId, msgInfo.offset, msgInfo.length);
#endif
         HandleMsg(msgInfo);
      } else {
#ifdef notdef
         pollCount++;
         if (pollCount % 60000 == 0) {
            printf("%0.2f: Polled %d times\n", (curTime - baseTime) / 1000000.0, 
                  pollCount);
         }
         usleep(1000);
#endif
         // fprintf(stderr, "WaitForMsg failed with %d\n", status);
      }
   }
}
