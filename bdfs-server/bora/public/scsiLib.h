/************************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 *
 *  scsiLib.h  --
 *
 *   Public definition of the scsiLib interface.
 *
 ************************************************************/

#ifndef _SCSILIB_H_
#define _SCSILIB_H_

typedef void * ScsiLibHandle;

#define SCSILIB_NULL_HANDLE 0

// Flags
#define SCSILIB_FLAG_GROW_FAST                   0x00000001
#define SCSILIB_FLAG_DISKMODE_UNDOABLE           0x00000002
#define SCSILIB_FLAG_DISKMODE_NONPERSISTENT      0x00000004

/* The following flag is meaningful only for nbd disks   *
 * readonly_nbd caches writes in in a sparse disk file   *
 * instead of writing to the target.The writes are       *
 * discarded on disconnect.                              */
#define SCSILIB_FLAG_READONLY_NBD                0x00000008 

typedef enum ScsiLibStatus {
   SCSILIB_STATUS_OK,
   SCSILIB_STATUS_ALREADY_INITIALIZED,
   SCSILIB_STATUS_INVALID_OPERATION,
   SCSILIB_STATUS_INVALID_PARAMETER,
   SCSILIB_STATUS_NOT_SUPPORTED,
   SCSILIB_STATUS_INTERNAL_ERROR,
   SCSILIB_STATUS_INSUFFICIENT_RESOURCES,
   SCSILIB_STATUS_PLATFORM_ERROR
} ScsiLibStatus;

typedef struct ScsiLibDiskInfo {
   struct {
      unsigned long cylinders;
      unsigned long heads;
      unsigned long sectors;
      unsigned long bytesPerSector;
   } geo;

   uint64 capacityInBytes;

} ScsiLibDiskInfo;

typedef enum ScsiLibFileType {
   SCSILIB_FILE_DISK,          // local virtual disk or NBD disk
   SCSILIB_FILE_CD_IMAGE,      // flat ISO image file
   SCSILIB_FILE_FLOPPY_IMAGE   // flat floppy image file
} ScsiLibFileType;

typedef struct ScsiLibInterface {
   ScsiLibStatus (*Init) (int masterThread);
   ScsiLibStatus (*Shutdown) (void);
   ScsiLibStatus (*OpenDevice) (const char *name, ScsiLibFileType type, long flags, ScsiLibHandle *handle);
   ScsiLibStatus (*CloseDevice) (ScsiLibHandle *handle);
   ScsiLibStatus (*GetDiskInfo) (ScsiLibHandle handle, ScsiLibDiskInfo *info);
   ScsiLibStatus (*ExecuteSCSI) (ScsiLibHandle handle,
                                  char *cdb,
                                  int cdbLen,
                                  void *buf,
                                  size_t bufSize,
                                  char *scsiStatus,
                                  size_t *bytesTransferred);
   const char* (*GetLastErrorDescription) (void);
} ScsiLibInterface;

#endif
