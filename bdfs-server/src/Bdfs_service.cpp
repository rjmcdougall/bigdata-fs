#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include "Bdfs_service.h"

using namespace Bdfs;
using namespace std;

void 
BdfsServiceImpl::ListStatus(::google::protobuf::RpcController* controller,
      const ::Bdfs::ListStatusRequest* request,
      ::Bdfs::ListStatusResponse* response,
      ::google::protobuf::Closure* done)
{
   string path;

   if(request->has_path())
        printf("path is %s\n", path.c_str());

   uint32_t nstatus = 1;

   // DO stuff

   response->set_nstatus(nstatus);

   if(done)
      done->Run();
}
