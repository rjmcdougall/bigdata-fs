#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/time.h>

#include "Bdfs_service.h"

using namespace BdfsProto;
using namespace std;


void BdfsServiceImpl::SetBdfsServer(BdfsServer *bdfsServer)
{
   this->bdfsServer = bdfsServer;
}

void BdfsServiceImpl::ListStatus(::google::protobuf::RpcController* controller,
      const ::BdfsProto::ListStatusRequest *request,
      ::BdfsProto::BdfsResponse *response,
      ::google::protobuf::Closure* done)
{
   string name;
   ::BdfsProto::FileStatus *fileStatus;
   BdfsServer::ListStatusResult statusList;

   if(request->has_name()) {
      name = request->name();
   } else {
      return;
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
         fileStatus->set_name(statusList.list[i]->name.c_str());
         fileStatus->set_size(0);
         fileStatus->set_blocksize(0);
         fileStatus->set_isdirectory(true);
      } else {
         fileStatus->set_name(statusList.list[i]->name.c_str());
         fileStatus->set_size(statusList.list[i]->size);
         fileStatus->set_blocksize(statusList.list[i]->blockSize);
         fileStatus->set_isdirectory(false);
      }
   }

   if(done)
      done->Run();
}

void BdfsServiceImpl::GetFileStatus(::google::protobuf::RpcController* controller,
      const ::BdfsProto::GetFileStatusRequest *request,
      ::BdfsProto::BdfsResponse *response,
      ::google::protobuf::Closure* done)
{
   string name;
   BdfsServer::FileHandle handle;
   ::BdfsProto::FileStatus *fileStatus;
   BdfsServer::FileStatus fs;

   if(request->has_name()) {
      name = request->name();
   } else {
      return;
   }

   BdfsServer::Status status = bdfsServer->GetFileStatus(name, fs);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "GetFileStatus:failed with %d\n", status);
      response->set_nstatus(0);
      return;
   }

   response->set_nstatus(1);

   fileStatus = response->add_statuses();
   if (fs.isDirectory) {
      fileStatus->set_name(fs.name.c_str());
      fileStatus->set_size(0);
      fileStatus->set_blocksize(0);
      fileStatus->set_isdirectory(true);
   } else {
      fileStatus->set_name(fs.name.c_str());
      fileStatus->set_size(fs.size);
      fileStatus->set_blocksize(fs.blockSize);
      fileStatus->set_isdirectory(false);
   }

   if(done)
      done->Run();
}

void BdfsServiceImpl::Open(::google::protobuf::RpcController* controller,
      const ::BdfsProto::OpenRequest* request,
      ::BdfsProto::BdfsResponse* response,
      ::google::protobuf::Closure* done)
{
   BdfsServer::FileHandle handle = 0;
   const string& srcFile = request->name();
   BdfsServer::Status status = BdfsServer::SUCCESS;
   BdfsProto::ReturnStatus *returnstatus = response->mutable_status();

   status = bdfsServer->Open(srcFile, handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "BdfsServiceImpl::Open: Open(%s) failed with %d\n", 
              srcFile.c_str(), status);
   }
   response->set_filehandle(handle);
   returnstatus->set_code(convert_status(status));

   if(done)
      done->Run();
}

void BdfsServiceImpl::Append(::google::protobuf::RpcController* controller,
                             const ::BdfsProto::AppendRequest* request,
                             ::BdfsProto::BdfsResponse* response,
                             ::google::protobuf::Closure* done)
{
   BdfsServer::FileHandle handle = 0;
   const string& srcFile = request->name();
   BdfsServer::Status status = BdfsServer::SUCCESS;
   BdfsProto::ReturnStatus *returnstatus = response->mutable_status();

   status = bdfsServer->Append(srcFile, handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "BdfsServiceImpl::Append: Append(%s) failed with %d\n", 
              srcFile.c_str(), status);
   }
   response->set_filehandle(handle);
   returnstatus->set_code(convert_status(status));

   if (done) {
      done->Run();
   }
}

