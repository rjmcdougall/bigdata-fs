/* **********************************************************
 * Copyright 2003 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _REMOTE_DEVICE_DEFS_H_
#define _REMOTE_DEVICE_DEFS_H_

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

#define REMOTEMAGIC 0xFEEDF00D

#define REMOTEVERSIONMAJOR 1
#define REMOTEVERSIONMINOR 0

typedef enum RemoteOperation {
   REMOTE_OP_CONNECT = 0,
   REMOTE_OP_DISCONNECT,
   REMOTE_OP_ERROR,
   REMOTE_OP_DEVICESPECIFIC,
   REMOTE_OP_USBCONNECT,
   REMOTE_OP_USBRECONNECT,
   REMOTE_OP_LAST
} RemoteOperation;

typedef enum RemoteDisconnectReason {
   REMOTE_DISC_REASON_CLIENTREQUEST,   // The client requested a disconnect.
   REMOTE_DISC_REASON_SERVERREQUEST,   // The server requested a disconnect.
   REMOTE_DISC_REASON_CONNECTIONERROR, // There was an error with the connection.
                                       // subReason = AsyncSocket_GetLastError
   REMOTE_DISC_REASON_SENTERROR,       // We sent an error message to other side.
                                       // subReason = RemoteError
   REMOTE_DISC_REASON_RECEIVEDERROR,   // We received an error message from other side.
                                       // subReason = RemoteError
} RemoteDisconnectReason;

typedef enum RemoteError {
   REMOTE_ERR_NOERROR,
   REMOTE_ERR_HANGUP,            /* Hangup is internal to remoteDevice implementation. */
   REMOTE_ERR_DISCONNECTED,
   REMOTE_ERR_WRONGMAGIC,
   REMOTE_ERR_VERSIONTOOHIGH,
   REMOTE_ERR_NOSUCHDEVICE,
   REMOTE_ERR_ALREADYCONNECTED,
   REMOTE_ERR_NOMEM,
   REMOTE_ERR_BADCOMMAND,
   REMOTE_ERR_FAILED,
   REMOTE_ERR_NOMESGLOOP,
   /* The following are used for USB */
   REMOTE_ERR_NOT_CONNECTED,
   REMOTE_ERR_DEVICE_BUSY,
   REMOTE_ERR_NO_PASSTHRU,
   REMOTE_ERR_NO_FREE_PORTS,
   REMOTE_ERR_DEVICE_VANISHED,
   REMOTE_ERR_NO_LAST_HID_CONNECT,
   REMOTE_ERR_TOO_MANY_DEVICES,
   REMOTE_ERR_IN_USE,
   /* End the USB codes */
   REMOTE_ERR_NOTLICENSED,
} RemoteError;

typedef 
#include "vmware_pack_begin.h"
struct RemoteDevMsg {
   uint32 magic;
   struct {
      uint16 major;
      uint16 minor;
   } version;
   uint32 operation;
   uint32 subOperation;
   uint32 datalen;
} 
#include "vmware_pack_end.h"
RemoteDevMsg;

typedef enum {
   REMOTE_DEV_TYPE_CDROMNORMAL = 0,
   REMOTE_DEV_TYPE_CDROMIMAGE,
   REMOTE_DEV_TYPE_CDROMRAW,
   REMOTE_DEV_TYPE_CDROMRAWEXCLUSIVE,
   REMOTE_DEV_TYPE_FLOPPYNORMAL,
   REMOTE_DEV_TYPE_USB,
   REMOTE_DEV_TYPE_LAST
} RemoteDeviceType;

#endif
