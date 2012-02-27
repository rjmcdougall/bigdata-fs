/* **********************************************************
 * Copyright 2006 VMware, Inc.  All rights reserved. -- VMware Confidential
 * *********************************************************/

/*
 * vusbDefs.h --
 *
 *      Constants, macros, and data types for Virtual USB which are useful
 *      outside the VMX process. These are relevant to values which are
 *      exposed over VMDB to libraries and user interfaces.
 */

#ifndef _VUSB_DEFS_H_
#define _VUSB_DEFS_H_

#include "vmware.h"

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

typedef int64 UsbDeviceId;
typedef uint32 UsbDeviceFamily;

/*
 * Official vendor/product IDs for VMware virtual devices
 *
 * USB_DEVICE_IDs from 0xF000 to 0xFFFF are reserved for USB Smoker.
 *
 */
#define USB_VENDOR_ID_VMWARE            0x0E0F
#define USB_DEVICE_ID_VMWARE_GENERIC    0x0001   // Fake USB device used on win32 and MacOS
#define USB_DEVICE_ID_VMWARE_HUB        0x0002
#define USB_DEVICE_ID_VMWARE_MOUSE      0x0003
#define USB_DEVICE_ID_VMWARE_CCID       0x0004
#define USB_DEVICE_ID_VMWARE_STORAGE    0x0005
#define USB_DEVICE_ID_VMWARE_KEYBOARD   0x0006
#define USB_DEVICE_ID_VMWARE_HID        0x0007
#define USB_DEVICE_ID_VMWARE_BLUETOOTH  0x0008

/*
 * A USB device ID uniquely identifies a device within the VUSB system.
 * It is a 64-bit number, with the 3 MSB containing the runtime backend id,
 * The 32 LSB contain the vendor and product IDs. The remaining 29 bits
 * contain backend-specific information used to locate the device within
 * that backend.
 *
 *    64   61                  32            16           0
 *    |----|-------------------|-------------|------------|
 *     BEid   BE-Specific         Vendor ID    Product ID
 *            Info
 *
 */

#define USBDEVID_PRODUCT_SHIFT 0
#define USBDEVID_PRODUCT_MASK 0xFFFF

#define USBDEVID_VENDOR_SHIFT 16
#define USBDEVID_VENDOR_MASK 0xFFFF

#define USBDEVID_INFO_SHIFT 32
#ifdef _WIN32
#define USBDEVID_INFO_MASK 0x1FFFFFFF
#else
#define USBDEVID_INFO_MASK 0xFFFFFFF
#endif

#define USBDEVID_BE_SHIFT 61
#define USBDEVID_BE_MASK 0x7
#define USBDEVID_MAX_BES (USBDEVID_BE_MASK + 1)

