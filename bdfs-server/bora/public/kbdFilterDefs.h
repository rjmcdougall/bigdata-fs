/* **********************************************************
 * Copyright 2005 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * kbdFilterDefs.h --
 *
 * This header is shared between the win32 keyboard filter driver and the mks.
 * It defines all the data structures used for driver<->vmx communication.
 */

#ifndef _KBDFILTERDEFS_H
#define _KBDFILTERDEFS_H
#include "devioctl.h"

/* Bit for bit, same as windows kernel's KEYBOARD_INPUT_DATA */
typedef struct WinKeyboardInputData {
   USHORT unitId;
   USHORT makeCode;
   USHORT flags;
   USHORT reserved;
   ULONG extraInformation;
} WinKeyboardInputData;

/* Bit for bit, same as windows kernel's MOUSE_INPUT_DATA */
typedef struct WinMouseInputData {
   USHORT unitId;
   USHORT flags;
   union {
      ULONG buttons;
      struct {
         USHORT buttonFlags;
         USHORT buttonData;
      };
   };
   ULONG rawButtons;
   LONG  lastX;
   LONG  lastY;
   ULONG extraInformation;
} WinMouseInputData;

/*
 * WinKeyboardInputData.flags
 */
#define KBDFILTER_INPUT_FLAG_MAKE             0
#define KBDFILTER_INPUT_FLAG_BREAK            1
#define KBDFILTER_INPUT_FLAG_E0               2
#define KBDFILTER_INPUT_FLAG_E1               4
#define KBDFILTER_INPUT_FLAG_TERMSRV_SET_LED  8
#define KBDFILTER_INPUT_FLAG_TERMSRV_SHADOW   0x10
#define KBDFILTER_INPUT_FLAG_TERMSRV_VKPACKET 0x20

/*
 * WinMouseInputData definitions for flags and buttons.
 */
#define KBDFILTER_MOUSE_MOVE_RELATIVE         0
#define KBDFILTER_MOUSE_MOVE_ABSOLUTE         1
#define KBDFILTER_MOUSE_VIRTUAL_DESKTOP       0x02
#define KBDFILTER_MOUSE_ATTRIBUTES_CHANGED    0x04

#define KBDFILTER_MOUSE_BUTTON_1_DOWN   0x0001  // Left Button changed to down.
#define KBDFILTER_MOUSE_BUTTON_1_UP     0x0002  // Left Button changed to up.
#define KBDFILTER_MOUSE_BUTTON_2_DOWN   0x0004  // Right Button changed to down.
#define KBDFILTER_MOUSE_BUTTON_2_UP     0x0008  // Right Button changed to up.
#define KBDFILTER_MOUSE_BUTTON_3_DOWN   0x0010  // Middle Button changed to down.
#define KBDFILTER_MOUSE_BUTTON_3_UP     0x0020  // Middle Button changed to up.
#define KBDFILTER_MOUSE_BUTTON_4_DOWN   0x0040
#define KBDFILTER_MOUSE_BUTTON_4_UP     0x0080
#define KBDFILTER_MOUSE_BUTTON_5_DOWN   0x0100
#define KBDFILTER_MOUSE_BUTTON_5_UP     0x0200

#define KBDFILTER_MOUSE_WHEEL           0x0400
#define KBDFILTER_MOUSE_HWHEEL          0x0800



/*
 * Reply structure from the DRAIN_KEYS ioctl.
 */
typedef struct IoctlDrainKeysReply {
   int numKeys;
   BOOLEAN moreRemaining;
   WinKeyboardInputData keys[1];
} IoctlDrainKeysReply;

/*
 * Input to the REGISTER_EVENT ioctl.
 */
typedef struct IoctlRegisterEventParams {
   /*
    * We pad the event parameter because the 64-bit vmkbd driver will be
    * expecting 8 byte handles.
    */
   union {
      HANDLE event;
      LONGLONG _pad;
   };
} IoctlRegisterEventParams;

/*
 * Reply structure from the GET_VERSION ioctl.
 */
typedef struct IoctlGetVersionReply {
   ULONG majorVersion;
   ULONG minorVersion;
} IoctlGetVersionReply;

/*
 * Reply enum for the ARE_WE_ALONE ioctl.
 */
typedef enum KbdFilterPrivacy {
   KBDFILTER_PRIVACY_NOSAMPLES    = 0,
   KBDFILTER_PRIVACY_UNKNOWN      = 1,
   KBDFILTER_PRIVACY_EAVESDROPPER = 2,
   KBDFILTER_PRIVACY_EXCLUSIVE    = 3,
   KBDFILTER_PRIVACY_MAX
} KbdFilterPrivacy;

/*
 * Reply structure for the ARE_WE_ALONE ioctl.
 */
typedef struct IoctlAreWeAloneReply {
   KbdFilterPrivacy privacy;
} IoctlAreWeAloneReply;

/*
 * INJECT_INPUT ioctl.
 */
typedef enum WinInputEventType {
   KBDFILTER_KEYBOARD_EVENT = 0,
   KBDFILTER_MOUSE_EVENT,
} WinInputEventType;

typedef struct {
   WinInputEventType type;
   union {
      WinKeyboardInputData keyEvent;
      WinMouseInputData mouseEvent;
   };
} InjectInputEvent;

typedef struct IoctlInjectInput {
   int numEvents;
   InjectInputEvent events[1];
} IoctlInjectInput;

/*
 * Reply structure from the INJECT_INPUT ioctl.
 */
typedef struct IoctlInjectInputReply {
   ULONG eventsConsumed;
} IoctlInjectInputReply;

/*
 * XXX: FILE_DEVICE_KEYBOARD is probably inappropriate. Think of
 * appropriate code.
 */

#define IOCTL_REGISTER_EVENT \
   CTL_CODE(FILE_DEVICE_KEYBOARD, 0x803, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_UNREGISTER_EVENT \
   CTL_CODE(FILE_DEVICE_KEYBOARD, 0x804, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_GRAB_LOW \
   CTL_CODE(FILE_DEVICE_KEYBOARD, 0x807, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_GRAB_HIGH \
   CTL_CODE(FILE_DEVICE_KEYBOARD, 0x808, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_UNGRAB \
   CTL_CODE(FILE_DEVICE_KEYBOARD, 0x809, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_DRAIN_KEYS \
   CTL_CODE(FILE_DEVICE_KEYBOARD, 0x810, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_GET_VERSION \
   CTL_CODE(FILE_DEVICE_KEYBOARD, 0x811, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_ARE_WE_ALONE \
   CTL_CODE(FILE_DEVICE_KEYBOARD, 0x812, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_INJECT_INPUT \
   CTL_CODE(FILE_DEVICE_KEYBOARD, 0x813, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_ENABLE_CONSOLE_INPUT \
   CTL_CODE(FILE_DEVICE_KEYBOARD, 0x814, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_DISABLE_CONSOLE_INPUT \
   CTL_CODE(FILE_DEVICE_KEYBOARD, 0x815, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define HL_SYMBOLIC_NAME_STRING  L"\\DosDevices\\VMwareKbdFilter"

#endif // KBDFILTERDEFS_H
