/*
 *  vstor3Driver.h  ---
 *
 *    Defines the IOCTL interface and data structures an application uses
 *    to communicate with the Plug and Play Virtual Volume driver.
 *
 *    Copyright 2004 VMware, Inc.  All rights reserved. -- VMware Confidential
 *
 */

/*
 * Define an Interface Guid for vstor3 bus enumerator class.
 * This GUID is used to register (IoRegisterDeviceInterface) 
 * an instance of an interface so that enumerator application 
 * can send an ioctl to the bus driver.
 */

// {57DB8831-D00E-4968-9EA7-62EFF408BD0C}
DEFINE_GUID(GUID_DEVINTERFACE_BUSENUM_VSTOR3,
            0x57db8831, 0xd00e, 0x4968, 0x9e, 0xa7, 0x62, 0xef, 0xf4, 0x8, 0xbd, 0xc);

/*
 * Define a WMI GUID to get vstor3 busenum info.
 */

// {2A3F5F3F-10CD-4e4a-AD6F-E02D9EA1FB06}
DEFINE_GUID(VSTOR3_BUS_WMI_STD_DATA_GUID,
            0x2a3f5f3f, 0x10cd, 0x4e4a, 0xad, 0x6f, 0xe0, 0x2d, 0x9e, 0xa1, 0xfb, 0x6);


/*
 * GUID definition are required to be outside of header inclusion pragma to avoid
 * error during precompiled headers.
 */

#ifndef _VSTOR3_DRIVER_H_
#define _VSTOR3_DRIVER_H_

#include "vstor2Driver.h"

#define VSTOR3_DEVICE_ID      L"VMWARE_VSTOR"
#define VSTOR3_VOLUME_ID      L"VSTOR3_VOLUME"
#define VSTOR3_CDROM_ID       L"VSTOR3_CDROM"
#define VSTOR3_DISK_DEVICE_ID  VSTOR3_DEVICE_ID L"\\" VSTOR3_VOLUME_ID
#define VSTOR3_CDROM_DEVICE_ID VSTOR3_DEVICE_ID L"\\" VSTOR3_CDROM_ID

#define VSTOR3_DEVICE_NAME    "Virtual Volume Storage Device"

#ifndef ARRAYSIZE
#define ARRAYSIZE(_array) (sizeof(_array) / sizeof((_array)[0]))
#endif

/*
 * Vstor3 only expects one hardware id which is the device id. So the maximum length
 * (in characters) will be the length of the device id plus two NULL terminators.
 */
#define VSTOR3_MAX_HARDWARE_IDS_LENGTH    32
#define VSTOR3_MAX_VENDOR_NAME_LENGTH     32
#define VSTOR3_MAX_PRODUCT_NAME_LENGTH    32

/*
 *  Data structure used in PlugIn and UnPlug ioctls
 */

typedef struct _VSTOR3_PLUGIN_HARDWARE
{
    /*
     * sizeof (struct _VSTOR3_HARDWARE)
     */
    IN ULONG Size;                          
    
    /*
     * Unique serial number of the device to be enumerated.
     * Enumeration will be failed if another device on the 
     * bus has the same serail number.
     */

    IN ULONG SerialNo;

    
    /*
     * An array of (zero terminated wide character strings). The array itself
     * also null terminated (ie, MULTI_SZ). In Vstor3 case, only one hardware
     * ID is expected.
     */
    
    IN WCHAR   HardwareIDs[VSTOR3_MAX_HARDWARE_IDS_LENGTH]; 

    /*
     * The information of the volume to be plugged into the bus.
     */
    IN VSTOR2_VOLUME_INFO     VolumeInfo;

    IN char VendorName[VSTOR3_MAX_VENDOR_NAME_LENGTH]; // null terminated 
    IN char ProductName[VSTOR3_MAX_PRODUCT_NAME_LENGTH];// null terminated 

} VSTOR3_PLUGIN_HARDWARE, *PVSTOR3_PLUGIN_HARDWARE;

#endif   // _VSTOR3_DRIVER_H_

