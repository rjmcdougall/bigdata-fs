/* **********************************************************
 * Copyright (C) 2002 VMware, Inc.
 * All Rights Reserved
 * **********************************************************/

/*
 * vncKeyMap.h --
 *
 *	Interface for the VNC/X11 keysym => VScancode translation module. VNC
 *	backends can use the lookup function to translate from X KeySym values
 *	to Vscancodes, using the specified keymap.
 *
 *      The user can specify vnc keymap with options vnc.keymapFile (absolute 
 *      path to a keymap file) or vnc.keymap (keymap name provided by VMware).
 *      Default keymap is US.
 */

#ifndef _VNC_KEYMAP_H_
#define _VNC_KEYMAP_H_

#include "keycodes.h"       /* for VScancode definitions */
#include "vnc.h"            /* for VNCKeySym definition  */

/*
 * Define our KeySym->VScancode type and keymap table
 */

typedef struct VNCKeyMapEntry {
   VNCKeySym sym;
   VScancode code;
} VNCKeyMapEntry;

typedef struct VNCKeyMapTable {
   VNCKeyMapEntry *map;
   int	           numEntries;
   Bool            sorted;
} VNCKeyMapTable;

VScancode VNCKeyMap_VNCKeySymToVScancode(const VNCKeyMapTable *vncKeyMapTable, 
                                         VNCKeySym sym);
VNCKeyMapTable *VNCKeyMap_Load(char *path);
VNCKeyMapTable *VNCKeyMap_LoadDefault(void);
void VNCKeyMap_Free(VNCKeyMapTable *vncKeyMapTable);

#endif
