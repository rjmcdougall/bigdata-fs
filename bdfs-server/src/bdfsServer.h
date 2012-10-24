#ifndef _BDFS_SERVER_H_
#define _BDFS_SERVER_H_

#include <map>

#include "BdfsDB.h"

#include "scsi_defs.h"
#include "bdfs_filter3_defs.h"

class BdfsServer {
   public:
      static const int defaultPortNumber;
      struct ObjectInfo {
         BdfsObjectId   oid;
         BdfsObjectInfo info;
      };

      class FileStatus {
         public:
            std::string name;
            int64_t size;
            int64_t blockSize;
            bool isDirectory;
      };

      class ListStatusResult {
         public:
            ~ListStatusResult() {
               for (int i = 0; i < list.size(); i++) {
                  delete list[i];
               }
            }
            std::vector<FileStatus *> list;
      };

      class BlockLocation {
         public:
            int64_t oid;
      };

      typedef unsigned int FsPermission;

      typedef int64_t FileHandle;

      enum Status {
         SUCCESS,
         FAILURE,
         NOT_FOUND,
         EXISTS,
         PERMISSION_DENIED,
         INVALID_HANDLE,
         INVALID_ARGUMENT,
         NOT_DIRECTORY,
         WRITE_CONFLICT,
      };

      enum FileInfoFlags {
         FILE_INFO_IN_DB = 0x01,
         FILE_INFO_APPENDING = 0x02
      };

      class FileInfo {
         public:
            FileInfo(const std::string& inPath, int64_t inHandle, 
                     BdfsDB::FileDescriptor *inDesc, uint32 flags) {
               path = inPath;
               handle = inHandle;
               desc = inDesc;
               appendBlockOffset = 0;
               appendBlockIndex = 0;
               lastWrittenBlockOffset = 0;      
               nextBlockToCommit = desc->blockIds.size();
               inDB = (bool) (flags & FILE_INFO_IN_DB);
               appending = (bool) (flags & FILE_INFO_APPENDING);
               refCount = 1;
            }
            ~FileInfo() {
               if (desc != NULL) {
                  delete desc;
               }
            }

            std::string                      path;
            int64_t                          handle;
            BdfsDB::FileDescriptor           *desc;
            bool                             inDB;
            bool                             appending;
            int                              appendBlockOffset;
            int                              appendBlockIndex;
            int                              lastWrittenBlockOffset;
            int                              nextBlockToCommit;
            int                              refCount;
      };
      Status CreateObject(const std::string& objectName, 
            int64_t blockSize, int64_t numBlocks);
      Status CreateFile(const std::string& path, FsPermission permission, bool overwrite,
            int replication, int64_t blockSize, FileHandle& handle);
      Status Open(const std::string& path, FileHandle& handle);
      Status Append(const std::string& path, FileHandle& handle);      
      Status Flush(FileHandle handle);
      Status Close(FileHandle handle);
      Status Write(FileHandle handle, const void *buf, int64_t size, int64_t offset);
      Status Read(FileHandle handle, void *buf, int64_t size, int64_t offset, 
            int64_t& bytesRead);
      Status Mkdir(const std::string& path, FsPermission permission);
      Status ListStatus(const std::string& path, ListStatusResult& statusList);
      Status GetFileStatus(FileHandle handle, FileStatus& fileStatus);
      Status GetFileStatus(const std::string& path, FileStatus& fileStatus);
      Status Rename(const std::string& srcPath, const std::string& dstPath);
      Status DeleteFile(const std::string& path);
      Status GetFileBlockLocations(const std::string& path, int64_t start, int64_t len,
            std::vector<BlockLocation>& locations);
      Status GetObjectList(std::vector<ObjectInfo>& objectList);
      void Run(BdfsDB *db, const char *devName, bool fastIO);
      void ThreadInit();
      void ThreadCleanup();
      void ProcessSCSIMsgs();
   private:
      static const int newFileBlockSize;

      int64_t minBlockSize, maxBlockSize;
      BdfsDB *bdfsDB;

      std::map<BdfsObjectId, ObjectInfo *> oidToObjectMap;;
      std::map<int64_t, std::vector<ObjectInfo *> > objectSizeMap;

      std::map<std::string, FileInfo *> nameMap;
      std::map<int64_t, FileInfo *> handleMap;
      std::vector<BdfsDB::ObjectListEntry *> bdfsObjectList;

      FileInfo *Lookup(const std::string& path);
      Status OpenWork(const std::string& path, FileHandle& handle, bool append,
                      FileInfo*& fi);
      Status FlushFile(FileInfo *fi);
      Status FlushFileInDB(FileInfo *fi);
      Status FlushFileOnDisk(FileInfo *fi);
      Status ReadFromDB(FileInfo *fi, void *buf, int64_t size, int64_t offset,
            int64_t& bytesRead);
      Status ReadFromDisk(FileInfo *fi, void *buf, int64_t size, int64_t offset,
            int64_t& bytesRead);
      void BuildObjectList();
      void AddObject(const std::string& name, BdfsObjectId oid);
      bool HandleMsg(BdfsMsgInfo& msgInfo);
      void FreeBlockIds(std::vector<BdfsDB::BlockId> &blockIds);
      Status WriteNextBlock(FileInfo *fi);
      BdfsServer::ObjectInfo *SelectAllocationObject(int64_t blockSize);
      void ReportAllocationError(ObjectInfo *obj);
      Status AllocateBlock(FileInfo *fi, ObjectInfo*& obj, BdfsBlockNumber& blockNum);
      void DecRefCount(FileInfo *fi);
      ObjectInfo *LookupOid(BdfsObjectId oid);

};

#endif
