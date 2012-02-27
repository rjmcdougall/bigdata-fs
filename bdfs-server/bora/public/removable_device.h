/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _REMOVABLE_DEVICE_H_
#define _REMOVABLE_DEVICE_H_

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

#define REMOVABLE_DEVICE_PRETTY_NAME_LENGTH 32

typedef struct {
   char 	name[REMOVABLE_DEVICE_PRETTY_NAME_LENGTH];
   uint32	uid;
   Bool		enabled;
} RD_Info;

#endif
