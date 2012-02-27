/* *************************************************************************
 * Copyright 2007 VMware, Inc. All rights reserved. -- VMware Confidential
 * *************************************************************************/

/*
 * toolsversionmap.h --
 *
 *    Miscellaneous tools component version info.
 *
 */

#ifndef _TOOLSVERSIONMAP_H_
#define _TOOLSVERSIONMAP_H_

/*
 * It provides mapping between tools component names and component versions.
 * It used only for Linux guests now. For windows guest we have that mapping
 * inside msi installer database.
 *
 * Each include file below contains single version string for separate
 * tools component. For example version string for vmxnet driver
 * (VMXNET_DRIVER_VERSION_STRING) defined in vmxnet/linux/vmxnet_version.h.
 */

#if defined(linux)

#include "apps/checkvm/checkvm_version.h"
#include "apps/hgfsclient/hgfsclient_version.h"
#include "apps/hgfsmounter/hgfsmounter_version.h"
#include "apps/vmGuestLib/vmguestlib_version.h"
#include "apps/vmGuestLibJava/vmguestlibjava_version.h"
#include "apps/upgrader/upgrader_version.h"
#include "crosstalk/linux/vmci_version.h"
#include "hgfs/linux/vmhgfs_version.h"
#include "install/Linux/3.3.x/svga_version.h"
#include "install/Linux/4.x/svga_version.h"
#include "install/Linux/4.2.x/svga_version.h"
#include "install/Linux/4.2.x/vmmouse_version.h"
#include "install/Linux/4.3.x/svga_version.h"
#include "install/Linux/4.3.x/vmmouse_version.h"
#include "install/Linux/4.3.x_64/svga_version.h"
#include "install/Linux/4.3.x_64/vmmouse_version.h"
#include "install/Linux/6.7.x/svga_version.h"
#include "install/Linux/6.7.x/vmmouse_version.h"
#include "install/Linux/6.7.x_64/svga_version.h"
#include "install/Linux/6.7.x_64/vmmouse_version.h"
#include "install/Linux/6.8.x/svga_version.h"
#include "install/Linux/6.8.x/vmmouse_version.h"
#include "install/Linux/6.8.x_64/svga_version.h"
#include "install/Linux/6.8.x_64/vmmouse_version.h"
#include "install/Linux/7.0/svga_version.h"
#include "install/Linux/7.0/vmmouse_version.h"
#include "install/Linux/7.0_64/svga_version.h"
#include "install/Linux/7.0_64/vmmouse_version.h"
#include "install/Linux/7.1/svga_version.h"
#include "install/Linux/7.1/vmmouse_version.h"
#include "install/Linux/7.1_64/svga_version.h"
#include "install/Linux/7.1_64/vmmouse_version.h"
#include "install/Linux/7.3/svga_version.h"
#include "install/Linux/7.3/vmmouse_version.h"
#include "install/Linux/7.3_64/svga_version.h"
#include "install/Linux/7.3_64/vmmouse_version.h"
#include "install/Linux/7.3.99/svga_version.h"
#include "install/Linux/7.3.99/vmmouse_version.h"
#include "install/Linux/7.3.99_64/svga_version.h"
#include "install/Linux/7.3.99_64/vmmouse_version.h"
#include "install/Linux/7.4/svga_version.h"
#include "install/Linux/7.4/vmmouse_version.h"
#include "install/Linux/7.4_64/svga_version.h"
#include "install/Linux/7.4_64/vmmouse_version.h"
#include "install/Linux/7.5/svga_version.h"
#include "install/Linux/7.5/vmmouse_version.h"
#include "install/Linux/7.5_64/svga_version.h"
#include "install/Linux/7.5_64/vmmouse_version.h"
#include "install/Linux/7.6/svga_version.h"
#include "install/Linux/7.6/vmmouse_version.h"
#include "install/Linux/7.6_64/svga_version.h"
#include "install/Linux/7.6_64/vmmouse_version.h"
#include "toolbox/linux/gtk/toolboxgtk_version.h"
#include "services/public/vmtoolsd_version.h"
#include "sync/linux/vmsync_version.h"
#include "vmballoon/linux/vmmemctl_version.h"
#include "vmxnet/linux/vmxnet_version.h"
#include "vmxnet3/linux/vmxnet3_version.h"
#include "modules/vmblock/linux/vmblock_version.h"
#include "modules/vsock/linux/vsock_version.h"
#include "pvscsi/linux/pvscsi_version.h"
#include "apps/toolbox-cmd/toolboxcmd_version.h"

/*
 * The component names in that array have to correspond
 * component names from config.pl.
 */
typedef struct tagComponentVersionItem {
   char *name;                // component name in the manifest file and config.pl
   char *version;             // version string
   int  numSignificantFields; // number of significant fields in dotted version string
} ComponentVersionItem;

