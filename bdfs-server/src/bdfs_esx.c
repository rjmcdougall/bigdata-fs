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
#include <scsi_defs.h>

#include "bdfs_scsi.h"
#include "bdfs_filter3_defs.h"

static int devFd;
#define SENSE_LEN 255
static unsigned char senseBuffer[SENSE_LEN];

struct sg_io_hdr *
SCSIInit(const char *devName)
{
   devFd = open(devName, O_RDWR);
   if (devFd < 0) {
      perror(devName);
      return NULL;
   }

   struct sg_io_hdr * p_scsi_hdr = (struct sg_io_hdr *)malloc(sizeof(struct sg_io_hdr));
   memset(p_scsi_hdr, 0, sizeof(struct sg_io_hdr));
   p_scsi_hdr->interface_id = 'S'; /* this is the only choice we have! */
   p_scsi_hdr->flags = SG_FLAG_LUN_INHIBIT; 
   p_scsi_hdr->sbp = senseBuffer;
   p_scsi_hdr->mx_sb_len = SENSE_LEN;

   return p_scsi_hdr;
}

int
SCSIIssueCommand(struct sg_io_hdr *p_hdr, const char *tag)
{
   char buf[100];
   int ret = ioctl(devFd, SG_IO, p_hdr);
   if (ret < 0) {
      fprintf(stderr, "%s ioctl failed: %s\n",
              tag, strerror_r(errno, buf, sizeof(buf)));
      return errno;
   }

   if (p_hdr->status == SDSTAT_GOOD) {
      return 0;
   }

   int error = EIO;
   if (p_hdr->status == SDSTAT_CHECK) {
      fprintf(stderr, "Check condition\n");
      SCSISenseData *sd = (SCSISenseData *)senseBuffer;
      switch (sd->key) {
      case SCSI_SENSE_KEY_ILLEGAL_REQUEST:
         fprintf(stderr, "SCSI_SENSE_KEY_ILLEGAL_REQUEST\n");
         error = EINVAL;
         break;
      case SCSI_SENSE_KEY_DATA_PROTECT:
         fprintf(stderr, "SCSI_SENSE_KEY_DATA_PROTECT\n");
         error = EACCES;
         break;
      case SCSI_SENSE_KEY_VENDOR_SPECIFIC: {
         fprintf(stderr, "SCSI_SENSE_KEY_VENDOR_SPECIFIC\n");
         BdfsStatus *retStatus = (BdfsStatus *) sd->additional;
         fprintf(stderr, "status 0x%x\n", *retStatus);
         switch (*retStatus) {
         case BDFS_NOT_FOUND:
            error = ENOENT;
            break;
         case BDFS_IO_ERROR:
            error = EIO;
            break;
         case BDFS_FAILURE:
            error = EIO;
            break;
         default:
            error = EIO;
            break;
         }
         break;
      }
      default:
         error = EIO;
         break;
      }
   }

   fprintf(stderr, "%s failed: %s\n", tag, strerror_r(error, buf, sizeof(buf)));
   return error;
}
