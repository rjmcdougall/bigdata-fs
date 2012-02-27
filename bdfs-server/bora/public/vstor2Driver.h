/*
 *  vstor2Driver.h  ---
 *
 *    Defines the IOCTL interface and data structures an application uses
 *    to communicate with the Virtual Volume driver.
 *
 *    Copyright 2003 VMware, Inc.  All rights reserved. -- VMware Confidential
 *
 */


#ifndef _VSTOR2_DRIVER_H_
#define _VSTOR2_DRIVER_H_

#include "vstorIoCtl.h"

#define VSTOR2_DRIVER_NAME_W L"vstor2"
#define VSTOR2_DRIVER_NAME "vstor2"

//
//  Data structure used in PlugIn and UnPlug ioctls
//

#define VSTOR2_MAX_VOLUME_UNIQUE_ID_LENGTH 50
/*
 * Device path needs twice the size of unique ID plus spaces for prefix and NULL.
 */
#define VSTOR2_MAX_DEVICE_PATH_LENGTH (VSTOR2_MAX_VOLUME_UNIQUE_ID_LENGTH * 2 + 28)
/*
 * Symbolic name needs 4 extra space to device name for the difference between
 * \DosDevices\ and \Device\.
 */
#define VSTOR2_MAX_SYMBOLIC_DEVICE_PATH_LENGTH (VSTOR2_MAX_DEVICE_PATH_LENGTH + 4)

#ifndef MIN
#define MIN(_a, _b) ((_a) < (_b) ? (_a):(_b))
#endif

typedef struct _VSTOR2_CREATE_VOLUME {
   ULONG maxPayloadSize;
   DISK_GEOMETRY geo;
   PARTITION_INFORMATION part;
   BOOLEAN isCdRom;
   BOOLEAN isWritable;
   /*
    * Version 2
    */
   BOOLEAN notifyMountPointManager; // whether or not to notify the mount point manager
   BOOLEAN isDynamicVolume;
   BOOLEAN cleanupMountPointRegEntries;

   /*
    * Unique ID in bytes. The vmount will generate a unique ID based on the file path of
    * the vmdk file, disk signature, and partition info for basic volume. For dynamic
    * volume the unique ID is from the GUID of the volume.
    */
   UCHAR uniqueID[VSTOR2_MAX_VOLUME_UNIQUE_ID_LENGTH];
   USHORT uniqueIDSize; // unique ID length in bytes
   GUID guid;     // suggested GUID for the volume
   char driveHint;   // suggested drive letter assignment.
} VSTOR2_VOLUME_INFO,
*PVSTOR2_VOLUME_INFO;

typedef struct _VSTOR2_CREATE_VOLUME_RESULTS {
   
   CHAR devPath[VSTOR2_MAX_DEVICE_PATH_LENGTH];


} VSTOR2_CREATE_VOLUME_RESULTS,
*PVSTOR2_CREATE_VOLUME_RESULTS;

/*
 * From XP DDK
 */
#ifndef IOCTL_MOUNTDEV_QUERY_STABLE_GUID
#define IOCTL_MOUNTDEV_QUERY_STABLE_GUID  CTL_CODE(MOUNTDEVCONTROLTYPE, 6, METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Output structure for IOCTL_MOUNTDEV_QUERY_STABLE_GUID.
 */
typedef struct _MOUNTDEV_STABLE_GUID {
    GUID    StableGuid;
} MOUNTDEV_STABLE_GUID, *PMOUNTDEV_STABLE_GUID;
#endif

#endif