void BdfsServiceImpl::Read(::google::protobuf::RpcController* controller,
      const ::BdfsProto::ReadRequest* request,
      ::BdfsProto::BdfsResponse* response,
      ::google::protobuf::Closure* done)
{
   int64_t bytesRead;

   BdfsServer::FileHandle handle = request->filehandle();
   BdfsServer::Status status = BdfsServer::SUCCESS;
   BdfsProto::ReturnStatus *returnstatus = response->mutable_status();

   //struct timeval time;
   //gettimeofday(&time, NULL);
   //printf("timestamp start = %lld\n", time.tv_sec * 1000000000 + time.tv_usec);

   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, request->size()) < 0) {
      char buf[100];
      fprintf(stderr, "BdfsServerImpl::Read: posix_memalign failed: %s",
            strerror_r(errno, buf, sizeof(buf)));
      return;
   }

   status = bdfsServer->Read(handle, (char *)buf, request->size(), request->offset(), bytesRead);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "BdfsServerImpl::Read: Read of bdfs file failed with %d\n", status);
      goto out;
   }

out:
   response->set_buffer(buf, bytesRead);
   returnstatus->set_code(convert_status(status));

   free(buf);

   if (done)
      done->Run();

   //gettimeofday(&time, NULL);
   //printf("timestamp end = %lld\n", time.tv_sec * 1000000000 + time.tv_usec);
}

void BdfsServiceImpl::Write(::google::protobuf::RpcController* controller,
      const ::BdfsProto::WriteRequest* request,
      ::BdfsProto::BdfsResponse* response,
      ::google::protobuf::Closure* done)
{
   BdfsServer::FileHandle handle = request->filehandle();
   BdfsServer::Status status = BdfsServer::SUCCESS;
   BdfsProto::ReturnStatus *returnstatus = response->mutable_status();
   string buf;

   buf = request->buffer();

   status = bdfsServer->Write(handle, (void *)buf.c_str(), request->size(), request->offset());
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "Write of bdfs file failed with %d\n", status);
      goto out;
   }

out:
   returnstatus->set_code(convert_status(status));

   // Delete string buf?

   if (done)
      done->Run();

}

void BdfsServiceImpl::Flush(::google::protobuf::RpcController* controller,
      const ::BdfsProto::FlushRequest* request,
      ::BdfsProto::BdfsResponse* response,
      ::google::protobuf::Closure* done)
{
   BdfsServer::FileHandle handle = request->filehandle();
   BdfsServer::Status status = BdfsServer::SUCCESS;
   BdfsProto::ReturnStatus *returnstatus = response->mutable_status();

   status = bdfsServer->Flush(handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "Flush of bdfs file failed with %d\n", status);
      goto out;
   }

out:
   returnstatus->set_code(convert_status(status));

   if (done)
      done->Run();
}

void BdfsServiceImpl::Close(::google::protobuf::RpcController* controller,
      const ::BdfsProto::CloseRequest* request,
      ::BdfsProto::BdfsResponse* response,
      ::google::protobuf::Closure* done)
{
   BdfsServer::FileHandle handle = request->filehandle();
   BdfsServer::Status status = BdfsServer::SUCCESS;
   BdfsProto::ReturnStatus *returnstatus = response->mutable_status();

   status = bdfsServer->Close(handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "Close of bdfs file failed with %d\n", status);
      goto out;
   }

out:
   returnstatus->set_code(convert_status(status));

   if (done)
      done->Run();
}

