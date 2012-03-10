#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/user.h>
#include <fcntl.h>
#include <scsi/sg.h>
#include <getopt.h>
#include <errno.h>
#include <unistd.h>
#include <sys/time.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#include <google/protobuf/wire_format_lite.h>
#include <google/protobuf/io/zero_copy_stream_impl.h>
#include <google/protobuf/io/coded_stream.h>

#include "rpc_channel.h"
#include "rpc_controller.h"

#include "proto/Bdfs.pb.h"
#include "connection.h"

static int bufferSize = 65536;
static int64_t blockSize = 65536;

using namespace std;
using namespace BdfsProto;

static void
Cat(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   trpc::SocketRpcController controller;
   BdfsProto::OpenFileRequest openReq;
   BdfsProto::OpenFileResponse openResp;
   BdfsProto::ReadFileRequest readReq;
   BdfsProto::ReadFileResponse readResp;
   string buffer;
   int64_t offset = 0;
   BdfsProto::ReturnStatus status;
   int64_t handle = 0;

   if (args.size() != 2) {
      fprintf(stderr, "cpout src-file\n");
      return;
   }

   const string& srcFile = args[1];
   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufferSize) < 0) {
      char buf[100];
      fprintf(stderr, "CopyOut: posix_memalign failed: %s",
            strerror_r(errno, buf, sizeof(buf)));
      return;
   }

   openReq.set_name(srcFile);
   bs.OpenFile(&controller, &openReq, &openResp, NULL);
   handle = openResp.filehandle();
   status = openResp.status();
   if(controller.Failed()) {
      printf("OpenFile failed: %s\n",controller.ErrorText().c_str());
   } else {
      printf("OpenFile returned: handle %d\n", handle);
   }

   if (status.code() != ReturnStatus::SUCCESS) {
      fprintf(stderr, "open(%s) failed\n", srcFile.c_str());
      goto out;
   }


   readReq.set_filehandle(handle);
   while (1) {
      int64_t bytesRead;
      //   status = bdfsServer->Read(handle, (char *)buf, bufferSize, offset, bytesRead);
      readReq.set_size(bufferSize);
      readReq.set_offset(offset);
      bs.ReadFile(&controller, &readReq, &readResp, NULL);
      status = readResp.status();
      buffer = readResp.buffer();
      bytesRead = buffer.size();
      if(controller.Failed()) {
         printf("ReadFile failed: %s\n",controller.ErrorText().c_str());
      } else {
         printf("ReadFile returned: %d\n",status.code());
      }
      if (status.code() != ReturnStatus::SUCCESS) {
         fprintf(stderr, "CopyOut: Read of bdfs file failed with %d\n", status.code());
         goto out;
      }
      if (bytesRead == 0) {
         break;
      }
      offset += bytesRead;
      if (write(1, buffer.c_str(), bytesRead) != bytesRead) {
         char buf[100];
         fprintf(stderr, "CopyOut: write failed: %s",
               strerror_r(errno, buf, sizeof(buf)));
         goto out;
      }
   }

out:
   if (handle != 0) {
      //bdfsServer->Close(handle);
   }
   free(buf);
}

   static void
List(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   trpc::SocketRpcController controller;
   BdfsProto::ListStatusRequest req;
   BdfsProto::ListStatusResponse resp;

   string dir;
   if (args.size() == 1) {
      dir = "/";
   } else {
      dir = args[1];
   }
   req.set_name(dir);
   bs.ListStatus(&controller, &req, &resp, NULL);
   if(controller.Failed()) {
      printf("ListStatus failed: %s\n",controller.ErrorText().c_str());
   } else {
      printf("ListStatus returned: %d\n",resp.nstatus());
   }

   for (int i = 0; i < resp.statuses_size(); i++) {
      const BdfsProto::FileStatus fileStatus = resp.statuses(i);
      if (fileStatus.isdirectory()) {
         printf("%-20s DIR\n", fileStatus.name().c_str());
      } else {
         printf("%-20s %lld %lld\n", 
               fileStatus.name().c_str(), fileStatus.size(), 
               fileStatus.blocksize());
      }
   }
}

   static void
