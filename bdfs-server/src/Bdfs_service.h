#include <stdio.h>

#include "proto/Bdfs.pb.h"
#include "bdfsServer.h"


namespace BdfsProto {

   class BdfsServiceImpl : public BdfsService {
      public:
         BdfsServiceImpl() { }
         ~BdfsServiceImpl() { }

         BdfsServer *bdfsServer;
         virtual void SetBdfsServer(BdfsServer *bdfsServer);

         virtual void ListStatus(::google::protobuf::RpcController* controller,
               const ::BdfsProto::ListStatusRequest* request,
               ::BdfsProto::BdfsResponse* response,
               ::google::protobuf::Closure* done);

         virtual void GetFileStatus(::google::protobuf::RpcController* controller,
               const ::BdfsProto::GetFileStatusRequest* request,
               ::BdfsProto::BdfsResponse* response,
               ::google::protobuf::Closure* done);

         virtual void Open(::google::protobuf::RpcController* controller,
               const ::BdfsProto::OpenRequest* request,
               ::BdfsProto::BdfsResponse* response,
               ::google::protobuf::Closure* done);

         virtual void Append(::google::protobuf::RpcController* controller,
               const ::BdfsProto::AppendRequest* request,
               ::BdfsProto::BdfsResponse* response,
               ::google::protobuf::Closure* done);

         virtual void Read(::google::protobuf::RpcController* controller,
               const ::BdfsProto::ReadRequest* request,
               ::BdfsProto::BdfsResponse* response,
               ::google::protobuf::Closure* done);

         virtual void Write(::google::protobuf::RpcController* controller,
               const ::BdfsProto::WriteRequest* request,
               ::BdfsProto::BdfsResponse* response,
               ::google::protobuf::Closure* done);

         virtual void CreateFile(::google::protobuf::RpcController* controller,
               const ::BdfsProto::CreateFileRequest* request,
               ::BdfsProto::BdfsResponse* response,
               ::google::protobuf::Closure* done);

         virtual void Flush(::google::protobuf::RpcController* controller,
               const ::BdfsProto::FlushRequest* request,
               ::BdfsProto::BdfsResponse* response,
               ::google::protobuf::Closure* done);

         virtual void Close(::google::protobuf::RpcController* controller,
               const ::BdfsProto::CloseRequest* request,
               ::BdfsProto::BdfsResponse* response,
               ::google::protobuf::Closure* done);

         virtual void CreateObject(::google::protobuf::RpcController* controller,
               const ::BdfsProto::CreateObjectRequest* request,
               ::BdfsProto::BdfsResponse* response,
               ::google::protobuf::Closure* done);

         virtual void DeleteFile(::google::protobuf::RpcController* controller,
               const ::BdfsProto::DeleteFileRequest* request,
               ::BdfsProto::BdfsResponse* response,
               ::google::protobuf::Closure* done);

         virtual void Mkdir(::google::protobuf::RpcController* controller,
               const ::BdfsProto::MkdirRequest* request,
               ::BdfsProto::BdfsResponse* response,
               ::google::protobuf::Closure* done);

         virtual void GetObjectList(::google::protobuf::RpcController* controller,
               const ::BdfsProto::GetObjectListRequest* request,
               ::BdfsProto::BdfsResponse* response,
               ::google::protobuf::Closure* done);

      private:
         BdfsServer::FsPermission convert_permission_to(const BdfsProto::FsPermission& permission) 
         {
                BdfsServer::FsPermission return_permission;
                return_permission = permission.perm();
                return return_permission;
         }

         BdfsProto::ReturnStatus_StatusCode convert_status(BdfsServer::Status& status) 
         {
            switch (status)
            {
               case BdfsServer::SUCCESS:
                  return ReturnStatus::SUCCESS;                                                                                                                
                  break;
               case BdfsServer::NOT_FOUND:
                  return ReturnStatus::NOT_FOUND;
                  break;
               case BdfsServer::EXISTS:
                  return ReturnStatus::EXISTS;
                  break;
               case BdfsServer::PERMISSION_DENIED:
                  return ReturnStatus::PERMISSION_DENIED;
                  break;
               case BdfsServer::INVALID_HANDLE:
                  return ReturnStatus::INVALID_HANDLE;
                  break;
               case BdfsServer::INVALID_ARGUMENT:
                  return ReturnStatus::INVALID_ARGUMENT;
                  break;
               case BdfsServer::NOT_DIRECTORY:
                  return ReturnStatus::NOT_DIRECTORY;
                  break;
            }     
            return ReturnStatus::FAILURE;                                                                                                                
         }
   };

}

