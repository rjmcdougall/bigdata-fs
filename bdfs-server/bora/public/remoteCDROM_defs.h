/* **********************************************************
 * Copyright 2003 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _REMOTE_CDROM_DEFS_H_
#define _REMOTE_CDROM_DEFS_H_

#include "scsi_defs.h"
#include "cdromlib.h"
#include "disk_result.h"

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

#define CDROM_PACKET_SIZE 12

/*
 * If the type of RemoteCDROMMsg changes or the protocol changes
 * bump the version numer.
 */

#define CDROMREMOTEVERSION 1

/*
 * Never modify this.
 */
typedef enum {
   REMOTE_CDROM_RESULT_SUCCESS                  = 1975,
   REMOTE_CDROM_RESULT_TRUE                     = 1976,
   REMOTE_CDROM_RESULT_FALSE                    = 1977,
   REMOTE_CDROM_RESULT_ENDOFDISK                = 1979,
   REMOTE_CDROM_RESULT_READ                     = 1982,
   REMOTE_CDROM_RESULT_WRITE                    = 1983,
   REMOTE_CDROM_RESULT_ATAPI_NOMEDIA            = 1984,
   REMOTE_CDROM_RESULT_ATAPI_BADMEDIA           = 1986,
   REMOTE_CDROM_RESULT_ATAPI_ERROR              = 1988,
   REMOTE_CDROM_RESULT_CDROM_NOT_PRESENT        = 1989,
   REMOTE_CDROM_RESULT_CDROM_MEDIA_CHANGED      = 1990,
   REMOTE_CDROM_RESULT_CDROM_BAD_MEDIA          = 1991,
} RemoteCDROMResult;


/*
 *---------------------------------------------------------------------------
 *
 * DiskResult2RemoteCDROMResult --
 *
 *      Converts from Disk_Result to RemoteCDROMResult.
 *
 * Result:
 *      A RemoteCDROMResult.
 *
 * Side effects:
 *      None.
 *
 *---------------------------------------------------------------------------
 */

static INLINE RemoteCDROMResult
DiskResult2RemoteCDROMResult(Disk_Result res)         // IN
{
   switch (res) {
   case DISK_RESULT_SUCCESS:             return REMOTE_CDROM_RESULT_SUCCESS;
   case DISK_RESULT_TRUE:                return REMOTE_CDROM_RESULT_TRUE;
   case DISK_RESULT_FALSE:               return REMOTE_CDROM_RESULT_FALSE;
   case DISK_RESULT_ENDOFDISK:           return REMOTE_CDROM_RESULT_ENDOFDISK;
   case DISK_RESULT_READ:                return REMOTE_CDROM_RESULT_READ;
   case DISK_RESULT_WRITE:               return REMOTE_CDROM_RESULT_WRITE;
   case DISK_RESULT_ATAPI_NOMEDIA:       return REMOTE_CDROM_RESULT_ATAPI_NOMEDIA;
   case DISK_RESULT_ATAPI_BADMEDIA:      return REMOTE_CDROM_RESULT_ATAPI_BADMEDIA;
   case DISK_RESULT_ATAPI_ERROR:         return REMOTE_CDROM_RESULT_ATAPI_ERROR;
   case DISK_RESULT_CDROM_NOT_PRESENT:   return REMOTE_CDROM_RESULT_CDROM_NOT_PRESENT;
   case DISK_RESULT_CDROM_MEDIA_CHANGED: return REMOTE_CDROM_RESULT_CDROM_MEDIA_CHANGED;
   case DISK_RESULT_CDROM_BAD_MEDIA:     return REMOTE_CDROM_RESULT_CDROM_BAD_MEDIA;
   default:                              NOT_REACHED();
   }
}


/*
 *---------------------------------------------------------------------------
 *
 * RemoteCDROMResult2DiskResult --
 *
 *      Converts from RemoteCDROMResult to Disk_Result.
 *
 * Result:
 *      A Disk_Result.
 *
 * Side effects:
 *      None.
 *
 *---------------------------------------------------------------------------
 */

static INLINE Disk_Result
RemoteCDROMResult2DiskResult(RemoteCDROMResult res)     // IN
{
   switch (res) {
   case REMOTE_CDROM_RESULT_SUCCESS:             return DISK_RESULT_SUCCESS;
   case REMOTE_CDROM_RESULT_TRUE:                return DISK_RESULT_TRUE;
   case REMOTE_CDROM_RESULT_FALSE:               return DISK_RESULT_FALSE;
   case REMOTE_CDROM_RESULT_ENDOFDISK:           return DISK_RESULT_ENDOFDISK;
   case REMOTE_CDROM_RESULT_READ:                return DISK_RESULT_READ;
   case REMOTE_CDROM_RESULT_WRITE:               return DISK_RESULT_WRITE;
   case REMOTE_CDROM_RESULT_ATAPI_NOMEDIA:       return DISK_RESULT_ATAPI_NOMEDIA;
   case REMOTE_CDROM_RESULT_ATAPI_BADMEDIA:      return DISK_RESULT_ATAPI_BADMEDIA;
   case REMOTE_CDROM_RESULT_ATAPI_ERROR:         return DISK_RESULT_ATAPI_ERROR;
   case REMOTE_CDROM_RESULT_CDROM_NOT_PRESENT:   return DISK_RESULT_CDROM_NOT_PRESENT;
   case REMOTE_CDROM_RESULT_CDROM_MEDIA_CHANGED: return DISK_RESULT_CDROM_MEDIA_CHANGED;
   case REMOTE_CDROM_RESULT_CDROM_BAD_MEDIA:     return DISK_RESULT_CDROM_BAD_MEDIA;
   default:                                      NOT_REACHED();
   }
}

typedef 
#include "vmware_pack_begin.h"
struct RemoteCDROMMsg {
   uint32       version;
   uint32       context;
   uint8        packet[CDROM_PACKET_SIZE];
   ATAPIAction  action;
   uint8        _pad0[2];
   SCSIXferType direction;
   uint8        senseBuf[SENSEBUFLEN];
   uint8        _pad1;
   RemoteCDROMResult  result;
   VmTimeType   debugTime;
   uint32       datalen;
   uint8        data[];
} 
#include "vmware_pack_end.h"
RemoteCDROMMsg;

#endif
