/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/**
 * \file  vmsafe_defs.h
 * \brief Constants and types used for VM CPU and memory inspection.
 */

#ifndef _VMSAFE_DEFS_H_
#define _VMSAFE_DEFS_H_

#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMMON
#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_DISTRIBUTE
#include "includeCheck.h"

#include "vm_basic_types.h"

/**
 * \defgroup vmsafe_constants  Constants and definitions
 * @{ 
 */

/** Size of VM UUID in binary format in bytes. */
#define VMSAFE_UUID_SIZE                16

/** Maximum size of VM UUID in text format in bytes. */
#define VMSAFE_UUID_STRING_SIZE         48

/** Maximum number of VCPUs on each VM. */
#define VMSAFE_MAX_VCPUS                32

/** Number of bits used as page offsets. */
#define VMSAFE_PAGE_SHIFT               12

/** Page size in bytes. */
#define VMSAFE_PAGE_SIZE                (1 << VMSAFE_PAGE_SHIFT)

/** Mask value for page offsets. */
#define VMSAFE_PAGE_MASK                (VMSAFE_PAGE_SIZE - 1)

/** Macro that returns page offset. */
#define VMSAFE_PAGE_OFFSET(x)           ((uintptr_t)(x) & VMSAFE_PAGE_MASK)

/** Macro that returns page base address. */
#define VMSAFE_PAGE_BASE(x)             ((x) & ~VMSAFE_PAGE_MASK)

/** Size in bytes of execution coverage map for a page. */
#define VMSAFE_EXEC_MAP_SIZE            (VMSAFE_PAGE_SIZE >> 3)

/** Byte index of the specified page offset in an execution coverage map. */
#define VMSAFE_EXEC_MAP_BYTE_POS(offset)    ((offset) >> 3)

/** Bit mask for the specified page offset in an execution coverage map. */
#define VMSAFE_EXEC_MAP_BIT_MASK(offset)    (1 << ((offset) & 0xf))

/** Intel 32-bit CPU mode. */
#define VMSAFE_CPU_ARCH_X86             0

/** Intel x86-64 64-bit CPU mode. */
#define VMSAFE_CPU_ARCH_X64             1

/** Unknown CPU manufacturer. */
#define VMSAFE_CPU_MANUFACTURER_UNKNOWN 0

/** CPU manufactured by Intel. */
#define VMSAFE_CPU_MANUFACTURER_INTEL   1

/** CPU manufactured by AMD. */
#define VMSAFE_CPU_MANUFACTURER_AMD     2

/** CPU feature bit indicating long mode support. */
#define VMSAFE_CPUFEATURE_LONGMODE      0x00000004

/** CPU feature bit indicating SYSENTER/SYSEXIT support. */
#define VMSAFE_CPUFEATURE_SEP           0x00000008

/** CPU feature bit indicating local APIC enabled. */
#define VMSAFE_CPUFEATURE_LOCAL_APIC    0x00000010

/** CPU feature bit indicating support of Non-eXecute or Execute-Disable. */
#define VMSAFE_CPUFEATURE_NX            0x00000020

/** CPU feature bit indicating support of 32-bit SYSCALL/SYSRET. */
#define VMSAFE_CPUFEATURE_SYSC32        0x10000000

/** Maximum length of VM display name in bytes. */
#define VMSAFE_DISPLAY_NAME_MAXLEN      64

/** Maximum length of VM guest OS name in bytes. */
#define VMSAFE_GUESTOS_NAME_MAXLEN      64

/** Read access to physical memory. */
#define VMSAFE_PHYSMEM_ACCESS_READ      (1ul << 0)

/** Write access to physical memory. */
#define VMSAFE_PHYSMEM_ACCESS_WRITE     (1ul << 1)

/** Execute access to physical memory. */
#define VMSAFE_PHYSMEM_ACCESS_EXEC      (1ul << 2)

/** Mask value for physical memory access modes. */
#define VMSAFE_PHYSMEM_ACCESS_MASK      (VMSAFE_PHYSMEM_ACCESS_READ  |     \
                                         VMSAFE_PHYSMEM_ACCESS_WRITE |     \
                                         VMSAFE_PHYSMEM_ACCESS_EXEC)

/** Direction value indicating XSA reads from VM physical memory. */
#define VMSAFE_PHYSMEM_COPY_TO_XSA      0

/** Direction value indicating XSA writes into VM physical memory. */
#define VMSAFE_PHYSMEM_COPY_FROM_XSA    1

