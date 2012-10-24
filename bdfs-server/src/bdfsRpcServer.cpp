#include <stdio.h>
#include <signal.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <getopt.h>
#include <errno.h>

#include "connection.h"
#include "Bdfs_service.h"
#include "bdfsServer.h"

static BdfsServer *bdfsServer;
static int bufferSize = 65536;
static int64_t blockSize = 65536;

using namespace std;

extern "C" {
   void DevInit(const char *devName);
}


int s_listen = -1;     // listening socket
int s_client = -1;     // client socket

bool setup_listen()
{
   socklen_t sa_size;
   struct sockaddr_in addr;

   s_listen = socket(PF_INET, SOCK_STREAM, 0);

   int reuse = 1;
   if (setsockopt(s_listen, SOL_SOCKET,
                  SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
      perror("SO_REUSEADDR");
      return false;
   }


   int port = 8000;
   memset(&addr,0,sizeof(struct sockaddr_in));
   addr.sin_family = AF_INET;
   addr.sin_addr.s_addr = htonl(INADDR_ANY);

   while (1) {
      addr.sin_port = htons(port);   
      if (bind(s_listen,(struct sockaddr*)&addr,sizeof(struct sockaddr_in)) == 0) {
         break;
      } else {
         fprintf(stderr, "Bind to port %d failed: %s\n", port, strerror(errno));
      }
      port++;
   }   

   if(listen(s_listen, 10) != 0) {
      perror("listen");
      return false;
   }   

   sa_size = sizeof(struct sockaddr_in);
   if(getsockname(s_listen,(struct sockaddr*)&addr,&sa_size) != 0) {
      perror("getsockname");
      return false;
   }

   printf("bdfs_server listening on port %d\n", ntohs(addr.sin_port));

   return true;
}

static BdfsProto::BdfsServiceImpl server;

void *ServerThread(void *arg)
{
   bdfsServer->ThreadInit();
   trpc::Connection *conn = (trpc::Connection *)arg;
   conn->runEventLoop();
   delete conn;
   bdfsServer->ThreadCleanup();
   return NULL;
}

void serve()
{
   struct sockaddr_in ca;
   trpc::Connection *conn;

   while (true) {
      socklen_t ca_sz = sizeof(struct sockaddr_in);
      s_client = accept(s_listen,(struct sockaddr*)&ca,&ca_sz);
      if(0 > s_client) {
         perror("accept");
         return;
      }

      conn = new trpc::Connection(s_client);
      conn->setService(&server);
      server.SetBdfsServer(bdfsServer);

      pthread_t thread;
      if (pthread_create(&thread, NULL, ServerThread, conn) < 0) {
         perror("pthread_create");
         exit(1);
      }

      // shutdown(s_listen,SHUT_RDWR);
      // close(s_listen);
      // s_listen = -1;

   }
}

static struct option longOptions[] = {
   { "dev", 1, 0, 'd' },
   { "dbhost", 1, 0, 'h' },
   { "dbport", 1, 0, 'p' },
   { "fastio", 1, 0, 'f' },
   { "help", 1, 0, 'H' },
   { 0, 0, 0, 0 }
};

static void
Usage(char *appName)
{
   fprintf(stderr, "%s [--dev -d devname] [--dbhost -h dbhostname] [--dbport -p dbportname] --help\n", appName);
}

int main(int argc, char**argv)
{
   const char *hostName = "localhost";
   int port = 9160;
   const char *devName = "/dev/sdb";
   bool fastIO = false;

   int optionIndex;
   while (1) {
      int opt = getopt_long(argc, argv, "d:h:p:fH", longOptions, &optionIndex);
      if (opt == -1) {
         break;
      }
      switch (opt) {
      case 'd':
	 devName = optarg;
	 break;
      case 'h':
         hostName = optarg;
	 break;
      case 'p':
         port = strtol(optarg, NULL, 0);
	 break;
      case 'H':
         Usage(argv[0]);
	 exit(0);
      case 'f':
         fastIO = true;
         break;
      default:
         Usage(argv[0]);
	 exit(1);
      }
   }

   printf("Connecting to DB at %s:%d\n", hostName, port); fflush(stdout);

   BdfsDB *bdfsDB = BdfsDB::GetInstance();
   bdfsDB->Connect(hostName, port);

   bdfsServer = new BdfsServer();

   bdfsServer->Run(bdfsDB, devName, fastIO);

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

