#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <scsi/sg.h>
#include <errno.h>
#include <unistd.h>
#include <sys/time.h>

#include "bdfsServer.h"

static BdfsServer *bdfsServer;
static int bufferSize = 65536;
static int64_t blockSize = 65536;

using namespace std;

static void
Cat(const vector<string>& args)
{
   int64_t offset = 0;
   BdfsServer::FileHandle handle = 0;
   BdfsServer::Status status = BdfsServer::SUCCESS;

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

   status = bdfsServer->Open(srcFile, handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "open(%s) failed with %d\n", srcFile.c_str(), status);
      goto out;
   }

   while (1) {
      int64_t bytesRead;
      status = bdfsServer->Read(handle, (char *)buf, bufferSize, offset, bytesRead);
      if (status != BdfsServer::SUCCESS) {
         fprintf(stderr, "CopyOut: Read of bdfs file failed with %d\n", status);
         goto out;
      }
      if (bytesRead == 0) {
         break;
      }
      offset += bytesRead;
      if (write(1, buf, bytesRead) != bytesRead) {
         char buf[100];
         fprintf(stderr, "CopyOut: write failed: %s",
                 strerror_r(errno, buf, sizeof(buf)));
         goto out;
      }
   }

out:
   if (handle != 0) {
      bdfsServer->Close(handle);
   }
   free(buf);
}

static void
CopyOut(const vector<string>& args)
{
   int64_t offset = 0;
   int fd = -1;
   BdfsServer::FileHandle handle = 0;
   BdfsServer::Status status = BdfsServer::SUCCESS;

   if (args.size() != 3) {
      fprintf(stderr, "cpout src-file dest-file\n");
      return;
   }

   const string& srcFile = args[1];
   const string& dstFile = args[2];
   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufferSize) < 0) {
      char buf[100];
      fprintf(stderr, "CopyOut: posix_memalign failed: %s",
              strerror_r(errno, buf, sizeof(buf)));
      return;
   }

   status = bdfsServer->Open(srcFile, handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "open(%s) failed with %d\n", srcFile.c_str(), status);
      goto out;
   }

   fd = open(dstFile.c_str(), O_CREAT | O_WRONLY | O_TRUNC, 0666);
   if (fd < 0) {
      perror(dstFile.c_str());
      goto out;
   }

   while (1) {
      int64_t bytesRead;
      status = bdfsServer->Read(handle, (char *)buf, bufferSize, offset, bytesRead);
      if (status != BdfsServer::SUCCESS) {
         fprintf(stderr, "CopyOut: Read of bdfs file failed with %d\n", status);
         goto out;
      }
      if (bytesRead == 0) {
         break;
      }
      offset += bytesRead;
      if (write(fd, buf, bytesRead) != bytesRead) {
         char buf[100];
         fprintf(stderr, "CopyOut: write failed: %s",
                 strerror_r(errno, buf, sizeof(buf)));
         goto out;
      }
   }

out:
   if (fd < 0) {
      close(fd);
   }
   if (handle != 0) {
      bdfsServer->Close(handle);
   }
   free(buf);
}

static void
CopyIn(const vector<string>& args)
{
   int64_t offset = 0;
   BdfsServer::FileHandle handle = 0;
   BdfsServer::Status status = BdfsServer::SUCCESS;

   if (args.size() != 3) {
      fprintf(stderr, "cpin src-file dest-file\n");
      return;
   }

   const string& srcFile = args[1];
   const string& dstFile = args[2];

   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufferSize) < 0) {
      char errBuf[100];
      fprintf(stderr, "CopyIn: posix_memalign failed: %s",
              strerror_r(errno, errBuf, sizeof(errBuf)));
      return;
   }

   int fd = open(srcFile.c_str(), O_RDONLY);
   if (fd < 0) {
      perror(srcFile.c_str());
      goto out;
   }

   status = bdfsServer->CreateFile(dstFile, 0, false, 1, blockSize, handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "createFile(%s) failed with %d\n", dstFile.c_str(), status);
      goto out;
   }

   offset = 0;
   while (1) {
      int len = read(fd, buf, bufferSize);
      if (len < 0) {
         char errBuf[100];
         fprintf(stderr, "CopyIn: read failed: %s",
              strerror_r(errno, errBuf, sizeof(errBuf)));
         goto out;
      } else if (len == 0) {
         break;
      }

      status = bdfsServer->Write(handle, buf, len, offset);
      if (status != BdfsServer::SUCCESS) {
         fprintf(stderr, "CopyIn: Write failed with %d\n", status);
         goto out;
      }
      offset += len;
   }

   bdfsServer->Flush(handle);