/** @} */


/**
 * \defgroup vmsafe_types  Type definitions
 * @{
 */

/** Type to use for physical addresses. */
typedef uint64 VMsafePhysicalAddress;

/** Type to use for linear addresses. */
typedef uint64 VMsafeLinearAddress;

/** Type to use for virtual addresses. */
typedef uint64 VMsafeVirtualAddress;

/** Type to use for register values. */
typedef uint64 VMsafeRegisterValue;

/** Type to use for CPU identifiers. */
typedef uint32 VMsafeCpuId;

/** Type to use for page numbers. */
typedef uint64 VMsafePageNum;

/** Type to use for physical page numbers. */
typedef uint64 VMsafePhysicalPageNum;

/** Type to use for linear page numbers. */
typedef uint64 VMsafeLinearPageNum;

/** Type to use for virtual page numbers. */
typedef uint64 VMsafeVirtualPageNum;

/** Type to use for page count. */
typedef uint64 VMsafePageCount;

/**
 * One of VMSAFE_PHYSMEM_ACCESS_READ, VMSAFE_PHYSMEM_ACCESS_WRITE,
 * or VMSAFE_PHYSMEM_ACCESS_EXEC.
 */
typedef uint8 VMsafePageAccessType;

/**
 * Any combination of VMSAFE_PHYSMEM_ACCESS_READ, VMSAFE_PHYSMEM_ACCESS_WRITE,
 * or VMSAFE_PHYSMEM_ACCESS_EXEC.
 */ 
typedef uint8 VMsafePageAccessMask;

/** Macro to convert linear address to linear page number. */
#define VMsafe_LA_2_LPN(_la)    ((_la) >> VMSAFE_PAGE_SHIFT)

/** Macro to convert linear page number to linear address. */
#define VMsafe_LPN_2_LA(_lpn)   ((_lpn) << VMSAFE_PAGE_SHIFT)

/** Macro to convert physical address to physical page number. */
#define VMsafe_PA_2_PPN(_pa)    ((_pa) >> VMSAFE_PAGE_SHIFT)

/** Macro to convert physical page number to physical address. */
#define VMsafe_PPN_2_PA(_ppn)   \
   ((VMsafePhysicalAddress)(_ppn) << VMSAFE_PAGE_SHIFT)

/** @} */

/** 
 ***********************************************************************
 *
 * \ingroup vmsafe_types
 * \brief   Names for general and control registers.
 *
 ***********************************************************************
 */
typedef enum VMsafeRegisterName {
   /* Version 1.0 */
   VMSAFE_REG_RIP,      /**< */
   VMSAFE_REG_RFLAGS,   /**< */
   VMSAFE_REG_RAX,      /**< */
   VMSAFE_REG_RCX,      /**< */
   VMSAFE_REG_RDX,      /**< */
   VMSAFE_REG_RBX,      /**< */
   VMSAFE_REG_RSP,      /**< */
   VMSAFE_REG_RBP,      /**< */
   VMSAFE_REG_RSI,      /**< */
   VMSAFE_REG_RDI,      /**< */
   VMSAFE_REG_EIP    = VMSAFE_REG_RIP,    /**< */
   VMSAFE_REG_EFLAGS = VMSAFE_REG_RFLAGS, /**< */
   VMSAFE_REG_EAX    = VMSAFE_REG_RAX,    /**< */
   VMSAFE_REG_ECX    = VMSAFE_REG_RCX,    /**< */
   VMSAFE_REG_EDX    = VMSAFE_REG_RDX,    /**< */
   VMSAFE_REG_EBX    = VMSAFE_REG_RBX,    /**< */
   VMSAFE_REG_ESP    = VMSAFE_REG_RSP,    /**< */
   VMSAFE_REG_EBP    = VMSAFE_REG_RBP,    /**< */
   VMSAFE_REG_ESI    = VMSAFE_REG_RSI,    /**< */
   VMSAFE_REG_EDI    = VMSAFE_REG_RDI,    /**< */
   VMSAFE_REG_R8,       /**< */
   VMSAFE_REG_R9,       /**< */
   VMSAFE_REG_R10,      /**< */
   VMSAFE_REG_R11,      /**< */
   VMSAFE_REG_R12,      /**< */
   VMSAFE_REG_R13,      /**< */
   VMSAFE_REG_R14,      /**< */
   VMSAFE_REG_R15,      /**< */
   VMSAFE_REG_CR0,      /**< */
   VMSAFE_REG_CR2,      /**< */
   VMSAFE_REG_CR3,      /**< */
   VMSAFE_REG_CR4,      /**< */
   VMSAFE_REG_CR8,      /**< */
   VMSAFE_REG_MSR_EFER, /**< */
   /* Version 1.1 */
   VMSAFE_REG_FS_BASE,        /**< */
   VMSAFE_REG_GS_BASE,        /**< */
   VMSAFE_REG_KERNEL_GS_BASE, /**< */
   VMSAFE_REG_STAR,           /**< */
   VMSAFE_REG_LSTAR,          /**< */
   VMSAFE_REG_CSTAR,          /**< */
   VMSAFE_REG_SFMASK,         /**< */
   VMSAFE_REG_SYSENTER_RSP,   /**< */
   VMSAFE_REG_SYSENTER_RIP,   /**< */
   VMSAFE_REG_SYSENTER_CS,    /**< */

   VMSAFE_NUM_REGS            /**< */
} VMsafeRegisterName;


