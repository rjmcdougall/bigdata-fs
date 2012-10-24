#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
#include <string.h>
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
#include <netdb.h>

#include <google/protobuf/wire_format_lite.h>
#include <google/protobuf/io/zero_copy_stream_impl.h>
#include <google/protobuf/io/coded_stream.h>

#include "rpc_channel.h"
#include "rpc_controller.h"

#include "proto/Bdfs.pb.h"
#include "connection.h"

#include <scsi_defs.h>
#include "bdfs_scsi.h"
#include <bdfs_filter3_defs.h>

#include "bdfsServer.h"

static int noCopy = 0;

static int64_t bufferSize = 65536;
static int64_t blockSize = 65536;
static bool fastIO;
using namespace std;
using namespace BdfsProto;

struct sg_io_hdr *p_hdr;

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

static void
Cat(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   trpc::SocketRpcController controller;
   BdfsProto::OpenRequest openReq;
   BdfsProto::BdfsResponse resp;
   BdfsProto::ReadRequest readReq;
   BdfsProto::CloseRequest closeReq;
   string buffer;
   int64_t offset = 0;
   int64_t handle = 0;

   if (args.size() != 2) {
      fprintf(stderr, "cpout src-file\n");
      return;
   }

   const string& srcFile = args[1];
   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufferSize) < 0) {
      char buf[100];
      fprintf(stderr, "Cat: posix_memalign failed: %s",
            strerror_r(errno, buf, sizeof(buf)));
      return;
   }

   openReq.set_name(srcFile);
   bs.Open(&controller, &openReq, &resp, NULL);
   handle = resp.filehandle();
   if (checkReply(controller, resp, std::string("Open")) != true) {
      goto out;
   }

   readReq.set_filehandle(handle);
   while (1) {
      int64_t bytesRead;

      readReq.set_size(bufferSize);
      readReq.set_offset(offset);
      bs.Read(&controller, &readReq, &resp, NULL);
      if (checkReply(controller, resp, std::string("Read")) != true) {
         goto out;
      }

      buffer = resp.buffer();
      bytesRead = buffer.size();
      if (bytesRead == 0) {
         break;
      }
      offset += bytesRead;
      if (write(1, buffer.c_str(), bytesRead) != bytesRead) {
         char buf[100];
         fprintf(stderr, "Cat: write failed: %s",
               strerror_r(errno, buf, sizeof(buf)));
         goto out;
      }
   }

out:
   if (handle != 0) {
      closeReq.set_filehandle(handle);
      bs.Close(&controller, &closeReq, &resp, NULL);
      if (checkReply(controller, resp, std::string("Close")) != true) {
         goto out;
      }
   }
   free(buf);
}