static const ComponentVersionItem componentVersionMap[] = {
/*  name,             version                                      number of significant fields in */
/*                                                                 dot-separated version string    */
   {"svga33",         SVGA_XFREE86_33_DRIVER_VERSION_STRING,       3},
   {"svga4",          SVGA_XFREE86_4_DRIVER_VERSION_STRING,        3},
   {"vmmouse42",      VMMOUSE_XFREE86_42_DRIVER_VERSION_STRING,    3},
   {"svga42",         SVGA_XFREE86_42_DRIVER_VERSION_STRING,       3},
   {"vmmouse43",      VMMOUSE_XFREE86_43_DRIVER_VERSION_STRING,    3},
   {"svga43",         SVGA_XFREE86_43_DRIVER_VERSION_STRING,       3},
   {"vmmouse43_64",   VMMOUSE_XFREE86_43_64_DRIVER_VERSION_STRING, 3},
   {"svga43_64",      SVGA_XFREE86_43_64_DRIVER_VERSION_STRING,    3},
   {"vmmouse67",      VMMOUSE_XORG_67_DRIVER_VERSION_STRING,       3},
   {"svga67",         SVGA_XORG_67_DRIVER_VERSION_STRING,          3},
   {"vmmouse67_64",   VMMOUSE_XORG_67_64_DRIVER_VERSION_STRING,    3},
   {"svga67_64",      SVGA_XORG_67_64_DRIVER_VERSION_STRING,       3},
   {"vmmouse68",      VMMOUSE_XORG_68_DRIVER_VERSION_STRING,       3},
   {"svga68",         SVGA_XORG_68_DRIVER_VERSION_STRING,          3},
   {"vmmouse68_64",   VMMOUSE_XORG_68_64_DRIVER_VERSION_STRING,    3},
   {"svga68_64",      SVGA_XORG_68_64_DRIVER_VERSION_STRING,       3},
   {"vmmouse70",      VMMOUSE_XORG_70_DRIVER_VERSION_STRING,       3},
   {"svga70",         SVGA_XORG_70_DRIVER_VERSION_STRING,          3},
   {"vmmouse70_64",   VMMOUSE_XORG_70_64_DRIVER_VERSION_STRING,    3},
   {"svga70_64",      SVGA_XORG_70_64_DRIVER_VERSION_STRING,       3},
   {"vmmouse71",      VMMOUSE_XORG_71_DRIVER_VERSION_STRING,       3},
   {"svga71",         SVGA_XORG_71_DRIVER_VERSION_STRING,          3},
   {"vmmouse71_64",   VMMOUSE_XORG_71_64_DRIVER_VERSION_STRING,    3},
   {"svga71_64",      SVGA_XORG_71_64_DRIVER_VERSION_STRING,       3},
   {"vmmouse73",      VMMOUSE_XORG_73_DRIVER_VERSION_STRING,       3},
   {"svga73",         SVGA_XORG_73_DRIVER_VERSION_STRING,          3},
   {"vmmouse73_64",   VMMOUSE_XORG_73_64_DRIVER_VERSION_STRING,    3},
   {"svga73_64",      SVGA_XORG_73_64_DRIVER_VERSION_STRING,       3},
   {"vmmouse73_99",   VMMOUSE_XORG_73_DRIVER_VERSION_STRING,       3},
   {"svga73_99",      SVGA_XORG_73_99_DRIVER_VERSION_STRING,       3},
   {"vmmouse73_99_64",VMMOUSE_XORG_73_64_DRIVER_VERSION_STRING,    3},
   {"svga73_99_64",   SVGA_XORG_73_99_64_DRIVER_VERSION_STRING,    3},
   {"vmmouse74",      VMMOUSE_XORG_74_DRIVER_VERSION_STRING,       3},
   {"svga74",         SVGA_XORG_74_DRIVER_VERSION_STRING,          3},
   {"vmmouse74_64",   VMMOUSE_XORG_74_64_DRIVER_VERSION_STRING,    3},
   {"svga74_64",      SVGA_XORG_74_64_DRIVER_VERSION_STRING,       3},
   {"vmmouse75",      VMMOUSE_XORG_75_DRIVER_VERSION_STRING,	    3},
   {"svga75",         SVGA_XORG_75_DRIVER_VERSION_STRING,	       3},
   {"vmmouse75_64",   VMMOUSE_XORG_75_64_DRIVER_VERSION_STRING,    3},
   {"svga75_64",      SVGA_XORG_75_64_DRIVER_VERSION_STRING,	    3},
   {"vmmouse76",      VMMOUSE_XORG_76_DRIVER_VERSION_STRING,	    3},
   {"svga76",         SVGA_XORG_76_DRIVER_VERSION_STRING,	       3},
   {"vmmouse76_64",   VMMOUSE_XORG_76_64_DRIVER_VERSION_STRING,    3},
   {"svga76_64",      SVGA_XORG_76_64_DRIVER_VERSION_STRING,	    3},
   {"checkvm",        CHECKVM_VERSION_STRING,                      3},
   {"toolboxgtk",     TOOLBOXGTK_VERSION_STRING,                   3},
   {"vmtoolsd",       VMTOOLSD_VERSION_STRING,                     3},
   {"upgrader",       UPGRADER_VERSION_STRING,                     3},
   {"hgfsclient",     HGFSCLIENT_VERSION_STRING,                   3},
   {"hgfsmounter",    HGFSMOUNTER_VERSION_STRING,                  3},
   {"vmguestlib",     VMGUESTLIB_VERSION_STRING,                   3},
   {"vmguestlibjava", VMGUESTLIBJAVA_VERSION_STRING,               3},
   {"toolbox-cmd",    TOOLBOXCMD_VERSION_STRING,                   3},
   {"vmci",           VMCI_DRIVER_VERSION_STRING,                  3},
   {"vmhgfs",         VMHGFS_DRIVER_VERSION_STRING,                3},
   {"vmmemctl",       VMMEMCTL_DRIVER_VERSION_STRING,              3},
   {"vmsync",         VMSYNC_DRIVER_VERSION_STRING,                3},
   {"vmxnet",         VMXNET_DRIVER_VERSION_STRING,                3},
   {"vmxnet3",        VMXNET3_DRIVER_VERSION_STRING,               3},
   {"vmblock",        VMBLOCK_DRIVER_VERSION_STRING,               3},
   {"vsock",          VSOCK_DRIVER_VERSION_STRING,                 3},
   {"pvscsi",         PVSCSI_DRIVER_VERSION_STRING,                3}
};

#else
#error - We use toolsversionmap.h only for linux tools manifest
#endif

#endif // _TOOLSVERSIONMAP_H_
