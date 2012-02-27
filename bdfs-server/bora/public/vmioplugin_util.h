/* **********************************************************
 * Copyright 2009 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * vmioplugin_util.h --
 *
 *      Some commonly used utility functions and macros
 */

#ifndef _VMIOPLUGIN_UTIL_H_
#define _VMIOPLUGIN_UTIL_H_

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

/*
 * Macros that convert from uint32 to handles.
 * These are used for processing the opaque handles
 * in the plugin API that are really disguised
 * DIM ARRAY indexes.
 */
#define TO_HANDLE(_I32, _H) do {               \
   uint64 i64 = (uint64)_I32;                  \
   vmiop_handle_t *p = (vmiop_handle_t *)&i64; \
   _H = *p;                                    \
} while (0);

#define FROM_HANDLE(_H, _I32) do {     \
   uint64 *i64 = (uint64 *)&_H;        \
   _I32 = (uint32)(*i64 & 0xFFFFFFFF); \
} while (0);

/*
 * Reserve entry 0 so that handles don't have a 0 value.  The
 * VMIO plugin design returns opaque handles to the caller.
 * Since we use DIM ARRAY structures for our databases,
 * we can return a cast of the DIM ARRAY index for the
 * opaque handle.  But we don't want to ever use entry 0.
 * This macro reserves entry 0 in a generic DIM ARRAY.
 */
#define DIMARRAY_RESERVE_0(ARRAYNAME, ARRAYVAR) do {        \
   ARRAYNAME *p;                                            \
   uint32 id;                                               \
   id = ARRAYNAME ## Array_GetAvailableEntry(&ARRAYVAR, 0); \
   assert(id == 0);                                         \
   ARRAYNAME ## Array_SetValid(&ARRAYVAR, 0, TRUE);         \
   p = ARRAYNAME ## Array_AddressOf(&ARRAYVAR, 0);          \
   assert(p);                                               \
   memset(p, 0, sizeof *p);                                 \
} while (0);

#endif // ifndef _VMIOPLUGIN_UTIL_H_
