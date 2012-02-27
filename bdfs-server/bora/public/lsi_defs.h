/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * lsi_defs.h --
 *
 *      vLSILogic definitions shared by both hosted and vmkernel paths.
 */


#ifndef _LSI_DEFS_H_
#define _LSI_DEFS_H_

#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMKERNEL

#define INCLUDE_ALLOW_VMX
#include "includeCheck.h"

/* Maximum number of chain elements in a s/g table */
#define LSI_IOC_MAX_CHAIN_DEPTH          64

#endif
