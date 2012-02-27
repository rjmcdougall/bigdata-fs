/* **********************************************************
 * Copyright 2009 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * availabilityMacOS.h --
 *
 *      Wrapper around Mac OS SDK AvailabilityMacros.h, to allow
 *      kernel code targeted at Mac OS X 10.4 to use
 *      MAC_OS_X_VERSION_MIN_REQUIRED.
 */

#ifndef _VM_AVAILABILITY_MACOS_H_
#define _VM_AVAILABILITY_MACOS_H_

#ifndef __APPLE__
#error This header is only supported on Mac OS platforms.
#endif

#ifndef KERNEL

// All user-space SDKs provide AvailabilityMacros.h.
#include <AvailabilityMacros.h>

#else // KERNEL

/*
 * In kernel code, we can only #include AvailabilityMacros.h when
 * using the 10.5 or later SDK.
 *
 * This replicates the part of AvailabilityMacros.h that defines
 * MAC_OS_X_VERSION_MIN_REQUIRED, so we can at least rely upon that
 * for 10.4 kernel modules.
 */

#ifndef MAC_OS_X_VERSION_MIN_REQUIRED

#ifndef MAC_OS_X_VERSION_10_4
#define MAC_OS_X_VERSION_10_4 1040
#endif

#ifdef __ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__
#define MAC_OS_X_VERSION_MIN_REQUIRED \
   __ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__
#else
#define MAC_OS_X_VERSION_MIN_REQUIRED MAC_OS_X_VERSION_10_4
#endif // __ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__

#endif // MAC_OS_X_VERSION_MIN_REQUIRED

#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
// We can pull in the rest of AvailabilityMacros.
#include <AvailabilityMacros.h>
#endif

#endif // KERNEL

#endif // _VM_AVAILABILITY_MACOS_H_
