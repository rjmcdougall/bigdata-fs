/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * migrate_defs.h --
 *
 *	Common definitions and datastructures shared between the vmkernel,
 *	monitor, vmx, and hostd migration code.
 *
 */

#ifndef _MIGRATE_DEFS_H_
#define _MIGRATE_DEFS_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_VMKERNEL

#define INCLUDE_ALLOW_VMK_MODULE
#include "includeCheck.h"

#include "vm_basic_types.h"
#include "stateLoggerIP.h"

#ifdef _WIN32
#define _STRUCTATTR32_
#else
#include "vmk_basic_types.h"
#endif

#define MON_PRECOPY_NUM                 1024 
#define MON_PRECOPY_UPDATE_FREQ         2560 // 10MB in pages
#define MAX_MIG_DATA_IO_SIZE		16384
#define MIGRATE_MAX_MSG_DATA_LENGTH	32768
#define MIGRATE_MAX_THUMBPRINT_LEN	64
#define MIGRATE_MAX_FILE_LENGTH         2048 /* FS_MAX_PATH_NAME_LENGTH, but 
                                              * can't include fs_public.h here
                                              */
#define MIGRATE_DEFAULT_DISKOP_FILENAME_SUFFIX "-diskOp.tmp"

/*
 * Default maximum downtimes (in seconds).  These are hard timeouts that are
 * enforced by the VMkernel.  See bora/modules/vmkernel/migrate/vmotion.c for
 * more details.
 */

#define VMOTION_DEFAULT_MAX_DOWNTIME	100
#define FT_DEFAULT_MAX_DOWNTIME_DEBUG	30
#define FT_DEFAULT_MAX_DOWNTIME_RELEASE	8
#define FSR_DEFAULT_MAX_DOWNTIME	100

/*
 * Define our own version of VMK_ReturnStatus and Sched_GroupID.  We can't
 * include "return_status.h" and "sched_types.h" in this file because it pulls
 * in too much VMkernel stuff.
 */
typedef uint32 Migrate_VMKReturnStatus;
typedef uint32 Migrate_SchedGroupID;
typedef uint32 MigratePluginHandle;
typedef uint64 MigratePluginMigHandle;

#define MIGRATE_INVALID_PLUGIN_HANDLE  0

/*
 * When added a type here, please also add it to
 * bora/modules/vmkernel/migrate/migratemod_vsi.h to MigrateVsiType.
 */
typedef enum {
   MIGRATE_TYPE_INVALID = 0,
   MIGRATE_TYPE_VMOTION,
   MIGRATE_TYPE_FSR,
   MIGRATE_TYPE_FT,
   MIGRATE_TYPE_DISKSONLY, 
   MIGRATE_TYPE_MEMMIRROR, 
   MIGRATE_TYPE_MAX
} Migrate_Type;

typedef enum {
   MIGRATE_NOT_INITIALIZED,
   MIGRATE_OFF_REQUESTED,
   MIGRATE_ON_REQUESTED,
   MIGRATE_PRECOPY,
   MIGRATE_QUIESCE,
   MIGRATE_CPTXFER,
   MIGRATE_CPTLOAD,
   MIGRATE_PAGEIN,
   MIGRATE_COMPLETE,
   MIGRATE_FAILED
} Migrate_State;

typedef enum {
   MIGRATE_ADAPTERTYPE_SCSI,
   MIGRATE_ADAPTERTYPE_IDE,
   MIGRATE_ADAPTERTYPE_MAX
} Migrate_AdapterType;

typedef enum {
   MIGRATE_DISKTRANSFORM_NONE,
   MIGRATE_DISKTRANSFORM_FLAT,
   MIGRATE_DISKTRANSFORM_SPARSE,
   MIGRATE_DISKTRANSFORM_EZT,
   MIGRATE_DISKTRANSFORM_MAX
} Migrate_DiskTransform;

typedef enum {
   MIGRATE_REMOTE_FAULT_NORMAL,
   MIGRATE_REMOTE_FAULT_SWAP_SLOT
} MigrateRemoteFaultType;

/*
 * Error codes returned by vmx in migration. 
 */
