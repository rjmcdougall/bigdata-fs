/* **********************************************************
 * Copyright 1999 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 *
 * toe.h -- 
 *
 *    Contains TOE related definitions that are shared between guest DLL/Driver and
 *    VMKernel.
 */

#ifndef _TOE_H_
#define _TOE_H_

#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_DISTRIBUTE
#include "includeCheck.h"



/*
 * TOE commands.
 */
typedef enum {
   VMXNET_TOE_CMD_CREATE_SOCKET,
   VMXNET_TOE_CMD_CLOSE_SOCKET,
   VMXNET_TOE_CMD_BIND,
   VMXNET_TOE_CMD_CONNECT,
   VMXNET_TOE_CMD_ACCEPT,
   VMXNET_TOE_CMD_ACCEPTEX,
   VMXNET_TOE_CMD_RECVEX,
   VMXNET_TOE_CMD_LISTEN,
   VMXNET_TOE_CMD_SENDTO,
   VMXNET_TOE_CMD_RECVFROM,
   VMXNET_TOE_CMD_SETSOCKOPT,
   VMXNET_TOE_CMD_GETSOCKOPT,
   VMXNET_TOE_CMD_GETSOCKNAME,
   VMXNET_TOE_CMD_POLL,
   VMXNET_TOE_CMD_SINGLE_SOCKET_POLL,
   VMXNET_TOE_CMD_TOESHUTDOWN,
   VMXNET_TOE_CMD_ACCEPTEX_INIT,
   VMXNET_TOE_CMD_SHUTDOWN_SOCKET,
   VMXNET_TOE_CMD_ADAPTER_ATTACH,
   VMXNET_TOE_CMD_ADAPTER_ADD_ADDRESS,
   VMXNET_TOE_CMD_ADAPTER_ADD_ROUTE,
   VMXNET_TOE_CMD_GET_ADAPTER_HANDLE,
   VMXNET_TDI_CMD_CREATE_SOCKET,
   VMXNET_TDI_CMD_CLOSE_SOCKET,
   VMXNET_TDI_CMD_BIND,
   VMXNET_TDI_CMD_CONNECT,
   VMXNET_TDI_CMD_ACCEPT,
   VMXNET_TDI_CMD_ACCEPTEX,
   VMXNET_TDI_CMD_RECVEX,
   VMXNET_TDI_CMD_LISTEN,
   VMXNET_TDI_CMD_SENDTO,
   VMXNET_TDI_CMD_RECVFROM,
   VMXNET_TDI_CMD_SETSOCKOPT,
   VMXNET_TDI_CMD_GETSOCKOPT,
   VMXNET_TDI_CMD_GETSOCKNAME,
   VMXNET_TDI_CMD_POLL,
   VMXNET_TDI_CMD_SINGLE_SOCKET_POLL,
   VMXNET_TDI_CMD_TOESHUTDOWN,
   VMXNET_TDI_CMD_ACCEPTEX_INIT,
   VMXNET_TDI_CMD_SHUTDOWN_SOCKET,
   VMXNET_TDI_CMD_ADAPTER_ATTACH,
   VMXNET_TDI_CMD_ADAPTER_ADD_ADDRESS,
   VMXNET_TDI_CMD_ADAPTER_ADD_ROUTE,
   VMXNET_TDI_CMD_GET_ADAPTER_HANDLE,
} Vmxnet_TOECommand;

#define VMXNET_MAX_TOE_SOCKETS              128

#define VMXNET_MAX_ADDR_LENGTH               32

#define MAX_TOE_CMDS                        256

// Region shared between vmkernel(TOE) and the guest kernel
#define TOE_EVENT_RING_LENGTH               128
#define TOE_ACCEPTEX_RING_LENGTH            128

#define VMXNET_MAX_TOE_EVENT_SHARED_PAGES     2

#define VMXNET_OPTVAL_LENGTH	             32
#define VMXNET_MAX_SEND_RECV_PPNS	    128

#define TOE_EVENT_OWNERSHIP_VMXNET        0x001
#define TOE_EVENT_OWNERSHIP_VMK           0x400
#define TOE_ACCEPTEX_OWNERSHIP_VMXNET     0x001
#define TOE_ACCEPTEX_OWNERSHIP_VMK        0x400

#define TOE_FDSET_SIZE  64

#ifdef _MSC_VER
#pragma pack(push)
#pragma pack(4)
#endif

typedef struct _Vmxnet_TOECmdIndex_Array_
{
   uint32 cmdPPN;
   uint32 offset;
} Vmxnet_TOECmdIndex_Array;