out:
   if (fd < 0) {
      close(fd);
   }
   if (handle != 0) {
      bdfsServer->Close(handle);
   }
   free(buf);
}

static void
ReadPerf(const vector<string>& args)
{
   int64_t offset = 0;
   double startTime = 0;
   double endTime = 0;
   if (args.size() != 2) {
      fprintf(stderr, "rdperf src-file\n");
      return;
   }

   BdfsServer::FileHandle handle = 0;
   BdfsServer::Status status = BdfsServer::SUCCESS;

   const string& srcFile = args[1];
   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufferSize) < 0) {
      char buf[100];
      fprintf(stderr, "ReadPerf: posix_memalign failed: %s",
              strerror_r(errno, buf, sizeof(buf)));
      return;
   }   

   status = bdfsServer->Open(srcFile, handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "open(%s) failed with %d\n", srcFile.c_str(), status);
      goto out;
   }

   struct timeval tv;
   gettimeofday(&tv, NULL);
   startTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   offset = 0;
   while (1) {
      int64_t bytesRead;
      status = bdfsServer->Read(handle, buf, bufferSize, offset, bytesRead);
      if (status != BdfsServer::SUCCESS) {
         fprintf(stderr, "ReadPerf: Read of bdfs file failed with %d\n", status);
         goto out;
      }
      if (bytesRead == 0) {
         break;
      }
      offset += bytesRead;
   }

   gettimeofday(&tv, NULL);
   endTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   printf("%0.2f seconds to read %d bytes\n", (endTime - startTime) / 1000000, 
          offset);

out:
   if (handle != 0) {
      bdfsServer->Close(handle);
   }
   free(buf);          
}

static void
WritePerf(const vector<string>& args)
{
   int64_t offset = 0;
   double startTime = 0;
   double endTime = 0;

   BdfsServer::FileHandle handle = 0;
   BdfsServer::Status status = BdfsServer::SUCCESS;

   if (args.size() != 3) {
      fprintf(stderr, "wrperf dst-file filemb\n");
      return;
   }

   const string& dstFile = args[1];
   int fileSize = strtol(args[2].c_str(), NULL, 0) * 1024 * 1024;

   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufferSize) < 0) {
      char errBuf[100];
      fprintf(stderr, "WritePerf: posix_memalign failed: %s",
              strerror_r(errno, errBuf, sizeof(errBuf)));
      return;
   }

   status = bdfsServer->Open(dstFile.c_str(), handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "open(%s) failed with %d\n", dstFile.c_str(), status);
      goto out;
   }

   struct timeval tv;
   gettimeofday(&tv, NULL);
   startTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   offset = 0;
   while (offset < fileSize) {
      status = bdfsServer->Write(handle, buf, bufferSize, offset);
      if (status != BdfsServer::SUCCESS) {
         fprintf(stderr, "WritePerf: Write failed with %d\n", status);
         goto out;
      }
      offset += bufferSize;
   }

   bdfsServer->Flush(handle);

   gettimeofday(&tv, NULL);
   endTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   printf("%0.2f seconds to write %d bytes\n", (endTime - startTime) / 1000000, 
          fileSize);

out:
   if (handle != 0) {
      bdfsServer->Close(handle);
   }
   free(buf);          
}

