/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _DISK_RESULT_H_
#define _DISK_RESULT_H_

#define INCLUDE_ALLOW_USERLEVEL

#include "includeCheck.h"

/* Values returned by disk operations */
typedef enum {
   /*
    * Used by generic operations
    */

   /* Success */
   DISK_RESULT_SUCCESS = 1975,

   /*
    * Used by operations willing to return a Bool
    */

   /* True */
   DISK_RESULT_TRUE,
   /* False */
   DISK_RESULT_FALSE,

   /*
    * Used by read and write operations
    */

   /* range fell off the end of the disk*/
   DISK_RESULT_ENDOFDISK,
   /* A read(2) failed */
   DISK_RESULT_READ,
   /* A write(2) failed */
   DISK_RESULT_WRITE,
   /* No media present */
   DISK_RESULT_ATAPI_NOMEDIA,		/* OBSOLETE! */
   /* Invalid media type (i.e. audio vs data for a cdrom) */
   DISK_RESULT_ATAPI_BADMEDIA,		/* OBSOLETE! */
   /* More general ATAPI error reporting. */
   DISK_RESULT_ATAPI_ERROR,
   /* The CDROM is not present in the drive. */
   DISK_RESULT_CDROM_NOT_PRESENT,
   /* The CD has been replaced by a different CD. */
   DISK_RESULT_CDROM_MEDIA_CHANGED,
   /* Invalid media type (i.e. audio vs data for a cdrom) */
   DISK_RESULT_CDROM_BAD_MEDIA
} Disk_Result;

#endif /* _DISK_RESULT_H_ */
