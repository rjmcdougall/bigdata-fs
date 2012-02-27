/* **********************************************************
 * Copyright (C) 2007 VMware, Inc.
 * All Rights Reserved
 * **********************************************************/

/*
 * mksInputTypes.h --
 *
 *      Various type definitions and structures for
 *      keyboard and mouse related stuff.
 */

#ifndef _MKS_INPUT_TYPES_H_
#define _MKS_INPUT_TYPES_H_

#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"
#include "keycodes.h"

/*
 * XXX: This is defined for compatability purposes with portions of the UI.
 *    This macro is now deprecated, and users of this should switch to the new
 *    HID_RAW_VAL contained in bora/lib/public/hid.h.  When that transition is
 *    finished, this macro should be removed.
 */
#define MKSHID_RAW_VAL(usagePage, usageCode) ((usageCode) << 16 | (usagePage))

typedef struct {
   int32       x, y;
   int32       dx, dy, dz;
   int32       button0, button1, button2, button3;
   int32       button4, button5;
   Bool        isScaled;
   Bool        isAbsolute;
} MKSMousePacket;

typedef struct {
   VScancode key;
   Bool down;
} MKSKeyboardPacket;

typedef enum MKSClipboardType {
   MKSCLIPBOARD_TEXT
} MKSClipboardType;

typedef struct MKSClipboardPacket {
   MKSClipboardType     type;
   uint32               len;
   uint8*               data;
} MKSClipboardPacket;

#endif /* _MKS_INPUT_TYPES_H_ */


