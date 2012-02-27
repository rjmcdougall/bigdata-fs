/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved.
 * VMware Confidential
 * **********************************************************/

/*
 * remoteUSB_defs.h --
 *
 *      Public structures for remote USB.
 */

#ifndef _REMOTE_USB_DEFS_H_
#define _REMOTE_USB_DEFS_H_

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"
#include "uuid.h"
#include "usblib.h"

#include "remoteDevice_defs.h"

/*
 * The KLNEXT version of the protocol isn't quite KLNEXT compatible. In
 * particular we send a v2 usb string along with the connection request.
 * Only v1 usb strings can be parsed by a KLNEXT host. However this is ok
 * because we only shipped remote-host devices in KLNEXT so a connection can
 * never be started on a KLNEXT host from our v15 protocol. A connection
 * to a KLNEXT host can only happen after a vmotion (a reconnect). In any
 * case where that can happen we send across a v1 string.
 */

#define REMUSBVER_KLNEXT 15
#define REMUSBVER_MN     16

#define REMUSBVER_MIN     REMUSBVER_KLNEXT
#define REMUSBVER_CURRENT REMUSBVER_MN

#define REMUSBVER_CURRENT_SHIFT 0
#define REMUSBVER_CURRENT_MASK 0xFFFF

#define REMUSBVER_MIN_SHIFT 16
#define REMUSBVER_MIN_MASK 0xFFFF