typedef struct _Vmxnet_TOECmdIndex_ {
   uint32 toeEventRingPPN;
   Vmxnet_TOECmdIndex_Array cmdIndexArray [MAX_TOE_CMDS];
} Vmxnet_TOECmdIndex;
typedef uint64 winEvent;


typedef struct Vmxnet_TOECmd {
   Vmxnet_TOECommand    cmd;
   int32                socketID;
   uint32               result;
   winEvent             eventHandle;
   uint32               ipAddr;
   uint32               port;
   /* used only for accept */
   uint32               localAddr;
   uint32               localPort;
   uint32               dataStart;      // Offset inside data ppns.
   uint32               dataLength;
   /*
    * Send receive buffers.
    */
   uint32               eventRingPPN;
   uint8                disableNagle;
   int32                flags;
   uint32		dataPPNs[VMXNET_MAX_SEND_RECV_PPNS];

   uint32               magicIn;
   uint32		magicOut;
   int32                isTCP;
   uint8                disconnect;
   int32                backLog;
   uint32		cmdIoPort;

   /* used for socket based polling */
   uint32               eventsToPoll;
   uint32               highestSocket;

   /*
    * Sock opt arguments.
    */
   int32		level;   
   int32		optName;
   int32		optLength;
   uint8		optVal[VMXNET_OPTVAL_LENGTH];
} Vmxnet_TOECmd;

#define TOE_MAX_PPNS_PER_MDL  32
#define TOE_MAX_MDLS          2

typedef struct TOE_MDL {
   uint32   startOffset;
   uint32   endOffset;
   PPN      ppns[TOE_MAX_PPNS_PER_MDL];
} TOE_MDL;

typedef struct TOE_TDICmd {
   Vmxnet_TOECommand    cmd;
   int32                socketID; // vmkSocket ID
   uint32               result;
   winEvent             eventHandle;
   uint32               ipAddr;
   uint32               port;
   /* used only for accept */
   uint32               localAddr;
   uint32               localPort;
   uint32               dataStart;      // Offset inside data ppns.
   uint32               dataLength;

   uint32               irp;      // points to Irp that TDI uses

   /*
    * Send receive buffers.
    */
   uint32               eventRingPPN;
   uint8                disableNagle;
   int32                flags;

   TOE_MDL              Mdls[TOE_MAX_MDLS];

   uint32               magicIn;
   uint32		magicOut;
   int32                isTCP;
   uint8                disconnect;
   int32                backLog;
   uint32		cmdIoPort;

   /* used for socket based polling */
   uint32               eventsToPoll;
   uint32               highestSocket;

   /*
    * Sock opt arguments.
    */
   int32		level;   
   int32		optName;
   int32		optLength;
   uint8		optVal[VMXNET_OPTVAL_LENGTH];
} TOE_TDICmd;

/*
 * Used for passing select descriptors down to VMK
 */

typedef struct Vmxnet_TOESelectParameters {
   uint32 vmkSockets[TOE_FDSET_SIZE];
   uint32 localSockets[TOE_FDSET_SIZE];
   uint32  eventsToPoll[TOE_FDSET_SIZE];
} Vmxnet_TOESelectParameters;


/*
 * Event ring consists of the following fields:
 *  ----- item ---------
 *  0         32      64
 *  | context | event  |
 *  --------------------
 *
 * 
 *
 * Case I:
 *  context = 0 and event = valid_windows_event
 *    Regular windows event processing
 *
 * Case II:
 *  context != 0 and event = <process event ring index> and 
 *  toeCmdIndex = INVALID 
 *    Overlapped operations. Event points to a user level process event ring
 *    which contains a valid event inside.
 *
 * 
 */

#define INVALID_TOE_CMD_INDEX 0xffffffff

typedef struct Vmxnet_TOEEventRingEntry {
   uint64 item;
   uint32 ownership;
} Vmxnet_TOEEventRingEntry;

typedef struct Vmxnet_TOEEventRing {
   int32 consumerIndex; // vmxnet_drv is the consumer of events
   int32 producerIndex; // VMK TOE is the producer of events
} Vmxnet_TOEEventRing;

typedef struct Vmxnet_TOEAcceptExRingEntry {
   uint32 toeCmdPPN;
   uint32 toeCmdOffset;
   uint32 ownership;
} Vmxnet_TOEAcceptExRingEntry;
   
typedef struct Vmxnet_TOEAcceptExRing {
   uint32 consumerIndex;
   uint32 producerIndex;
} Vmxnet_TOEAcceptExRing;

typedef struct NetTOEEventType {
   uint64 event;
   int cmdindex;
} NetTOEEventType;

typedef NetTOEEventType guest_toe_event_t;

#ifdef _MSC_VER
#pragma pack(pop)
#endif

#endif
