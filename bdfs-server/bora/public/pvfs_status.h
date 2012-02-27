/* ************************************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * ************************************************************************/

/*
 * pvfs_status.h
 *
 *    This file defines pvfs status used by pvfslib, pvfsfilter and the guest 
 *    components.
 */

#ifndef __PVFS_STATUS_H__
#define __PVFS_STATUS_H__

#include "vm_basic_types.h"
#include "vm_assert.h"

/* 
 * Pvfs specific errors - the guest and the host use these to communicate 
 * semantic information across. These are set in stone. After the first
 * release, we can only add new values, but we can't remove existing ones.
 * (Once we've established exactly what we need, it may make sense to
 *  fold these into VMK_ReturnStatus.)
 */
#define PVFS_ERROR_CODES \
   DEFINE_PVFS_ERR(STALE_HANDLE,       "Stale file handle (VFD was evicted)") \
   DEFINE_PVFS_ERR(METADATA_IS_LOCKED, "Metadata is locked") \
   DEFINE_PVFS_ERR(FILE_BUSY,          "File is busy") \
   DEFINE_PVFS_ERR(NS_CORRUPT,         "Namespace corruption detected") \
   DEFINE_PVFS_ERR(FILE_EXISTS,        "File exists") \
   DEFINE_PVFS_ERR(VFD_EXISTS,         "VFD is already assigned") \
   DEFINE_PVFS_ERR(FAILURE,            "Failure") \
   DEFINE_PVFS_ERR(INVALID_ARGS,       "Invalid arguements") \
   DEFINE_PVFS_ERR(FILE_NOT_FOUND,     "File lookup failed") \
   DEFINE_PVFS_ERR(RPC_OP_FAILED,      "RPC Operation failed") \
   DEFINE_PVFS_ERR(NOT_IMPLEMENTED,    "Not implemented") 


#define DEFINE_PVFS_ERR(_err, _str) PVFS_ ## _err,
/*
 * Alias VMK_* values as PVFS_VMK_* values so that a debugger
 * will be able to provide a symbol for Pvfs_ReturnStatus when
 * it's used for VMK_ errors.
 */
#define DEFINE_VMK_ERR(_err, _str, _uerr) PVFS_ ## _err,
#define DEFINE_VMK_ERR_AT(_err, _str_, _val, _uerr) PVFS_ ## _err = _val,

typedef enum {
   PVFS_OK = 0,
#ifdef VMK_ERROR_CODES
   VMK_ERROR_CODES
#endif
   __PVFS_ERROR_START = 0xfbad0000,
   PVFS_ERROR_CODES
   __PVFS_ERROR_END
} Pvfs_ReturnStatus;

#undef DEFINE_PVFS_ERR
#undef DEFINE_VMK_ERR
#undef DEFINE_VMK_ERR_AT

static INLINE Bool
Pvfs_IsPvfsReturnStatus(Pvfs_ReturnStatus status)
{
   return status > __PVFS_ERROR_START && status < __PVFS_ERROR_END;
}

#ifdef VMK_ERROR_CODES
/*
 * Catch overlap between PVFS_* errors and VMK_* errors at compile time.
 */
#define DEFINE_PVFS_ERR(_err, _str) case PVFS_ ## _err:
#define DEFINE_VMK_ERR(_err, _str, _uerr) case _err:
#define DEFINE_VMK_ERR_AT(_err, _str, _val, _uerr) case _err:

MY_ASSERTS(PVFS_RETURN_STATUS_DOES_NOT_OVERLAP_VMK_RETURN_STATUS,
   switch(VMK_OK) {
      PVFS_ERROR_CODES
      VMK_ERROR_CODES
      default:
         break;
   }
)

#undef DEFINE_VMK_ERR_AT
#undef DEFINE_VMK_ERR
#undef DEFINE_PVFS_ERR

/*
 * Error code conversions.
 */
static INLINE Pvfs_ReturnStatus
Pvfs_Vmk2PvfsReturnStatus(VMK_ReturnStatus status)
{
   ASSERT(!Pvfs_IsPvfsReturnStatus(status));
   return (Pvfs_ReturnStatus)status;
}

static INLINE VMK_ReturnStatus
Pvfs_Pvfs2VmkReturnStatus(Pvfs_ReturnStatus status)
{
   ASSERT(!Pvfs_IsPvfsReturnStatus(status));
   return (VMK_ReturnStatus)status;
}

#endif /* VMK_ERROR_CODES */

#endif /* __PVFS_STATUS_H__ */