#define REMUSBVER_GET_FIELD(_version, _field) \
    (((uint32)((_version) >> REMUSBVER_ ## _field ## _SHIFT)) & REMUSBVER_ ## _field ## _MASK )
#define REMUSBVER_GET_CURRENT(_version) REMUSBVER_GET_FIELD(_version, CURRENT)
#define REMUSBVER_GET_MIN(_version) REMUSBVER_GET_FIELD(_version, MIN)

static INLINE uint32
REMUSBVER_CONSTRUCT(uint32 min, uint32 current)
{
   ASSERT((min & REMUSBVER_MIN_MASK) == min);
   ASSERT((current & REMUSBVER_CURRENT_MASK) == current);
   return ((uint32)(min) << REMUSBVER_MIN_SHIFT) |
          ((uint32)(current) << REMUSBVER_CURRENT_SHIFT);
}

/*
 * Bitfield offsets within the endpointAddr.
 */

#define USB_ENDPOINT_STREAMID_MASK    0x00FFFF00
#define USB_ENDPOINT_STREAMID_SHIFT   8

/*
 * Specifies the type of message being passed from the VMX and the remote client.
 */

typedef enum RemoteUSBMsgType {
   REMOTEUSBMSGTYPE_URB,                // Server <--> Client
   REMOTEUSBMSGTYPE_RESET_PORT,         // Server ---> Client
   REMOTEUSBMSGTYPE_MIGRATE,            // Server ---> Client
   REMOTEUSBMSGTYPE_PENDING_DISCONNECT, // Client <--> Server
   REMOTEUSBMSGTYPE_RECONNECT,          // Client ---> Server
   REMOTEUSBMSGTYPE_MIGRATE_STARTING,   // Server ---> Client
} RemoteUSBMsgType;

typedef enum RemoteUSBDisconnectState {
   USB_DISCONNECT_STATE_NONE,                // No disconnect in progress
   USB_DISCONNECT_STATE_PENDING_DISCONNECT,  // Disconnected from the client
   USB_DISCONNECT_STATE_RECEIVED_ACK,        // Received an ack from the server
   USB_DISCONNECT_STATE_RECEIVED_DEV,        // Received device on the client
   USB_DISCONNECT_STATE_RECONNECTING,        // Reconnect interrupted during migration
} RemoteUSBDisconnectState;

/*
 * This is an arbitrarily picked upper bound for the usb description strings
 * we send across the wire.
 */
#define RemoteUSB_UsbStringMaxLen 262144

typedef
#include "vmware_pack_begin.h"
struct RemoteUSBMsg {
   uint32 endpointAddr;  // endpoint address, direction, and stream ID
   uint32 datalen;       // vurb bufferlen or actuallen
   uint32 len;           // length of additional data to receive
   union {
      int32 status;         // status of the operation
      uint32 numPackets;    // number of packets in the urb
   };
   uint64 packetIndex;    // Packet index
   uint64 lastRecvIndex;  // Last received packet
}
#include "vmware_pack_end.h"
RemoteUSBMsg;

typedef
#include "vmware_pack_begin.h"
struct RemoteUSBClientReconnectHeader {
   RemoteUSBDisconnectState disconnectState;
   uint8 uuid[UUID_SIZE];  // UUID previously sent by the remote VMX
}
#include "vmware_pack_end.h"
RemoteUSBClientReconnectHeader;

typedef
#include "vmware_pack_begin.h"
struct RemoteUSBClientReconnectMsg {
   /*
    * devMsg is sent across the wire but stripped off on the
    * server side before it makes it to the remoteUSB layer
    */
   /* RemoteDevMsg devMsg; */
   RemoteUSBClientReconnectHeader header;
   /*
    * Fields after this point are not sent in all states.
    * If you are adding or removing anything from this code be sure
    * to look at places that use the RemoteUSBClientReconnectMsg_ShortLen
    */
   uint64 lastRecvIndex[MAX_PIPES];
   uint64 resetIndex;
}
#include "vmware_pack_end.h"
RemoteUSBClientReconnectMsg;

#define RemoteUSBClientReconnectMsg_Len \
   (sizeof(RemoteUSBClientReconnectMsg))

#define RemoteUSBClientReconnectMsg_ShortLen \
   (RemoteUSBClientReconnectMsg_Len - (MAX_PIPES * sizeof(uint64)) - sizeof (uint64))

#define RemoteUSBClientReconnectMsg_PayloadMaxLen \
   RemoteUSBClientReconnectMsg_Len

/*
 * The RemoteUSBServerReconnectMsg message is only sent by v16 clients and
 * newer. lastRecvIndex is only valid if the client reconnect message header
 * disconnectState was equal to USB_DISCONNECT_STATE_NONE when sent.
 * v15 clients only send lastRecvIndex (under the same conditions as v16
 * clients)
 */

typedef
#include "vmware_pack_begin.h"
struct RemoteUSBServerReconnectMsg {
   RemoteDevMsg devMsg;
   uint64 lastRecvIndex;
}
#include "vmware_pack_end.h"
RemoteUSBServerReconnectMsg;

#define RemoteUSBServerReconnectMsg_Len \
   (sizeof(RemoteUSBServerReconnectMsg))

#define RemoteUSBServerReconnectMsg_ShortLen \
   (RemoteUSBServerReconnectMsg_Len - sizeof (uint64))

//include
//#typedef "vmware_pack_begin.h"
//struct RemoteUSBClientConnectMsg {
   /*
    * devMsg is sent across the wire but stripped off on the
    * server side before it makes it to the remoteUSB layer
    */
   /* RemoteDevMsg devMsg; */
   /* char descStr[0]; */ /* This is a variable length field */
//}
//#include "vmware_pack_end.h"
//RemoteUSBClientConnectMsg;

#define RemoteUSBClientConnectMsg_PayloadMaxLen \
   RemoteUSB_UsbStringMaxLen

typedef
#include "vmware_pack_begin.h"
struct RemoteUSBServerConnectMsg {
   RemoteDevMsg devMsg;
   uint8 uuid[UUID_SIZE];
}
#include "vmware_pack_end.h"
RemoteUSBServerConnectMsg;

typedef
#include "vmware_pack_begin.h"
struct RemoteUSBClientReconnectDeviceMsg {
   RemoteUSBMsgType type;
   uint32 descStrLen;
   /* char descStr[0]; */ /* This is a variable length field */
}
#include "vmware_pack_end.h"
RemoteUSBClientReconnectDeviceMsg;

/* The maximum value of descStrLen */
#define RemoteUSBClientReconnectDeviceMsg_PayloadMaxLen \
   (RemoteUSB_UsbStringMaxLen + sizeof (RemoteUSBClientReconnectDeviceMsg))

typedef
#include "vmware_pack_begin.h"
struct RemoteUSBUrbMsg {
   RemoteUSBMsgType type;
   RemoteUSBMsg msg;
   /* uint8 urb[0]; */ /* This is a variable length field. */
}
#include "vmware_pack_end.h"
RemoteUSBUrbMsg;

typedef
#include "vmware_pack_begin.h"
struct RemoteUSBServerMigrateMsg {
   RemoteUSBMsgType type;
   int32 payloadLen;
   /* uint8 payload[0]; */
   /*
    * The payload consists the following variable length strings:
    * char *dstIp;
    * char *ticket;
    * char *vm;
    * char *dstSSLThumbprint (Version 16+ only)
    */
}
#include "vmware_pack_end.h"
RemoteUSBServerMigrateMsg;

/*
 * At a minimum the server must send us a payload that contains 3
 * empty (but '\0' terminated) strings. This won't actually work but at
 * least we will have something to make sense of.
 */
#define RemoteUSBServerMigrateMsg_PayloadMinLen 3
#define RemoteUSBServerMigrateMsgV16_PayloadMinLen 4

/*
 * The payload max is the sum of the destination ip, the ticket and the
 * vm cfg path.
 * When writing this code the max for each of the variables is as follows:
 * destination ip: 46 chars
 * ticket:         48 chars
 * cfg path:       Possibly max filesystem path
 * I'm choosing 256KB as a reasonable starting point for an upper bound.
 */
#define RemoteUSBServerMigrateMsg_PayloadMaxLen 262238

#endif // ifndef _REMOTE_USB_DEFS_H_
