#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#include "Bdfs_service.h"

using namespace BdfsProto;
using namespace std;


void BdfsServiceImpl::SetBdfsServer(BdfsServer *bdfsServer)
{
   this->bdfsServer = bdfsServer;
}

void BdfsServiceImpl::ListStatus(::google::protobuf::RpcController* controller,
      const ::BdfsProto::ListStatusRequest* request,
      ::BdfsProto::ListStatusResponse* response,
      ::google::protobuf::Closure* done)
{
   string name;
   ::BdfsProto::FileStatus *fileStatus;
   BdfsServer::ListStatusResult statusList;

   if(request->has_name()) {
      name = request->name();
      printf("name is %s\n", name.c_str());
   }

   BdfsServer::Status status = bdfsServer->ListStatus(name, statusList);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "List: listStatus failed with %d\n", status);
      response->set_nstatus(0);
      return;
   }

   response->set_nstatus(statusList.list.size());
   for (int i = 0; i < statusList.list.size(); i++) {
      fileStatus = response->add_statuses();
      if (statusList.list[i]->isDirectory) {
         printf("%-20s DIR\n", statusList.list[i]->name.c_str());
         fileStatus->set_name(statusList.list[i]->name.c_str());
         fileStatus->set_size(0);
         fileStatus->set_blocksize(0);
         fileStatus->set_isdirectory(true);
      } else {
         printf("%-20s %lld %lld\n",
               statusList.list[i]->name.c_str(), statusList.list[i]->size, 
               statusList.list[i]->blockSize);
         fileStatus->set_name(statusList.list[i]->name.c_str());
         fileStatus->set_size(statusList.list[i]->size);
         fileStatus->set_blocksize(statusList.list[i]->blockSize);
         fileStatus->set_isdirectory(false);
      }
   }

   if(done)
      done->Run();
}

void BdfsServiceImpl::OpenFile(::google::protobuf::RpcController* controller,
      const ::BdfsProto::OpenFileRequest* request,
      ::BdfsProto::OpenFileResponse* response,
      ::google::protobuf::Closure* done)
{
   BdfsServer::FileHandle handle = 0;
   const string& srcFile = request->name();
   BdfsServer::Status status = BdfsServer::SUCCESS;
   BdfsProto::ReturnStatus *returnstatus = response->mutable_status();

   status = bdfsServer->Open(srcFile, handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "open(%s) failed with %d\n", srcFile.c_str(), status);
   }
   fprintf(stderr, "open(%s) succeeded with %d\n", srcFile.c_str(), status);
   response->set_filehandle(handle);
   returnstatus->set_code(convert_status(status));

   if(done)
      done->Run();
}

void BdfsServiceImpl::ReadFile(::google::protobuf::RpcController* controller,
      const ::BdfsProto::ReadFileRequest* request,
      ::BdfsProto::ReadFileResponse* response,
      ::google::protobuf::Closure* done)
{
   int64_t bytesRead;

   BdfsServer::FileHandle handle = request->filehandle();
   BdfsServer::Status status = BdfsServer::SUCCESS;
   BdfsProto::ReturnStatus *returnstatus = response->mutable_status();


   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, request->size()) < 0) {
      char buf[100];
      fprintf(stderr, "CopyOut: posix_memalign failed: %s",
            strerror_r(errno, buf, sizeof(buf)));
      return;
   }

   status = bdfsServer->Read(handle, (char *)buf, request->size(), request->offset(), bytesRead);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "CopyOut: Read of bdfs file failed with %d\n", status);
      goto out;
   }
   if (write(1, buf, bytesRead) != bytesRead) {
      char buf[100];
      fprintf(stderr, "CopyOut: write failed: %s",
            strerror_r(errno, buf, sizeof(buf)));
   }
   out:
   response->set_buffer(buf, bytesRead);
   returnstatus->set_code(convert_status(status));
        
   free(buf);
}
}

