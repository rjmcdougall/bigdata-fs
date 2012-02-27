/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _DUMPER_H_
#define _DUMPER_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"

#include "file_extensions.h" // for FOO_EXT which formerly lived here.

/*
 * Dumper Version (for the on disk format).
 *
 * Our versioning starts at 7, because it matched the checkpoint
 * version in Workstation 4.0 (HW 3). There was no versioning
 * before that time, so the 4 byte header magic was modified and
 * versioning was implemented with CPT_VERSION equal to
 * CPTDUMP_VERSION.
 *
 * Notes,
 * - CPT_VERSION relates to the device state. That version will
 *   change much more regularly.
 * - The header magic should never need to be updated again. Use
 *   dumper version instead.
 *
 * version 7 - HW 3 (32-bit offsets, 96 groups, old magic)
 * version 8 - HW 4-7 (64-bit offsets, compression, 192 groups)
 * version 9 - HW 8 (1200 groups)
 */

#define CPTDUMP_VERSION_7                   7
#define CPTDUMP_VERSION_8                   8
#define CPTDUMP_VERSION_9                   9

/*
 * Compatibility version helpers.
 */
#define CPTDUMP_VERSION_OLDEST              CPTDUMP_VERSION_7
#define CPTDUMP_VERSION_COMPATIBLE_64BIT    CPTDUMP_VERSION_8
#define CPTDUMP_VERSION_COMPATIBLE_COMPRESS CPTDUMP_VERSION_8

/*
 * Always the max support version.
 */
#define CPTDUMP_VERSION                     CPTDUMP_VERSION_9

/*
 * Path defines.  XXX It would be nice to move these out and make dumper more
 * standalone. --Tommy
 *
 * Used only by lib/vmdbvmcfg, lib/undopoint, and vmx/checkpoint.
 */

#define CPTDIR          "."
#define CPTNAME         "VMSN"

#define MAX_LENGTH      64  // Maximum length of group and item names
#define MAX_CPTGROUPS 1200  // Max number of groups allowed in checkpoint file
                            // Each disk is a group, and we allow 1000 disks.
#define MAX_INDICES      2  // Max number of indeces allowed to index
#define MAX_VALBYTES     8  // Max size allowed in Item data

#define NO_INDEX (-1)

/*
 * The dumper handle and the group descriptor are exported as opaque types.
 */

typedef struct CptDumper      CptDumper;
typedef struct CptGroupDesc   CptGroupDesc;

typedef void * (*DumperOpenFunc)(CptDumper *dumper, const char *cptname,
                                 Bool saving, int mode,
                                 void *openData);
typedef Bool   (*DumperCloseFunc)(CptDumper *dumper);
typedef size_t (*DumperReadFunc)(CptDumper *dumper, void *ptr, size_t size);
typedef size_t (*DumperWriteFunc)(CptDumper *dumper, const void *ptr, size_t size);
typedef uint64 (*DumperSeekFunc)(CptDumper *dumper, uint64 offset);
typedef Bool   (*DumperTruncateFunc)(CptDumper *dumper, uint64 size);
typedef const char * (*DumperErrorFunc)(uintptr_t err);


typedef struct DumperErrorTag {
   int index;
} *DumperError;

EXTERN DumperError DUMPER_ERROR_SUCCESS;
EXTERN DumperError DUMPER_ERROR_NEED_KEY;
EXTERN DumperError DUMPER_ERROR_BAD_FORMAT;
EXTERN DumperError DUMPER_ERROR_IO_ERROR;
EXTERN DumperError DUMPER_ERROR_CRYPTO_ERROR;
EXTERN DumperError DUMPER_ERROR_UNKNOWN;
EXTERN DumperError DUMPER_ERROR_CANT_OPEN;
EXTERN DumperError DUMPER_ERROR_BAD_MAGIC;
EXTERN DumperError DUMPER_ERROR_NEWER_VERSION;

static INLINE Bool
Dumper_VersionIs64Bit(int version) // IN
{
   ASSERT(version >= CPTDUMP_VERSION_OLDEST &&
          version <= CPTDUMP_VERSION);
   return version >= CPTDUMP_VERSION_COMPATIBLE_64BIT;
}

static INLINE Bool
Dumper_VersionIsCompressible(int version)   // IN
{
   ASSERT(version >= CPTDUMP_VERSION_OLDEST &&
          version <= CPTDUMP_VERSION);
   return version >= CPTDUMP_VERSION_COMPATIBLE_COMPRESS;
}

EXTERN Bool DumperError_IsSuccess(DumperError error);    // IN
EXTERN const char *DumperError_ToString(DumperError error);    // IN

EXTERN CptDumper* Dumper_Allocate(DumperOpenFunc open, void *openData);
EXTERN void Dumper_Free(CptDumper*);

EXTERN Bool Dumper_BeginSave(CptDumper *dumper, unsigned int numgroups,
                             const char * pathname, int compressLevel,
                             int version);
