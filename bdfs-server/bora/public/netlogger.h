/* **********************************************************
 * Copyright 2010 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * netlogger.h --
 *
 *      Some very basic publicly definitions used by vmkernel and clients
 *      for network logging. This file is 
 *      factored from net_public.h to exclude other dependencies.
 */

#ifndef _NET_LOG_H_
#define _NET_LOG_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_VMK_MODULE

#include "includeCheck.h"

#ifdef _WIN32
#define _STRUCTATTR32_
#else
#include "vmk_basic_types.h"
#endif

#define NET_LOG_MSG_MAGIC       0xbad1fc2
#define NET_LOG_CONTROL_PORT    6300


// logger and debugger stuff
typedef enum {
   NET_LOG_MSG_FETCH,
   NET_LOG_MSG_DATA,
   NET_LOG_MSG_BUSY,
   NET_LOG_MSG_CONNECT,
} Net_LogMsgType;

typedef struct Net_LogMsgHdr {
   int32		magic;
   Net_LogMsgType	type;
   int32 		nextLogChar;
   int32		logBufferSize;
   int32		length;
   int32		override;
   uint64		bootTS;
   uint64		pad;	// Windows wants to 8-byte align things.
} Net_LogMsgHdr;
#endif // _NET_LOG_H_
