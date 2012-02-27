/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * statelogger_backdoor_def.h --
 *
 *      Backdoor command definitions for record/replay.
 */

#ifndef _STATELOGGER_BACKDOOR_DEF_H_
#define _STATELOGGER_BACKDOOR_DEF_H_

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_VMKERNEL
#include "includeCheck.h"

#define STATELOGGER_BKDR_VM_REPLAYABLE             0
#define STATELOGGER_BKDR_START_LOGGING             1
#define STATELOGGER_BKDR_STOP_LOGGING              2
#define STATELOGGER_BKDR_LAST_SNAPSHOT_UID         3
#define STATELOGGER_BKDR_GET_BRANCH_COUNT          4
#define STATELOGGER_BKDR_START_REPLAYING         100

#endif /* _STATELOGGER_BACKDOOR_DEF_H_ */
