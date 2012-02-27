/* **************************************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **************************************************************************/

/*
 *  disklib_defs.h --
 *
 *      Definition of the types used by disklib.
 */


#ifndef __DISKLIB_DEFS_H__
#define __DISKLIB_DEFS_H__


#define SPARSE_MAGICNUMBER              0x564d444b /* 'V' 'M' 'D' 'K' */
#define SPARSE_VERSION_INITIAL          1
#define SPARSE_VERSION_SHRINK_REDO      2
#define SPARSE_VERSION_INCOMPAT_FLAGS   3
#define SPARSE_VERSION_CURRENT  SPARSE_VERSION_INCOMPAT_FLAGS

#define SPARSE_VERSION_HAS_SHRINK_REDO(x)       ((x) >= SPARSE_VERSION_SHRINK_REDO)
#define SPARSE_VERSION_HAS_INCOMPAT_FLAGS(x)    ((x) >= SPARSE_VERSION_INCOMPAT_FLAGS)

#define SPARSE_MIN_GRAINSIZE            8
#define SPARSE_MAX_EXTENTSIZE           0xffffffff /* 32 bit GTEs for now */

#define SPARSE_GTE_EMPTY                0x0  /* No grain reference */
#define SPARSE_GTE_ALL_ZERO             0x1  /* The grain is all zero */
#define SPARSE_GTE_MAX_SPECIAL_NUMBER   0x1  /* Any GTE <= this is a magic number and 
                                              * should pass all tests, no questions asked */

#define SPARSE_COMPAT_MAX_EXTENT_SIZE (2047 * ((1 << 20) / DISKLIB_SECTOR_SIZE))

#define SPARSE_GTE_IS_SPECIAL(x) (x <= SPARSE_GTE_MAX_SPECIAL_NUMBER)

/*
 * For extents with embedded LBA, if gdOffset is this, we have a second header at
 * the end of the file, which contains the real GD offset.
 */
#define SPARSE_GD_AT_END                CONST64U(0xFFFFFFFFFFFFFFFF)

/*
 * Used in SparseExtentHeader to detect when a file was corrupted by newline
 * conversion.
 */
#define SPARSE_SINGLE_NEWLINE_SEQUENCE        '\n'
#define SPARSE_DOUBLE_NEWLINE_SEQUENCE_CHAR1  '\r'
#define SPARSE_DOUBLE_NEWLINE_SEQUENCE_CHAR2  '\n'
#define SPARSE_NON_NEWLINE_CHAR               ' '

/*
 * Compatible flags.
 *
 * Bits 0...15 are "compatible" flags.  Disklib can safely open, read, and
 * write disks with unsupported or unknown compatible flags, although it will
 * warn about them.
 *
 * SPARSEFLAG_MAGIC_GTE is not really a compatible flag, but it was introduced
 * long before the "incompatible flags" were invented (see below).  If it is
 * set, then the sparse version must be at least SPARSE_VERSION_SHRINK_REDO
 * (see SparseUtil_CalculateVersionGivenFlags).
 */ 
#define SPARSEFLAG_COMPATIBLE_FLAGS             ((uint32) 0x0000ffff)
#define SPARSEFLAG_VALID_NEWLINE_DETECTOR       (1 << 0)
#define SPARSEFLAG_USE_REDUNDANT                (1 << 1)
#define SPARSEFLAG_MAGIC_GTE                    (1 << 2)

/*
 * Incompatible flags.
 *
 * Bits 16...31 are "incompatible" flags, which indicate incompatible changes
 * to the disk format.  Disklib will refuse to open disks with unsupported
 * incompatible flags.
 *
 * Support for incompatible flags starts with SPARSE_VERSION_INCOMPAT.  No
 * flags in the incompatible range were used prior to this version.
 */
#define SPARSEFLAG_INCOMPATIBLE_FLAGS           ((uint32) 0xffff0000)
#define SPARSEFLAG_COMPRESSED                   (1 << 16)
#define SPARSEFLAG_EMBEDDED_LBA                 (1 << 17)

/*
 * Supported flags.
 */
#define SPARSEFLAG_SUPPORTED_FLAGS     \
       (SPARSEFLAG_VALID_NEWLINE_DETECTOR | SPARSEFLAG_USE_REDUNDANT | \
        SPARSEFLAG_MAGIC_GTE | SPARSEFLAG_COMPRESSED | \
        SPARSEFLAG_EMBEDDED_LBA)
#define SPARSEFLAG_UNSUPPORTED_COMPAT_FLAGS \
        (SPARSEFLAG_COMPATIBLE_FLAGS & ~SPARSEFLAG_SUPPORTED_FLAGS)
#define SPARSEFLAG_UNSUPPORTED_INCOMPAT_FLAGS \
        (SPARSEFLAG_INCOMPATIBLE_FLAGS & ~SPARSEFLAG_SUPPORTED_FLAGS)

/*
 * Default flags.
 *
 * SPARSEFLAG_MAGIC_GTE is not included because it is only for child disks.
 * Setting MAGIC_GTE on a base disk will cause older disklib to assert-fail in
 * SparseExtentCopyShrink(), in fact.  MAGIC_GTE will be set when we shrink for
 * the first time.
 */
#define SPARSEFLAG_NEW_DISK_DEFAULTS SPARSEFLAG_VALID_NEWLINE_DETECTOR

/*
 * Sparse Header.
 */
