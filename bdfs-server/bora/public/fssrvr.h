/* **********************************************************
 * Copyright 2000 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * fssrvr.h --
 *
 *	External definitions for a simple remote file system.
 */


#ifndef _FS_SRVR_H
#define _FS_SRVR_H

#include "scattergather.h"

/*
 * XXX Currently, the only client in existence using NFC's FSSRVR feature
 * is the vmount/vstor driver stack on Windows. The default maximum
 * packet size that current version of vstor driver generates is 64K
 * which is equal to maximum io size that Windows Cache manager ever 
 * generates - 64K
 * Limit our max packet size to two times of such packet - it should work
 * unless somebody uses bigger then defaul vstor transfer size.
 */
#define MAX_IO_SIZE (0x20000 + sizeof(FSMsgHdr))

#define FS_REMOTE_PORT	7000

typedef enum {
   FS_OK,
   FS_NOT_FOUND,
   FS_IO_ERROR,
   FS_WRITE_ERROR,
   FS_READ_ERROR,
   FS_LIMIT_EXCEEDED,
} FSStatus;

typedef struct FSFileAttributes {
   uint64	length;			// Length of file
   uint32	diskBlockSize;		// Block size of disk
   uint32	fsBlockSize;		// Block size of file system
   uint32       mtime;
   uint32       ctime;
   uint32       atime;
   uint32	uid;
   uint32	gid;
   uint32	mode;
   uint32	cylinders;
   uint32	heads;
   uint32	sectors;
   uint32	pad;
} FSFileAttributes;

typedef enum {
   FS_MSG_OPEN,
   FS_MSG_CLOSE,
   FS_MSG_READ,
   FS_MSG_WRITE,
   FS_MSG_REMOVE,
   FS_MSG_GET_SCSI_INFO,
   FS_MSG_SET_FILE_LENGTH,
   FS_MSG_GET_DISK_LIST,
   FS_MSG_GET_EXTENDED_DISK_LIST,
} FSMsgType;

typedef struct FSMsgHdr {
   FSMsgType		type;
   uint32		msgID;
   FSStatus		status;
   uint32		msgLength;
   uint32		dataLength;
   uint32		pad;
} FSMsgHdr;

#define FS_FILE_NAME_LENGTH	255
typedef struct FSOpenRequest {
   FSMsgHdr	hdr;
   char		fileName[FS_FILE_NAME_LENGTH + 1];
} FSOpenRequest;

typedef struct FSOpenReply {
   FSMsgHdr		hdr;
   FSFileAttributes	attrs;
} FSOpenReply;

typedef struct FSRemoveRequest {
   FSMsgHdr	hdr;
   char		fileName[FS_FILE_NAME_LENGTH + 1];
} FSRemoveRequest;

typedef struct FSSetFileLengthRequest {
   FSMsgHdr		hdr;
   uint64		length;
} FSSetFileLengthRequest;

typedef struct FSIORequest {
   FSMsgHdr		hdr;
   uint64		offset;
   uint32		length;
} FSIORequest;

#endif
