/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * vnetWin32.h --
 *
 *      This file defines the external interface to the virtual subnet.
 *
 */

#ifndef _VNETWIN32_H_
#define _VNETWIN32_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_MODULE
#include "includeCheck.h"

/*
 * XXX Include Linux vnet.h to get the common definitions.
 * XXX There should be a vnetLinux.h and vnet.h should be generic.
 */

#include "vm_basic_types.h"
#include "vnet.h"
#include "vnetFilter.h"

/* 
 * Number of vnets is no longer exported publically exported via VNET_MAX_DEVICES
 * #define, and it must be queried from the driver.
 */
#define VNET_MAX_LEGACY_DEVICES 10
#if (!defined(VNET_MAX_DEVICES) && !defined(MODULE))
#define VNET_MAX_DEVICES VNET_MAX_LEGACY_DEVICES
#endif



#define FILE_DEVICE_VNET         0x8102
#define VNET_IOCTL_BASE_INDEX    0x801

/* 
 * Get and Set hardware address; take a 6-byte MAC address
 * for the ``connection'' to the VMnet.
 *
 * IOCTL_VNET_SETIFADDR is deprecated, use IOCTL_VNET_SETMACADDR instead.
 */
#define IOCTL_VNET_GETIFADDR     CTL_CODE(FILE_DEVICE_VNET, \
					  VNET_IOCTL_BASE_INDEX + 0, \
                                          METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_VNET_SETIFADDR     CTL_CODE(FILE_DEVICE_VNET, \
				          VNET_IOCTL_BASE_INDEX + 1, \
                                          METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Get and Set interface flags (unsigned).  Flags are taken
 * from the UNIX definitions (see below).  IFF_UP forces an 
 * interface up and ready for use.  IFF_PROMISC enables 
 * promiscuous reception.
 */
#ifndef IFF_UP
#  define IFF_UP                 0x01
#else
   C_ASSERT(IFF_UP == 0x01);
#endif
#ifndef IFF_BROADCAST
#  define IFF_BROADCAST          0x02
#else
   C_ASSERT(IFF_BROADCAST == 0x02);
#endif
#define IFF_DEBUG                0x04
#define IFF_PROMISC              0x08
#ifndef IFF_MULTICAST
#  define IFF_MULTICAST          0x10
#else
   C_ASSERT(IFF_MULTICAST == 0x10);
#endif
#define IFF_RUNNING              0x20
#define IFF_ALLMULTI            0x200

#define IOCTL_VNET_SETIFFLAGS    CTL_CODE(FILE_DEVICE_VNET, \
					  VNET_IOCTL_BASE_INDEX + 3, \
                                          METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Get and Set bridging state.
 *
 * Get returns an unsigned value that indicates the state of bridging:
 *    0x00	No bridge is running.
 *    0x01	Bridge is running but adapter is down.
 *    0x02	Bridge is running and adapter is up.
 * Set enables bridging to an installed adapter card.  An unsigned
 * parameter is supplied that specifies the card number in the registry
 * to use in finding the adapter.
 */
#define IOCTL_VNET_GETIFBR       CTL_CODE(FILE_DEVICE_VNET, \
					  VNET_IOCTL_BASE_INDEX + 4, \
                                          METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Get and Set interface statistics.
 *
 * Statistics are collected only at the vmnet-level; no state is
 * available for the associated adapter if the interface is bridged.
 */
typedef struct {
        int     rx_packets;             /* total packets received */
        int     tx_packets;             /* total packets transmitted */
	int	rx_bridge;		/* total packets recvd from bridge */
	int	tx_bridge;		/* total packets sent to bridge */
        int     rx_errors;              /* bad packets received */
        int     tx_errors;              /* packet transmit problems */
        int     rx_dropped;             /* no space in queue */
        int     tx_dropped;             /* no space available at vnet-level */
	int	rx_nopacket;		/* no NDIS packet available in bridge */
	int	tx_nopacket;		/* no NDIS packet available in bridge */
	int	rx_nobuffer;		/* no NDIS buffer available in bridge */
	int	tx_nobuffer;		/* no NDIS buffer available in bridge */
	int	rx_nothing;		/* total recv requests w/o queued data */
	int	rx_nomatch;		/* total packets rcvd w/o matching rcvr */
	int	rx_noports;		/* total packets rcvd w/o any active ports */
        int     multicast;              /* multicast packets received */
	int     numports;	        /* number of open ports on hub */
	int     numactiveports;	        /* number of ports on hub up & running */
} VMnetStatistics;
#define IOCTL_VNET_GETIFSTATS     CTL_CODE(FILE_DEVICE_VNET, \
					  VNET_IOCTL_BASE_INDEX + 6, \
                                          METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_VNET_SETIFSTATS     CTL_CODE(FILE_DEVICE_VNET, \
					  VNET_IOCTL_BASE_INDEX + 7, \
                                          METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Ioctl for setting a logical address filter for filtering 
 * multicast packets.  This is in the lance chip and is being
 * implemented mostly in the vnet driver.  The ioctl sends a 
 * 8-byte value concurrent with the lance's 64-bit logical address
 * filter.
 */

#define IOCTL_VNET_SETLADRF     CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 8, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Ioctl for setting the port MAC address.
 * This supercedes IOCTL_VNET_SETIFADDR.
 */

#define IOCTL_VNET_SETMACADDR	CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 9, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)


/*
 * Ioctl for setting up the event to wait on for receives.
 */

#define IOCTL_VNET_SETUP_RECV_EVENT	CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 10, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_VNET_SET_NOTIFY	        CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 11, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_VNET_UNSET_NOTIFY	        CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 12, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_VNET_SET_CLUSTER_SIZE	CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 13, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Ioctls for getting and setting bridge binding.
 */

#define IOCTL_VNET_GETBRSTATE		CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 14, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_VNET_SETBRSTATE		CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 15, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)


/*
 * Ioctl used to bind to a vnet
 */

#define IOCTL_VNET_BIND          CTL_CODE(FILE_DEVICE_VNET, \
					  VNET_IOCTL_BASE_INDEX + 16, \
                                          METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Ioctl used to connect/disconnect host-only adapters from VNet (WHQL)
 */

#define IOCTL_VNET_DISCONNECT_ADAPTERS  CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 17, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_VNET_CONNECT_ADAPTERS     CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 18, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Ioctl used to connect/disconnect two vnets to/from each other (WHQL)
 */

#define IOCTL_VNET_DISCONNECT_VNETS     CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 19, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_VNET_CONNECT_VNETS        CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 20, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Ioctl used to as aliases for read/write
 */

#define IOCTL_VNET_READ_PACKET	       CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 21, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_VNET_WRITE_PACKET        CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 22, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Ioctl used to send/receive multiple packets
 */

#define IOCTL_VNET_READ_PACKETS	       CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 23, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_VNET_WRITE_PACKETS        CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 24, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Ioctl used to obtain the current API version
 */

#define IOCTL_VNET_GET_API_VERSION       CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 25, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_VNET_SET_NOTIFY2	        CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 26, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_VNET_GETBRPENDIO		CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 27, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_VNET_FILTERLOG		CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 29, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

/* refer to vnetFilter.h for how to use this ioctl() */
#define IOCTL_VNET_FILTERHOST2		CTL_CODE(FILE_DEVICE_VNET, \
				         VNET_IOCTL_BASE_INDEX + 30, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Ioctl used to set the event listener of the user interface, the input buffer
 * is of type VNet_SetEventListener, there is no output buffer
 */

#define IOCTL_VNET_SETEVENTLISTENER     CTL_CODE(FILE_DEVICE_VNET, \
                                         VNET_IOCTL_BASE_INDEX + 31, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)
#include "vmware_pack_begin.h"
typedef struct VNet_SetEventListener {
   uint32 version;    /* the version */
   uint32 classMask;  /* listener classmask, zero removes the listener */
   HANDLE eventReady; /* user event to set when events are ready, can be */
                      /* INVALID_HANDLE_VALUE, Note: handle has different */
                      /* size on 32-bit vs. 64-bit platforms */
} VNet_SetEventListener;
#include "vmware_pack_end.h"

/*
 * Ioctl used to  read an event from the user interface, the output buffer is
 * of type VNet_EventHeader or an extension of it, there is no input buffer
 */

#define IOCTL_VNET_READEVENT            CTL_CODE(FILE_DEVICE_VNET, \
                                         VNET_IOCTL_BASE_INDEX + 32, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Ioctl used to notify bridge of new hints in registry.
 */

#define IOCTL_VNET_BRIDGEHINT   CTL_CODE(FILE_DEVICE_VNET, \
                                         VNET_IOCTL_BASE_INDEX + 33, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)