static void
List(const vector<string>& args)
{
   string dir;
   if (args.size() == 1) {
      dir = "/";
   } else {
      dir = args[1];
   }

   BdfsServer::ListStatusResult statusList;
   BdfsServer::Status status = bdfsServer->ListStatus(dir, statusList);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "List: listStatus failed with %d\n", status);
      return;
   }
   for (int i = 0; i < statusList.list.size(); i++) {
      if (statusList.list[i]->isDirectory) {
         printf("%-20s DIR\n", statusList.list[i]->name.c_str());
      } else {
         printf("%-20s %lld %lld\n", 
               statusList.list[i]->name.c_str(), statusList.list[i]->size, 
               statusList.list[i]->blockSize);
      }
   }
}

static void
Remove(const vector<string>& args)
{
   if (args.size() != 2) {
      fprintf(stderr, "Remove: filename\n");
      return;
   }
   BdfsServer::Status status = bdfsServer->DeleteFile(args[1]);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "Remove(%s) failed with %d\n", args[1].c_str(), status);
   }
}

static void
MkDir(const vector<string>& args)
{
   if (args.size() != 2) {
      fprintf(stderr, "MkDir: filename\n");
      return;
   }
   BdfsServer::Status status = bdfsServer->Mkdir(args[1], 0);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "MkDir(%s) failed with %d\n", args[1].c_str(), status);
   }
}

static void
CreateObject(const vector<string>& args)
{
   if (args.size() != 4) {
      fprintf(stderr, "createobj object-name block-size num-blocks\n");
      return;
   }

   const string& objectName = args[1];
   int blockSize = strtol(args[2].c_str(), NULL, 0);
   int numBlocks = strtol(args[3].c_str(), NULL, 0);

   BdfsServer::Status status = 
      bdfsServer->CreateObject(objectName, blockSize, numBlocks);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "CreateObject: failed with %d\n", status);
   }
}

static void
Quit(const vector<string>& args) 
{
   exit(0);
}

static void
BlockSize(const vector<string>& args)
{
   if (args.size() == 1) {
      printf("%lld\n", blockSize);
   } else {
      blockSize = strtol(args[1].c_str(), NULL, 0);
   }
}

static void
BufferSize(const vector<string>& args)
{
   if (args.size() == 1) {
      printf("%d\n", bufferSize);
   } else {
      bufferSize = strtol(args[1].c_str(), NULL, 0);
   }
}

static void
ListObjects(const vector<string>& args)
{
   vector<BdfsServer::ObjectInfo> objects;
   bdfsServer->GetObjectList(objects);
   for (int i = 0; i < objects.size(); i++) {
      printf("%-10s oid=%lld blockSize=%lld numBlocks=%d freeBlocks=%d\n",
            objects[i].info.name, objects[i].oid, objects[i].info.blockSize,
            objects[i].info.numBlocks, objects[i].info.freeBlocks);
   }
}

extern "C" {
   void StubInit();
}


static void
Usage() 
{
   fprintf(stderr, "bdfs_server_cli scsi-dev\n");
   exit(1);
}

struct Command {
   const char *name;
   void (*cmd)(const vector<string>& args);
};

static Command commands[] = {
   { "cat", Cat },
   { "cpout", CopyOut }, 
   { "cpin", CopyIn }, 
   { "ls", List }, 
   { "rdperf", ReadPerf }, 
   { "wrperf", WritePerf }, 
   { "createobj", CreateObject }, 
   { "rm", Remove }, 
   { "mkdir", MkDir },
   { "bufsize", BufferSize },
   { "blocksize", BlockSize },
   { "lsobj", ListObjects },
   { "quit", Quit },
   { "exit", Quit },
};

static void
DoCmd(vector<string>& args)
{
   for (int i = 0; i < sizeof(commands) / sizeof(Command); i++) {
      if (args[0] == commands[i].name) {
         commands[i].cmd(args);
         return;
      }
   }
   printf("Unrecognized command %s\n", args[0].c_str());
}

int main(int argc, char **argv) {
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
         DoCmd(args);
      }
      printf("> ");
   }
}