Quit(BdfsProto::BdfsService_Stub& bs, const vector<string>& args) 
{
   exit(0);
}

   static void
Usage() 
{
   fprintf(stderr, "bdfs_server_cli scsi-dev\n");
   exit(1);
}

struct Command {
   const char *name;
   void (*cmd)(BdfsProto::BdfsService_Stub& bs, const vector<string>& args);
};

static Command commands[] = {
   { "ls", List }, 
   { "cat", Cat }, 
   { "quit", Quit },
};



   static void
DoCmd(BdfsProto::BdfsService_Stub& bs, vector<string>& args)
{
   for (int i = 0; i < sizeof(commands) / sizeof(Command); i++) {
      if (args[0] == commands[i].name) {
         commands[i].cmd(bs, args);
         return;
      }
   }
   printf("Unrecognized command %s\n", args[0].c_str());
}

class ClientThread 
{
   public:
      ClientThread(trpc::Connection * c) : m_conn(c)
   { }

      void start()
      {
         fprintf(stderr,"ClientThread start() invoked\n");
         m_conn->runEventLoop();
         fprintf(stderr,"ClientThread RunEventLoop finished\n");
      }

   private:
      trpc::Connection * m_conn;
};

void *
start_thread(void * arg) {
   ClientThread * ct = (ClientThread*)arg;
   ct->start();
   return NULL;
}

/* getopt decl */
extern char *optarg;
extern int optind;
extern int optopt;
extern int opterr;
extern int optreset;

int parse_options(int argc, char**argv)
{
   int ch;

   static struct option long_options[] = {
      {"help",no_argument,0,'h'}
   };

   int option_index = 0;

   while((ch=
            getopt_long(argc,argv,"h",long_options,&option_index)) != -1)
   {
      switch(ch) {
         default:
            printf("Illegal option %c\n",ch);
         case 'h':
            Usage();
            exit(1);
      }
   }

   return optind;
}





int main(int argc, char **argv) {
   int devFd = -1;

#ifdef NON_ESX_TEST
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
   struct sockaddr_in sa;
   int port;
   int s;

   int argindex = parse_options(argc,argv);
   if(argindex>argc-1) {
      Usage();
      exit(1);
   }
   port = atoi(argv[argindex]);

   sa.sin_family = AF_INET;
   sa.sin_port = htons(port);
   sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

   if(0 > (s = socket(PF_INET,SOCK_STREAM,0))) {
      perror("socket");
      exit(1);
   }

   if(0 != connect(s,(struct sockaddr*)&sa,sizeof(struct sockaddr_in))) {
      perror("connect");
      exit(1);
   }

   // Get a new Connection that uses this socket
   trpc::Connection * cconn = new trpc::Connection(s);

   // Set up the RPC stub
   trpc::SocketRpcChannel channel(cconn);
   BdfsProto::BdfsService_Stub bs(&channel);

   // launch a worker thread that runs the connection
   ClientThread client(cconn);
   pthread_t cthread;
   int ret = pthread_create(&cthread,NULL,start_thread,&client);
   if(ret != 0) {
      fprintf(stderr,"pthread_create failed: %d (%s)\n",ret,strerror(ret));
      exit(1);
   }

   printf("> ");
   char lineBuf[500];
   while (fgets(lineBuf, sizeof(lineBuf), stdin) != NULL) {
      vector<string> args;
      args.clear();
      char *tok = strtok(lineBuf, " \n");
      while (tok != NULL) {
         args.push_back(tok);
         tok = strtok(NULL, " \n");
      }
      if (args.size() > 0) {
         DoCmd(bs, args);
      }
      printf("> ");
   }

   // whack the socket
   shutdown(s,SHUT_RDWR);
   close(s);

   // thread join  & exit
   pthread_join(cthread,NULL);

   delete cconn;

   return 0;

}