#define VNET_BRSTATE_NUM_ADAPTERS 64
#define VNET_BRSTATE_ADAPTER_NAME_SIZE 128

/* Ioctl used to set multicast filter in VNet layer */
#define IOCTL_VNET_SETMCASTFILTER      CTL_CODE(FILE_DEVICE_VNET, \
                                         VNET_IOCTL_BASE_INDEX + 34, \
                                         METHOD_BUFFERED, FILE_ANY_ACCESS)


typedef struct VNet_BridgeStateIOCTL {
   int version;
   int defaultVNet;
   int numAdapters;
   struct {
      int flags;
   } vnet[VNET_MAX_LEGACY_DEVICES];
   struct {
      int id;
      int vnet;
      int flags;
      WCHAR name[VNET_BRSTATE_ADAPTER_NAME_SIZE];
      WCHAR printName[VNET_BRSTATE_ADAPTER_NAME_SIZE];
      uint8 macAddress[6];
   } adapter[VNET_BRSTATE_NUM_ADAPTERS];
} VNet_BridgeStateIOCTL;

// vnet[].flags
#define VNET_BRSTATEF_BRIDGED	0x0001
#define VNET_BRSTATEF_HOSTONLY	0x0002

// adapter[].flags
#define VNET_BRSTATE_ADAPTERF_CONNECTED		0x0001
#define VNET_BRSTATE_ADAPTERF_DISCONNECTED	0x0002
#define VNET_BRSTATE_ADAPTERF_ACTIVE		0x0004

