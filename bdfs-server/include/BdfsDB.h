#ifndef _BDFS_DB_H
#define _BDFS_DB_H

#include <stdint.h>
#include <vector>
#include <string>

class BdfsDB {
public:
   static BdfsDB *GetInstance();

   struct BlockId {
      BlockId(int64_t inOid, int32_t inBlockNum) {
         oid = inOid;
         blockNum = inBlockNum;
      }

      int64_t oid;
      int32_t blockNum;
   };

   class ByteArray {
   public:
      ByteArray(unsigned char *b = NULL, int l = 0) {
         bytes = b;
         length = l;
      }

      ~ByteArray() {
         if (bytes != NULL) {
            free(bytes);
         }
      }

      unsigned char *bytes;
      int length;
   };

   class FileDescriptor {
   public:
      static const int byteArrayChunkSize;
      static const int byteArrayAlignmentSize;

      FileDescriptor() {
         isDirectory = false;
         size = 0;
         blockSize = 0;
         dataInDB = false;
      }
      ~FileDescriptor() {
         ClearBlockByteArrays();
      }

      void ClearBlockByteArrays()
      {
         for (int i = 0; i < blockByteArrays.size(); i++) {
            delete blockByteArrays[i];
         }
         blockByteArrays.clear();
      }

      ByteArray *AppendBlockByteArray();

      bool                     isDirectory;
      bool                     dataInDB;
      int64_t                  size;
      int64_t                  blockSize;
      std::vector<BlockId>     blockIds;
      std::vector<ByteArray *> blockByteArrays;
   };

   class ObjectListEntry {
   public:
      ObjectListEntry(const std::string& n, long o) {
         name = n;
         oid = o;
      }
      std::string name;
      int64_t oid;
   };

   class Exception : public std::exception {
   public:
      Exception(const char *inReason) {
         reason = inReason;
      }
      ~Exception() throw() {
      }

      virtual const char * what() const throw() {
         return reason.c_str();
      }
   private:
      std::string reason;
   };

   virtual void Connect(const std::string& hostName, int port) = 0;
   virtual void PutFileWithIds(const std::string& fileName,
                                 const FileDescriptor *desc,
                                 int nextBlockToCommit) = 0;
   virtual void PutFileWithData(const std::string& fileName,
                                  const FileDescriptor *desc) = 0;
   virtual void AddDirectory(const std::string& fileName) = 0;
   virtual void GetFile(const std::string& fileName, FileDescriptor& desc) = 0;
   virtual void AddObjectMapping(const std::string& objectName, long oid) = 0;
   virtual int64_t LookupObjectByName(const std::string& objectName) = 0;
   virtual std::string LookupObjectByOid(int64_t oid) = 0;
   virtual void GetObjectList(std::vector<ObjectListEntry *>&) = 0;
   virtual void GetFileList(std::vector<std::string>& fileList) = 0;
   virtual void DeleteFile(std::string path) = 0;

private:
   static BdfsDB *_instance;   
};

#endif
