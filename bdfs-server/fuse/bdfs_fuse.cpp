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

static int bufferSize = 65536;

BdfsProto::BdfsService_Stub *bs;

static int checkReply(trpc::SocketRpcController& controller, BdfsProto::BdfsResponse& resp, string name)
{        
   BdfsProto::ReturnStatus status;
   if(controller.Failed()) {
      printf("%s failed\n", name.c_str());
      return -ENXIO;
   }         

   status = resp.status(); 
   if (status.code() != ReturnStatus::SUCCESS) {
      fprintf(stderr, "%s failed\n", name.c_str());
      switch (status.code()) {
         case ReturnStatus::NOT_FOUND:
            return -ENOENT;
            break;
         case ReturnStatus::PERMISSION_DENIED:
            return -EPERM;
            break;
         case ReturnStatus::INVALID_HANDLE:
            return -EBADF;
            break;
         case ReturnStatus::INVALID_ARGUMENT:
            return -EINVAL;
            break;
         default:
            return -ENXIO;
      }
   }
   return 0;
}   

static int bdfs_getattr(const char *path, struct stat *stbuf)
{
   int rtn = 0;
   trpc::SocketRpcController controller;
   BdfsProto::GetFileStatusRequest req;
   BdfsProto::BdfsResponse resp;

#ifdef DEBUG
   printf("getattr(%s): %d\n", path, (int)stbuf->st_ino);
#endif

   memset(stbuf, 0, sizeof(struct stat));
   if(strcmp(path, "/") == 0) {
      stbuf->st_mode = S_IFDIR | 0755;
      stbuf->st_nlink = 2;
   } else {
      req.set_name(path);
      bs->GetFileStatus(&controller, &req, &resp, NULL);
      if (rtn = checkReply(controller, resp, std::string("GetFileStatus"))) {
         goto out;
      }
      if (resp.statuses_size() != 1) {
         rtn = -ENOENT;
         goto out;
      }
      const BdfsProto::FileStatus fileStatus = resp.statuses(0);
      if (fileStatus.isdirectory()) {
         stbuf->st_mode |= S_IFDIR;
         stbuf->st_mode |= 0777;
      } else {
         stbuf->st_mode |= S_IFREG;
         stbuf->st_mode |= 0666;
      }
      stbuf->st_size = fileStatus.size();
   }

out:

   return rtn;
}

static int bdfs_chown(const char* path, uid_t uid, gid_t gid)
{
   return 0;
}

static int bdfs_utimens(const char* path, const struct timespec ts[2])
{
   return 0;
}

static int bdfs_truncate(const char* path, off_t size)
{
   return 0;
}


