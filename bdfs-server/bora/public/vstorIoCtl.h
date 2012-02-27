/*
 *  vstorIoCtl.h  ---
 *
 *    Defines the IOCTL for vstor, vstor2, and vstor3 drivers
 *
 *    Copyright 2004 VMware, Inc.  All rights reserved. -- VMware Confidential
 *
 */

#ifndef _VSTOR_IOCTL_H_
#define _VSTOR_IOCTL_H_

#define FILE_DEVICE_VSTOR           FILE_DEVICE_BUS_EXTENDER
#define FILE_DEVICE_VSTOR2          FILE_DEVICE_BUS_EXTENDER
#define FILE_DEVICE_VSTOR3          FILE_DEVICE_BUS_EXTENDER


#define VSTOR_IOCTL(_index_) \
    CTL_CODE (FILE_DEVICE_VSTOR, _index_, METHOD_BUFFERED, FILE_ANY_ACCESS)

/*
 * Introduced since vstor
 */
#define IOCTL_VSTOR_PLUGIN_HARDWARE                VSTOR_IOCTL (0x0)
#define IOCTL_VSTOR_UNPLUG_HARDWARE                VSTOR_IOCTL (0x1)
#define IOCTL_VSTOR_EJECT_HARDWARE                 VSTOR_IOCTL (0x2)
#define IOCTL_VSTOR_DONT_DISPLAY_IN_UI_DEVICE      VSTOR_IOCTL (0x3)
#define IOCTL_VSTOR_SHUTDOWN                       VSTOR_IOCTL (0x4)

/*
 * Introduced after vstor2
 */
#define IOCTL_VSTOR2_CREATE_VOLUME                 VSTOR_IOCTL (0x5)
#define IOCTL_VSTOR2_GET_VOLUME_NAME               VSTOR_IOCTL (0x6)
#define IOCTL_VSTOR_DISCONNECT                    VSTOR_IOCTL (0x7)

/*
 * Introduced after vstor3
 */
#define IOCTL_VSTOR3_PLUGIN_HARDWARE               VSTOR_IOCTL (0x8)


#endif   // _VSTOR_IOCTL_H_

