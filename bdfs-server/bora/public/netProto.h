/* **********************************************************
 * Copyright 2003 VMware, Inc.  All rights reserved. 
 * **********************************************************/


/************************************************************
 *
 *  net_proto.h
 *
 *    macros and inlines useful for handling network protocol 
 *    headers
 *
 ************************************************************/

#ifndef _NET_PROTO_H
#define _NET_PROTO_H

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_DISTRIBUTE
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

#include "eth_public.h"

#ifndef _WIN32

static inline unsigned short ip_fast_csum(unsigned char * iph,
					  unsigned int ihl) {
	unsigned int sum;

	__asm__ __volatile__("\t"
	    "movl (%1), %0"   "\n\t"
	    "subl $4, %2"     "\n\t"
	    "jbe 2f"          "\n\t"
	    "addl 4(%1), %0"  "\n\t"
	    "adcl 8(%1), %0"  "\n\t"
	    "adcl 12(%1), %0" "\n"
"1:	    adcl 16(%1), %0"  "\n\t"
	    "lea 4(%1), %1"   "\n\t"
	    "decl %2"         "\n\t"
	    "jne	1b"   "\n\t"
	    "adcl $0, %0"     "\n\t"
	    "movl %0, %2"     "\n\t"
	    "shrl $16, %0"    "\n\t"
	    "addw %w2, %w0"   "\n\t"
	    "adcl $0, %0"     "\n\t"
	    "notl %0"         "\n"
"2:\n"
	/* Since the input registers which are loaded with iph and ipl
	   are modified, we must also specify them as outputs, or gcc
	   will assume they contain their original values. */
	: "=r" (sum), "=r" (iph), "=r" (ihl)
	: "1" (iph), "2" (ihl));
	return(sum);
}

#endif

#define IPV4                    4
#define IPV6                    6

#define IP_HDR_MIN_LENGTH      20
#define TCP_HDR_MIN_LENGTH     20
#define TCP_CSUM_OFFSET        16
#define UDP_CSUM_OFFSET        6
#define ICMP_CSUM_OFFSET       2
#define INET_CSUM_LENGTH       (sizeof(uint16))

/* 
 * This is the maximum value for the length field in the IP header. The meaning
 * varies with IP protocols:
 *    IPv4: the total ip length (including ip header and extention)
 *    IPv6: the IP payload length (including IP extensions) 
 */ 
#define IP_MAX_PACKET          0xFFFF

#define IPPROTO_ICMP	1

/* Needed since otherwise make server complains that it is already defined in glibc */
#ifndef IPPROTO_IGMP
#define IPPROTO_IGMP    2
#endif

#define IPPROTO_UDP     17 
#define IPPROTO_TCP     6
#define IPPROTO_RSVD    0xff

#ifndef IPPROTO_HOPOPTS
/*
 * brash assumption that if IPPROTO_HOPOPTS is undefined,
 * all of the ipv6 extention headers are also undefined.
 */
#define IPPROTO_HOPOPTS         0               /* Hop-by-hop option header */
#define IPPROTO_IPV6            41              /* IPv6 in IPv6 */
#define IPPROTO_ROUTING         43              /* Routing header */
#define IPPROTO_FRAGMENT        44              /* Fragmentation/reassembly header */
#define IPPROTO_GRE             47              /* General Routing Encapsulation */
#define IPPROTO_ESP             50              /* Encap. Security Payload */
#define IPPROTO_AH              51              /* Authentication header */
#define IPPROTO_ICMPV6          58              /* ICMP for IPv6 */
#define IPPROTO_NONE            59              /* No next header */
#define IPPROTO_DSTOPTS         60              /* Destination options header */
#define IPPROTO_ETHERIP         97              /* etherIp tunneled protocol */

#endif 



#define	ARPOP_REQUEST	1	        /* ARP request.  */
#define	ARPOP_REPLY	2       	/* ARP reply.    */
#define	RARPOP_REQUEST	3       	/* RARP request. */
#define	RARPOP_REPLY	4       	/* RARP reply.   */

                                        /* all ARP NBO's assume short ar_op */
#define ARPOP_REQUEST_NBO  0x0100       /* NBO ARP request.   */
#define ARPOP_REPLY_NBO    0x0200       /* NBO ARP reply.     */
#define RARPOP_REQUEST_NBO 0x0300       /* NBO RARP request.  */
#define RARPOP_REPLY_NBO   0x0300       /* NBO RARP reply.    */

#define ICMP_ECHO		8	/* Echo Request	*/
#define ICMP_ECHOREPLY		0	/* Echo Reply */
#define ICMP_DEST_UNREACH	3	/* Destination Unreachable */

/* IGMP related constants */                                                                                         
#define IGMP_UNKNOWN    0x00    /* For IGMP packets where we don't know the type */                                  
                                /* Eg: Fragmented packets without the header */                                      

/* Constants from RFC 3376 */
#define IGMP_QUERY      0x11    /* IGMP Host Membership Query.    */
#define IGMP_V1REPORT   0x12    /* IGMPv1 Host Membership Report. */
#define IGMP_V2REPORT   0x16    /* IGMPv2 Host Membership Report. */
#define IGMP_V3REPORT   0x22    /* IGMPv3 Host Membership Report. */
#define IGMP_V2LEAVE    0x17    /* IGMPv2 Leave.                  */

/* Constants from RFC 2710  and RFC 3810 */
#define MLD_QUERY       0x82    /* Multicast Listener Query.      */
#define MLD_V1REPORT    0x83    /* Multicast Listener V1 Report.  */
#define MLD_V2REPORT    0x8F    /* Multicast Listener V2 Report.  */
#define MLD_DONE        0x84    /* Multicast Listener Done.       */

