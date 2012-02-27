/* **********************************************************
 * Copyright 2006 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * netDHCP.h --
 * 
 *      DHCP interface
 */

#ifndef _NET_DHCP_H
#define _NET_DHCP_H

#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

#include "net.h"

#define IP_IS_UDP(iphdr) (iphdr->protocol == IPPROTO_UDP)

#define UDP_BOOTP_CLIENT_PORT  68

#define UDP_IS_DHCP_REPLY(udphdr) (udphdr->dest == htons(UDP_BOOTP_CLIENT_PORT))

// DHCP header definitions copied from apps/vmnet/nt/vnetdhcp/includes/dhcp.h

#define DHCP_UDP_OVERHEAD       (14 + /* Ethernet header */             \
                                 20 + /* IP header */                   \
                                 8)   /* UDP header */
#define DHCP_SNAME_LEN          64
#define DHCP_FILE_LEN           128
#define DHCP_FIXED_NON_UDP      236
#define DHCP_FIXED_LEN          (DHCP_FIXED_NON_UDP + DHCP_UDP_OVERHEAD)
                                // Everything but options.
#define DHCP_MTU_MAX            1500
#define DHCP_OPTION_LEN         (DHCP_MTU_MAX - DHCP_FIXED_LEN)

typedef struct dhcp_packet_ {
   uint8    op;           // Message opcode/type
   uint8    htype;        // Hardware addr type (see net/if_types.h
   uint8    hlen;         // Hardware addr length
   uint8    hops;         // Number of relay agent hops from client
   uint32   xid;          // Transaction ID
   uint16   secs;         // Seconds since client started looking
   uint16   flags;        // Flag bits
   uint32   ciaddr;       // Client IP address (if already in use)
   uint32   yiaddr;       // Client IP address
   uint32   siaddr;       // IP address of next server to talk to
   uint32   giaddr;       // DHCP relay agent IP address
   unsigned char chaddr [16];      // Client hardware address
   char sname [DHCP_SNAME_LEN];    // Server name
   char file [DHCP_FILE_LEN];      // Boot filename
        unsigned char options [DHCP_OPTION_LEN];
                                // Optional parameters
                                // (actual length dependent on MTU).
} dhcp_packet;

#endif // _NET_DHCP_H
