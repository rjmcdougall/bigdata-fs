/* **********************************************************
 * Copyright 2010 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/
/*
 * smbios_defs.h --
 */

#ifndef _SMBIOS_DEFS_H
#define _SMBIOS_DEFS_H

#define SMBIOS_ENTRY_POINT_ADDRESS_START  0xF0000
#define SMBIOS_ENTRY_POINT_ADDRESS_LIMIT  0x100000
#define SMBIOS_PARAGRAPH_SIZE             16

typedef uint8 SMBIOSStringIndex;

/* SMBIOS Structure Table Entry Point */
typedef
#include "vmware_pack_begin.h"
struct {
   char     anchorString[4]; /* '_SM_' */
   uint8    checksum;
   uint8    length;
   uint8    majorVersion;
   uint8    minorVersion;
   uint16   maxStructSize;
   uint8    entryPointRevision;
   uint8    formattedArea[5];
   char     intermediateAnchorString[5];  /* '_DMI_' */
   uint8    intermediateChecksum;
   uint16   SMBIOSStructTableLength;
   uint32   SMBIOSStructTableAddress;
   uint16   SMBIOSStructNumber;
   uint8    versionBCD;
}
#include "vmware_pack_end.h"
SMBIOSEntryPoint;

/* Structure Header */
typedef
#include "vmware_pack_begin.h"
struct {
   uint8    structType;
   uint8    length;
   uint16   handle;
}
#include "vmware_pack_end.h"
SMBIOSStructHeader;

/* BIOS information (Type 0) */
typedef
#include "vmware_pack_begin.h"
struct {
   SMBIOSStructHeader header;
   SMBIOSStringIndex     vendor;
   SMBIOSStringIndex     biosVersion;
   uint16             biosStartingAddressSegment;
   SMBIOSStringIndex     biosReleaseDate;
   // XXX SMBIOS spec specifies more fields.
   // Let's add more entry as needed.
}
#include "vmware_pack_end.h"
SMBIOSBIOSInformation;

/* System information (Type 1) */
typedef
#include "vmware_pack_begin.h"
struct {
   SMBIOSStructHeader   header;
   SMBIOSStringIndex    manufacturer;
   SMBIOSStringIndex    productName;
   SMBIOSStringIndex    version;
   SMBIOSStringIndex    serialNumber;
   uint8                UUID[16];
   uint8                wakeupType;
}
#include "vmware_pack_end.h"
SMBIOSSystemInformation;

/* System Enclosure or Chassis information (Type 3) */
typedef
#include "vmware_pack_begin.h"
struct {
   SMBIOSStructHeader   header;
   SMBIOSStringIndex    manufacturer;
   uint8                type;
   SMBIOSStringIndex    version;
   SMBIOSStringIndex    serialNumber;
   SMBIOSStringIndex    assetTag;
   // XXX SMBIOS spec specifies more fields.
   // Let's add more entry as needed.
}
#include "vmware_pack_end.h"
SMBIOSChassisInfo;

/* System Slot (Type 9) */
typedef
#include "vmware_pack_begin.h"
struct {
   SMBIOSStructHeader   header;
   SMBIOSStringIndex    slotDesig;
   uint8                slotType;
   uint8                slotDataBusWidth;
   uint8                currentUsage;
   uint8                slotLength;
   uint16               slotID;
   uint8                slotCharac1;
   uint8                slotCharac2;
   uint16               segGroupNumber;
   uint8                busNum;
   uint8                dfNum;
}
#include "vmware_pack_end.h"
SMBIOSSystemSlot;

/* IPMI Device Information (Type 38) */
#define SMBIOS_IPMI_DEVICE_INFORMATION 38
typedef
#include "vmware_pack_begin.h"
struct {
   SMBIOSStructHeader   header;
   uint8                intType;
   uint8                ipmiSpec;
   uint8                icSlaveAddr;
   uint8                nvStorageDevAddr;
   uint64               baseAddr;
}
#include "vmware_pack_end.h"
SMBIOSIpmiDeviceInfo;

/* Onboard Devices Extended Information (Type 41) */
typedef
#include "vmware_pack_begin.h"
struct {
   SMBIOSStructHeader   header;
   SMBIOSStringIndex    slotDesig;
   uint8                devType;
   uint8                devTypeInstance;
   uint16               segGroupNumber;
   uint8                busNum;
   uint8                dfNum;
}
#include "vmware_pack_end.h"
SMBIOSOnBoardDevExtInfo;

#endif /* _SMBIOS_DEFS_H */
