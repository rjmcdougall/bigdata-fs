#include <stdio.h>

#include "Bdfs_service.h"

using namespace Bdfs;

   void 
BdfsServiceImpl::Bdfs(::google::protobuf::RpcController* controller,
      const ::Bdfs::ListStatusRequest* request,
      ::Bdfs::ListStatusResponse* response,
      ::google::protobuf::Closure* done)
{

   string path;
   if(request->has_path())
        printf("path is %s\n", path);

   uint32_t nstatus = 1;

   // DO stuff

   response->set_nstatus(nstatus);

   if(done)
      done->Run();
}
