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

static void
CopyOut(BdfsServer *bdfsServer, int argc, char **argv)
{
   int64_t offset = 0;
   int fd = -1;
   BdfsServer::FileHandle handle = 0;
   BdfsServer::Status status = BdfsServer::SUCCESS;

   if (argc < 4) {
      fprintf(stderr, "cpout src-file dest-file bufsize\n");
      return;
   }

   char *srcFile = argv[1];
   char *dstFile = argv[2];
   int bufSize = strtol(argv[3], NULL, 0);
   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufSize) < 0) {
      char buf[100];
      fprintf(stderr, "CopyOut: posix_memalign failed: %s",
              strerror_r(errno, buf, sizeof(buf)));
      return;
   }

   status = bdfsServer->Open(srcFile, handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "open(%s) failed with %d\n", srcFile, status);
      goto out;
   }

   fd = open(dstFile, O_CREAT | O_WRONLY | O_TRUNC, 0666);
   if (fd < 0) {
      perror(dstFile);
      goto out;
   }

   while (1) {
      int64_t bytesRead;
      status = bdfsServer->Read(handle, (char *)buf, bufSize, offset, bytesRead);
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
CopyIn(BdfsServer *bdfsServer, int argc, char **argv)
{
   int64_t offset = 0;
   BdfsServer::FileHandle handle = 0;
   BdfsServer::Status status = BdfsServer::SUCCESS;

   if (argc != 4) {
      fprintf(stderr, "cpin src-file dest-file bufsize\n");
      return;
   }

   char *srcFile = argv[1];
   char *dstFile = argv[2];
   int bufSize = strtol(argv[3], NULL, 0);

   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufSize) < 0) {
      char errBuf[100];
      fprintf(stderr, "CopyOut: posix_memalign failed: %s",
              strerror_r(errno, errBuf, sizeof(errBuf)));
      return;
   }

   int fd = open(srcFile, O_RDONLY);
   if (fd < 0) {
      perror(srcFile);
      goto out;
   }

   status = bdfsServer->CreateFile(dstFile, 0, false, 1, 65536, handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "createFile(%s) failed with %d\n", dstFile, status);
      goto out;
   }

   offset = 0;
   while (1) {
      int len = read(fd, buf, bufSize);
      if (len < 0) {
         char errBuf[100];
         fprintf(stderr, "CopyOut: read failed: %s",
              strerror_r(errno, errBuf, sizeof(errBuf)));
         goto out;
      } else if (len == 0) {
         break;
      }

      status = bdfsServer->Write(handle, buf, len, offset);
      if (status != BdfsServer::SUCCESS) {
         fprintf(stderr, "CopyOut: Write failed with %d\n", status);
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
ReadPerf(BdfsServer *bdfsServer, int argc, char **argv)
{
   int64_t offset = 0;
   double startTime = 0;
   double endTime = 0;
   if (argc < 3) {
      fprintf(stderr, "rdperf src-file bufsize\n");
      return;
   }

   BdfsServer::FileHandle handle = 0;
   BdfsServer::Status status = BdfsServer::SUCCESS;

   char *srcFile = argv[1];
   int bufSize = strtol(argv[2], NULL, 0);
   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufSize) < 0) {
      char buf[100];
      fprintf(stderr, "CopyOut: posix_memalign failed: %s",
              strerror_r(errno, buf, sizeof(buf)));
      return;
   }   

   status = bdfsServer->Open(srcFile, handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "open(%s) failed with %d\n", srcFile, status);
      goto out;
   }

   struct timeval tv;
   gettimeofday(&tv, NULL);
   startTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   offset = 0;
   while (1) {
      int64_t bytesRead;
      status = bdfsServer->Read(handle, buf, bufSize, offset, bytesRead);
      if (status != BdfsServer::SUCCESS) {
         fprintf(stderr, "CopyOut: Read of bdfs file failed with %d\n", status);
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
WritePerf(BdfsServer *bdfsServer, int argc, char **argv)
{
   int64_t offset = 0;
   double startTime = 0;
   double endTime = 0;

   BdfsServer::FileHandle handle = 0;
   BdfsServer::Status status = BdfsServer::SUCCESS;

   if (argc != 4) {
      fprintf(stderr, "wrperf dst-file filemb bufsize\n");
      return;
   }

   char *dstFile = argv[1];
   int fileSize = strtol(argv[2], NULL, 0) * 1024 * 1024;
   int bufSize = strtol(argv[3], NULL, 0);

   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufSize) < 0) {
      char errBuf[100];
      fprintf(stderr, "CopyOut: posix_memalign failed: %s",
              strerror_r(errno, errBuf, sizeof(errBuf)));
      return;
   }

   status = bdfsServer->Open(dstFile, handle);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "open(%s) failed with %d\n", dstFile, status);
      goto out;
   }

   struct timeval tv;
   gettimeofday(&tv, NULL);
   startTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   offset = 0;
   while (offset < fileSize) {
      status = bdfsServer->Write(handle, buf, bufSize, offset);
      if (status != BdfsServer::SUCCESS) {
         fprintf(stderr, "CopyOut: Write failed with %d\n", status);
         goto out;
      }
      offset += bufSize;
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
List(BdfsServer *bdfsServer, int argc, char **argv)
{
   char *dir = argv[1];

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
Remove(BdfsServer *bdfsServer, int argc, char **argv)
{
   if (argc != 2) {
      fprintf(stderr, "Remove: filename\n");
      return;
   }
   BdfsServer::Status status = bdfsServer->DeleteFile(argv[1]);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "Remove(%s) failed with %d\n", argv[1], status);
   }
}

