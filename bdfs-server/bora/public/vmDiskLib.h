/************************************************************
 * Copyright 2004 VMware, Inc.  All rights reserved.
 *
 *  vmDiskLib.h  --
 *
 *   Public header file for vmDiskLib, a simplified wrapper around
 *   DiskLib which is externally distributable.
 *
 ************************************************************/

#ifndef _VMDISKLIB_H_
#define _VMDISKLIB_H_


#ifdef _WIN32
#include "pshpack4.h"           // 4-byte alignment
#endif

#include "vm_basic_types.h"

typedef uint64 VmDiskLibSectorType;
#define VMDISKLIB_SECTOR_SIZE 512

/*
 * VmDiskLibError is a 32 bit error code. The lower 8 bits represent error code category.
 * The upper 24 bit contain extended error info. 
 */

typedef uint32 VmDiskLibError;

/*
 * Type of error which has occurred, not containing extended information
 */
#define DISKLIBERRORS \
   /* Common errors */ \
   _DLE(SUCCESS,                 0, "The operation completed successfully")       \
   _DLE(INVAL,                   1, "One of the parameters supplied is invalid")  \
   _DLE(NOINIT,                  2, "The disk library has not been initialized")  \
   _DLE(ASYNC,                   3, "Operation completes asynchronously")         \
   _DLE(NOIO,                    4, "The called function requires the virtual "   \
                                    "disk to be opened for I/O")                  \
   _DLE(PARTIALCHAIN,            5, "The called function cannot be performed on " \
                                    "partial chains. Please open the parent "     \
                                    "virtual disk")                               \
   _DLE(RDONLY,                  6, "The function was called on a virtual disk "  \
                                    "opened read-only, but it requires write "    \
                                    "access to the virtual disk")                 \
   /* Underlying library errors--see also ZLIB below. */                          \
   _DLE(IOMGR,                   7, "XXX I/O Manager error should follow")        \
   _DLE(FILEIO,                  8, "XXX File Library error should follow")       \
   _DLE(SYSTEM,                  9, "XXX System error should follow")             \
   _DLE(CRYPTO,                 10, "XXX Crypto error should follow")             \
   _DLE(KEYSAFE,                11, "XXX Key safe error should follow")           \
   /* Specific API errors */                                                      \
   _DLE(TOOBIGFORFS,            12, "The destination file system does not "       \
                                    "support large files")                        \
   _DLE(NOSPACE,                13, "There is not enough space on the file "      \
                                    "system for the selected operation")          \
   _DLE(NEEDSREPAIR,            14, "The specified virtual disk needs repair")    \
   _DLE(INVALIDDISK,            15, "The file specified is not a virtual disk")   \
   _DLE(PERMISSIONS,            16, "You have requested access to an area of "    \
                                    "the virtual disk that is prohibited")        \
   _DLE(OUTOFRANGE,             17, "You have requested access to an area of "    \
                                    "the virtual disk that is out of bounds")     \
   _DLE(CID_MISMATCH,           18, "The parent virtual disk has been modified "  \
                                    "since the child was created")                \
   _DLE(CANTSHRINK,             19, "The specified virtual disk cannot be "       \
                                    "shrunk because it is not the parent disk")   \
   _DLE(INVALIDDEVICE,          20, "The specified device is not a valid "        \
                                    "physical disk device")                       \
   _DLE(PARTMISMATCH,           21, "The partition table on the physical disk "   \
                                    "has changed since the disk was created. "    \
                                    "Remove the physical disk from the virtual "  \
                                    "machine, then add it again")                 \
   _DLE(UNSUPPORTEDDISKVERSION, 22, "The version of the virtual disk is newer "   \
                                    "than the version supported by this program") \
   _DLE(OPENPARENT,             23, "The parent of this virtual disk could not "  \
                                    "be opened")                                  \
   _DLE(NOTSUPPORTED,           24, "The specified feature isn't supported by "   \
                                    "this version")                               \
   _DLE(FILENOTFOUND,           25, "The system cannot find the file specified")  \
   _DLE(NEEDKEY,                26, "One or more required keys were not "         \
                                    "provided")                                   \
   _DLE(NOKEYOVERRIDE,          27, "Won't create unencrypted child of encrypted "\
                                    "disk without explicit request")              \
   _DLE(NOTENCRYPTED,           28, "Not an encrypted disk")                      \
   _DLE(NOKEY,                  29, "No keys supplied for encrypting disk")       \
   _DLE(INVALIDPARTITIONTABLE,  30, "The partition table is invalid")             \
   _DLE(NOTNORMAL,              31, "Only sparse extents with embedded "          \
                                    "descriptors may be encrypted")               \
   _DLE(NOTENCDESC,             32, "Not an encrypted descriptor file")           \
   _DLE(CANCELLED,              33, "Operation was canceled")                    \
   _DLE(NBD,                    34, "XXX Network block device error should follow")\
   _DLE(NOTVMFS,                35, "File system isn't VMFS")                     \
   _DLE(BLKLST,                 36, "Block list server error should follow")      \
   _DLE(RAWTOOBIG,              37, "The physical disk is too big. The maximum "  \
                                    "size allowed is "                            \
                                    DISKLIB_RAWDISK_MAX_CAPACITY_TEXT)            \
   _DLE(FILENOPERMISSION,       38, "Insufficient permission to access file")     \
   _DLE(FILEEXISTS,             39, "The file already exists")                    \
   _DLE(TOOMANYOPENFILES,       40, "Reached the host's limit for open files")    \
   _DLE(TOOMANYREDO,            41, "Too many levels of redo logs")               \
   _DLE(RAWTOOSMALL,            42, "The physical disk is too small")             \
   _DLE(INVALIDCHAIN,           43, "Invalid disk chain: cannot mix ESX & hosted "\
                                    "style disks in the same chain")              \
   _DLE(THIRDPARTY,             44, "ThirdParty Image error description should"   \
                                    "follow")                                     \
   _DLE(NAMETOOLONG,            45, "Filename too long.")                         \
   _DLE(CMPRDONLY,              46, "Cannot open compressed disk for writing")    \
   _DLE(CANTCMP,                47, "Cannot compress this type of disk")          \
   _DLE(CMPUNSUP,               48, "Unsupported compression algorithm")          \
   _DLE(INVALIDMULTIWRITER,     49, "Thin/TBZ disks cannot be opened in "         \
                                    "multiwriter mode.")                          \
   _DLE(GENFILE,                50, "Generic Genfile error.")                     \
   _DLE(INVCHILDGEN,            51, "Parent generation disk has been modified.")  \
   _DLE(INVGENATTACH,           52, "Trying to open/attach invalid genlink chain.")\
   _DLE(INVGENCREATE,           53, "Unsupported number of genlinks in the chain.")\
   _DLE(INVGENCREATEOPENCHAIN,  54, "Genlinks can be only created by opening "    \
                                    "the complete chain")                         \
   _DLE(UPDATEGEN,              55, "Generation update error.")                   \
   _DLE(ZLIB,                   56, "XXX zlib error should follow")               \
   _DLE(UNSUPPORTEDFEATURE,     57, "The virtual disk requires a feature not "    \
                                    "supported by this program")                  \
   _DLE(NOPERMISSION,           58, "Insufficient permission to perform this "    \
                                    "operation.")                                 \
   _DLE(MARKEDASNODELETE,       59, "The disk is marked as non-deletable.")        \


