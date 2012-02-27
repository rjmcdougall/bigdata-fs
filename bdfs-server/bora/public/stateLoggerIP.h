/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 **********************************************************/

/*
 *  stateLoggerIP.h --
 *  
 *       Contains definitions of structures used for IPv4 and IPv6 in
 *       the statelogger.
 *
*/

#ifndef _STATE_LOGGER_IP_H
#define _STATE_LOGGER_IP_H

#define SL_FMT_IPLEN  sizeof("ffff:ffff:ffff:ffff:ffff:ffff:255.255.255.255")
typedef char StateLogger_IpAddrStr[SL_FMT_IPLEN];

#define SL_FMT_IP "<%s>"
#define SL_FMT_IP_ARGS(family, ip, out) StateLogger_Addr2Str(family, &(ip), out)

typedef union StateLogger_IpAddrUnion {
   uint32    _u_addr32;
   uint8     _u_addr8[16];
} StateLogger_IpAddrUnion;

typedef struct StateLogger_IpAddress {
   StateLogger_IpAddrUnion u;
#define  mip4Addr u._u_addr32
#define  mip6Addr u._u_addr8
} StateLogger_IpAddress;

typedef enum {
   STATELOGGER_INET_ANY = 0, 
   STATELOGGER_INET4 = 4, 
   STATELOGGER_INET6 = 6, 
} StateLogger_IpFamily;

typedef struct StateLogger_IPData {
   StateLogger_IpAddress ipAddr;
   StateLogger_IpFamily ipFamily;
} StateLogger_IPData;


#endif

