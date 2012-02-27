/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * mksHotKeyTypes.h --
 *
 *      MKS Hotkey type definitions.
 */

#ifndef _MKS_HOTKEY_TYPES_H
#define _MKS_HOTKEY_TYPES_H

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

typedef enum {
   MKS_HOTKEY_STATE_DONT_CARE = -1,
   MKS_HOTKEY_STATE_UP = 0,
   MKS_HOTKEY_STATE_DOWN = 1,
} MKSHotkeyState;

#endif /* _MKS_HOTKEY_TYPES_H */
