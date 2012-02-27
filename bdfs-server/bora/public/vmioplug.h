/* **********************************************************
 * Copyright 2006 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * vmioplug.h --
 *
 *   Definitions that form the public interface to the vmioplug.kext
 */

#ifndef _VMIOPLUG_H_
#define _VMIOPLUG_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_MODULE
#include "includeCheck.h"

/*
 * vmioplug driver version.
 *
 * Increment major version when you make an incompatible change.
 * Compatibility goes both ways (old driver with new executable
 * as well as new driver with old executable).
 */

#define VMIOPLUG_API_VERSION            (1 << 16 | 0)
#define VMIOPLUG_API_VERSION_MAJOR(v)	((uint32) (v) >> 16)
#define VMIOPLUG_API_VERSION_MINOR(v)	((uint16) (v))

/*
 * Public class names
 */
#define VMIOPLUG_USBPORTARBITER_CLASS        "com_vmware_kext_UsbPortArbiter"
#define VMIOPLUG_USBPORTARBITERCLIENT_CLASS  "com_vmware_kext_UsbPortArbiterUserClient"
#define VMIOPLUG_USB_DEVICE_CLASS            "com_vmware_kext_UsbDevice"
#define VMIOPLUG_KEYBOARDSTATE_CLASS         "com_vmware_kext_KeyboardState"

/*
 * There is currently only one valid property name for
 * UsbPortArbiterUserClient which isn't a claim: This
 * property is used to associate an arbitrary identification
 * object to each client.
 */
#define VMIOPLUG_IDENTITY                 "identity"

/*
 * Valid claims. These can be used as keys on a UsbPortArbiter or
 * a UsbPortArbiterUserClient.
 */
#define VMIOPLUG_CLAIM_ALL_NEW_DEVICES    "claimAllNewDevices"
#define VMIOPLUG_CLAIM_PORT_FMT           "port[%08x]"
#define VMIOPLUG_CLAIM_PORT_PATTERN       "port[########]"

/*
 * Claim states. These are values to which a claim can be set
 * on a UsbPortArbiterUserClient.
 *
 * Each USB port on the machine is associated with a small
 * state machine in kernelspace. This state machine exists
 * primarily because the kernel module needs input from userspace
 * in order to decide whether a device should be claimed.
 *
 * VMIOPLUG_STATE_CLAIMED is the typical way to claim a port
 * or to claim all devices. VMIOPLUG_STATE_DEFAULT removes any
 * previous state from a claim. VMIOPLUG_STATE_DISCLAIM_ONESHOT
 * will temporarily negate the effects of VMIUOPLUG_CLAIM_ALL.
 * It is only meaningful when applied to an individual port.
 *
 * Note that booleans are no longer valid claim states. One of
 * the symbols here must be used.
 */
#define VMIOPLUG_STATE_DEFAULT             "default"
#define VMIOPLUG_STATE_CLAIMED             "claimed"
#define VMIOPLUG_STATE_DISCLAIM_ONESHOT    "disclaim-oneshot"
#define VMIOPLUG_STATE_DISCLAIM_INTERFACES "disclaim-interfaces"

/*
 * Properties for the UsbDevice object.
 */
#define VMIOPLUG_USBDEVICE_OWNER           "owner"
#define VMIOPLUG_USBDEVICE_OWNERPID        "ownerPID"
#define VMIOPLUG_USBDEVICE_OWNER_IS_ARBITER "ownerIsVMwareArbiter"

#define VMIOPLUG_REAL_VID                  "idVendorReal"
#define VMIOPLUG_REAL_PID                  "idProductReal"
/*
 * Dictionary keys for individual keyboard states, for use with
 * KeyboardState's individual keyboard state dictionaries.
 */
#define VMIOPLUG_KEYBOARD_CAPS_LOCK        "capsLock"
#define VMIOPLUG_KEYBOARD_NUM_LOCK         "numLock"

/*
 * Properties for the KeyboardState object.
 *
 * The userspace process can supply a single new state to be applied
 * to all keyboards, or it can ask the state of all keyboards to be
 * saved/restored into a single kernelspace slot ("savedStates") in a
 * dictionary keyed by keyboard name.
 *
 * Currently the arguments for saveAllStates and restoreAllStates are
 * ignored, but userspace should pass "savedStates" for
 * forward-compatibility reasons.
 */
#define VMIOPLUG_KEYBOARD_OFFSET0               "offset0"
#define VMIOPLUG_KEYBOARD_SET_ALL_TO_ONE_STATE  "setAllToOneState"
#define VMIOPLUG_KEYBOARD_SAVE_ALL_STATES       "saveAllStates"
#define VMIOPLUG_KEYBOARD_RESTORE_ALL_STATES    "restoreAllStates"
#define VMIOPLUG_KEYBOARD_SAVED_STATES          "savedStates"

#endif // ifndef _VMIOPLUG_H_