EXTERN Bool Dumper_PartialSave(CptDumper *dumper, unsigned int numgroups);
EXTERN Bool Dumper_EndSave(CptDumper *dumper, unsigned int numgroups);
EXTERN Bool Dumper_BeginSaveGroup(CptDumper *dumper, const char *name);
EXTERN Bool Dumper_EndSaveGroup(CptDumper *dumper, const char *name);

EXTERN DumperError Dumper_BeginRestoreEx(CptDumper *dumper, const char *pathname,
                                         Bool writable, Bool allowPartial);
EXTERN DumperError Dumper_BeginRestore(CptDumper *dumper, const char *pathname,
                                       Bool writable);
EXTERN Bool Dumper_EndRestore(CptDumper *dumper, Bool updateHdr);
EXTERN Bool Dumper_BeginRestoreGroup(CptDumper *dumper, const char *name);
EXTERN void Dumper_EndRestoreGroup(CptDumper *dumper, const char *name);

EXTERN Bool Dumper_WriteItem(CptDumper *dumper, const char *name, int32 i1, int32 i2,
                             const void *val, uint32 nbytes);

EXTERN Bool Dumper_BeginWriteBlock(CptDumper *dumper, const char *name, int32 i1,
                                   int32 i2, const void *addr, uint64 nbytes,
                                   uint32 align_mask);
EXTERN uint32 Dumper_WriteBlock(CptDumper *dumper, const void *addr, uint32 bytes);
EXTERN Bool Dumper_SkipWriteBlock(CptDumper *dumper, uint64 bytes);
EXTERN Bool Dumper_EndWriteBlock(CptDumper *dumper);

EXTERN Bool Dumper_SkipBlock(CptDumper *dumper, const char *name, int32 i1, int32 i2,
                             const void *addr, uint32 nbytes, uint32 align_mask);
EXTERN Bool Dumper_ReadItem(CptDumper *dumper, const char *name, int32 i1, int32 i2,
                            void *val, uint32 nbytes);

EXTERN Bool Dumper_BeginReadBlock(CptDumper *dumper, const char *name, int32 i1,
                                  int32 i2, uint64 *nbytes, uint32 align_mask);
EXTERN uint32 Dumper_ReadBlock(CptDumper *dumper, void *addr, uint32 nbytes);
EXTERN Bool Dumper_SkipReadBlock(CptDumper *dumper, uint64 bytes);
EXTERN Bool Dumper_EndReadBlock(CptDumper *dumper);
EXTERN Bool Dumper_HasItem(CptDumper *dumper, const char *name, int32 i1, int32 i2);

EXTERN CptGroupDesc *Dumper_FindGroupDesc(CptDumper *dumper, const char *name);
EXTERN uint64 Dumper_GetGroupSize(CptGroupDesc *desc);

EXTERN uint64 Dumper_GetPosition(CptDumper *dumper);
EXTERN uint64 Dumper_SetPosition(CptDumper *dumper, uint64 offset);
EXTERN Bool Dumper_Truncate(CptDumper *dumper, uint64 size);
EXTERN Bool Dumper_IsVMFSFile(const CptDumper *dumper);
EXTERN Bool Dumper_IsMappable(const CptDumper *dumper);

EXTERN void Dumper_SetAuxFunctions(CptDumper           *dumper,
                                   DumperCloseFunc      close,
                                   DumperReadFunc       read,
                                   DumperWriteFunc      write,
                                   DumperSeekFunc       seek,
                                   DumperTruncateFunc   truncate,
                                   DumperErrorFunc      error);

EXTERN void *Dumper_GetHandle(const CptDumper *dumper);
EXTERN Bool Dumper_HasIOError(const CptDumper *dumper);
EXTERN void Dumper_SetIOError(CptDumper *dumper, uintptr_t err);
EXTERN const char *Dumper_GetErrorMsgString(CptDumper *dumper);

EXTERN int Dumper_Version(CptDumper *dumper);
EXTERN unsigned Dumper_VersionGroupLimit(int version);
EXTERN Bool Dumper_VersionCompat(Bool longOffsets, Bool compressable,
                                 unsigned numGroups, int *version);

EXTERN Bool Dumper_BeginRewriteBlock(CptDumper *dumper, const char *name, int32 i1,
                                     int32 i2, uint64 *nbytes, uint32 align_mask);
EXTERN uint32 Dumper_RewriteBlock(CptDumper *dumper, const void *addr, uint32 bytes);
EXTERN Bool Dumper_EndRewriteBlock(CptDumper *dumper);

EXTERN Bool Dumper_IsEncrypted(const char *pathName);

EXTERN void *
Dumper_DefaultFileOpen(CptDumper *dumper,
                       const char *pathName,
                       Bool saving,
                       int mode,
                       void *openData /* const CryptoKey* */);

#endif