static int bdfs_readdir(const char *path, void *buf, fuse_fill_dir_t filler,
      off_t offset, struct fuse_file_info *fi)
{

   trpc::SocketRpcController controller;
   BdfsProto::ListStatusRequest req;
   BdfsProto::BdfsResponse resp;
   struct stat st;

   string dir = path;

   if(strcmp(path, "/") == 0) {
      filler(buf, ".", NULL, 0);
      filler(buf, "..", NULL, 0);
   }

   req.set_name(dir);
   bs->ListStatus(&controller, &req, &resp, NULL);
   if (checkReply(controller, resp, std::string("ListStatus"))) {
      goto out;
   }

   for (int i = 0; i < resp.statuses_size(); i++) {
      const BdfsProto::FileStatus fileStatus = resp.statuses(i);
      if (fileStatus.isdirectory()) {
         st.st_mode = S_IFDIR | 0777;
         st.st_nlink = 2;
         st.st_ino = 3;
         filler(buf, fileStatus.name().c_str(), &st, 0);
      } else {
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

static int bdfs_mkdir(const char *path, mode_t mode)
{

   trpc::SocketRpcController controller;
   BdfsProto::MkdirRequest req;
   BdfsProto::BdfsResponse resp;
   struct stat st;
   int rtn;
   BdfsProto::FsPermission *permission = req.mutable_permission();

   string dir = path;
   req.set_name(dir);
   permission->set_perm(0);
   bs->Mkdir(&controller, &req, &resp, NULL);

   return checkReply(controller, resp, std::string("Mkdir"));
}

static int bdfs_open(const char *path, struct fuse_file_info *fi)
{
   trpc::SocketRpcController controller;
   BdfsProto::OpenRequest openReq;
   BdfsProto::BdfsResponse resp;
   BdfsProto::ReturnStatus status;
   int rtn;

   openReq.set_name(path);
   bs->Open(&controller, &openReq, &resp, NULL);
   if (rtn = checkReply(controller, resp, std::string("Open"))) {
      return rtn;
   }
   fi->fh = resp.filehandle();

   return 0;
}

static int bdfs_release(const char* path, struct fuse_file_info *fi)
{
   trpc::SocketRpcController controller;
   BdfsProto::CloseRequest closeReq;
   BdfsProto::FlushRequest flushReq;
   BdfsProto::BdfsResponse resp;
   int rtn;

#ifdef DEBUG
   printf("Close %d\n", fi->fh);
#endif

   if (fi->fh) {
      flushReq.set_filehandle(fi->fh);
      bs->Flush(&controller, &flushReq, &resp, NULL);
      if (rtn = checkReply(controller, resp, std::string("Flush")) != true) {
         return rtn;
      }
      closeReq.set_filehandle(fi->fh);
      bs->Close(&controller, &closeReq, &resp, NULL);
      if (rtn = checkReply(controller, resp, std::string("Close")) != true) {
         printf("close failed");
         return rtn;
      }
   }

   return 0;
}

static int bdfs_create(const char *path, mode_t mode, struct fuse_file_info *fi)
{
   trpc::SocketRpcController controller;
   BdfsProto::CreateFileRequest createReq;
   BdfsProto::BdfsResponse resp;
   BdfsProto::ReturnStatus status;
   BdfsProto::FsPermission *permission = createReq.mutable_permission();
   int rtn;

   createReq.set_name(path);
   createReq.set_overwrite(true);
   createReq.set_replication(1);
   createReq.set_blocksize(65536);
   permission->set_perm(0);
   bs->CreateFile(&controller, &createReq, &resp, NULL);
   if (rtn = checkReply(controller, resp, std::string("Createfile"))) {
      return rtn;
   }
   fi->fh = resp.filehandle();

   return 0;
}

static int bdfs_read(const char *path, char *buf, size_t size, off_t offset,
      struct fuse_file_info *fi)
{
   trpc::SocketRpcController controller;
   BdfsProto::ReadRequest readReq;
   BdfsProto::BdfsResponse resp;
   BdfsProto::ReturnStatus status;
   string buffer;
   int rtn;
   size_t bytesRemaining = size;
   size_t bytesReadNow;
   size_t bytesRead = 0;
   size_t trimSize;

   while (bytesRemaining) {
      trimSize = bytesRemaining;
      if (trimSize > bufferSize) {
         trimSize = bufferSize;
      }

      readReq.set_filehandle(fi->fh);
      readReq.set_size(trimSize);
      readReq.set_offset(offset);
      bs->Read(&controller, &readReq, &resp, NULL);
      if (rtn = checkReply(controller, resp, std::string("Read"))) {
         return rtn;
      }
      buffer = resp.buffer();
      bytesReadNow = buffer.size();
      memcpy(buf, buffer.c_str(), buffer.size());

      if (bytesReadNow < bufferSize) {
         bytesRemaining = 0;
      }

      bytesRead += bytesReadNow;
      offset += bytesReadNow;
      bytesRemaining -= bytesReadNow;
   }

   return bytesRead;
}


static int bdfs_write(const char *path, const char *buf, size_t size, off_t offset,
      struct fuse_file_info *fi)
{
   trpc::SocketRpcController controller;
   BdfsProto::WriteRequest writeReq;
   BdfsProto::BdfsResponse resp;
   BdfsProto::ReturnStatus status;
   string buffer;
   int rtn;
   size_t bytesRemaining = size;
   size_t bytesWritten = 0;
   size_t trimSize;

   while (bytesRemaining) {
      trimSize = bytesRemaining;
      if (trimSize > bufferSize) {
         trimSize = bufferSize;
      }

      writeReq.set_filehandle(fi->fh);
      writeReq.set_size(trimSize);
      writeReq.set_offset(offset);
      writeReq.set_buffer((const char *)buf, trimSize);
      bs->Write(&controller, &writeReq, &resp, NULL);
      if (rtn = checkReply(controller, resp, std::string("Write"))) {
         return rtn;
      }

      bytesWritten += trimSize;
      offset += trimSize;
      bytesRemaining -= trimSize;
      if (bytesRemaining < 0)
         bytesRemaining = 0;
   }
   return bytesWritten;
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
static const char *hostName = "localhost";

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
   char *fuse_arg[5];

   bdfs_oper.getattr	= bdfs_getattr;
   bdfs_oper.chown	= bdfs_chown;
   bdfs_oper.utimens	= bdfs_utimens;
   bdfs_oper.truncate	= bdfs_truncate;
   bdfs_oper.readdir	= bdfs_readdir;
   bdfs_oper.mkdir      = bdfs_mkdir;
   bdfs_oper.create     = bdfs_create;
   bdfs_oper.open	= bdfs_open;
   bdfs_oper.read	= bdfs_read;
   bdfs_oper.write	= bdfs_write;
   bdfs_oper.release	= bdfs_release;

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
   fuse_arg[2] = (char *)"-s";
   fuse_arg[3] = (char *)"-f";
   return fuse_main(4, fuse_arg, &bdfs_oper, NULL);

   shutdown(s,SHUT_RDWR);
   close(s);

   pthread_join(cthread,NULL);

   delete cconn;

}