static bool
CopyInWork(BdfsProto::BdfsService_Stub& bs, 
           const string& srcFile,
           const string& dstFile,
           bool append,
           int64_t *fileHandlePtr)
{
   bool status = false;
   string buffer;
   int64_t offset = 0;
   int64_t handle = 0;
   struct timeval tv;
   uint64 lastTime, curTime;
   trpc::SocketRpcController controller;
   BdfsProto::BdfsResponse resp;
   BdfsProto::WriteRequest writeReq;
   BdfsProto::FlushRequest flushReq;
   BdfsProto::CloseRequest closeReq;

   if (fileHandlePtr != NULL) {
      handle = *fileHandlePtr;
   }

   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufferSize) < 0) {
      char errBuf[100];
      fprintf(stderr, "CopyIn: posix_memalign failed: %s",
            strerror_r(errno, errBuf, sizeof(errBuf)));
      return false;
   }

   int fd = open(srcFile.c_str(), O_RDONLY);
   if (fd < 0) {
      perror(srcFile.c_str());
      goto out;
   }

   if (handle == 0) {
      if (append) {
         BdfsProto::AppendRequest appendReq;   
         appendReq.set_name(dstFile);
         bs.Append(&controller, &appendReq, &resp, NULL);
         if (checkReply(controller, resp, std::string("Append")) != true) {
            goto out;
         }
      } else {
         BdfsProto::CreateFileRequest createReq;
         BdfsProto::FsPermission *permission = createReq.mutable_permission();      
         createReq.set_name(dstFile);
         createReq.set_overwrite(false);
         createReq.set_replication(1);
         createReq.set_blocksize(blockSize);
         permission->set_perm(0);
         bs.CreateFile(&controller, &createReq, &resp, NULL);
         if (checkReply(controller, resp, std::string("CreateFile")) != true) {
            goto out;
         }
      }
   
      handle = resp.filehandle();
   }

   writeReq.set_filehandle(handle);

   gettimeofday(&tv, NULL);
   lastTime = (uint64)tv.tv_sec * 1000000 + tv.tv_usec;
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

      if (fastIO) {
         BdfsRWFileCDB cdb;
         cdb.command = SCSI_CMD_BDFS_WRITE_FILE;
         cdb.fid = handle;
         cdb.vsn = (uint32)(offset >> BDFS_IO_BLOCK_SIZE_SHIFT);
         p_hdr->dxferp = buf;
         p_hdr->dxfer_len = bufferSize;
         p_hdr->dxfer_direction = SG_DXFER_TO_DEV;
         p_hdr->cmdp = (unsigned char*)&cdb;
         p_hdr->cmd_len = sizeof(cdb);
         int status = SCSIIssueCommand(p_hdr, "WriteFile");
         if (status != 0) {
            fprintf(stderr, "SCSIIssueCommand failed with status %d\n", status);
            goto out;
         }
      } else {
         writeReq.set_size(len);
         writeReq.set_offset(offset);
         writeReq.set_buffer((const char *)buf, len);
         bs.Write(&controller, &writeReq, &resp, NULL);
         if (checkReply(controller, resp, std::string("Write")) != true) {
            goto out;
         }
      }

      offset += len;

      gettimeofday(&tv, NULL);
      curTime = (uint64)tv.tv_sec * 1000000 + tv.tv_usec;
      if (curTime - lastTime > 1000000) {
         char buf[100];
         sprintf(buf, "%lld", offset);
         write(1, buf, strlen(buf));
         lastTime = curTime;
         write(1, "\r", 1);         
      }
   }

   flushReq.set_filehandle(handle);
   bs.Flush(&controller, &flushReq, &resp, NULL);
   if (checkReply(controller, resp, std::string("Flush")) != true) {
      goto out;
   }

   status = true;

   if (fileHandlePtr != NULL) {
      *fileHandlePtr = handle;
      handle = 0;
   }

out:
   if (handle != 0) {
      closeReq.set_filehandle(handle);
      bs.Close(&controller, &closeReq, &resp, NULL);
      checkReply(controller, resp, std::string("Close"));
   }
   if (fd < 0) {
      close(fd);
   }
   free(buf);

   return status;
}

static void
CopyIn(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   if (args.size() != 3) {
      fprintf(stderr, "cpin src-file dest-file\n");
      return;
   }

   CopyInWork(bs, args[1], args[2], false, NULL);
}

