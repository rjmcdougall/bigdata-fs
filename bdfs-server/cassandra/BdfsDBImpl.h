#ifndef _BDFS_DB_IMPL_H_
#define _BDFS_DB_IMPL_H_

#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <linux/socket.h>
#include <arpa/inet.h>

#include <boost/scoped_array.hpp>
#include <stdint.h> 

#include "Thrift.h"
#include "transport/TSocket.h"
#include "transport/TTransport.h"
#include "transport/TBufferTransports.h"
#include "protocol/TProtocol.h"
#include "protocol/TBinaryProtocol.h"
#include "Cassandra.h"

#include "BdfsDB.h"

class BdfsDBImpl : public BdfsDB {
private:
   org::apache::cassandra::CassandraClient *client;

   void AddFileWithIds(const std::string& fileName, const FileDescriptor *desc);
   void AddFileWithData(const std::string& fileName, const FileDescriptor *desc);
public:
   void Connect(const std::string& hostName, int port);
   void PutFileWithData(const std::string& fileName, const FileDescriptor *desc);
   void PutFileWithIds(const std::string& fileName, const FileDescriptor *desc, 
                       int nextBlockToCommit);
   void AddDirectory(const std::string& fileName);
   void GetFile(const std::string& fileName, FileDescriptor& desc);
   void AddObjectMapping(const std::string& objectName, long oid);
   int64_t LookupObjectByName(const std::string& objectName);
   std::string LookupObjectByOid(int64_t oid);
   void GetObjectList(std::vector<ObjectListEntry *>&);
   void GetFileList(std::vector<std::string>& fileList);
   void DeleteFile(std::string path);
};

#endif