#define VMDISKLIBERRORS \
   _DLE(NOMEMORY,              201, "Memory allocation error")                    \
   _DLE(INVALIDHANDLE,         202, "Invalid handle")                             \
   _DLE(BUFFERTOOSMALL,        203, "Buffer is too small")                        \
   _DLE(KEYNOTPRESENT,         204, "Key is not present")                         \
   _DLE(INVALIDCHARACTER,      205, "Path contains invalid character(s)")         \


#define _DLE(err, code, str) VMDISKLIBERR_##err,
typedef enum {
   DISKLIBERRORS
   VMDISKLIBERR_V2I = VMDISKLIBERR_THIRDPARTY,
   VMDISKLIBERR_FIRST = 200,
   VMDISKLIBERRORS
   VMDISKLIBERR_LAST 
} VmDiskLibErrorCategory;
#undef _DLE


/*
 * Geometry 
 */
typedef struct {
   uint32 cylinders;
   uint32 heads;
   uint32 sectors;
} VmDiskLibGeometry;

/*
 * Disk types
 */
typedef enum {
   VMDISKLIB_DISK_DEFAULT,            
   VMDISKLIB_DISK_MONOLITHIC_SPARSE,   // monolithic file, sparse
   VMDISKLIB_DISK_MONOLITHIC_FLAT,     // monolithic file, all space pre-allocated
   VMDISKLIB_DISK_UNKNOWN,             // unknown type
   
} VmDiskLibDiskType;

/*
 * Disk adapter types
 */
typedef enum {
   VMDISKLIB_ADAPTER_DEFAULT,             
   VMDISKLIB_ADAPTER_IDE,             // default when GuestOS==XP
   VMDISKLIB_ADAPTER_SCSI_BUSLOGIC,   // default when GuestOS==NT & 2000
   VMDISKLIB_ADAPTER_SCSI_LSILOGIC,   // used by GSX 3.1+ and ESX 2.0+ when GuestOS==W2003
   VMDISKLIB_ADAPTER_UNKNOWN
} VmDiskLibAdapterType;

/*
 * Virtual hardware version
 */
typedef enum {
   VMDISKLIB_HWVERSION_DEFAULT,             
   VMDISKLIB_HWVERSION_WORKSTATION_4,    // VMware Workstation 4.x and GSX Server 3.x
   VMDISKLIB_HWVERSION_WORKSTATION_5,    // VMware Workstation 5.x and Server 1.x
   VMDISKLIB_HWVERSION_ESX_31,           // VMware ESX Server 3.5
   VMDISKLIB_HWVERSION_WORKSTATION_6,    // VMware Workstation 6.x
   VMDISKLIB_HWVERSION_7,                // hardware version 7
} VmDiskLibHwVersion;

