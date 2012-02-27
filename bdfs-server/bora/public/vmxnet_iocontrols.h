/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/


/*
 * vmxnet_iocontrols.h
 *
 *        The vmxnet driver io controls.
 */

#ifndef _VMXNET_IOCONTROLS_H_
#define _VMXNET_IOCONTROLS_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_MONITOR
#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMKERNEL
#include "includeCheck.h"

typedef enum Vmxnet_IOCTLCmd {
   IOCTLCMD_VMXNET_TOE_INIT = 200,
   IOCTLCMD_VMXNET_TOE_ADAPTER_ATTACH = 205, /* needed for backward compatibility */
   IOCTLCMD_VMXNET_TOE_ADAPTER_DETACH = 206, /* needed for backward compatibility */
   IOCTLCMD_VMXNET_TOE_GET_ADAPTER_INDEX,
   IOCTLCMD_VMXNET_TOE_GET_TOE_RING,
   IOCTLCMD_VMXNET_TOE_PUT_TOE_RING,
   IOCTLCMD_VMXNET_GET_ADAPTER_INFO,
   IOCTLCMD_VMXNET_SET_WAKEUP_ROUTINE,
} Vmxnet_IOCTLCmd;

/* These values cannot be changed since some of the ioctl values are public. */
#define FILE_DEVICE_VMX86        0x8101
#define VMX86_IOCTL_BASE_INDEX   0x801
#define VMIOCTL_BUFFERED(name) \
     CTL_CODE(FILE_DEVICE_VMX86, \
	       VMX86_IOCTL_BASE_INDEX + IOCTLCMD_ ## name, \
	       METHOD_BUFFERED, \
	       FILE_ANY_ACCESS)
#define VMIOCTL_NEITHER(name) \
      CTL_CODE(FILE_DEVICE_VMX86, \
	       VMX86_IOCTL_BASE_INDEX + IOCTLCMD_ ## name, \
	       METHOD_NEITHER, \
	       FILE_ANY_ACCESS)

#define VMXNET_IOCTL_TOE_INIT 		VMIOCTL_BUFFERED(VMXNET_TOE_INIT)
#define VMXNET_IOCTL_TOE_ADAPTER_ATTACH     VMIOCTL_BUFFERED(VMXNET_TOE_ADAPTER_ATTACH)
#define VMXNET_IOCTL_TOE_ADAPTER_DETACH     VMIOCTL_BUFFERED(VMXNET_TOE_ADAPTER_DETACH)
#define VMXNET_IOCTL_TOE_GET_ADAPTER_INDEX VMIOCTL_BUFFERED(VMXNET_TOE_GET_ADAPTER_INDEX)
#define VMXNET_IOCTL_TOE_GET_TOE_RING VMIOCTL_BUFFERED(VMXNET_TOE_GET_TOE_RING)
#define VMXNET_IOCTL_TOE_PUT_TOE_RING VMIOCTL_BUFFERED(VMXNET_TOE_PUT_TOE_RING)

#ifndef ETHER_ADDR_LEN
#define ETHER_ADDR_LEN 6
#endif

#define VMXNET_INVALID_ADAPTER_INDEX 0xffffffff

typedef struct VmxnetAdapterInfo {
   uint32 adapterIndex;
   uint32 present;
   ULONG  ioAddr;
   uint8  macAddr[ETHER_ADDR_LEN];
   void   (*TOEWakeupRoutine)(void);
} VmxnetAdapterInfo;

#endif // ifndef _VMXNET_IOCONTROLS_H_
