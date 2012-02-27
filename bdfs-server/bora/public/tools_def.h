/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * tools_def.h --
 *
 *    Handle the dialog with the tools guest applications
 */

#ifndef _TOOLS_DEF_H_
#define _TOOLS_DEF_H_

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"


/*
 * Guest OS Phase
 *
 * Be careful when changing this enum, it is used in the checkpointed
 * state --hpreg
 */

typedef enum {
   GuestOsPhase_UNKNOWN,
   GuestOsPhase_RUNNING,
   GuestOsPhase_HALTINGREBOOTING, // LEGACY
   GuestOsPhase_STATECHANGING,
} GuestOsPhase;


/*
 * Tools state flags
 *
 * Be careful when changing those flags, they are used in the checkpointed
 * state --hpreg
 */

/* Tools have been seen running during the last power-on/power-off session */
#define TOOLSSTATE_HAVE_RUN                        (1 << 0)
/* LEGACY: The tools know how to halt/reboot the guest OS */
#define TOOLSSTATE_HALTREBOOT_CAPABLE              (1 << 1)
/* The tools know how to send state change request to the guest OS */
#define TOOLSSTATE_STATECHANGE_CAPABLE             (1 << 2)
/* The tools have not answered the last state change request yet */
#define TOOLSSTATE_STATECHANGE_REQUEST_IN_PROGRESS (1 << 3)
/* The tools have run recently */
#define TOOLSSTATE_RAN_RECENTLY                    (1 << 4)
/* The tools have checked for autoupgrade. */
#define TOOLSSTATE_AUTOUPGRADE_CHECKED             (1 << 5)
/* The tools can retry a soft power op ignoring script failures. */
#define TOOLSSTATE_SOFTPOWEROPRETRY_CAPABLE        (1 << 6)


#endif // ifndef _TOOLS_DEF_H_