// adapter[].flags for set bridge state calls
#define VNET_BRSTATE_ADAPTERF_WIRELESS		0x0010
#define VNET_BRSTATE_ADAPTERF_NOT_WIRELESS	0x0020
#define VNET_BRSTATE_ADAPTERF_TEAMED_GARP	0x0040
#define VNET_BRSTATE_ADAPTERF_NOT_TEAMED_GARP	0x0080
#define VNET_BRSTATE_ADAPTERF_TEAMED_SMAC	0x0100
#define VNET_BRSTATE_ADAPTERF_NOT_TEAMED_SMAC	0x0200

/* Name of per-adapter registry keys */
#define REGISTRY_WIRELESS_ADAPTER_KEY_NAME	"WirelessAdapter"
#define REGISTRY_TEAMED_ADAPTER_KEY_NAME	"TeamedAdapter"
#define REGISTRY_PKT_FILTER_KEY_NAME		"ActiveBridgePacketFilter"

/* values for 'TeamedAdapter' key that can be specified for an adapter in registry */
#define REGISTRY_TEAMED_NEED_GARP_FORCE_ON	0x01
#define REGISTRY_TEAMED_NEED_SMAC_FORCE_ON	0x02
#define REGISTRY_TEAMED_NEED_GARP_FORCE_OFF	0x04
#define REGISTRY_TEAMED_NEED_SMAC_FORCE_OFF	0x08
#define REGISTRY_TEAMED_NEED_GARP_AUTODETECT	0x10
#define REGISTRY_TEAMED_NEED_SMAC_AUTODETECT	0x20

#define VNET_FILTER_LOG_LENGTH  20
#define VNET_FILTER_LOG_PKT_LEN 48  /* IP header (20) + TCP/UDP header (20) + 8 payload = 48 */

// VNet_FilterLogIOCTL.version
#define VNET_FILTER_LOG_VERSION       1

// VNet_FilterLogIOCTL.opcode
#define VNET_FILTER_LOG_START  1
#define VNET_FILTER_LOG_STOP   2
#define VNET_FILTER_LOG_QUERY  3

// VNet_FilterLogPacket.action for dropped packets
#define VNET_FILTER_ACTION_DRP	       (1)
#define VNET_FILTER_ACTION_DRP_SHORT   (2)
#define VNET_FILTER_ACTION_DRP_MATCH   (3)
#define VNET_FILTER_ACTION_DRP_DEFAULT (4)

// VNet_FilterLogPacket.action for forwarded packets
#define VNET_FILTER_ACTION_FWD	       (1<<8 | 1)
//#define VNET_FILTER_ACTION_FWD_ICMP    (1<<8 | 2)
//#define VNET_FILTER_ACTION_FWD_DHCP    (1<<8 | 3)
//#define VNET_FILTER_ACTION_FWD_DNS     (1<<8 | 4)
#define VNET_FILTER_ACTION_FWD_LOOP    (1<<8 | 5)
#define VNET_FILTER_ACTION_FWD_MATCH   (1<<8 | 6)
#define VNET_FILTER_ACTION_FWD_DEFAULT (1<<8 | 7)

typedef struct VNet_FilterLogPacket {
   uint32 packetID;
   uint16 action;
   uint16 origLength;		 /* oriiginal length of packet */
   uint16 dataLength;		 /* length of data stored in 'data' */
   uint16 unused;		 /* unused (for alignment) */
   uint8  data[VNET_FILTER_LOG_PKT_LEN]; 
} VNet_FilterLogPacket;

typedef struct VNet_FilterLogIOCTL {
   uint32 version;
   uint32 opcode;
   union {
      struct {	/* VNET_FILTER_LOG_START */
	 uint64 event;	/* in: event to set when pkt logged */
      } start;
      struct {	/* VNET_FILTER_LOG_QUERY */
	 uint32 droppedPackets;   /* out: num dropped packets */
	 uint32 forwardedPackets; /* out: num forwarded packets */
	 uint32 numPackets;       /* in/out: length of VNet_FilterLogPacket array 
					     that comes after this struct */
      } query;
      struct {
	 uint8 pad[16];	/* get app/driver size consistent */
      } unused;
   } operand;
} VNet_FilterLogIOCTL;

#endif // ifndef _VNETWIN32_H_
