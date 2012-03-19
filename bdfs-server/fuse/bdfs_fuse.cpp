#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/user.h>
#include <fcntl.h>
#include <getopt.h>
#include <errno.h>
#include <unistd.h>
#include <sys/time.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <netdb.h>

#define FUSE_USE_VERSION 26
#include <fuse.h>

#include <google/protobuf/wire_format_lite.h>
#include <google/protobuf/io/zero_copy_stream_impl.h>
#include <google/protobuf/io/coded_stream.h>

#include "rpc_channel.h"
#include "rpc_controller.h"

#include "../src/proto/Bdfs.pb.h"
#include "connection.h"

using namespace std;
using namespace BdfsProto;

BdfsProto::BdfsService_Stub *bs;

static bool checkReply(trpc::SocketRpcController& controller, BdfsProto::BdfsResponse& resp, string name)
{        
   BdfsProto::ReturnStatus status;
   if(controller.Failed()) {
      printf("%s failed\n", name.c_str());
      return false;
   }         

   status = resp.status(); 
   if (status.code() != ReturnStatus::SUCCESS) {
      fprintf(stderr, "%s failed\n", name.c_str());
      return false;
   }
   return true;
}   

static int bdfs_getattr(const char *path, struct stat *stbuf)
{
   int res = 0;
   trpc::SocketRpcController controller;
   BdfsProto::GetFileStatusRequest req;
   BdfsProto::BdfsResponse resp;

   printf("getattr(%s): %d\n", path, stbuf->st_ino);

   memset(stbuf, 0, sizeof(struct stat));
   if(strcmp(path, "/") == 0) {
      stbuf->st_mode = S_IFDIR | 0755;
      stbuf->st_nlink = 2;
   } else {
      req.set_name(path);
      bs->GetFileStatus(&controller, &req, &resp, NULL);
      if (checkReply(controller, resp, std::string("GetFileStatus")) != true) {
         goto out;
      }
      if (resp.statuses_size() != 1) {
         goto out;
      }
      const BdfsProto::FileStatus fileStatus = resp.statuses(0);
      if (fileStatus.isdirectory()) {
         stbuf->st_mode |= S_IFDIR;
      } else {
         stbuf->st_mode |= S_IFREG;
      }
      stbuf->st_size = fileStatus.size();
   }


   /*
      string name = path;
      req.set_name(name);
      bs->ListStatus(&controller, &req, &resp, NULL);
      if (checkReply(controller, resp, std::string("ListStatus")) != true) {
      goto out;
      }
      */

out:

   return res;
}

static int bdfs_readdir(const char *path, void *buf, fuse_fill_dir_t filler,
      off_t offset, struct fuse_file_info *fi)
{

   trpc::SocketRpcController controller;
   BdfsProto::ListStatusRequest req;
   BdfsProto::BdfsResponse resp;
   struct stat st;

   printf("readdir(%s)\n", path);

   string dir = path;

   if(strcmp(path, "/") == 0) {
      filler(buf, ".", NULL, 0);
      filler(buf, "..", NULL, 0);
   }

   req.set_name(dir);
   bs->ListStatus(&controller, &req, &resp, NULL);
   if (checkReply(controller, resp, std::string("ListStatus")) != true) {
      goto out;
   }

   for (int i = 0; i < resp.statuses_size(); i++) {
      const BdfsProto::FileStatus fileStatus = resp.statuses(i);
      if (fileStatus.isdirectory()) {
         printf("%-20s DIR\n", fileStatus.name().c_str());
         st.st_mode = S_IFDIR | 0777;
         st.st_nlink = 2;
         st.st_ino = 3;
         filler(buf, fileStatus.name().c_str(), &st, 0);
      } else {
         printf("%-20s %lld %lld\n",
               fileStatus.name().c_str(), fileStatus.size(),
               fileStatus.blocksize());
         st.st_mode = S_IFREG | 0666;
         st.st_nlink = 1;
         st.st_ino = 4;
         st.st_size = fileStatus.size();
         filler(buf, fileStatus.name().c_str(), &st, 0);
      }
   }

out:
   return 0;
}

