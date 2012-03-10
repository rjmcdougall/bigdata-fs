#include <stdio.h>
#include <signal.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#include "connection.h"
#include "Bdfs_service.h"
#include "bdfsServer.h"

static BdfsServer *bdfsServer;
static int bufferSize = 65536;
static int64_t blockSize = 65536;

using namespace std;

extern "C" {
   void StubInit();
}


int s_listen = -1;     // listening socket
int s_client = -1;     // client socket

bool setup_listen()
{
   socklen_t sa_size;
   struct sockaddr_in addr;

   s_listen = socket(PF_INET, SOCK_STREAM, 0);

   memset(&addr,0,sizeof(struct sockaddr_in));
   addr.sin_family = AF_INET;
   addr.sin_port = htons(0);
   addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

   if(0 != bind(s_listen,(struct sockaddr*)&addr,sizeof(struct sockaddr_in)))
   {
      perror("bind");
      return false;
   }   

   if(0 != listen(s_listen, 10)) {
      perror("listen");
      return false;
   }   

   sa_size = sizeof(struct sockaddr_in);
   if(0 != getsockname(s_listen,(struct sockaddr*)&addr,&sa_size))
   {
      perror("getsockname");
      return false;
   }

   printf("bdfs_server listening on port %d\n",ntohs(addr.sin_port));

   return true;
}

void serve()
{
   struct sockaddr_in ca;
   trpc::Connection * conn;
   BdfsProto::BdfsServiceImpl server;

   socklen_t ca_sz = sizeof(struct sockaddr_in);
   s_client = accept(s_listen,(struct sockaddr*)&ca,&ca_sz);
   if(0 > s_client) {
      perror("accept");
      return;
   }

   shutdown(s_listen,SHUT_RDWR);
   close(s_listen);
   s_listen = -1;

   conn = new trpc::Connection(s_client);
   conn->setService(&server);
   server.SetBdfsServer(bdfsServer);
   conn->runEventLoop();

   delete conn;
}

int main(int argc, char**argv)
{
   int devFd = -1;

#ifdef NON_ESX_TEST
   StubInit();
#else
   if (argc != 2) {
      Usage();
   }
   devFd = open(argv[1], O_RDWR);
   if (devFd < 0) {
      perror(argv[1]);
      exit(1);
   }
#endif

   BdfsDB *bdfsDB = BdfsDB::GetInstance();
   bdfsDB->Connect("192.168.191.1", 9160);

   bdfsServer = new BdfsServer();

   bdfsServer->Run(bdfsDB, devFd);


   // establish listening socket & listen
   if(setup_listen()) {
      printf("Serve() starting\n");
      serve();
      printf("Serve() finishing\n");
   }

   if(s_listen > 0)
      close(s_listen);
   if(s_client > 0)
      close(s_client);

   return 0;
}