/* IPv4 offset flags */
#define IP_CE           0x8000          /* Flag: "Congestion"           */
#define IP_DF           0x4000          /* Flag: "Don't Fragment"       */
#define IP_MF           0x2000          /* Flag: "More Fragments"       */
#define IP_OFFSET       0x1FFF          /* "Fragment Offset" part       */

#define IP_OFFSET_NBO   0xFF1F          /* "Fragment Offset" part, NBO   */
#define IP_DF_NBO       0x0040          /* NBO version of don't fragment */
#define IP_MF_NBO       0x0020          /* NBO version of more fragments */

#define IPOPT_RTRALT    0x94

#define IP_IHL_NO_OPTIONS 5
#define IP_HDR_LEN(iph) (iph->ihl << 2)

/* IP Explicit Congestion Notification bits (TOS field) */
#define IP_ECN_NOT_ECT 0
#define IP_ECN_ECT_1   1
#define IP_ECN_ECT_0   2
#define IP_ECN_CE      3
#define IP_ECN_MASK    3

/* TCP options */
#define TCP_OPT_NOP              1       /* Padding */
#define TCP_OPT_EOL              0       /* End of options */
#define TCP_OPT_MSS              2       /* Segment size negotiating */
#define TCP_OPT_WINDOW           3       /* Window scaling */
#define TCP_OPT_SACK_PERM        4       /* SACK Permitted */
#define TCP_OPT_SACK             5       /* SACK Block */
#define TCP_OPT_TIMESTAMP        8       /* Better RTT estimations/PAWS */
#define TCP_OPT_MD5SIG           19      /* MD5 Signature (RFC2385) */

#define TCP_OPT_LEN_MSS          4
#define TCP_OPT_LEN_WINDOW       3
#define TCP_OPT_LEN_SACK_PERM    2
#define TCP_OPT_LEN_TIMESTAMP    10
#define TCP_OPT_LEN_MD5SIG       18

#define TCP_DATA_OFFSET_NO_OPTIONS     5
#define TCP_DATA_OFFSET_WITH_TIMESTAMP 8
#define TCP_HDR_LEN(tcph) (tcph->doff << 2)
#define TCP_DATA_LENGTH(iph, tcph) (ntohs(iph->tot_len) -                \
                                    IP_HDR_LEN(iph) - TCP_HDR_LEN(tcph))

typedef struct IPHdr {
   uint8	ihl:4,
                version:4;
   uint8	tos;
   uint16	tot_len;
   uint16	id;
   uint16	frag_off;
   uint8	ttl;
   uint8	protocol;
   uint16	check;
   uint32	saddr;
   uint32	daddr;
} IPHdr;

typedef struct IPv6Hdr {
   uint8      trafficClass_0:4;
   uint8      version:4;
   uint8      flowLabel_0:4;
   uint8      trafficClass_1:4;
   uint16     flowLabel_1;
   uint16     payloadLen;
   uint8      nextHeader;
   uint8      hopLimit;
   uint8      saddr[16];
   uint8      daddr[16];
} IPv6Hdr;

typedef struct ICMPHdr {
   uint8	type;
   uint8	code;
   uint16	checksum;
} ICMPHdr;

typedef struct ICMPEcho {
   uint16       id;
   uint16       seq;
} ICMPEcho;

typedef struct UDPHdr {
   uint16	source;
   uint16	dest;
   uint16	len;
   uint16	check;
} UDPHdr;

typedef struct TCPHdr {
   uint16	source;
   uint16	dest;
   uint32	seq;
   uint32	ack_seq;
   uint16	res1:4,
                doff:4,
                fin:1,
                syn:1,
                rst:1,
                psh:1,
                ack:1,
                urg:1,
                ece:1,
                cwr:1;
   uint16	window;
   uint16	check;
   uint16	urg_ptr;
} TCPHdr;

typedef struct PseudoHdr {
   uint32	sourceIPAddr;
   uint32	destIPAddr;
   uint8	zero;
   uint8	protocol;
   uint16	length;
} PseudoHdr;

typedef struct PseudoHdrIPv6 {
   uint8       	sourceIPAddr[16];
   uint8	destIPAddr[16];
   uint8	zero;
   uint8	protocol;
   uint16	length;
} PseudoHdrIPv6;

struct ArpHdr {
   unsigned short int ar_hrd;		/* Format of hardware address.  */
   unsigned short int ar_pro;		/* Format of protocol address.  */
   unsigned char ar_hln;		/* Length of hardware address.  */
   unsigned char ar_pln;		/* Length of protocol address.  */
   unsigned short int ar_op;		/* ARP opcode (command).  */
};

typedef struct	EtherArp {
   struct ArpHdr ea_hdr;		/* fixed-size header */
   Eth_Address   arp_sha;	        /* sender hardware address */
   uint8         arp_spa[4];		/* sender protocol address */
   Eth_Address   arp_tha;	        /* target hardware address */
   uint8         arp_tpa[4];		/* target protocol address */
} EtherArp;

typedef struct IGMPHdr {
   uint8    type;
   uint8    maxResponseTime;
   uint16   csum;
   uint8    groupAddr[4];
} IGMPHdr;

typedef struct IGMPV3Trailer {
   uint8  qrv:3,
            s:1,
         resv:4;
   uint8 qqic;
   uint16 numSources;
} IGMPV3Trailer;

typedef struct IPOpt {
   uint8 type;   
   uint8 length;   
   uint16 value;   
} IPOpt;

#endif // _NET_PROTO_H