void BdfsServiceImpl::CreateFile(::google::protobuf::RpcController* controller,
      const ::BdfsProto::CreateFileRequest* request,
      ::BdfsProto::BdfsResponse* response,
      ::google::protobuf::Closure* done)
{
   BdfsServer::FileHandle handle = 0;
   // Need to check if exists 
   bool overwrite = request->overwrite();
   uint32_t replication = request->replication();
   uint64_t blocksize = request->blocksize();
   const string& dstFile = request->name();
   BdfsServer::Status status = BdfsServer::SUCCESS;
   BdfsProto::ReturnStatus *returnstatus = response->mutable_status();
   //BdfsProto::FsPermission p = request->permission();
   //printf("name = %s, permission = %d\n", dstFile.c_str(), p.perm());

   BdfsServer::FsPermission fspermission = convert_permission_to(request->permission());

   status = bdfsServer->CreateFile(dstFile, fspermission, overwrite, replication, blocksize, handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "createfile(%s) failed with %d\n", dstFile.c_str(), status);
   }
   response->set_filehandle(handle);
   returnstatus->set_code(convert_status(status));

   if(done)
      done->Run();
}

void BdfsServiceImpl::CreateObject(::google::protobuf::RpcController* controller,
      const ::BdfsProto::CreateObjectRequest* request,
      ::BdfsProto::BdfsResponse* response,
      ::google::protobuf::Closure* done)
{
   BdfsServer::Status status = BdfsServer::SUCCESS;
   BdfsProto::ReturnStatus *returnstatus = response->mutable_status();

   status = bdfsServer->CreateObject(request->name(), request->size(), request->numblocks());
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "CreateObject failed with %d\n", status);
      goto out;
   }

out:
   returnstatus->set_code(convert_status(status));

   if (done)
      done->Run();
}

void BdfsServiceImpl::DeleteFile(::google::protobuf::RpcController* controller,
      const ::BdfsProto::DeleteFileRequest* request,
      ::BdfsProto::BdfsResponse* response,
      ::google::protobuf::Closure* done)
{
   BdfsServer::Status status = BdfsServer::SUCCESS;
   BdfsProto::ReturnStatus *returnstatus = response->mutable_status();

   status = bdfsServer->DeleteFile(request->name());
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "DeleteFile failed with %d\n", status);
      goto out;
   }

out:
   returnstatus->set_code(convert_status(status));

   if (done)
      done->Run();
}

void BdfsServiceImpl::Mkdir(::google::protobuf::RpcController* controller,
      const ::BdfsProto::MkdirRequest* request,
      ::BdfsProto::BdfsResponse* response,
      ::google::protobuf::Closure* done)
{
   BdfsServer::Status status = BdfsServer::SUCCESS;
   BdfsProto::ReturnStatus *returnstatus = response->mutable_status();
   BdfsServer::FsPermission fspermission = convert_permission_to(request->permission());

   status = bdfsServer->Mkdir(request->name(), fspermission);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "Mkdir failed with %d\n", status);
      goto out;
   }

out:
   returnstatus->set_code(convert_status(status));

   if (done)
      done->Run();
}

void BdfsServiceImpl::GetObjectList(::google::protobuf::RpcController* controller,
      const ::BdfsProto::GetObjectListRequest* request,
      ::BdfsProto::BdfsResponse* response,
      ::google::protobuf::Closure* done)
{
   BdfsServer::Status status = BdfsServer::SUCCESS;
   BdfsProto::ReturnStatus *returnstatus = response->mutable_status();
   vector<BdfsServer::ObjectInfo> objects;
   BdfsProto::Object *object;

   status = bdfsServer->GetObjectList(objects);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "GetObjectList failed with %d\n", status);
      goto out;
   }
   for (int i = 0; i < objects.size(); i++) {
      object = response->add_objects();
      object->set_name(objects[i].info.name);
      object->set_oid(objects[i].info.oid);
      object->set_blocksize(objects[i].info.blockSize);
      object->set_numblocks(objects[i].info.numBlocks);
      object->set_freeblocks(objects[i].info.freeBlocks);
   }

out:
   returnstatus->set_code(convert_status(status));

   if (done)
      done->Run();
}