/** 
 ***********************************************************************
 *
 * \ingroup vmsafe_types
 * \brief   Names for segment registers.
 *
 ***********************************************************************
 */
typedef enum VMsafeSegmentName {
   VMSAFE_SEG_ES,       /**< */
   VMSAFE_SEG_CS,       /**< */
   VMSAFE_SEG_SS,       /**< */
   VMSAFE_SEG_DS,       /**< */
   VMSAFE_SEG_FS,       /**< */
   VMSAFE_SEG_GS,       /**< */
   VMSAFE_SEG_LDTR,     /**< */
   VMSAFE_SEG_TR,       /**< */

   VMSAFE_NUM_SEGS      /**< */
} VMsafeSegmentName;


/** 
 ***********************************************************************
 *
 * \ingroup vmsafe_types
 * \brief   Status for VMsafe operations.
 *
 ***********************************************************************
 */
typedef enum VMsafeStatus {
   /* Version 1.0 */
   VMSAFE_SUCCESS                                  = 0,  /**< */
   VMSAFE_ERROR_GENERIC                            = -1, /**< */
   VMSAFE_ERROR_VM_DISCONNECTED                    = -2, /**< */
   VMSAFE_ERROR_CALLBACK_NOT_SET                   = -3, /**< */
   VMSAFE_ERROR_INVALID_CALLBACK                   = -4, /**< */
   VMSAFE_ERROR_INVALID_PAGE_ACCESS_TYPE           = -5, /**< */
   VMSAFE_ERROR_INVALID_PAGE_ACCESS_MASK           = -6, /**< */
   VMSAFE_ERROR_INVALID_CPU_ID                     = -7, /**< */
   VMSAFE_ERROR_CALLBACK_ALREADY_SET               = -8, /**< */
   VMSAFE_ERROR_INVALID_PHYSICAL_ADDRESS           = -9, /**< */
   VMSAFE_ERROR_ADDR_NOT_PAGE_ALIGNED              = -10, /**< */
   VMSAFE_ERROR_INVALID_ADDR_RANGE                 = -11, /**< */
   VMSAFE_ERROR_INVALID_REGISTER_NAME              = -12, /**< */
   VMSAFE_ERROR_INVALID_SEGMENT_NAME               = -13, /**< */
   VMSAFE_ERROR_INVALID_PAGE_COPY_DIR              = -14, /**< */
   VMSAFE_ERROR_BUSY                               = -15, /**< */
   VMSAFE_ERROR_INTERNAL_ERROR                     = -16, /**< */
   VMSAFE_ERROR_CPU_NOT_READY                      = -17, /**< */
   VMSAFE_ERROR_CPU_RUNNING                        = -18, /**< */
   VMSAFE_ERROR_NOT_PERMITTED                      = -19, /**< */
   VMSAFE_ERROR_TRY_AGAIN                          = -20, /**< */
   VMSAFE_ERROR_UNSUPPORTED_VMX_VERSION            = -21, /**< */
   VMSAFE_ERROR_VM_IMMUTABLE                       = -22, /**< */
   VMSAFE_ERROR_VM_REPLAYING                       = -23, /**< */
   VMSAFE_ERROR_IMMUTABLE_REGISTER                 = -24, /**< */
   VMSAFE_ERROR_IMMUTABLE_SEGMENT                  = -25, /**< */
   /* Version 1.1 */
   VMSAFE_ERROR_NOT_SUPPORTED                      = -26, /**< */
   VMSAFE_ERROR_SIZE_TOO_SMALL                     = -27, /**< */
   VMSAFE_ERROR_SIZE_TOO_LARGE                     = -28, /**< */
   VMSAFE_ERROR_INVALID_ARG                        = -29, /**< */
   VMSAFE_ERROR_UNMAPPED_LINEAR_ADDRESS            = -30, /**< */
   VMSAFE_ERROR_NOT_FOUND                          = -31, /**< */
   VMSAFE_ERROR_INACCESSIBLE_PHYSICAL_ADDRESS      = -32, /**< */
} VMsafeStatus;