#include "vmware_pack_begin.h"
typedef struct SparseExtentHeader {
   uint32       magicNumber;          
   uint32       version;          /* Extent version */
   uint32       flags;            /* Extent flags */
   SectorType   capacity;         /* The total capacity of the extent */
   SectorType   grainSize;        /* Granularity of extent */
   SectorType   descriptorOffset; /* Offset of embedded desc. (0 if not present) */
   SectorType   descriptorSize;   /* Size of embedded descriptor */
   uint32       numGTEsPerGT;     /* Number of entries per Grain Table */ 
   SectorType   rgdOffset;        /* Redundant grain directory offset */
   SectorType   gdOffset;         /* Grain directory offset */
   SectorType   overHead;         /* Amount of data consumed by the metaData */
   Bool         uncleanShutdown;  /* Was the disk shutdown cleanly */
   char         singleEndLineChar;/* Used to detect when a file was corrupted by newline conversion. */
   char         nonEndLineChar;
   char         doubleEndLineChar1;
   char         doubleEndLineChar2;
   uint16       compressAlgorithm;/* Valid only with SPARSEFLAG_COMPRESSED. */
   uint8        pad[433];
} 
#include "vmware_pack_end.h"
SparseExtentHeader;

/*
 * Header for grains in compressed sparse extents with embedded LBA
 */
typedef
#include "vmware_pack_begin.h"
struct SparseGrainLBAHeader {
   SectorType lba;     /* logical sector offset relative to beginning of extent */
   uint32     cmpSize; /* size of compressed data in grain (or 0 in metadata grains */
}
#include "vmware_pack_end.h"
SparseGrainLBAHeader;


#define LEGACY_GTES_PER_GT              512
#define LEGACY_GTES_PER_GT_VMFSSPARSE   4096

#define LEGACY_MAGIC           0x44574f43  // 'COWD'
#define LEGACY_MAGIC_OLD       0x434f5744  // 'DWOC'
#define LEGACY_ROOT            0x01
#define LEGACY_CHECKCAPABLE    0x02
#define LEGACY_INCONSISTENT    0x04
#define LEGACY_BIGDISK         0x08
#define LEGACY_VERSIONED       0x10

#define LEGACY_MAX_NAME_LEN    60
#define LEGACY_MAX_DESC_LEN    512
#define LEGACY_MAX_PARENT_FILELEN  1024
#define LEGACY_MAX_DRIVE_NAME_LEN  8

#define LEGACY_MIN_GRAN                 16
#define LEGACY_DEFAULT_GRAN             128
#define LEGACY_OLD_DEFAULT_GRAN         32
#define LEGACY_MAX_GRAN                 256
#define LEGACY_DEFAULT_ROOTOFF          4

#define LEGACY_MAX_REDOLOG_SIZE_IN_MB  2048
#define LEGACY_MIN_REDOLOG_SIZE_IN_MB  4
#define LEGACY_MIN_FREE_SPACE_IN_KB    4096

/* 
 * # disk sectors added when size of VMFSSPARSE file needs to be increased.
 * 16Mbytes
 */
#define LEGACY_SIZE_INCREMENT_VMFSSPARSE        32768
#define LEGACY_MAX_NUM_ROOT_ENTRIES             512

#define LEGACYSPARSE_COMPAT_VERSION          3
#define LEGACYSPARSE_COMPAT_VIRTUALHWVERSION 2
#define LEGACYSPARSE_COMPAT_TOOLSVERSION     0 /* TOOLS_VERSION_NONE */

typedef struct LegacySparseHeader {
   uint32         magicNumber;
   /* Legacy header versions:
    * 1: original (WS 1-2.0.x) cowdisk, limited in size to 2G
    * 2: big cowdisk (no size limit) (since GSX1.0 Linux)
    * 3: grainSize!=OLD_DEFAULT_GRAN (32) (new gran. default
    *    introduced in GSX Win/WS3), + gran.-related bug fixes
    */
   uint32         version;  
   uint32         flags;
   uint32         numSectors; /* Total sectors in virtual disk */
   uint32         grainSize;  /* # of sectors pointed to by each leaf entry*/
   uint32         rootOffset; /* Sector offset of start of root
                                 entries in COW file */
   uint32         numRootEntries;/* # of root entries to cover numSectors */
   uint32         freeSector;
   union {
      struct {
         uint32   cylinders;
         uint32   heads;
         uint32   sectors;
      } root;
      struct {
         char     parentFileName[LEGACY_MAX_PARENT_FILELEN];
         uint32   parentGeneration;
      } child;
   } u;
   uint32         generation;   /* Generation (modified on first write) */
   char           name[LEGACY_MAX_NAME_LEN];
   char           description[LEGACY_MAX_DESC_LEN];
   uint32         savedGeneration;  /* Generation when clean - added for 1.1*/
   char           driveType[LEGACY_MAX_DRIVE_NAME_LEN]; // added for 2.0

   /* Big CowDisk added fields */
   uint32 diskNum;
   uint32 numDisks;
   uint32 totalCylinders;
   uint32 totalHeads;
   uint32 totalSectors;
   uint32 totalCapacity;
   uint32 sequenceNumber;
   uint32 singleCOWDiskSize;
   /* End Big CowDisk added fields */

   /* virtualHW version of the VM that created the disk */
   uint32 virtualHWVersion; 
   /* 
    * version of the tools installed on this disk - or, more correctly, on the
    * disk that was booted in the same configuration with this disk... 
    */
   uint32 toolsVersion;       
   uint8  pad[360]; // padding
} LegacySparseHeader;


#endif /* __DISKLIB_DEFS_H__ */
