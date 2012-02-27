/*
 *  vstorDriver.h  ---
 *
 *    Defines the IOCTL interface and data structures an application uses
 *    to communicate with the Virtual Storage bus driver.
 *
 *    Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 *
 */


//
// Define an Interface Guid for vstor bus class.
// This GUID is used to register (IoRegisterDeviceInterface) 
// an instance of an interface so that enumerator application 
// can send an ioctl to the bus driver.
//

// {7A143236-C00B-423a-9CA0-2D43F85CA2A5}
DEFINE_GUID(GUID_VSTOR_BUS_INTERFACE_CLASS, 
   0x7a143236, 0xc00b, 0x423a, 0x9c, 0xa0, 0x2d, 0x43, 0xf8, 0x5c, 0xa2, 0xa5);


//
// GUID definition are required to be outside of header inclusion pragma to avoid
// error during precompiled headers.
//

#include "vstor.h"
#include "vstorIoCtl.h"

#ifndef _VSTOR_DRIVER_H_
#define _VSTOR_DRIVER_H_

#define VSTOR_DEVICE_ID L"VMWARE_VSTOR"
#define VSTOR_DISK_DEVICE_ID VSTOR_DEVICE_ID L"\\VSTOR_DISK"
#define VSTOR_CDROM_DEVICE_ID VSTOR_DEVICE_ID L"\\VSTOR_CDROM"

#define VSTOR_DEVICE_ID_SIZE sizeof (VSTOR_DEVICE_ID)
#define VSTOR_DRIVER_NAME L"vstor"

#define VSTOR_GENERIC_HARDWARE_ID_DISK L"GenDisk"
#define VSTOR_GENERIC_HARDWARE_ID_FLOPPY L"GenFloppy"

//
//  Data structure used in PlugIn and UnPlug ioctls
//

#define VSTOR_MAX_PRODUCT_NAME_LENGTH 32
#define VSTOR_MAX_VENDOR_NAME_LENGTH 32
#define VSTOR_MAX_HARDWARE_IDS_LENGTH 32
#define VSTOR_MAX_DEVICE_ID_LENGTH 32

#ifndef MIN
#define MIN(_a, _b) ((_a) < (_b) ? (_a):(_b))
#endif

typedef struct _VSTOR_PLUGIN_HARDWARE {
   //
   // Total size of structure, including variable length portion of dd
   //
   IN ULONG Size;

   //
   // Unique serial number of the device to be enumerated.
   // Enumeration will be failed if another device on the 
   // bus has the same serail number.
   //

   IN ULONG SerialNo;

   // Maximum request payload size
   IN ULONG MaxPayloadSize;

   // Disk geometry
   IN ULONG Cylinders;
   IN ULONG TracksPerCylinder;
   IN ULONG SectorsPerTrack;
   IN ULONG BytesPerSector;

   //
   // An array of (zero terminated wide character strings). The array itself
   //  also null terminated (ie, MULTI_SZ)
   //
   // In actuality, for VSTOR the array is assumed to contain exactly one
   // hardwareID ('GenDisk', 'GenFloppy', etc...) and its length in wide
   // characters is at most VSTOR_MAX_HARDWARE_IDS_LENGTH]; - 2

   IN WCHAR HardwareIDs[VSTOR_MAX_HARDWARE_IDS_LENGTH];

   IN WCHAR DeviceID[VSTOR_MAX_DEVICE_ID_LENGTH];

   IN BOOLEAN CommandQueueing;      // tagged queueing?  currently not supported
   IN char ScsiDeviceClass;         // only disks (0) currently supported
   IN char RemovableMedia;          // not currently supported
   IN char Reserved;                // not used

   IN char VendorName[VSTOR_MAX_VENDOR_NAME_LENGTH]; // null terminated 
   IN char ProductName[VSTOR_MAX_PRODUCT_NAME_LENGTH];// null terminated 

} VSTOR_PLUGIN_HARDWARE,
*PVSTOR_PLUGIN_HARDWARE;

typedef struct _VSTOR_UNPLUG_HARDWARE {
   //
   // sizeof (struct _REMOVE_HARDWARE)
   //

   IN ULONG Size;

   //
   // Serial number of the device to be plugged out    
   //

   ULONG SerialNo;

   ULONG Reserved[2];

} VSTOR_UNPLUG_HARDWARE,
*PVSTOR_UNPLUG_HARDWARE;

typedef struct _VSTOR_EJECT_HARDWARE {
   //
   // sizeof (struct _EJECT_HARDWARE)
   //

   IN ULONG Size;

   //
   // Serial number of the device to be ejected
   //

   ULONG SerialNo;

   ULONG Reserved[2];

} VSTOR_EJECT_HARDWARE,
*PVSTOR_EJECT_HARDWARE;

/*
 * To determine if a volume or disk device belongs to VStor, an application
 * sends it a IOCTL_SCSI_MINIPORT with a SRB_IO_CONTROL signature set
 * to VSTOR_SRB_IOCTL_SIGNATURE. If the successful, the VStor device id is
 * returned in the SRB_IO_CONTROL's ReturnCode field.
 */

// SRB_IO_CONTROL signature, must be at most 8 bytes long
#define VSTOR_SRB_IOCTL_SIGNATURE "VSTORDV"


#endif
