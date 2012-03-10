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
               ::BdfsProto::ListStatusResponse* response,
               ::google::protobuf::Closure* done);

         virtual void OpenFile(::google::protobuf::RpcController* controller,
               const ::BdfsProto::OpenFileRequest* request,
               ::BdfsProto::OpenFileResponse* response,
               ::google::protobuf::Closure* done);

         virtual void ReadFile(::google::protobuf::RpcController* controller,
               const ::BdfsProto::ReadFileRequest* request,
               ::BdfsProto::ReadFileResponse* response,
               ::google::protobuf::Closure* done);

      private:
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
   }

};