#define USBDEVID_GET_FIELD(_id, _field) \
   (((int)((_id) >> USBDEVID_ ## _field ## _SHIFT)) & USBDEVID_ ## _field ## _MASK )

#define USBDEVID_GET_PRODUCT(_id) USBDEVID_GET_FIELD(_id, PRODUCT)
#define USBDEVID_GET_VENDOR(_id)  USBDEVID_GET_FIELD(_id, VENDOR)
#define USBDEVID_GET_INFO(_id)    USBDEVID_GET_FIELD(_id, INFO)
#define USBDEVID_GET_BE(_id)      USBDEVID_GET_FIELD(_id, BE)

#ifdef __APPLE__

/*
 * USB Generic Mac OS Backend info (part of UsbDeviceId)
 *
 * On Linux, we can get away with using a device's bus and address.
 * Since our vmioplug on Mac OS is similar to hcmon on Windows, the device
 * will reconnect (and change address) when we try to attach it to the VM.
 *
 * We therefore need to represent the physical port here, like Windows
 * does. For convenience, we'll use Mac OS's locationID. This has a few
 * nice properties:
 *
 *  - We can fit it into the required 30 bits by truncating the low nybble.
 *    This limits us to 5 nested USB hubs, but that limitation is already
 *    imposed by the way we encode PhysPaths.
 *
 *  - This lets us conveniently obtain a device's locationID, without
 *    converting back from a PhysPath.
 */

#define USBDEVID_GET_LOCATIONID(id) (USBDEVID_GET_INFO(id) << 4)
#define USBGM_BEINFO_CONSTRUCT(loc) ((loc) >> 4)

/*
 * Host claim preferences:
 * We use native preferences because VMware prefs cannot
 * handle being read and set by multiple processes.
 *
 * Prefs are stored in VM_PREFS_BUNDLE_ID.
 * Prefs are in a CFDictionaryRef named USB_VM_PREFS_DICTIONARY_ID
 * The keys to the dictionary are strings in the format
 *   USBDEVID_GET_INFO.USBDEVID_GET_VENDOR.USBDEVID_GET_PRODUCT
 * and the values a CFDictionaryRef containing the keys/values below.
 * Unless otherwise specified, the preferences are CFBooleanRefs;
 * a missing value indicates FALSE.
 */

#define VM_PREFS_BUNDLE_ID CFSTR("com.vmware.fusion")
#define USB_VM_PREFS_KEY_FORMAT "%08x.%04x.%04x"
#define USB_VM_PREFS_DICTIONARY_ID CFSTR("VMUSBPluginBehavior")
#define USB_DETECTION_TOOL_APP "USBDetectionTool"

/*
 * TRUE if this device should connect to the host,
 * FALSE if it should connect to the VM in VMPath.
 */
#define USB_VM_PREFS_HOST_RESERVED CFSTR("isReservedByHost")

/*
 * The full file path to the VM that the device should connect to. (CFStringRef)
 */
#define USB_VM_PREFS_VM_PATH CFSTR("VMPath")

/*
 * TRUE if the device should connect without prompting the user.
 */
#define USB_VM_PREFS_IS_DEFAULT CFSTR("isDefault")

/*
 * TRUE if this is a built-in device; they always connect to the host.
 */
#define USB_VM_PREFS_IS_BUILT_IN CFSTR("isBuiltIn")

/*
 * TRUE if the current settings are device-specific predetermined defaults.
 * This should be cleared when user settings are applied.
 */
#define USB_VM_PREFS_HAS_PRESET_VALUES CFSTR("hasPresetValues")

#endif

/*
 * USB speed constants
 */

#define USB_SPEED_LOW     (1 << 0)
#define USB_SPEED_FULL    (1 << 1)
#define USB_SPEED_HIGH    (1 << 2)
#define USB_SPEED_SUPER   (1 << 3)
#define USB_SPEED_UNKNOWN (1 << 31)

#define USB_ALL_SPEEDS (USB_SPEED_LOW | USB_SPEED_FULL | USB_SPEED_HIGH | USB_SPEED_SUPER)

#define UHCI_COMPATIBLE_SPEEDS (USB_SPEED_LOW | USB_SPEED_FULL)
#define EHCI_COMPATIBLE_SPEEDS (USB_SPEED_HIGH)
#define XHCI_COMPATIBLE_SPEEDS (USB_ALL_SPEEDS)

/*
 * USB Families
 *
 * This is a simplified representation of USB device and interface
 * classes. We "flatten" the configuration/interface and the
 * base/subclass hierarchies in order to present a USB device's
 * classes as a simple bitmask.
 *
 * To prevent confusion between these designations and official
 * device classes, they get a different name. We call these
 * "device families." By analogy with biological taxonomies,
 * a family is more specific than a class, but still contains
 * many individual device 'species.'
 */
#define USB_FAMILY_VENDOR       (1 <<  0)  // Supports a vendor-specific protocol
#define USB_FAMILY_UNKNOWN      (1 <<  1)  // The descriptors couldn't be read/parsed
#define USB_FAMILY_OTHER        (1 <<  2)  // Supports an unknown device/interface class
#define USB_FAMILY_AUDIO        (1 <<  3)
#define USB_FAMILY_COMM         (1 <<  4)
#define USB_FAMILY_HID          (1 <<  5)  // All HID devices, regardless of protocol
#define USB_FAMILY_HID_BOOTABLE (1 <<  6)  // Typically mice/keyboards only
#define USB_FAMILY_PHYSICAL     (1 <<  7)  // Force-feedback devices (PID)
#define USB_FAMILY_IMAGING      (1 <<  8)
#define USB_FAMILY_PRINTER      (1 <<  9)
#define USB_FAMILY_STORAGE      (1 << 10)
#define USB_FAMILY_HUB          (1 << 11)
#define USB_FAMILY_SMART_CARD   (1 << 12)
#define USB_FAMILY_SECURITY     (1 << 13)  // "Content security" class
#define USB_FAMILY_VIDEO        (1 << 14)
#define USB_FAMILY_WIRELESS     (1 << 15)  // All "Wireless Controllers," incl. Bluetooth
#define USB_FAMILY_BLUETOOTH    (1 << 16)
#define USB_FAMILY_WUSB         (1 << 17)  // All standard Wireless USB classes
#define USB_FAMILY_PDA          (1 << 18)  // Standard ActiveSync and Palm classes

#define USB_ALL_FAMILIES        (~(UsbDeviceFamily)0)

/*
 * Types of USB device that can be connected to a VM
 *
 * Note: We skip (1 << {0,1,2}) because they have legacy meaning in some
 * products (K/L.next).
 */

#define USB_LEGACY_DEVICE_REMOTE_HOST   (1 << 0)
#define USB_LEGACY_DEVICE_REMOTE_CLIENT (1 << 1)
#define USB_LEGACY_DEVICE_VIRTUAL       (1 << 2)

#define USB_LEGACY_DEVICE_ALL (USB_LEGACY_DEVICE_REMOTE_HOST   | \
                               USB_LEGACY_DEVICE_REMOTE_CLIENT | \
                               USB_LEGACY_DEVICE_VIRTUAL)

#define USB_DEVICE_PASSTHROUGH        0
#define USB_DEVICE_VIRTUAL_SMARTCARD  (1 << 3)  // Virtual smartcard backend
#define USB_DEVICE_VIRTUAL_HUB        (1 << 4)
#define USB_DEVICE_VIRTUAL_HID        (1 << 5)
#define USB_DEVICE_VIRTUAL_STORAGE    (1 << 6)
#define USB_DEVICE_VIRTUAL_BLUETOOTH  (1 << 7)

#define USB_DEVICE_ALL_VIRTUAL (USB_DEVICE_VIRTUAL_SMARTCARD | \
                                USB_DEVICE_VIRTUAL_HUB       | \
                                USB_DEVICE_VIRTUAL_HID       | \
                                USB_DEVICE_VIRTUAL_STORAGE   | \
                                USB_DEVICE_VIRTUAL_BLUETOOTH )

#define USB_LOCATION_LOCAL         0
#define USB_LOCATION_REMOTE_HOST   (1 << 0) // Device is backed on a remote host
#define USB_LOCATION_REMOTE_CLIENT (1 << 1) // Device is backed on a remote client

#define USB_LOCATION_ALL_REMOTE (USB_LOCATION_REMOTE_HOST | \
                                 USB_LOCATION_REMOTE_CLIENT)

#endif // ifndef _VUSB_DEFS_H_
