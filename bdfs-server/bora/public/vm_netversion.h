/* **********************************************************
 * Copyright 2003 VMware, Inc.  All rights reserved. 
 * -- VMware Confidential
 * **********************************************************/

/*
 * vm_netversion.h --
 *
 *      This header file defines the version information 
 *      that is reported by the network drivers on Windows
 *      hosts (the point being that these drivers need to
 *      report something that isn't tied to a specific
 *      hosted product).  This file overrides some of
 *      the values specified by vm_version.h, so it should
 *      be included either after (or instead of) vm_version.h,
 *      and before vm_version.rc.
 */

#ifndef _VM_NETVERSION_H_
#define _VM_NETVERSION_H_

#include "vm_version.h"

/*
 * Any version change should also update netadapter.inf and
 * netbridge.inf.
 *
 * If you change the major or minor number then be sure
 * to update ADAPTER_VENDOR_MAJOR_VERSION and/or
 * ADAPTER_VENDOR_MINOR_VERSION in adapter.c.
 */

/* defines for "vm_version.rc" (only used by bridge notify DLL) */

#undef  PRODUCT_VERSION
#define PRODUCT_VERSION 4,0,6,0

#undef  PRODUCT_VERSION_STRING
#define PRODUCT_VERSION_STRING "4.0.6.0"

#undef  PRODUCT_FULL_NAME
#define PRODUCT_FULL_NAME "VMware Network Driver"

/* defines for "vm_driver_version.rc" */

#define DRIVER_DONT_APPEND_BUILD_NUMBER
#define DRIVER_FILE_VERSION         4,0,6,0
#define DRIVER_FILE_VERSION_STRING "4.0.6.0"

#endif