typedef enum {
   MIGRATE_E_SUCCESS = 0,
   MIGRATE_E_PLATFORM_ERROR,
   MIGRATE_E_LINUX_ERROR,
   MIGRATE_E_VMK_ERROR,
   MIGRATE_E_TIMEOUT,
   MIGRATE_E_UNKNOWN,
   MIGRATE_E_STATE,
   MIGRATE_E_RESUME,
   MIGRATE_E_DMOTION,
   MIGRATE_E_FT_ERROR,
   MIGRATE_E_FSRNOTREADY,
   MIGRATE_E_CANCELED,
} Migrate_Status;

#define MIGRATE_HOSTLOG_STATES \
   _HL_STATE(NONE,                0,   "none")         \
   _HL_STATE(EMIGRATING,          1,   "emigrating")   \
   _HL_STATE(IMMIGRATING,         2,   "immigrating")  \
   _HL_STATE(SUCCESS,             3,   "success")      \
   _HL_STATE(FAILURE,             4,   "failure")

#define _HL_STATE(state, code, str) MIGRATE_HL_##state = code,
typedef enum {
   MIGRATE_HOSTLOG_STATES
   MIGRATE_HL_MAX,
} Migrate_HostLogState;
#undef _HL_STATE

/*
 * XXX hack.  Will clean up later. -Kit
 */
typedef union Migrate_PathUnion {
   char		*path;
   uint64	path64;
} Migrate_PathUnion;

typedef struct Migrate_UpdatePathSpec {
   Migrate_PathUnion srcPath;
   Migrate_PathUnion dstPath;
} _STRUCTATTR32_ Migrate_UpdatePathSpec;

typedef union Migrate_UpdatePathSpecUnion {
   Migrate_UpdatePathSpec *spec;
   uint64 spec64;
} Migrate_UpdatePathSpecUnion;

typedef struct Migrate_DiskSpec {
   Migrate_AdapterType adapterType;
   int		adapter;
   int		target;
   Migrate_PathUnion filename;
   Migrate_PathUnion parentDiskFilename;
   Bool         parentShared;
   Migrate_PathUnion rdmDevice;
   Migrate_DiskTransform transform;
} _STRUCTATTR32_ Migrate_DiskSpec;

/*
 * XXX hack.  Will clean up later. -Kit
 */
typedef union Migrate_DiskSpecUnion {
   Migrate_DiskSpec *disks;
   uint64 disks64;
} Migrate_DiskSpecUnion;

// Yet another hack.  Cleaner than passing UserVA64s everywhere, though...
struct Migrate_StreamIpSpec;

typedef union Migrate_StreamIpUnion {
   struct Migrate_StreamIpSpec *streamIps;
   uint64                      spec64;
} Migrate_StreamIpUnion;

#define FMT_IPLEN  sizeof("ffff:ffff:ffff:ffff:ffff:ffff:255.255.255.255")
typedef char Migrate_IpAddrStr[FMT_IPLEN];

/*
 * XXX hack.  Need to clean up
 */
typedef union Migrate_IpAddrUnion {
   uint32    _u_addr32;
   uint8     _u_addr8[16];
} Migrate_IpAddrUnion;

typedef struct Migrate_IpAddress {
   Migrate_IpAddrUnion u;
#define  mip4Addr u._u_addr32
#define  mip6Addr u._u_addr8
} _STRUCTATTR32_ Migrate_IpAddress;

typedef enum {
   MIGRATE_ANY = 0,
   MIGRATE_INET4 = 4,
   MIGRATE_INET6 = 6
} Migrate_IpFamily;

typedef struct Migrate_StreamIpSpec {
   Migrate_IpFamily  addrFamily;
   Migrate_IpAddress srcIpAddr;
   Migrate_IpAddress dstIpAddr;
} Migrate_StreamIpSpec;