static void
MkDir(BdfsServer *bdfsServer, int argc, char **argv)
{
   if (argc != 2) {
      fprintf(stderr, "MkDir: filename\n");
      return;
   }
   BdfsServer::Status status = bdfsServer->Mkdir(argv[1], 0);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "MkDir(%s) failed with %d\n", argv[1], status);
   }
}

static void
CreateObject(BdfsServer *bdfsServer, int argc, char **argv)
{
   if (argc != 4) {
      fprintf(stderr, "create object-name block-size num-blocks\n");
      return;
   }

   char *objectName = argv[1];
   int blockSize = strtol(argv[2], NULL, 0);
   int numBlocks = strtol(argv[3], NULL, 0);

   BdfsServer::Status status = 
      bdfsServer->CreateObject(objectName, blockSize, numBlocks);
   if (status != BdfsServer::SUCCESS) {
      fprintf(stderr, "CreateObject: failed with %d\n", status);
   }
}

extern "C" {
   void StubInit();
}

static void
Usage() 
{
   fprintf(stderr, "bdfs_server_test [cpout cpin ls rdperf wrperf create] ...\n");
   exit(1);
}

int main(int argc, char **argv) {
   int devFd = -1;

#ifdef NON_ESX_TEST
   if (argc < 2) {
      Usage();
   }
   StubInit();
   int cmdArgc = argc - 1;
   char **cmdArgv = argv + 1; 
#else
   if (argc < 3) {
      Usage();
   }
   devFd = open(argv[1], O_RDWR);
   if (devFd < 0) {
      perror(argv[1]);
      exit(1);    
   }
   int cmdArgc = argc - 2;
   char **cmdArgv = argv + 2;   
#endif

   BdfsDB *bdfsDB = BdfsDB::GetInstance();
   bdfsDB->Connect("localhost", 9160);

   BdfsServer *bdfsServer = new BdfsServer();

   bdfsServer->Run(bdfsDB, devFd);

   if (strcmp(cmdArgv[0], "cpout") == 0) {
      CopyOut(bdfsServer, cmdArgc, cmdArgv);
   } else if (strcmp(cmdArgv[0], "cpin") == 0) {
      CopyIn(bdfsServer, cmdArgc, cmdArgv);
   } else if (strcmp(cmdArgv[0], "ls") == 0) {
      List(bdfsServer, cmdArgc, cmdArgv);
   } else if (strcmp(cmdArgv[0], "rdperf") == 0) {
      ReadPerf(bdfsServer, cmdArgc, cmdArgv);
   } else if (strcmp(cmdArgv[0], "wrperf") == 0) {
      WritePerf(bdfsServer, cmdArgc, cmdArgv);
   } else if (strcmp(cmdArgv[0], "create") == 0) {
      CreateObject(bdfsServer, cmdArgc, cmdArgv);
   } else if (strcmp(cmdArgv[0], "rm") == 0) {
      Remove(bdfsServer, cmdArgc, cmdArgv);
   } else if (strcmp(cmdArgv[0], "mkdir") == 0) {
      MkDir(bdfsServer, cmdArgc, cmdArgv);
   } else {
      Usage();
   }

   return 0;
}