/*
 * Protocol types for remote disks
 */
typedef enum {
   VMDISKLIB_PROTOCOL_DEFAULT,             
   VMDISKLIB_PROTOCOL_NBD_LEGACY,   // NBD server, no authentication
   VMDISKLIB_PROTOCOL_NBD_AUTHD,    // NBD/NFC server via AUTHD, authentication req. 
} VmDiskLibProtocol;

typedef struct
{
   VmDiskLibProtocol protocol;        // IN
   const wchar_t *host;               // IN optional
   const wchar_t *username;           // IN optional
   const wchar_t *password;           // IN optional
   uint32 port;                       // IN optional
} VmDiskLibConnectParams;

/*
 * Disk information
 */
typedef struct {
   VmDiskLibGeometry biosGeo;        // BIOS geometry for booting and partitioning
   VmDiskLibGeometry physGeo;        // physical geometry
   VmDiskLibSectorType capacity;     // total capacity in sectors
   VmDiskLibAdapterType adapterType; // adapter type
   int numLinks;                     // number of links (i.e. base disk + redo logs)
} VmDiskLibDiskInfo;

typedef void *VmDiskLibHandle;

/*
 * Flags
 */
#define VMDISKLIB_FLAG_OPEN_UNBUFFERED  0x00000001 // disable host disk caching
#define VMDISKLIB_FLAG_OPEN_SINGLE_LINK 0x00000002 // don't open parent disk(s)


/*
 * Create a local virtual disk file
 */
Bool 
VmDiskLib_Create(const wchar_t *path,               // IN
                 uint32 flags,                      // IN
                 VmDiskLibDiskType diskType,        // IN
                 VmDiskLibAdapterType adapterType,  // IN
                 VmDiskLibHwVersion hwVersion,      // IN
                 VmDiskLibSectorType capacity);     // IN sectors

/*
 * Create a redo log from a parent disk
 */
Bool 
VmDiskLib_CreateChild(const wchar_t *parentPath,         // IN
                      const wchar_t *childPath,          // IN
                      uint32 flags,                      // IN
                      VmDiskLibDiskType diskType);       // IN

/*
 * Open a local or remote virtual disk
 */
Bool 
VmDiskLib_Open(const wchar_t *path,                // IN
               uint32 flags,                       // IN
               VmDiskLibConnectParams *connParams, // IN optional
               VmDiskLibHandle *handle);           // OUT            

/*
 * Open a local or remote virtual disk
 */
Bool 
VmDiskLib_GetInfo(VmDiskLibHandle handle,    // IN
                  VmDiskLibDiskInfo *info);  // OUT            

/*
 * Close a disk
 */
Bool 
VmDiskLib_Close(VmDiskLibHandle handle);

/*
 * Synchronously read a sector range
 */
Bool 
VmDiskLib_Read(VmDiskLibHandle handle,             // IN
               VmDiskLibSectorType sectOffset,     // IN
               uint32 numSects,                    // IN
               char *buf);                         // IN
               
/*
 * Synchronously write a sector range
 */
Bool 
VmDiskLib_Write(VmDiskLibHandle handle,             // IN
                VmDiskLibSectorType sectOffset,     // IN
                uint32 numSects,                    // IN
                char *buf);                         // IN
               
/*
 * Get (english) description for last error.
 * Only valid if last function returned error status.
 */
void
VmDiskLib_GetLastErrorDescription(wchar_t *buf,        // OUT
                                  int numChars,        // IN
                                  int *requiredChars); // OUT optional

/*
 * Get the value of a metadata entry corresponding to the supplied key.
 *
 * If the entry does not exist, *requiredChars is set to zero, and
 * the function returns FALSE.
 *
 * If the entry exists but the the supplied buffer is too small, 
 * *requiredChars is non-zero (includes NULL character), and the
 * function returns FALSE.
 *
 */
Bool
VmDiskLib_ReadMetadata(VmDiskLibHandle handle, // IN
                       wchar_t *key,           // IN
                       wchar_t *val,           // OUT optional
                       int maxChars,           // IN
                       int *requiredChars);    // OUT optional

/*
 * Create or modify a metadata table entry.
 */
Bool
VmDiskLib_WriteMetadata(VmDiskLibHandle handle, // IN
                        wchar_t *key,           // IN
                        wchar_t *val);          // IN

/*
 * Enumerates the list of keys in the metadata table as a succession
 * of null-terminated strings, followed by an additional NULL character.
 */
Bool
VmDiskLib_GetMetadataKeys(VmDiskLibHandle h,     // IN
                          wchar_t *keys,         // OUT
                          int maxChars,          // IN
                          int *requiredChars);   // OUT includes double NULL

/*
 * Get an enumerated error code.
 * Only valid if last function returned error status.
 */
VmDiskLibError
VmDiskLib_GetLastError(); 

/*
 * Get an error type (basic type without extended error info).
 */
VmDiskLibErrorCategory 
VmDiskLib_GetErrorCategory(VmDiskLibError err);

#ifdef _WIN32
#include "poppack.h"   // restore previous alignment
#endif

#endif