/** 
 ***********************************************************************
 *
 * \ingroup vmsafe_types
 * \brief   Storage type for address translations.
 *
 ***********************************************************************
 */
typedef
#include "vmware_pack_begin.h"
struct VMsafeAddressTranslation {
   VMsafeRegisterValue   cr3;      /**< \brief CR3 to use for translation. */
   VMsafeLinearAddress   lAddr;    /**< \brief Linear address to translate. */
   VMsafePhysicalAddress pAddr;    /**< \brief Translated physical address. */
   uint64                pteFlags; /**< \brief PTE flags. */
   int16                 status;   /**< \brief Translation operation status.
                                        @sa VMsafeStatus */
}
#include "vmware_pack_end.h"
VMsafeAddressTranslation;


/** 
 ***********************************************************************
 *
 * \ingroup vmsafe_types
 * \brief   Storage type for per-VM info.
 *
 ***********************************************************************
 */
typedef
#include "vmware_pack_begin.h"
struct VMsafeVmInfo {
   uint8   cpuManufacturer;  /**< \brief one of
                              *   VMSAFE_CPU_MANUFACTURER_UNKNOWN, 
                              *   VMSAFE_CPU_MANUFACTURER_INTEL, or
                              *   VMSAFE_CPU_MANUFACTURER_AMD.
                              */
   uint32  cpuFeatures;      /**< \brief Combination of 
                              *   VMSAFE_CPUFEATURE_LONGMODE,
                              *   VMSAFE_CPUFEATURE_SEP,
                              *   VMSAFE_CPUFEATURE_LOCAL_APIC,
                              *   VMSAFE_CPUFEATURE_NX,
                              *   VMSAFE_CPUFEATURE_SYSC32
                              */
   uint32  numCPUs;          /**< \brief Number of VCPUs in VM. */
   uint32  mhzEstimate;      /**< \brief Processor clock speed in MHz. */
   uint32  memSizeInMBs;     /**< \brief Size of RAM in MBs. */
   uint32  pageSize;         /**< \brief Size of each page in bytes. */
   uint64  _reserved[4];     /**< \brief Reserved. */
   /** \brief Display name of VM. */
   char    displayName[VMSAFE_DISPLAY_NAME_MAXLEN];
   /** \brief Guest OS name of VM. */
   char    guestOSName[VMSAFE_GUESTOS_NAME_MAXLEN];
   /** \brief 128-bit SMBIOS UUID of VM represented in binary format. */
   uint8   uuid[VMSAFE_UUID_SIZE];
}
#include "vmware_pack_end.h"
VMsafeVmInfo;


/** 
 * \ingroup vmsafe_types
 * \brief   Type to use for descriptor table selectors.
 */
typedef uint16 VMsafeSelector;

/** 
 ***********************************************************************
 *
 * \ingroup vmsafe_types
 * \brief   Storage type for GDT/IDT register.
 *
 ***********************************************************************
 */
typedef
#include "vmware_pack_begin.h"
struct VMsafeDTR {
   uint16 limit;  /**< \brief Descriptor table limit in bytes. */
   uint64 offset; /**< \brief Descriptor table linear base address. */
}
#include "vmware_pack_end.h"
VMsafeDTR;

/** 
 ***********************************************************************
 *
 * \ingroup vmsafe_types
 * \brief   Storage type for segment state.
 *
 ***********************************************************************
 */
typedef
#include "vmware_pack_begin.h"
struct VMsafeSegmentState {
   VMsafeSelector sel;     /**< \brief Segment selector. */
   uint32         attrib;  /**< \brief Segment attributes. */
   uint32         limit;   /**< \brief Segment limit. */
   uint64         base;    /**< \brief Segment linear base address. */
}
#include "vmware_pack_end.h"
VMsafeSegmentState;

#endif  // _VMSAFE_DEFS_H_

