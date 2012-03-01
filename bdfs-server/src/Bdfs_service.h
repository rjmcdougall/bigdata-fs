#include <stdio.h>

#include "proto/Bdfs.pb.h"

   namespace Bdfs {

      class BdfsServiceImpl : public BdfsService {
         public:
            BdfsServiceImpl() { }
            ~BdfsServiceImpl() { }

            virtual void ListStatus(::google::protobuf::RpcController* controller,
                  const ::Bdfs::ListStatusRequest* request,
                  ::Bdfs::ListStatusResponse* response,
                  ::google::protobuf::Closure* done);
      };  

   }
