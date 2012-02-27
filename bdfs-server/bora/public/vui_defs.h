/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * vui_defs.h --
 *
 *	Types used in the UI-Model exported by the VMX.
 */

#ifndef _VUI_DEFS_H_
#define _VUI_DEFS_H_

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

// allow 10 ui connections (much more than this can cause
// overflows in our poll queues)
#define VUI_MAX_UI_THREADS 10

// allow 10 ui connections (much more than this can cause
// overflows in our poll queues)
#define VUI_MAX_CONTROL_THREADS 10

typedef enum {
   DIALOG_POST,
   DIALOG_HINT,
   DIALOG_QUESTION,
} DialogID;

/*
 * Whether the tools are running or not. Used to make decisions about
 * which toolbar button names to display.
 *
 * Note: Don't change these values w/o being aware of the
 * possibility of breaking IPC. Values can be added but
 * not modified. [greg]
 */

typedef enum {
   TOOLSRUNNING_NOTRUNNING,
   TOOLSRUNNING_RUNNING,
   TOOLSRUNNING_SCRIPTEXECUTING,
} ToolsRunningState;

/*
 * Generally defined stack levels for status messages.
 * A higher numbered level takes priority if its message
 * is not empty. There is lots of space between these #s
 * so it will be possible to add new stack levels. They are
 * negative so that older VMXs won't break connecting to new
 * UIs (if they were positive, the new UI's dynamically created
 * stack levels -- > INDEXSTART -- would clobber all messages from
 * the vmx).
 *
 * See http://vmweb/~greg/status_msgs.html for an overall
 * explanation of how the status message mechanism works.
 *
 * Note: Don't change these values w/o being aware of the
 * possibility of breaking IPC. Values can be added but
 * not modified. [greg]
 */

typedef enum {
   STATUSMSGID_BOTTOM =-10000,     // below the lowest valid stack id
   STATUSMSGID_TOOLS =-9000,       // tools-related msgs: at the bottom b/c not critical
   STATUSMSGID_MAIN  =-7000,       // most other msgs w/o a unique status id
   STATUSMSGID_INDEXSTART =-6000,  // the status id to start new levels from
} StatusMsgId;

/*
 * Types of updates from VMX to UI.
 * A UI can register for zero or more of these event classes.
 * When registered, the VUI will send it all events in the class.
 *
 * Note: Don't change or reorder these values w/o being aware of the
 * possibility of breaking IPC. Values can be added but not modified
 * or reordered. [greg]
 */
typedef enum {
   UPDATE_NONE,         // unused
   UPDATE_STILLNONE,    // unused, track down bug 5714
   UPDATE_CONFIG,	// changes to configuration database
   UPDATE_DIALOG,	// questions to user and other dialogs
   UPDATE_DIALOGNOTIFY,	// only be informed of dialogs, without replying
   UPDATE_APPSTATE,	// application state
   UPDATE_FAREWELL,	// normal exit
   UPDATE_MESSAGE,	// status messages
   UPDATE_PROGRESS,	// progress indicator
   UPDATE_CONFIGFILE,	// name and state of config file (XXX needs only name)
   UPDATE_MRULISTS,	// most-recently used lists
   UPDATE_CURSOR,	// busy (hourglass) cursor
   UPDATE_LEDINIT,	// blinking LEDs (initialization)
   UPDATE_LEDS,		// blinking LEDs
   UPDATE_DEVICES,	// configurable devices
   UPDATE_LICENSE,	// license information (user name, etc.)
   UPDATE_TOOLS,	// tools installation
   UPDATE_HELP,		// requests to display help
   UPDATE_SESSION,	// send a `sync display' event after many updates
   UPDATE_MHZ,		// virtual mhz rating
   UPDATE_VMXCD,        // Change of current directory for VMX
   UPDATE_FILEOPS,      // file wizard, new and open
   UPDATE_GOTOURL,      // GotoURL
   UPDATE_GUESTSTATE,	// guest(tools) state
   UPDATE_WIDGET,	// gui widgets
 
   UPDATE_MAX		// must be last
} UpdateClass;

#define VMX_CONTROL_SOCKETNAME "control"
#define VMX_SERVERCONTROL_SOCKETNAME  "servercontrol"

#endif