static int bdfs_open(const char *path, struct fuse_file_info *fi)
{
   /*
      if(strcmp(path, bdfs_path) != 0)
      return -ENOENT;

      if((fi->flags & 3) != O_RDONLY)
      return -EACCES;
      */
   return 0;
}

static int bdfs_read(const char *path, char *buf, size_t size, off_t offset,
      struct fuse_file_info *fi)
{
   /*
      size_t len;
      (void) fi;
      if(strcmp(path, bdfs_path) != 0)
      return -ENOENT;

      len = strlen(bdfs_str);
      if (offset < len) {
      if (offset + size > len)
      size = len - offset;
      memcpy(buf, bdfs_str + offset, size);
      } else
      size = 0;

      memset(buf, 0, size);

      return size;
      */
   return 0;
}

class ClientThread
{
   public:
      ClientThread(trpc::Connection * c) : m_conn(c)
   { }

      void start()
      {
         m_conn->runEventLoop();
      }

   private:
      trpc::Connection * m_conn;
};

void * start_thread(void * arg) {
   ClientThread * ct = (ClientThread*)arg;
   ct->start();
   return NULL;
}

static struct fuse_operations bdfs_oper;

/* getopt decl */
extern char *optarg;
extern int optind;
extern int optopt;
extern int opterr;
extern int optreset;

static int port;
static char *hostName = "localhost";

static void Usage(char *appName)
{
   fprintf(stderr, "%s [--fshost -h hostname] [--fsport -p port] --help\n", appName);
   exit(1);
}

int parse_options(int argc, char**argv)
{
   int ch;

   static struct option long_options[] = {
      {"fshost", 1, 0, 'h' },
      {"fsport", 1, 0, 'p' },
      {"help",no_argument,0,'H'},
   };

   int option_index = 0;

   while((ch = getopt_long(argc,argv,"h:p:H",long_options,&option_index)) != -1)
   {
      switch(ch) {
         case 'h':
            hostName = optarg;
            break;
         case 'p':
            port = strtol(optarg, NULL, 0);
            break;
         case 'H':
            Usage(argv[0]);
            exit(1);
      }
   }

   return optind;
}


int main(int argc, char *argv[])
{
   struct sockaddr_in sa;
   int s;
   char *fuse_arg[3];

   bdfs_oper.getattr	= bdfs_getattr;
   bdfs_oper.readdir	= bdfs_readdir;
   bdfs_oper.open	= bdfs_open;
   bdfs_oper.read	= bdfs_read;

   int argindex = parse_options(argc,argv);

   printf("Connecting to %s:%d\n", hostName, port); fflush(stdout);

   memset(&sa, 0, sizeof(sa));
   sa.sin_family = AF_INET;
   sa.sin_port = htons(port);
   hostent *he = gethostbyname(hostName);
   if (he == NULL) {
      fprintf(stderr, "Unknown host %s\n", hostName);
      exit(1);
   } else if (he->h_length != sizeof(sa.sin_addr)) {
      fprintf(stderr, "Wrong address size: %u\n", he->h_length);
      exit(1);
   }
   memcpy(&sa.sin_addr, he->h_addr, he->h_length);

   if(0 > (s = socket(PF_INET,SOCK_STREAM,0))) {
      perror("socket");
      exit(1);
   }

   if(0 != connect(s,(struct sockaddr*)&sa,sizeof(struct sockaddr_in))) {
      perror("connect");
      exit(1);
   }

   trpc::Connection * cconn = new trpc::Connection(s);

   trpc::SocketRpcChannel channel(cconn);
   bs = new BdfsProto::BdfsService_Stub(&channel);

   ClientThread client(cconn);
   pthread_t cthread;
   int ret = pthread_create(&cthread,NULL,start_thread,&client);
   if(ret != 0) {
      fprintf(stderr,"pthread_create failed: %d (%s)\n",ret,strerror(ret));
      exit(1);
   }

   fuse_arg[0] = argv[0];
   fuse_arg[1] = argv[argindex];
   fuse_arg[2] = "-d";
   return fuse_main(3, fuse_arg, &bdfs_oper, NULL);

   shutdown(s,SHUT_RDWR);
   close(s);

   pthread_join(cthread,NULL);

   delete cconn;

}