typedef struct Migrate_Spec {
   Migrate_Type	type;

   uint64	timestamp;

   Migrate_IpFamily  addrFamily;
   Migrate_IpAddress srcIpAddr;
   Migrate_IpAddress dstIpAddr;
   Migrate_IpFamily  mgmtAddrFamily;
   Migrate_IpAddress srcMgmtIpAddr;
   Migrate_IpAddress dstMgmtIpAddr;

   World_ID	dstWorldID;

   uint32	maxDowntime;
   Bool		checksumMemory;
   Bool		resumeDuringPageIn;
   Bool         latencyAware;
   Bool		highPriority;
   Bool		unsharedSwap;

   Bool		encrypted;
   char		remoteThumbprint[MIGRATE_MAX_THUMBPRINT_LEN];

   // Only available when src/dst have different config files
   Migrate_PathUnion dstPath;
   Migrate_PathUnion dstFileName;

   char         diskOpFile[MIGRATE_MAX_FILE_LENGTH];

   Bool		syncConfigs;

   int32	memMinToTransfer;
   int32	cpuMinToTransfer;

   Migrate_StreamIpUnion streamIpU;
   int                   numStreamIps;

   int numSnapshotUpdates;
   Migrate_UpdatePathSpecUnion us;
   int numDiskUpdates;
   Migrate_UpdatePathSpecUnion ud;

   Migrate_DiskSpecUnion u;
   int		numDisks;
   uint32       sharedConfig;
   uint32       hardwareReconfig;

   StateLogger_IpFamily  ftAddrFamily;
   StateLogger_IpAddress srcLogIpAddr; // FT logging IP on source host
   StateLogger_IpAddress dstLogIpAddr; // FT logging IP on destination host
} _STRUCTATTR32_ Migrate_Spec;

typedef struct Migrate_VmxParams {
   UserVA64     userSwapFilePath;
   UserVA64     userHostSwapFilePath;
   UserVA64     userUniqSwapFilePath;
   UserVA64     userUniqHostSwapFilePath;
   Bool         keepSwapFile;
   uint32	cptCacheSize;
   int32        sdpsMinMBps;
} _STRUCTATTR32_ Migrate_VmxParams;

typedef struct Migrate_ThreadCpuStats {
   World_ID		worldID;
   uint64		readyUsec;
   uint64		usedUsec;
} _STRUCTATTR32_ Migrate_ThreadCpuStats;

typedef struct Migrate_GroupCpuStats {
   Migrate_SchedGroupID	groupID;
   uint64		usedUsec;
} _STRUCTATTR32_ Migrate_GroupCpuStats;

typedef struct Migrate_CpuStats {
   Migrate_GroupCpuStats  vmGroup;
   Migrate_ThreadCpuStats vmxMainThread;
   Migrate_ThreadCpuStats migSendThread;
   Migrate_ThreadCpuStats migRecvThread;
} _STRUCTATTR32_ Migrate_CpuStats;

typedef struct Migrate_VmkMsgRmtData {
   uint32               type;
   uint32               length;
   uint32               rpcId;
   uint32               flags;
   UserVA64             addr;
} Migrate_VmkMsgRmtData;

typedef enum {
   MIGRATE_VMKMSG_SET_SUCCESS_AND_POWEROFF_SRC,
   MIGRATE_VMKMSG_SET_SUCCESS_AND_RESUME_SRC,
   MIGRATE_VMKMSG_SET_FAILURE_AND_POWEROFF_SRC,
   MIGRATE_VMKMSG_SET_FAILURE_AND_RESUME_SRC,
   MIGRATE_VMKMSG_SET_MAX_DOWNTIME_FAILURE_AND_RESUME_SRC,
   MIGRATE_VMKMSG_SUSPEND_SRC,
   MIGRATE_VMKMSG_SET_SUCCESS_DST,
   MIGRATE_VMKMSG_SET_FAILURE_AND_POWEROFF_DST,
   MIGRATE_VMKMSG_REMOTE_DST_RESUMED,
   MIGRATE_VMKMSG_REMOTE_USER_MESSAGE,
   MIGRATE_VMKMSG_FEATURE_EXCHANGE_COMPLETE,
   MIGRATE_VMKMSG_PREGROW_SWAP_DST,
} Migrate_VmkMsg;

typedef enum {
   MIGRATE_VMMMSG_SET_PRECOPY_FAILURE_SRC,
   MIGRATE_VMMMSG_SUSPEND_SRC,
   MIGRATE_VMMMSG_UPDATE_SRC,
   MIGRATE_VMMMSG_SET_RESUME_FAILURE_AND_POWEROFF_DST,
   MIGRATE_VMMMSG_SET_SUCCESS_DST,
} Migrate_VmmMsg;

typedef struct Migrate_CallBlock{
   Migrate_VMKReturnStatus status;
   int32                   preCopyPhase;
   int32                   pagesSent;
   int32                   pagesTotal;
} Migrate_CallBlock;

typedef struct Migrate_ProgressResult {
   Migrate_State state;
   Migrate_VMKReturnStatus errorCode;
   int preCopyPhase;
   int64 pagesModified;
   int64 pagesXferred;
} _STRUCTATTR32_ Migrate_ProgressResult;

#endif