static void
Append(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{

   if (args.size() != 4) {
      fprintf(stderr, "append src-file dest-file count\n");
      return;
   }

   int count = strtol(args[3].c_str(), NULL, 0);
   int64_t fileHandle = 0;
   for (int i = 0; i < count; i++) {
      if (!CopyInWork(bs, args[1], args[2], true, &fileHandle)) {
         fprintf(stderr, "CopyInWork failed on interation %d\n", i);
         break;
      }
   }

   if (fileHandle != 0) {
      trpc::SocketRpcController controller;
      BdfsProto::CloseRequest closeReq;
      BdfsProto::BdfsResponse resp;

      closeReq.set_filehandle(fileHandle);
      bs.Close(&controller, &closeReq, &resp, NULL);
      checkReply(controller, resp, std::string("Close"));
   }
}

static void
CopyOut(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   struct timeval tv;
   double startTime;
   double endTime;
   double seconds;
   trpc::SocketRpcController controller;
   BdfsProto::OpenRequest openReq;
   BdfsProto::ReadRequest readReq;
   BdfsProto::FlushRequest flushReq;
   BdfsProto::CloseRequest closeReq;
   BdfsProto::BdfsResponse resp;
   int64_t handle = 0;
   int64_t offset = 0;
   int fd = -1;
   string buffer;
   int srcFileSize;
   void *bufPtr = NULL;   
   bool noOutput = false;
   int numIter = 1;

   if (fastIO) {
      if (args.size() < 4) {
         fprintf(stderr, "cpout src-file dest-file src-file-size\n");
         return;
      }
      srcFileSize = strtol(args[3].c_str(), NULL, 0);
      if (args.size() == 5) {
         noOutput = true;
         numIter = strtol(args[4].c_str(), NULL, 0);
         printf("Not writing output to file\n"); fflush(stdout);
      }            
   } else {
      if (args.size() < 3) {
         fprintf(stderr, "cpout src-file dest-file\n");
         return;
      }
      if (args.size() == 4) {
         noOutput = true;
         numIter = strtol(args[3].c_str(), NULL, 0);
         printf("Not writing output to file\n"); fflush(stdout);
      }       
   }

   const string& srcFile = args[1];
   const string& dstFile = args[2];

   openReq.set_name(srcFile);
   bs.Open(&controller, &openReq, &resp, NULL);
   handle = resp.filehandle();
   if (checkReply(controller, resp, std::string("Open")) != true) {
      goto out;
   }

   fd = open(dstFile.c_str(), O_CREAT | O_WRONLY | O_TRUNC, 0666);
   if (fd < 0) {
      perror(dstFile.c_str());
      goto out;
   }

   if (fastIO) {
      if (posix_memalign(&bufPtr, PAGE_SIZE, bufferSize) < 0) {
         char buf[100];
         fprintf(stderr, "CopyOut: posix_memalign failed: %s",
                 strerror_r(errno, buf, sizeof(buf)));
         goto out;
      }
   } else {
      readReq.set_filehandle(handle);
   }

   gettimeofday(&tv, NULL);
   startTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   for (int i = 0; i < numIter; i++) {
      offset = 0;
      while (1) {
         int64_t bytesRead;
   
         if (fastIO) {
            BdfsRWFileCDB cdb;
            cdb.command = SCSI_CMD_BDFS_READ_FILE;
            cdb.fid = handle;
            cdb.vsn = (uint32)(offset >> BDFS_IO_BLOCK_SIZE_SHIFT);
            p_hdr->dxferp = bufPtr;
            p_hdr->dxfer_len = bufferSize;
            p_hdr->dxfer_direction = SG_DXFER_FROM_DEV;
            p_hdr->cmdp = (unsigned char*)&cdb;
            p_hdr->cmd_len = sizeof(cdb);
            int status = SCSIIssueCommand(p_hdr, "ReadFile");
            if (status != 0) {
               fprintf(stderr, "SCSIIssueCommand failed with status %d\n", status);
               goto out;
            }
            if (offset + bufferSize > srcFileSize) {
               bytesRead = srcFileSize - offset;
            } else {
               bytesRead = bufferSize;
            }
         } else {
            readReq.set_size(bufferSize);
            readReq.set_offset(offset);
            bs.Read(&controller, &readReq, &resp, NULL);
            if (checkReply(controller, resp, std::string("Read")) != true) {
               goto out;
            }
   
            buffer = resp.buffer();
            bufPtr = (void *)buffer.c_str();
            bytesRead = buffer.size();
         }
         if (bytesRead == 0) {
            break;
         }
         offset += bytesRead;
         if (!noOutput) {
            if (write(fd, bufPtr, bytesRead) != bytesRead) {
               char buf[100];
               fprintf(stderr, "CopyOut: write failed: %s",
                       strerror_r(errno, buf, sizeof(buf)));
               goto out;
            }
         }
         if (fastIO && offset == srcFileSize) {
            break;
         }
      }
   }

   gettimeofday(&tv, NULL);
   endTime = tv.tv_sec * 1000000.0 + tv.tv_usec;
   seconds = (endTime - startTime) / 1000000;

   printf("%0.2f seconds to copy %lld bytes (%0.2f MB per second)\n", 
          seconds, numIter * offset, (numIter * offset) / (1024.0 * 1024) / seconds);

out:
   if (handle != 0) {
      closeReq.set_filehandle(handle);
      bs.Close(&controller, &closeReq, &resp, NULL);
      checkReply(controller, resp, ("Close"));
   }
   if (fd < 0) {
      close(fd);
   }
   if (fastIO && bufPtr != NULL) {
      free(bufPtr);
   }
}


static void
List(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   trpc::SocketRpcController controller;
   BdfsProto::ListStatusRequest req;
   BdfsProto::BdfsResponse resp;

   string dir;
   if (args.size() == 1) {
      dir = "/";
   } else {
      dir = args[1];
   }

   req.set_name(dir);
   bs.ListStatus(&controller, &req, &resp, NULL);
   if (checkReply(controller, resp, std::string("ListStatus")) == true) {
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
}

static void
Remove(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   trpc::SocketRpcController controller;
   BdfsProto::DeleteFileRequest deleteReq;
   BdfsProto::BdfsResponse resp;

   if (args.size() != 2) {
      fprintf(stderr, "Remove: filename\n");
      return;
   }
   const string& objectName = args[1];
   deleteReq.set_name(objectName);
   bs.DeleteFile(&controller, &deleteReq, &resp, NULL);
   checkReply(controller, resp, std::string("DeleteFile"));
}

static void
MkDir(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   trpc::SocketRpcController controller;
   BdfsProto::MkdirRequest mkdirReq;
   BdfsProto::BdfsResponse resp;
   BdfsProto::FsPermission *permission = mkdirReq.mutable_permission();

   if (args.size() != 2) {
      fprintf(stderr, "MkDir: filename\n");
      return;
   }
   const string& objectName = args[1];
   mkdirReq.set_name(objectName);
   permission->set_perm(0);
   bs.Mkdir(&controller, &mkdirReq, &resp, NULL);
   checkReply(controller, resp, std::string("Mkdir"));
}

static void
CreateObject(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   trpc::SocketRpcController controller;
   BdfsProto::CreateObjectRequest crReq;
   BdfsProto::BdfsResponse resp;

   if (args.size() != 4) {
      fprintf(stderr, "createobj object-name block-size num-blocks\n");
      return;
   }

   const string& objectName = args[1];
   int blockSize = strtol(args[2].c_str(), NULL, 0);
   int numBlocks = strtol(args[3].c_str(), NULL, 0);

   crReq.set_name(objectName);
   crReq.set_size(blockSize);
   crReq.set_numblocks(numBlocks);
   bs.CreateObject(&controller, &crReq, &resp, NULL);
   checkReply(controller, resp, std::string("CreateObject"));
}

static void
ReadPerf(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   trpc::SocketRpcController controller;
   BdfsProto::OpenRequest openReq;
   BdfsProto::BdfsResponse resp;
   BdfsProto::ReadRequest readReq;
   BdfsProto::CloseRequest closeReq;
   string buffer;
   int64_t handle = 0;
   int64_t offset = 0;
   double startTime = 0;
   double endTime = 0;
   double seconds;
   uint64 bytesTransferred;


   if (args.size() < 2) {
      fprintf(stderr, "rdperf src-file [count]\n");
      return;
   }

   const string& srcFile = args[1];

   int count = 1;
   if (args.size() == 3) {
      count = strtol(args[2].c_str(), NULL, 0);
   }

   openReq.set_name(srcFile);
   bs.Open(&controller, &openReq, &resp, NULL);
   handle = resp.filehandle();
   if (checkReply(controller, resp, std::string("Open")) != true) {
      goto out;
   }

   readReq.set_filehandle(handle);

   struct timeval tv;
   gettimeofday(&tv, NULL);
   startTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   for (int i = 0; i < count; i++) {
      offset = 0;
      while (1) {
         int64_t bytesRead;
         readReq.set_size(bufferSize);
         readReq.set_offset(offset);
         bs.Read(&controller, &readReq, &resp, NULL);
         if (checkReply(controller, resp, std::string("Read")) != true) {
            goto out;
         }
   
         buffer = resp.buffer();
         bytesRead = buffer.size();
         if (bytesRead == 0) {
            break;
         }
         offset += bytesRead;
      }
   }

   gettimeofday(&tv, NULL);
   endTime = tv.tv_sec * 1000000.0 + tv.tv_usec;
   seconds = (endTime - startTime) / 1000000;
   bytesTransferred = (uint64)offset * count;

   printf("%0.2f seconds for %d reads for %lld bytes (%0.2f gigabits per second)\n", 
         seconds, count, bytesTransferred, 
         (bytesTransferred  * 8.0) / (seconds * 1000 * 1000 * 1000));

out:
   if (handle != 0) {
      closeReq.set_filehandle(handle);
      bs.Close(&controller, &closeReq, &resp, NULL);
      checkReply(controller, resp, std::string("Close"));
   }
}

static void
ReadPerf2(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   trpc::SocketRpcController controller;
   BdfsProto::OpenRequest openReq;
   BdfsProto::BdfsResponse resp;
   BdfsProto::ReadRequest readReq;
   void *bufPtr = NULL;   
   bool ipcTest = false;

   if (args.size() != 3) {
      fprintf(stderr, "rdperf2 src-file count\n");
      return;
   }

   const string& srcFile = args[1];
   int count = strtol(args[2].c_str(), NULL, 0);

   int64_t handle;
   if (srcFile == "None") {
      if (noCopy) {
         handle = 999;
      } else {
         handle = 0;
      }
      // ipcTest = true;
   } else {
      openReq.set_name(srcFile);
      bs.Open(&controller, &openReq, &resp, NULL);
      handle = resp.filehandle();
      if (checkReply(controller, resp, std::string("Open")) != true) {
         fprintf(stderr, "Open(%s) failed\n", srcFile.c_str());
         return;
      }
   }

   struct timeval tv;
   gettimeofday(&tv, NULL);
   double startTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   if (fastIO) {
      if (posix_memalign(&bufPtr, PAGE_SIZE, bufferSize + PAGE_SIZE) < 0) {
         char buf[100];
         fprintf(stderr, "ReadPerf2: posix_memalign failed: %s",
                 strerror_r(errno, buf, sizeof(buf)));
         exit(1);
      }
   } else {
      readReq.set_filehandle(handle);
   }

   int i;
   for (i = 0; i < count; i++) {
      if (fastIO) {
         BdfsRWFileCDB cdb;
         cdb.command = SCSI_CMD_BDFS_READ_FILE;
         cdb.fid = handle;
         if (handle == 0) {
            cdb.vsn = i;
         } else {
            cdb.vsn = 0;
         }
         if (ipcTest && i > 0) {
            p_hdr->dxferp = NULL;
            p_hdr->dxfer_len = 0;
            p_hdr->dxfer_direction = SG_DXFER_NONE;
         } else {
            // printf("Setting data buffer\n"); fflush(stdout);
            p_hdr->dxferp = bufPtr;
            p_hdr->dxfer_len = bufferSize;
            p_hdr->dxfer_direction = SG_DXFER_FROM_DEV;            
         }


         p_hdr->cmdp = (unsigned char*)&cdb;
         p_hdr->cmd_len = sizeof(cdb);
         int status = SCSIIssueCommand(p_hdr, "ReadFile");
         if (status != 0) {
            fprintf(stderr, "SCSIIssueCommand failed with status %d\n", status);
            exit(1);
         }
         if (handle == 0) {
            uint64 *iPtr = (uint64 *)((char *)bufPtr);
            if (*iPtr != i * BDFS_IO_BLOCK_SIZE) {
               printf("[%d] %lld != %d\n", i, *iPtr, i * BDFS_IO_BLOCK_SIZE);
            }
         }
      } else {
         readReq.set_size(bufferSize);
         readReq.set_offset(0);
         bs.Read(&controller, &readReq, &resp, NULL);
         if (checkReply(controller, resp, std::string("Read")) != true) {
            break;
         }
      }
   }

   if (i < count) {
      fprintf(stderr, "Iteration %d failed\n", i);
   } else {
      gettimeofday(&tv, NULL);
      double endTime = tv.tv_sec * 1000000.0 + tv.tv_usec;
      double seconds = (endTime - startTime) / 1000000;
      uint64 bytesTransferred = (uint64)bufferSize * count;

      printf("%0.2f seconds for %d reads for %lld bytes (%0.2f gigabits per second)\n", 
            seconds, count, bytesTransferred, 
            (bytesTransferred  * 8.0) / (seconds * 1000 * 1000 * 1000));
   }

   if (handle != 0 && handle != 999) {
      BdfsProto::CloseRequest closeReq;   
      closeReq.set_filehandle(handle);
      bs.Close(&controller, &closeReq, &resp, NULL);
      checkReply(controller, resp, std::string("Close"));
   }
}

static void
WritePerf(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   trpc::SocketRpcController controller;
   BdfsProto::OpenRequest openReq;
   BdfsProto::WriteRequest writeReq;
   BdfsProto::FlushRequest flushReq;
   BdfsProto::CloseRequest closeReq;
   BdfsProto::BdfsResponse resp;
   int64_t handle = 0;
   int fd = -1;
   string buffer;
   int64_t offset = 0;
   double startTime = 0;
   double endTime = 0;

   if (args.size() != 3) {
      fprintf(stderr, "wrperf dst-file filemb\n");
      return;
   }

   void *buf;
   if (posix_memalign(&buf, PAGE_SIZE, bufferSize) < 0) {
      char buf[100];
      fprintf(stderr, "CopyOut: posix_memalign failed: %s",
              strerror_r(errno, buf, sizeof(buf)));
      return;
   }

   const string& dstFile = args[1];
   int fileSize = strtol(args[2].c_str(), NULL, 0) * 1024 * 1024;

   openReq.set_name(dstFile);
   bs.Open(&controller, &openReq, &resp, NULL);
   handle = resp.filehandle();
   if (checkReply(controller, resp, std::string("Open")) != true) {
      goto out;
   }

   struct timeval tv;
   gettimeofday(&tv, NULL);
   startTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   offset = 0;
   while (offset < fileSize) {
      writeReq.set_size(bufferSize);
      writeReq.set_offset(offset);
      writeReq.set_buffer((const char *)buf, bufferSize);
      bs.Write(&controller, &writeReq, &resp, NULL);
      if (checkReply(controller, resp, std::string("Write")) != true) {
         goto out;
      }
      offset += bufferSize;
   }

   flushReq.set_filehandle(handle);
   bs.Flush(&controller, &flushReq, &resp, NULL);
   if (checkReply(controller, resp, std::string("Flush")) != true) {
      goto out;
   }

   gettimeofday(&tv, NULL);
   endTime = tv.tv_sec * 1000000.0 + tv.tv_usec;

   printf("%0.2f seconds to write %d bytes\n", (endTime - startTime) / 1000000, 
          fileSize);

out:
   if (handle != 0) {
      closeReq.set_filehandle(handle);
      bs.Close(&controller, &closeReq, &resp, NULL);
      checkReply(controller, resp, std::string("Close"));
   }
   free(buf);          
}


static void
BlockSize(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   if (args.size() == 1) {
      printf("%lld\n", blockSize);
   } else {
      blockSize = strtol(args[1].c_str(), NULL, 0);
   }
}

static void
FastIO(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   if (args.size() == 1) {
      printf("%s\n", fastIO ? "TRUE" : "FALSE");
   } else if (args[1] == "TRUE" || args[1] == "true") {
      fastIO = true;
   } else if (args[1] == "FALSE" || args[1] == "false") {
      fastIO = false;
   } else {
      fprintf(stderr, "Expected true or false but got %s\n", args[1].c_str());
   }
}


static void
BufferSize(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   if (args.size() == 1) {
      printf("%d\n", bufferSize);
   } else {
      bufferSize = strtol(args[1].c_str(), NULL, 0);
   }
}

static void
ListObjects(BdfsProto::BdfsService_Stub& bs, const vector<string>& args)
{
   trpc::SocketRpcController controller;
   BdfsProto::GetObjectListRequest req;
   BdfsProto::BdfsResponse resp;

   bs.GetObjectList(&controller, &req, &resp, NULL);
   if (checkReply(controller, resp, std::string("GetObjectList")) != true) {
      goto out;
   }

   for (int i = 0; i < resp.objects_size(); i++) {
      const BdfsProto::Object object = resp.objects(i);
      printf("%-10s oid=%lld blockSize=%lld numBlocks=%d freeBlocks=%d\n",
            object.name().c_str(), object.oid(), object.blocksize(),
            object.numblocks(), object.freeblocks());
   }
   out:
   ;
}

static void
Quit(BdfsProto::BdfsService_Stub& bs, const vector<string>& args) 
{
   exit(0);
}

struct Command {
   const char *name;
   void (*cmd)(BdfsProto::BdfsService_Stub& bs, const vector<string>& args);
};

static Command commands[] = {
   { "cat", Cat }, 
   { "cpin", CopyIn },
   { "cpout", CopyOut },
   { "append", Append },
   { "ls", List }, 
   { "rm", Remove },
   { "mkdir", MkDir },
   { "rdperf", ReadPerf },
   { "rdperf2", ReadPerf2 },
   { "wrperf", WritePerf },
   { "createobj", CreateObject },
   { "bufsize", BufferSize },
   { "blocksize", BlockSize },
   { "fastio", FastIO },
   { "lsobj", ListObjects },
   { "quit", Quit },
   { "exit", Quit },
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
         m_conn->runEventLoop();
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

static int port = 0;
static const char *hostName = "localhost";
static const char *devName = "/dev/sdb";

static void
Usage(char *appName) 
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
      { "dev", 1, 0, 'd' },
      { "nocopy", 1, 0, 'n' },
      {"help",no_argument,0,'H'},      
   };

   int option_index = 0;

   while((ch = getopt_long(argc,argv,"nd:h:p:H",long_options,&option_index)) != -1)
   {
      switch(ch) {
         default:
            printf("Illegal option %c\n",ch);
         case 'h':
            hostName = optarg;
            break;
         case 'p':
            port = strtol(optarg, NULL, 0);
            break;
         case 'd':
            devName = optarg;
            break;
         case 'n':
            noCopy = 1;
            break;
         case 'H':
            Usage(argv[0]);
            exit(1);
      }
   }

   return optind;
}

int main(int argc, char **argv) {

   struct sockaddr_in sa;
   int s;

   int argindex = parse_options(argc,argv);

   p_hdr = SCSIInit(devName);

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
   BdfsProto::BdfsService_Stub bs(&channel);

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


