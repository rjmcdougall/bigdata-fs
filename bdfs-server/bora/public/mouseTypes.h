/* **********************************************************
 * Copyright 2000 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _MOUSE_TYPES_H
#define _MOUSE_TYPES_H

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

typedef enum {
   MOUSE_AUTODETECT = 0,
   MOUSE_PS2,
   MOUSE_MOUSEMAN,      // Logitech MouseMan serial
   MOUSE_MSS,           // MS serial
   MOUSE_IMPS2,         // Intellimouse PS/2
   MOUSE_MSC,           // Mouse Systems
   MOUSE_MMANPLUSPS2,   // Logitech MouseMan+ PS/2
   MOUSE_EXPLORERPS2,
   MOUSE_NUM_TYPES
} MouseType;

struct MouseNameType {
   const char *name;
   int type;
};

/*
 * Global data.
 *
 * The first name for each type is displayed in the GUI.
 */

const struct MouseNameType mouseTypes[] = {
   { "autodetect", MOUSE_AUTODETECT },
   { "PS/2", MOUSE_PS2 },
   { "ps2", MOUSE_PS2 },
   { "MouseMan serial", MOUSE_MOUSEMAN },
   { "mouseman", MOUSE_MOUSEMAN },
   { "Microsoft serial", MOUSE_MSS },
   { "microsoft", MOUSE_MSS },
   { "mss", MOUSE_MSS },
   { "Intellimouse PS/2", MOUSE_IMPS2 },
   { "imps2", MOUSE_IMPS2 },
   { "imps/2", MOUSE_IMPS2 },
   { "intellimouseps2", MOUSE_IMPS2 },
   { "intellimouseps/2", MOUSE_IMPS2 },
   { "Mouse Systems", MOUSE_MSC },
   { "mousesystems", MOUSE_MSC },
   { "Logitech MouseMan+ PS/2", MOUSE_MMANPLUSPS2 },
   { "mousemanplusps/2", MOUSE_MMANPLUSPS2 },
   { "Intellimouse Explorer PS/2", MOUSE_EXPLORERPS2 },
   { "explorerps/2", MOUSE_EXPLORERPS2 },
   { NULL, 0}
};

const struct {
   int type;
   char const *vmdbId;
} mouseIds[] = {
   { MOUSE_AUTODETECT,  "autodetect" },
   { MOUSE_PS2,         "ps2" },
   { MOUSE_MOUSEMAN,    "mouseman" },
   { MOUSE_MSS,         "mss" },
   { MOUSE_IMPS2,       "imps2" },
   { MOUSE_MSC,         "msc" },
   { MOUSE_MMANPLUSPS2, "mmanplusps2" },
   { MOUSE_EXPLORERPS2, "explorerps2" }
};


#endif  /* _MOUSE_TYPES_H */

