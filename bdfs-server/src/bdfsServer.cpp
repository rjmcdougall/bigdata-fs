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

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
#define GLOBAL_LOCK() pthread_mutex_lock(&lock)
#define GLOBAL_UNLOCK() pthread_mutex_unlock(&lock)

struct sg_io_hdr *p_hdr;
static int devFd;

using namespace std;

static int64_t nextFileHandle = 1000;

static FILE *logFP;

typedef struct ThreadFileInfo {
public:
   ThreadFileInfo(BdfsServer::FileInfo *fileInfo) {
      refCount = 1;
      fi = fileInfo;
   }
   int                  refCount;
   BdfsServer::FileInfo *fi;
} ThreadFileInfo;

__thread std::map<int64_t, ThreadFileInfo *> *threadFileMap;


static void
ThreadFileMapAdd(BdfsServer::FileInfo *fi)
{
   map<int64_t, ThreadFileInfo *>::iterator it = threadFileMap->find(fi->handle);
   if (it == threadFileMap->end()) {
      (*threadFileMap)[fi->handle] = new ThreadFileInfo(fi);
   } else {
      ASSERT(it->second->fi == fi);
      it->second->refCount++;
   }
}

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
      fprintf(logFP, "Invalid offset\n");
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
      fprintf(logFP, "Invalid offset 0x%x\n", offset);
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
      fprintf(logFP, "Invalid offset 0x%x\n", offset);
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
      fprintf(logFP, "Failed to open object %s, %lld\n", name.c_str(), oid);
      delete obj;
   } else if (obj->info.blockSize < BdfsDB::FileDescriptor::byteArrayChunkSize) {
      fprintf(logFP, "BuildObjectList: obj block size too small\n");
      delete obj;
      return;
   } else {
      GLOBAL_LOCK();
      oidToObjectMap[oid] = obj;
      if (obj->info.blockSize > maxBlockSize) {
         maxBlockSize = obj->info.blockSize;
      } 
      if (minBlockSize == 0 || obj->info.blockSize < minBlockSize) {
         minBlockSize = obj->info.blockSize;
      }

      map<int64_t, vector<ObjectInfo *> >::iterator it = 
         objectSizeMap.find(obj->info.blockSize);
      if (it == objectSizeMap.end()) {
         vector<ObjectInfo *> vec;
         vec.push_back(obj);
         objectSizeMap[obj->info.blockSize] = vec;
      } else {
         it->second.push_back(obj);
      }
      GLOBAL_UNLOCK();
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
   Status status = SUCCESS;

#ifdef DEBUG
   fprintf(logFP, "BdfsServer::Create: %s\n", path.c_str()); fflush(logFP);
#endif

   try {
      BdfsDB::FileDescriptor desc;
      bdfsDB->GetFile(path, desc);
      return EXISTS;
   } catch (exception& ex) {
   }

   GLOBAL_LOCK();

   bool blockSizeExists = objectSizeMap.find(blockSize) != objectSizeMap.end();

   GLOBAL_UNLOCK();

   if (!blockSizeExists) {
      fprintf(logFP, "BdfsServer::CreateFile: No object with block size %lld\n", 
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
   BdfsDB::FileDescriptor *desc = new BdfsDB::FileDescriptor();
   desc->blockSize = blockSize;
   FileInfo *fi = new FileInfo(path, handle, desc, FILE_INFO_APPENDING);

   GLOBAL_LOCK();
   /*
    * This checks to see if someone else has created and opened the file
    * while this new version was being created.  This prevents us from overwriting
    * the hash table entries but since not all files are opened this doesn't prevent 
    * someone from creating the same file twice in the Database.
    */
   FileInfo *tfi = Lookup(path);
   if (tfi != NULL) {
      status = EXISTS;
   } else {
      nameMap[path] = fi;
      handleMap[handle] = fi;
   }
   GLOBAL_UNLOCK();

   if (status == SUCCESS) {
      ThreadFileMapAdd(fi);
   } else {
      delete fi;
   }

   return status;
}

BdfsServer::FileInfo *
BdfsServer::Lookup(const string& path)
{
   map<string, FileInfo *>::iterator it = nameMap.find(path);
   if (it != nameMap.end()) {
#ifdef DEBUG
      fprintf(logFP, "BdfsServer::Lookup found a fileinfo: size %d blockSize %d\n",
              (int)it->second->desc->size, (int)it->second->desc->blockSize);
#endif   
      if (it->second->desc == NULL) {
         fprintf(logFP, "BdfsServer::Open: null desc in fi\n");      
         abort();
      }

      it->second->refCount++;
      return it->second;
   } else { 
      return 0;
   }
}

void
BdfsServer::DecRefCount(FileInfo *fi)
{
#ifdef DEBUG
   fprintf(logFP, "DecRefCount: %s %d\n", fi->path.c_str(), fi->refCount);
#endif
   GLOBAL_LOCK();
   fi->refCount--;
   if (fi->refCount == 0) {
#ifdef DEBUG
      fprintf(logFP, "DecRefCount: Erasing %s from hash maps\n", fi->path.c_str());
#endif
      nameMap.erase(fi->path);
      handleMap.erase(fi->handle);
   } else {
      fi = NULL;
   }
   GLOBAL_UNLOCK();

   if (fi != NULL) {
      delete fi;
   }

}

BdfsServer::Status 
BdfsServer::OpenWork(const string& path, FileHandle& handle, bool append, FileInfo*& fi)
{
   Status status;
   GLOBAL_LOCK();
   fi = Lookup(path);
   GLOBAL_UNLOCK();
   if (fi != NULL) {
      if (fi->appending && append) {
         /*
          * Only allow a single writer to a file.
          */
         status = WRITE_CONFLICT;
         DecRefCount(fi);
         fi = NULL;
      } else {
         ThreadFileMapAdd(fi);
      }
      return status;
   } 

   BdfsDB::FileDescriptor *desc = new BdfsDB::FileDescriptor();
   try {
      bdfsDB->GetFile(string(path), *desc);
      fi = new FileInfo(path, handle, desc, 
                        append ? (FILE_INFO_IN_DB | FILE_INFO_APPENDING) : FILE_INFO_IN_DB);

      GLOBAL_LOCK();
      FileInfo *tfi = Lookup(path);
      if (tfi != NULL) {
         delete fi;
         fi = tfi;
         fi->appending = append;
      } else {
         handle = nextFileHandle++;         
         fi->handle = handle;
         nameMap[path] = fi;
         handleMap[handle] = fi;
      }
      GLOBAL_UNLOCK();

      ThreadFileMapAdd(fi);

      return SUCCESS;
   } catch (exception& ex) {
      delete desc;
      return NOT_FOUND;
   }
}

BdfsServer::Status 
BdfsServer::Open(const string& path, FileHandle& handle)
{
   FileInfo *fi;
   return OpenWork(path, handle, false, fi);
}

BdfsServer::Status 
BdfsServer::Append(const string& path, FileHandle& handle)
{
   FileInfo *fi;
   Status status = OpenWork(path, handle, true, fi);
   if (status != SUCCESS) {
      return status;
   } 

#ifdef DEBUG
   fprintf(logFP, "BdfsServer::Append: size %lld blockSize %d byteArray.size() %d\n",
           fi->desc->size, fi->desc->blockSize, fi->desc->blockByteArrays.size());
#endif

   if ((fi->desc->size % fi->desc->blockSize) == 0) {
      return SUCCESS;
   } else if (fi->desc->blockByteArrays.size() != 0) {
      if (fi->desc->dataInDB) {
         /*
          * The file is stored in the database.  In this case the data for the file
          * is stored in the byteArrays so all we have to start appending at the
          * end of the last append block.
          */
#ifdef DEBUG
         fprintf(logFP, "BdfsServer::Append: InDB %lld\n", fi->desc->size);
#endif
         fi->appendBlockOffset = fi->desc->size % BdfsDB::FileDescriptor::byteArrayChunkSize;
      } else {
         /*
          * The file is stored on disk.  Since the byteArrays exist it means that
          * the last block of data is already in the byteArrays so we don't need
          * to do anything.
          */
      }
      return SUCCESS;
   }

   /*
    * Need to setup the byte arrays to the end of the last block of the file.
    */
   int64 blockNum = fi->desc->size / fi->desc->blockSize;
   int lastBlockSize = fi->desc->size % fi->desc->blockSize;
   int numByteArrays = (lastBlockSize + BdfsDB::FileDescriptor::byteArrayChunkSize - 1) / BdfsDB::FileDescriptor::byteArrayChunkSize;
   for (int i = 0; i < numByteArrays; i++) {
      fi->desc->AppendBlockByteArray();
   }
   int appendBlockOffset = lastBlockSize % BdfsDB::FileDescriptor::byteArrayChunkSize;

#ifdef DEBUG
   fprintf(logFP, "BdfsServer::Append: size %lld blockSize %d blockNum %lld "
                  "   lastBlockSize %d numBytesArrays %d appendBlockOffset %d\n",
           fi->desc->size, fi->desc->blockSize, blockNum,
           lastBlockSize, numByteArrays, appendBlockOffset);
#endif

   if (appendBlockOffset != 0) {
      /*
       * The file stops in the middle of one of the byte array blocks so we need to
       * read it in.
       */
      int appendBlockNum = lastBlockSize / BdfsDB::FileDescriptor::byteArrayChunkSize;
      void *data = fi->desc->blockByteArrays[appendBlockNum]->bytes;
      int64 offset = blockNum * fi->desc->blockSize + appendBlockNum * BdfsDB::FileDescriptor::byteArrayChunkSize;

#ifdef DEBUG
      fprintf(logFP, "BdfsServer::Append: appendBlockNum %d, offset %lld\n",
              appendBlockNum, offset);
#endif

      int64 bytesRead;
      status = ReadFromDisk(fi, data, appendBlockOffset, offset, bytesRead);
      if (status != SUCCESS || bytesRead != appendBlockOffset) {
         if (status == SUCCESS) {
            fprintf(logFP, "Short read (%lld != %lld)\n", bytesRead, appendBlockOffset);
            status = FAILURE;
         }
         fi->desc->ClearBlockByteArrays();

         Close(handle);
         return status;
      }
      fi->appendBlockIndex = appendBlockNum;
   } else {
      fi->appendBlockIndex = numByteArrays;
   }
   fi->appendBlockOffset = appendBlockOffset;   
   fi->lastWrittenBlockOffset = lastBlockSize;
   fi->nextBlockToCommit = blockNum;

#ifdef DEBUG
   fprintf(logFP, "BdfsServer::Append: appendBlockOffset %d lastWrittenBlockOffset %d "
                  "   nextBlockToCommit %d\n",
           fi->appendBlockOffset, fi->lastWrittenBlockOffset, fi->nextBlockToCommit);
#endif
   return SUCCESS;
}

BdfsServer::Status 
BdfsServer::Flush(FileHandle handle)
{
   int status = 0;

#ifdef DEBUG
   fprintf(logFP, "BdfsServer::Flush: %lld\n", handle);
#endif

   map<int64_t, ThreadFileInfo *>::iterator it = threadFileMap->find(handle);
   if (it == threadFileMap->end()) {
      fprintf(logFP, "BdsServer::Flush: Couldn't find handle %lld\n", handle);
      return INVALID_HANDLE;
   }
   return FlushFile(it->second->fi);
}

BdfsServer::Status 
BdfsServer::FlushFile(FileInfo *fi)
{
   if (fi->desc->size <= minBlockSize / 2) {
#ifdef DEBUG
      fprintf(logFP, "FlushFile: InDB\n");
#endif
      return FlushFileInDB(fi);
   } else {
#ifdef DEBUG
      fprintf(logFP, "FlushFile: OnDisk\n");
#endif
      return FlushFileOnDisk(fi);
   }
}

BdfsServer::Status
BdfsServer::FlushFileInDB(FileInfo *fi)
{
   try {
      bdfsDB->PutFileWithData(fi->path, fi->desc);
      fi->desc->dataInDB = true;
      return SUCCESS;
   } catch (exception& ex) {
      fprintf(logFP, "PutFileWithData failed\n");
      return FAILURE;
   }      
}

BdfsServer::Status
BdfsServer::FlushFileOnDisk(FileInfo *fi)
{
   BdfsServer::Status status = SUCCESS;

   if (fi->lastWrittenBlockOffset < fi->desc->size) {
      BdfsServer::Status status = WriteNextBlock(fi);
      if (status != SUCCESS) {
         fprintf(logFP, "FlushFileOnDisk: Failed to write final block\n");
         return status;
      }
   }

   try {
      bdfsDB->PutFileWithIds(fi->path, fi->desc, fi->nextBlockToCommit);
      fi->nextBlockToCommit = fi->desc->blockIds.size();
      return SUCCESS;
   } catch (exception& ex) {
      fprintf(logFP, "PutFileWithIds failed\n");
      return FAILURE;
   }
}

BdfsServer::Status
BdfsServer::Write(FileHandle handle, const void *buf, int64_t size, int64_t offset)
{
#ifdef DEBUG
   fprintf(logFP, "BdfsServer::Write: %lld %d @ %d\n", handle, (int)size, (int)offset);
#endif
   Status status;

   map<int64_t, ThreadFileInfo *>::iterator it = threadFileMap->find(handle);
   if (it == threadFileMap->end()) {
      fprintf(logFP, "BdsServer::Write: Couldn't find handle %lld\n", handle);
      return INVALID_HANDLE;
   }

   FileInfo *fi = it->second->fi;
   if (!fi->appending) {
      fprintf(logFP, "BdfsServer::Write: File not open for appending\n");
      return PERMISSION_DENIED;
   }

   if (offset != fi->desc->size) {
      /*
       * For appending we should just use the end of the file and not require
       * an offset.  In fact shouldn't the offset argument should just be removed from
       * this function since all writes are append mode?
       */
#ifdef DEBUG
      fprintf(logFP, "BdfsServer::Write: Not appending at last offset\n");
#endif
      offset = fi->desc->size;
      // return INVALID_ARGUMENT;
   }

   while(size > 0) {
      if (fi->appendBlockOffset == 0) {
         if (fi->desc->blockByteArrays.size() == fi->appendBlockIndex) {
            fi->desc->AppendBlockByteArray();
         }
      }
      BdfsDB::ByteArray *data = fi->desc->blockByteArrays[fi->appendBlockIndex];
      int toCopy;
      if (fi->appendBlockOffset + size > data->length) {
         toCopy = data->length - fi->appendBlockOffset;
      } else {
         toCopy = size;
      }

      memcpy(data->bytes + fi->appendBlockOffset, buf, toCopy);

      buf = (char *)buf + toCopy;
      fi->desc->size += toCopy;
      fi->appendBlockOffset += toCopy;
      if (fi->appendBlockOffset == data->length) {
         fi->appendBlockOffset = 0;
         if ((fi->desc->size % fi->desc->blockSize) == 0) {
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
   BdfsServer::ObjectInfo *oi = NULL;

   GLOBAL_LOCK();
   map<int64_t, vector<ObjectInfo *> >::iterator it = objectSizeMap.find(blockSize);
   if (it == objectSizeMap.end()) {
      fprintf(logFP, "BdfsServer::SelectAllocationObject: No object with size %lld\n", 
            blockSize);
   } else {
      for (int i = 0; i < it->second.size(); i++) {
         if (it->second[i]->info.freeBlocks > 0) {
            oi = it->second[i];
            break;
         }
      }
      if (oi == NULL) {
         fprintf(logFP, "SelectAllocationObject: No objects with free space\n");
      }
   }
   GLOBAL_UNLOCK();

   return oi;
}

void
BdfsServer::ReportAllocationError(ObjectInfo *obj)
{
}

BdfsServer::Status
BdfsServer::AllocateBlock(FileInfo *fi, ObjectInfo*& obj, BdfsBlockNumber& blockNum)
{
   while (true) {
      obj = SelectAllocationObject(fi->desc->blockSize);
      if (obj == NULL) {
         fprintf(logFP, "No objects of size %d with free space\n", fi->desc->blockSize);
         return FAILURE;
      }
      if (::AllocateBlock(obj, &blockNum) != 0) {
         ReportAllocationError(obj);
         continue;
      }
      GLOBAL_LOCK();
      obj->info.freeBlocks--;
      GLOBAL_UNLOCK();

      fi->desc->blockIds.push_back(BdfsDB::BlockId(obj->oid, blockNum));
      return SUCCESS;
   }
}

BdfsServer::Status
BdfsServer::WriteNextBlock(FileInfo *fi)
{
#ifdef DEBUG
   fprintf(logFP, "WriteNextBlock: Writing block @ %lld\n", fi->desc->size);
#endif

   ASSERT(fi->desc->size != 0);

   BdfsBlockNumber blockNum;
   ObjectInfo *obj = NULL;   

   int64_t blockToWrite = (fi->desc->size - 1) / fi->desc->blockSize;
#ifdef DEBUG
   fprintf(logFP, "WriteNextBlock: Writing block %lld/%d lastWrittenBlockOffset %d\n", 
           blockToWrite, fi->desc->blockIds.size(), fi->lastWrittenBlockOffset);
#endif
   if (blockToWrite >= fi->desc->blockIds.size()) {
      ASSERT(blockToWrite == fi->desc->blockIds.size());
      Status status = AllocateBlock(fi, obj, blockNum);
      if (status != SUCCESS) {
         return status;
      }
#ifdef DEBUG
      fprintf(logFP, "WriteNextBlock: Allocated object block num %d\n", blockNum);
#endif
   } else {
      obj = LookupOid(fi->desc->blockIds[blockToWrite].oid);
      if (obj == NULL) {
         fprintf(logFP, "BdfsServer::WriteNextBlock: Couldn't find oid\n");
         return FAILURE;
      }

      blockNum = fi->desc->blockIds[blockToWrite].blockNum;
#ifdef DEBUG
      fprintf(logFP, "WriteNextBlock: Using object block num %d\n", blockNum);
#endif
   }

#define MAX_SG_PAGES 128

   int firstAppendBlockToFlush = 
      (fi->lastWrittenBlockOffset % fi->desc->blockSize) / BdfsDB::FileDescriptor::byteArrayChunkSize;
   int lastAppendBlockToFlush;
   {
      int blockOffset = fi->desc->size % fi->desc->blockSize;
      if (blockOffset == 0) {
         lastAppendBlockToFlush = fi->desc->blockByteArrays.size() - 1;
      } else {
         lastAppendBlockToFlush = (blockOffset - 1) / BdfsDB::FileDescriptor::byteArrayChunkSize;
      }
   }

   int maxEntries = MAX_SG_PAGES / (BdfsDB::FileDescriptor::byteArrayChunkSize / PAGE_SIZE);
   int sgLen = lastAppendBlockToFlush - firstAppendBlockToFlush + 1;
   if (sgLen >= maxEntries) {
      sgLen = maxEntries;
   } 
   sg_iovec sg[sgLen];

#ifdef DEBUG
   fprintf(logFP, "WriteNextBlock: first %d last %d sgLen %d\n",
           firstAppendBlockToFlush, lastAppendBlockToFlush, sgLen);
#endif
   int blockOffset = firstAppendBlockToFlush * BdfsDB::FileDescriptor::byteArrayChunkSize;
   int sgIndex = 0;
   int sgDataLen = 0;
   for (int i = firstAppendBlockToFlush; i <= lastAppendBlockToFlush; i++) {
      ASSERT(i < fi->desc->blockByteArrays.size());
      BdfsDB::ByteArray *data = fi->desc->blockByteArrays[i];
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

   if (sgIndex != 0) {
      if (WriteBlockSG(obj, blockNum, blockOffset, sgDataLen, sg, sgIndex)) {
         fprintf(logFP, "BdfsServer::WriteNewBlock: Failed to write block\n");
         if (WriteBlockSG(obj, blockNum, blockOffset, sgDataLen, sg, sgIndex) != 0) {
            fprintf(logFP, "BdfsServer::WriteNewBlock: Failed to write block again\n");
            return FAILURE;
         }
      }
   }

   ASSERT(blockOffset == fi->desc->blockSize);
   fi->lastWrittenBlockOffset = fi->desc->size;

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

   map<int64_t, ThreadFileInfo *>::iterator it = threadFileMap->find(handle);
   if (it == threadFileMap->end()) {
      fprintf(logFP, "BdsServer::Read: Couldn't find handle %lld\n", handle);
      return INVALID_HANDLE;
   }

   FileInfo *fi = it->second->fi;

   bytesRead = 0;
   if (offset >= fi->desc->size) {
      return SUCCESS;
   }

   if (offset + size > fi->desc->size) {
      size = fi->desc->size - offset;
   }

   if (fi->desc->blockByteArrays.size() != 0) {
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
   if (fi->desc->size == fi->desc->blockByteArrays[0]->length) {
      /*
       * This file lives in the first block.
       */
      memcpy(buf, fi->desc->blockByteArrays[0]->bytes + offset, size);
      bytesRead = size;
      return SUCCESS;
   }

   int blockSize = fi->desc->blockByteArrays[0]->length;
   int blockIndex = offset / blockSize;
   int blockOffset = offset % blockSize;
   while (bytesRead < size) {
      ASSERT(blockIndex < fi->desc->blockByteArrays.size());
      ASSERT(fi->desc->blockByteArrays[blockIndex]->length == blockSize);
      int toCopy;
      if (blockOffset + (size - bytesRead) > blockSize) {
         toCopy = blockSize - blockOffset;
      } else {
         toCopy = size - bytesRead;
      }

      memcpy((char *)buf + bytesRead, 
             fi->desc->blockByteArrays[blockIndex]->bytes + blockOffset, 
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

   bytesRead = 0;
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

         obj = LookupOid(fi->desc->blockIds[blockIndex].oid);
         if (obj == NULL) {
            fprintf(logFP, "Failed to lookup object %lld\n", 
                  fi->desc->blockIds[blockIndex].oid);
            return INVALID_ARGUMENT;
         }

         if (bufSize > obj->info.blockSize) {
            bufSize = obj->info.blockSize;
         }
         blockIndex++;
      }

      int bytesLeft = size - bytesRead;
      int toRead;
      if (bufSize > bytesLeft) {
         toRead = bytesLeft;
      } else {
         toRead = bufSize;
      }
      if (offset + toRead > fi->desc->size) {
         toRead = fi->desc->size - offset;
      }
      toRead = ROUNDUP(toRead, SECTOR_SIZE);

      if (ReadBlock(obj, blockNum, blockOffset, tbuf, toRead) != 0) {
         fprintf(logFP, "cpout: ReadBlock failed");
         return INVALID_ARGUMENT;
      }

      int toCopy;
      if (toRead > bytesLeft) {
         toCopy = bytesLeft;
      } else {
         toCopy = toRead;
      }
      if (offset + toCopy > fi->desc->size) {
         toCopy = fi->desc->size - offset;      
      }
      memcpy((char *)buf + bytesRead, tbuf, toCopy);
      bytesRead += toCopy;
      blockOffset += toRead;
      if (blockOffset == fi->desc->blockSize) {
         blockOffset = 0;
      }
      offset += toRead;
   }

   return SUCCESS;
}

void
BdfsServer::ThreadInit()
{
   threadFileMap = new std::map<int64_t, ThreadFileInfo *>;
}

void
BdfsServer::ThreadCleanup()
{
   map<int64_t, ThreadFileInfo *>::iterator it;
   for (it = threadFileMap->begin(); it != threadFileMap->end(); ++it) {
      fprintf(logFP, "ThreadCleanup: Closing file %s\n", it->second->fi->path.c_str());
      Close(it->first);
      delete it->second;
   }
   delete threadFileMap;
   threadFileMap = NULL;
}

BdfsServer::Status
BdfsServer::Close(FileHandle handle)
{
   map<int64_t, ThreadFileInfo *>::iterator it = threadFileMap->find(handle);
   if (it == threadFileMap->end()) {
      fprintf(logFP, "BdsServer::Close: Couldn't find handle %lld\n", handle);
      return INVALID_HANDLE;
   }

   FileInfo *fi = it->second->fi;
#ifdef DEBUG
   fprintf(logFP, "BdfsServer::Close tfi.refcount %d fi.refcount %d Path %s\n", 
           it->second->refCount, fi->refCount, fi->path.c_str());
#endif

   ASSERT(it->second->refCount >= 1);
   it->second->refCount--;
   if (it->second->refCount == 0) {
#ifdef DEBUG
      fprintf(logFP, "BdfsServer::Close: Removing threadFileMap entry\n");
#endif
      delete it->second;
      threadFileMap->erase(it);
      DecRefCount(fi);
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

   GLOBAL_LOCK();

   map<string, FileInfo *>::iterator it;
   it = nameMap.find(path);
   if (it != nameMap.end()) {
      transient = true; 
   }

   GLOBAL_UNLOCK();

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
   map<int64_t, ThreadFileInfo *>::iterator it = threadFileMap->find(handle);
   if (it == threadFileMap->end()) {
      fprintf(logFP, "BdsServer::GetFileStatus: Couldn't find handle %lld\n", handle);
      return INVALID_HANDLE;
   }

   FileInfo *fi = it->second->fi;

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
   GLOBAL_LOCK();
   map<BdfsObjectId, BdfsServer::ObjectInfo *>::iterator iter;
   for (iter = oidToObjectMap.begin(); iter != oidToObjectMap.end(); iter++) {
      objectList.push_back(*(iter->second));
   }
   GLOBAL_UNLOCK();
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
      ObjectInfo *obj = LookupOid(desc.blockIds[i].oid);
      if (obj == NULL) {
         fprintf(logFP, "DeleteFile: Can't find object %lld\n", desc.blockIds[i].oid);
      } else {
         FreeBlock(obj, desc.blockIds[i].blockNum);
#ifdef DEBUG
         fprintf(logFP, "DeleteFile: freeBlocks %d\n", obj->info.freeBlocks + 1);
#endif
         GLOBAL_LOCK();
         obj->info.freeBlocks++;
         GLOBAL_UNLOCK();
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

static void *dataBuffer;
static int dataBufferLength;

bool
BdfsServer::HandleMsg(BdfsMsgInfo& msgInfo)
{
   BdfsMsgReply reply;
   reply.msgId = msgInfo.msgId;
   reply.status = 1;

   bool setDataBuffer = false;
   if (msgInfo.fileId == 0 || msgInfo.fileId == 999) {
      if (dataBufferLength < msgInfo.length) {
         if (dataBuffer != NULL) {
            free(dataBuffer);
            dataBuffer = NULL;
         }
         posix_memalign(&dataBuffer, PAGE_SIZE, msgInfo.length);
         dataBufferLength = msgInfo.length;
         setDataBuffer = true;
      }

      setDataBuffer = true;

      struct BdfsPushDataCDB cdb;
      cdb.command = SCSI_CMD_BDFS_PUSH_DATA;
      cdb.msgId = msgInfo.msgId;
      cdb.status = msgInfo.fileId;

      for (int offset = 0; offset < msgInfo.length; offset += PAGE_SIZE) {
         *(uint64 *)((char *)dataBuffer + offset) = msgInfo.offset;
      }
      if (setDataBuffer) {
         // printf("Setting data buffer\n"); fflush(stdout);
         p_hdr->dxfer_len = msgInfo.length;
         p_hdr->dxferp = dataBuffer;      
      } else {
         p_hdr->dxfer_len = 0;
         p_hdr->dxferp = NULL;
         p_hdr->dxfer_direction = SG_DXFER_NONE;
      }

      p_hdr->dxfer_direction = SG_DXFER_TO_DEV;
      p_hdr->cmdp = (unsigned char *)&cdb;
      p_hdr->cmd_len = sizeof(cdb);
      int status = SCSIIssueCommand(p_hdr, "PushData");
      if (status != 0) {
         fprintf(logFP, "Couldn't push data\n");
         return false;
      } else {
         // fprintf(logFP, "Pushed reply\n");
         memcpy(&msgInfo, dataBuffer, sizeof(msgInfo));
         return true;
      }
   }

   FileInfo *fi = NULL;

   GLOBAL_LOCK();
   map<int64_t, FileInfo *>::iterator it = handleMap.find(msgInfo.fileId);
   if (it != handleMap.end()) {
      fi = it->second;
      fi->refCount++;
   }
   GLOBAL_UNLOCK();

   if (fi == NULL) {
      fprintf(logFP, "BdsServer::HandleMsg: Couldn't find handle %lld\n", 
            msgInfo.fileId);
   } else {
      reply.blockOffset = msgInfo.offset % fi->desc->blockSize;   
      int firstBlock = msgInfo.offset / fi->desc->blockSize;
      int lastBlock = (msgInfo.offset + msgInfo.length - 1) / fi->desc->blockSize;
      if (firstBlock != lastBlock) {
         fprintf(logFP, "HandleMsg: IO crosses blocks\n");
      } else if (msgInfo.isRead) {
         if (fi->desc->blockByteArrays.size() != 0) {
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
         } else if (msgInfo.offset != fi->desc->size) {
            fprintf(logFP, "BdfsServer::Handle: Not appending at last offset: %lld != %lld\n",
                    msgInfo.offset, fi->desc->size);
         } else if (firstBlock >= fi->desc->blockIds.size()) {
            BdfsBlockNumber blockNum;
            ObjectInfo *obj;
            ASSERT(firstBlock == fi->desc->blockIds.size());
            Status status = AllocateBlock(fi, obj, blockNum);
            if (status == SUCCESS) {
               reply.status = 0;
            } else {
               ASSERT(firstBlock == fi->desc->blockIds.size() - 1);
            }
         } else {
            reply.status = 0;
         }

         if (reply.status == 0) {
            reply.oid = fi->desc->blockIds[firstBlock].oid;
            reply.blockNum = fi->desc->blockIds[firstBlock].blockNum;               
            fi->desc->size += msgInfo.length;
            fi->lastWrittenBlockOffset = fi->desc->size;
         }
      }
      DecRefCount(fi);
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

   return false;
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
         // fprintf(stderr, "WaitForMsg returned msgId %lld fid %lld offset %lld length %lld\n", 
         //        msgInfo.msgId, msgInfo.fileId, msgInfo.offset, msgInfo.length);
again:
         if (HandleMsg(msgInfo)) {
#ifdef notdef
            fprintf(stderr, "HandleMsg returned msgId %lld fid %lld offset %lld length %lld\n", 
                    msgInfo.msgId, msgInfo.fileId, msgInfo.offset, msgInfo.length);
#endif
            goto again;
         } else {
            // fprintf(stderr ,"Calling WAIT_FOR_MSG\n");
         }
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

BdfsServer::ObjectInfo *
BdfsServer::LookupOid(BdfsObjectId oid)
{
   ObjectInfo *obj = NULL;

   GLOBAL_LOCK();
   map<BdfsObjectId, ObjectInfo *>::iterator iter = oidToObjectMap.find(oid);
   if (iter != oidToObjectMap.end()) {
      obj = iter->second;
   }
   GLOBAL_UNLOCK();

   return obj;
}
