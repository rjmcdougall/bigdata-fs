/* **********************************************************
 * Copyright 2006 VMware, Inc.  All rights reserved. 
 * VMware Confidential
 * **********************************************************/

/*
 *      Generate WWN address for Virtual machine
 */

#ifndef _WWNGEN_H_
#define _WWNGEN_H_
#include "vm_basic_types.h"

/*
 * Define external functions for WWN generation
 */
uint64 WWNGEN_GenerateHostWwn(uint32 wwninstance);
uint64 WWNGEN_GenerateVcWwn(uint32 wwninstance);
uint64 WWNGEN_GenerateAdminWwn(uint32 wwninstance);

#endif // _WWNGEN_H_
