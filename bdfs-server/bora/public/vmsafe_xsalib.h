/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved.  -- VMware Confidential
 * **********************************************************/

/**
 * \file  vmsafe_xsalib.h
 * \brief Function declarations for VM CPU and memory inspection.
 */

#ifndef _VMSAFE_XSALIB_H_
#define _VMSAFE_XSALIB_H_

#ifdef __cplusplus
extern "C" {
#endif

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_DISTRIBUTE
#include "includeCheck.h"

#include <stdarg.h>
#include "vmsafe_defs.h"

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_types
 * \brief   Opaque, internal representation of a VM.
 *
 ***********************************************************************
 */
typedef struct VMsafeVm VMsafeVm;


/**
 ***********************************************************************
 *
 * \ingroup vmsafe_types
 * \brief   The type used for user-defined logging functions.
 *
 ***********************************************************************
 */
typedef void (*VMsafeGenericLogFunc)(const char *fmt, va_list args);


/**
 * \defgroup vmsafe_callback_types  Event trigger callback types
 * \ingroup  vmsafe_types
 */

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_callback_types
 * \brief   Callback type for CPU Start trigger.
 *
 * \sa VMsafe_SetCpuStartCallback
 *
 * \param[in] vm      The VM
 * \param[in] cbData  Data associated with the callback
 *
 ***********************************************************************
 */
typedef void (*VMsafeCpuStartCallback)(VMsafeVm *vm,      // IN
                                       void     *cbData); // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_callback_types
 * \brief   Callback type for Power Off trigger.
 *
 * \sa VMsafe_SetPowerOffCallback
 *
 * \param[in] vm      The VM
 * \param[in] cbData  Data associated with the callback
 *
 ***********************************************************************
 */
typedef void (*VMsafePowerOffCallback)(VMsafeVm *vm,      // IN
                                       void     *cbData); // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_callback_types
 * \brief   Callback type for Page Access triggers.
 *
 * \sa VMsafe_SetPageAccessCallback
 *
 * \param[in] vm          The VM
 * \param[in] cpu         VCPU ID which caused the trigger
 * \param[in] cbData      Data associated with the callback
 * \param[in] accessType  Type of access that caused the trigger
 * \param[in] addr        Address of the triggered page 
 * \param[in] length      How many bytes are accessed
 *
 ***********************************************************************
 */
typedef void
(*VMsafePageAccessCallback)(VMsafeVm              *vm,         // IN
                            VMsafeCpuId           cpu,         // IN
                            void                  *cbData,     // IN
                            VMsafePageAccessType  accessType,  // IN
                            VMsafePhysicalAddress addr,        // IN
                            uint32                length);     // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_callback_types
 * \brief   Callback type for Periodic Timer trigger.
 *
 * \sa VMsafe_SetPeriodicTimerCallback
 *
 * \param[in] vm      The VM
 * \param[in] cpu     VCPU ID on which the timer is triggerd.
 * \param[in] cbData  Data associated with the callback
 *
 ***********************************************************************
 */
typedef void (*VMsafePeriodicTimerCallback)(VMsafeVm    *vm,      // IN
                                            VMsafeCpuId cpu,      // IN
                                            void        *cbData); // IN


/**
 * \defgroup vmsafe_xsa_functions  VMsafe CPU/Mem API functions
 *
 * \defgroup vmsafe_initialization  Initialization
 * \ingroup  vmsafe_xsa_functions
 *
 * \defgroup vmsafe_vm_lifecyle  Virtual machine lifecycle
 * \ingroup  vmsafe_xsa_functions
 *
 * \defgroup vmsafe_vm_data  Virtual machine-specific data
 * \ingroup  vmsafe_xsa_functions
 *
 * \defgroup vmsafe_callback_setup  Event trigger callback setup
 * \ingroup  vmsafe_xsa_functions
 *
 * \defgroup vmsafe_trigger_setup  Event trigger manipulation
 * \ingroup  vmsafe_xsa_functions
 *
 * \defgroup vmsafe_cpu_inspection  CPU state inspection
 * \ingroup  vmsafe_xsa_functions
 *
 * \defgroup vmsafe_mem_inspection  Memory state inspection
 * \ingroup  vmsafe_xsa_functions
 */


/**
 ***********************************************************************
 * \ingroup vmsafe_types
 * \brief   The type used for the library initialization options.
 *
 * \sa VMsafe_InitEx
 *
 * \since  Version 1.1.
 *
 ***********************************************************************
 */
typedef struct VMsafeInitOptions {
   uint32               flags;    /**< Must be zero. */
   VMsafeGenericLogFunc log;      /**< User-defined log function. */
   VMsafeGenericLogFunc warn;     /**< User-defined warning function. */
   VMsafeGenericLogFunc panic;    /**< User-defined panic function. */
} VMsafeInitOptions;


/**
 ***********************************************************************
 * \ingroup vmsafe_initialization
 * \brief   Initializes the library and starts listening on the specified
 *          security agent address.
 *
 *    The security agent address is specified as a string in the form of
 *    "ip:port".
 *
 *    Protected virtual machines need to have the following configuration
 *    options set to point at the security agent:
 *    \code
 *         vmsafe.enable = "TRUE"
 *         vmsafe.agentAddress = <ip>
 *         vmsafe.agentPort = <port>
 *    \endcode
 *
 * \param[in] apiVersionMajor  The highest API version (major) that the caller
 *                             can use.
 * \param[in] apiVersionMinor  The highest API version (minor) that the caller
 *                             can use.
 * \param[in] agentName        The security agent service address specified
 *                             in the form of "ip:port".
 * \param[in] options          The pointer to a \ref VMsafeInitOptions
 *                             structure, which contains additional options
 *                             used for initialization.  Can be NULL.
 *
 * \retval VMSAFE_SUCCESS               The library is ready to use.
 * \retval VMSAFE_ERROR_NOT_SUPPORTED   The requested API version is not
 *                                      supported.
 * \retval VMSAFE_ERROR_INVALID_ARG     One or more arguments have an invalid
 *                                      value.
 * \retval VMSAFE_ERROR_INTERNAL_ERROR  The library failed to initialize.
 *
 * \since  Version 1.1.
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_InitEx(uint32                  apiVersionMajor,  // IN
              uint32                  apiVersionMinor,  // IN
              const char              *agentName,       // IN
              const VMsafeInitOptions *options);        // IN OPTIONAL


/**
 ***********************************************************************
 *
 * \ingroup vmsafe_initialization
 * \brief   Initializes the library and starts listening on the specified
 *          security agent address.
 *
 *    The security agent address is specified as a string in the form of
 *    "ip:port".
 *
 *    Protected virtual machines need to have the following configuration
 *    options set to point at the security agent:
 *    \code
 *         vmsafe.enable = "TRUE"
 *         vmsafe.agentAddress = <ip>
 *         vmsafe.agentPort = <port>
 *    \endcode
 *
 * \param[in] agentName  The security agent service address specified
 *                       in the form of "ip:port".
 *
 * \retval VMSAFE_SUCCESS               The library is ready to use.
 * \retval VMSAFE_ERROR_INTERNAL_ERROR  The library failed to initialize.
 *
 * \deprecated Use \ref VMsafe_InitEx instead.
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_Init(const char *agentName); // IN


/**
 ***********************************************************************
 *
 * \ingroup vmsafe_vm_lifecyle
 * \brief   Wait for a new virtual machine to connect to the security agent.
 *
 * \param[out] vm  Output pointer to newly connected VM.
 *
 * \retval VMSAFE_ERROR_NOT_PERMITTED
 * \retval VMSAFE_ERROR_TRY_AGAIN
 * \retval VMSAFE_ERROR_INTERNAL_ERROR
 * \retval VMSAFE_ERROR_UNSUPPORTED_VMX_VERSION
 * \retval VMSAFE_SUCCESS
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_WaitForVm(VMsafeVm **vm); // OUT


/**
 ***********************************************************************
 *
 * \ingroup vmsafe_vm_lifecyle
 * \brief   Wait for and then process an event for a given virtual machine.
 *
 * \param[in] vm  The VM
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_ProcessVm(VMsafeVm *vm); // IN


/**
 ***********************************************************************
 *
 * \ingroup vmsafe_vm_lifecyle
 * \brief   Explicitly disconnect security agent from a given virtual machine.
 *
 *    The caller still needs to call \ref VMsafe_DestroyVm to free
 *    resources allocated for \a vm.
 *
 * \param[in] vm  The VM
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_INVALID_ARG     The given \a vm is invalid.
 *
 * \since  Version 1.1.
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_DisconnectFromVm(VMsafeVm *vm);  // IN


/**
 ***********************************************************************
 *
 * \ingroup vmsafe_vm_lifecyle
 * \brief   Free memory used for a given virtual machine and destroy
 *          associated handle.
 *
 * \param[in] vm  The VM
 *
 ***********************************************************************
 */
EXTERN void
VMsafe_DestroyVm(VMsafeVm *vm); // IN


/**
 ***********************************************************************
 *
 * \ingroup vmsafe_vm_data
 * \brief   Associate some data with a given virtual machine.
 *
 * \param[in] vm        The VM
 * \param[in] userData  The data
 *
 * \return Previously associated data.
 *
 ***********************************************************************
 */
EXTERN void *
VMsafe_SetUserData(VMsafeVm *vm,        // IN
                   void     *userData); // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_vm_data
 * \brief   Retrieve data associated with a given virtual machine.
 * 
 * \param[in] vm  The VM
 *
 * \return Associated data.
 *
 ***********************************************************************
 */
EXTERN void *
VMsafe_GetUserData(VMsafeVm *vm); // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_callback_setup
 * \brief   Register a CPU start callback function.
 *
 *    The callback is invoked when the first VCPU is about to start
 *    executing guest code.  The virtual machine remains blocked
 *    for the duration of the callback.
 *
 *    The callback can only be set before the first call to
 *    \ref VMsafe_ProcessVm.
 *
 * \sa VMsafeCpuStartCallback
 * 
 * \param[in] vm    The VM
 * \param[in] func  The callback
 * \param[in] data  Data associated with the callback
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_INVALID_CALLBACK
 * \retval VMSAFE_ERROR_CALLBACK_ALREADY_SET
 * \retval VMSAFE_ERROR_NOT_PERMITTED
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_SetCpuStartCallback(VMsafeVm               *vm,    // IN
                           VMsafeCpuStartCallback func,   // IN
                           void                   *data); // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_callback_setup
 * \brief   Register a Power Off callback function.
 *
 *    The callback is invoked when the virtual machine is about to
 *    power off or suspend.  The virtual machine will not be blocked and
 *    will continue its power-off or suspend operation.
 *
 *    The callback can only be set before the first call to
 *    \ref VMsafe_ProcessVm.
 *
 * \sa VMsafePowerOffCallback
 *
 * \param[in] vm    The VM
 * \param[in] func  The callback
 * \param[in] data  Data associated with the callback
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_INVALID_CALLBACK
 * \retval VMSAFE_ERROR_CALLBACK_ALREADY_SET
 * \retval VMSAFE_ERROR_NOT_PERMITTED
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_SetPowerOffCallback(VMsafeVm               *vm,    // IN
                           VMsafePowerOffCallback func,   // IN
                           void                   *data); // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_callback_setup
 * \brief   Register a page access trigger callback function.
 *
 *    The callback is invoked when a page access trigger installed by
 *    \ref VMsafe_InstallPageAccessTrigger is triggered.  The triggering
 *    VCPU remains blocked for the duration of the callback.
 *
 *    The callback can only be set before the first call to
 *    \ref VMsafe_ProcessVm.
 *
 * \sa VMsafePageAccessCallback
 * \sa VMsafe_InstallPageAccessTrigger
 * \sa VMsafe_RemovePageAccessTrigger
 *
 * \param[in] vm    The VM
 * \param[in] func  The callback
 * \param[in] data  Data associated with the callback
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_INVALID_CALLBACK
 * \retval VMSAFE_ERROR_CALLBACK_ALREADY_SET
 * \retval VMSAFE_ERROR_NOT_PERMITTED
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_SetPageAccessCallback(VMsafeVm                 *vm,    // IN
                             VMsafePageAccessCallback func,   // IN
                             void                     *data); // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_callback_setup
 * \brief   Register a periodic timer callback function.
 * 
 *    The callback is invoked periodically at the specified interval if
 *    the periodic timer is enabled for the virtual machine.  The
 *    triggering VCPU, which is always the first VCPU, remains blocked
 *    for the duration of the callback.
 *
 *    The callback can only be set before the first call to
 *    \ref VMsafe_ProcessVm.
 *
 * \sa VMsafePeriodicTimerCallback
 * \sa VMsafe_SetPeriodicTimer
 * \sa VMsafe_StopPeriodicTimer
 *
 * \param[in] vm    The VM
 * \param[in] func  The callback
 * \param[in] data  Data associated with the callback
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_INVALID_CALLBACK
 * \retval VMSAFE_ERROR_CALLBACK_ALREADY_SET
 * \retval VMSAFE_ERROR_NOT_PERMITTED
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_SetPeriodicTimerCallback(VMsafeVm                    *vm,    // IN
                                VMsafePeriodicTimerCallback func,   // IN
                                void                        *data); // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_trigger_setup
 * \brief   Install a page access trigger on a given page range.
 *
 *    When the specified type of page access happens to any page in the
 *    given range, the callback set by \ref VMsafe_SetPageAccessCallback
 *    will be invoked.
 *
 *    For page execute access, the callback is invoked before the
 *    triggering instruction is executed.  For page read and write
 *    access, the callback is invoked after the current instruction
 *    is executed.
 *
 * \sa VMsafe_SetPageAccessCallback
 * \sa VMsafe_RemovePageAccessTrigger
 *
 * \param[in] vm          The VM
 * \param[in] accessMask  Type of access which will trip the trigger.
 *                        This can be any combination of
 *                        VMSAFE_PHYSMEM_ACCESS_READ,
 *                        VMSAFE_PHYSMEM_ACCESS_WRITE, and
 *                        VMSAFE_PHYSMEM_ACCESS_EXEC.
 * \param[in] startPage   First page which will have the trigger installed.
 * \param[in] nrPages     Total number of pages to install the trigger on.
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_CALLBACK_NOT_SET
 * \retval VMSAFE_ERROR_INVALID_PAGE_ACCESS_MASK
 * \retval VMSAFE_ERROR_INVALID_ADDR_RANGE
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_InstallPageAccessTrigger(VMsafeVm             *vm,        // IN
                                VMsafePageAccessMask accessMask, // IN
                                VMsafePageNum        startPage,  // IN
                                VMsafePageCount      nrPages);   // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_trigger_setup
 * \brief   Remove a page access trigger from a specified page range.
 *
 * \sa VMsafe_InstallPageAccessTrigger
 *
 * \param[in] vm          The VM
 * \param[in] accessMask  Type of access trigger to remove.
 *                        This can be any combination of
 *                        VMSAFE_PHYSMEM_ACCESS_READ,
 *                        VMSAFE_PHYSMEM_ACCESS_WRITE, and
 *                        VMSAFE_PHYSMEM_ACCESS_EXEC.
 * \param[in] startPage   First page which will have the trigger removed.
 * \param[in] nrPages     Total number of pages to remove the trigger from.
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_CALLBACK_NOT_SET
 * \retval VMSAFE_ERROR_INVALID_PAGE_ACCESS_MASK
 * \retval VMSAFE_ERROR_INVALID_ADDR_RANGE
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_RemovePageAccessTrigger(VMsafeVm             *vm,        // IN
                               VMsafePageAccessMask accessMask, // IN
                               VMsafePageNum        startPage,  // IN
                               VMsafePageCount      nrPages);   // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_trigger_setup
 * \brief   Request the instruction execution coverage tracking on the
 *          specified physical page.
 *
 * \sa VMsafe_StopTrackPageExecution
 * \sa VMsafe_GetPageExecutionMap
 * \sa VMsafe_GetAllTrackPages
 *
 * \param[in] vm        The protected VM.
 * \param[in] trackPPN  The physical page to track.
 * \param[in] maxHits   The maximum executions to track on the page.
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 * \retval VMSAFE_ERROR_NOT_SUPPORTED
 * \retval VMSAFE_ERROR_INVALID_ARG
 *
 * \since Version 1.1.
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_TrackPageExecution(VMsafeVm              *vm,      // IN
                          VMsafePhysicalPageNum trackPPN, // IN
                          uint32                maxHits); // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_trigger_setup
 * \brief   Stop the instruction execution coverage tracking on the
 *          specified physical page.
 *
 * \sa VMsafe_TrackPageExecution
 * \sa VMsafe_GetPageExecutionMap
 * \sa VMsafe_GetAllTrackPages
 * \sa VMsafe_GetMaxTrackPages
 *
 * \param[in] vm           The protected VM.
 * \param[in] trackPPN     The physical page to stop tracking.
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 * \retval VMSAFE_ERROR_NOT_SUPPORTED
 * \retval VMSAFE_ERROR_INVALID_ARG
 *
 * \since Version 1.1.
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_StopTrackPageExecution(VMsafeVm              *vm,       // IN
                              VMsafePhysicalPageNum trackPPN); // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_trigger_setup
 * \brief   Retrieve the instruction execution coverage bitmap for the
 *          specified physical page.
 *
 * \sa VMsafe_TrackPageExecution
 * \sa VMsafe_StopTrackPageExecution
 * \sa VMsafe_GetAllTrackPages
 * \sa VMsafe_GetMaxTrackPages
 *
 * \param[in]  vm          The protected VM.
 * \param[in]  trackPPN    The physical page being tracked.
 * \param[in]  execMapSize The size of the \a execMap buffer, which should
 *                         always be \ref VMSAFE_EXEC_MAP_SIZE.
 * \param[out] execMap     The buffer to hold the retrieved execution coverage
 *                         bitmap of the specified page.
 * \param[out] hits        The number of executions tracked on the page.
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 * \retval VMSAFE_ERROR_NOT_SUPPORTED
 * \retval VMSAFE_ERROR_INVALID_ARG
 * \retval VMSAFE_ERROR_NOT_FOUND
 * \retval VMSAFE_ERROR_GENERIC
 *
 * \since Version 1.1.
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_GetPageExecutionMap(VMsafeVm              *vm,         // IN
                           VMsafePhysicalPageNum trackPPN,    // IN
                           uint32                execMapSize, // IN
                           uint8                 *execMap,    // OUT
                           uint32                *hits);      // OUT

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_trigger_setup
 * \brief   Retrieve all the pages that have execution coverage tracking
 *          enabled.
 *
 * \sa VMsafe_TrackPageExecution
 * \sa VMsafe_StopTrackPageExecution
 * \sa VMsafe_GetPageExecutionMap
 * \sa VMsafe_GetMaxTrackPages
 *
 * \param[in]    vm        The protected VM.
 * \param[inout] nrPages   On entry, the maximum number of pages that
 *                         \a trackPPNs can hold. On return, the actual
 *                         number of tracked pages.
 * \param[out]   trackPPNs The buffer to hold the retrieved tracked page
 *                         numbers.
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 * \retval VMSAFE_ERROR_NOT_SUPPORTED
 * \retval VMSAFE_ERROR_INVALID_ARG
 * \retval VMSAFE_ERROR_SIZE_TOO_SMALL
 * \retval VMSAFE_ERROR_GENERIC
 *
 * \since Version 1.1.
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_GetAllTrackPages(VMsafeVm              *vm,         // IN
                        VMsafePageCount       *nrPages,    // INOUT
                        VMsafePhysicalPageNum *trackPPNs); // OUT

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_trigger_setup
 * \brief   Retrieve the maximum number of pages that can have execution
 *          coverage tracking enabled at the same time.
 *
 * \sa VMsafe_TrackPageExecution
 * \sa VMsafe_StopTrackPageExecution
 * \sa VMsafe_GetPageExecutionMap
 * \sa VMsafe_GetAllTrackPages
 *
 * \param[in]  vm        The protected VM.
 * \param[out] nrPages   The maximum number of track pages that are supported.
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 *
 * \since Version 1.1.
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_GetMaxTrackPages(VMsafeVm         *vm,        // IN
                        VMsafePageCount  *nrPages);  // OUT

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_vm_data
 * \brief   Populate the VMsafeVmInfo data structure for a given virtual
 *          machine.
 *
 * \param[in] vm     The VM
 * \param[out] info  VMsafeVmInfo output
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_NOT_PERMITTED
 * \retval VMSAFE_ERROR_GENERIC
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_GetVmInfo(VMsafeVm     *vm,     // IN
                 VMsafeVmInfo *info);  // OUT

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_cpu_inspection
 * \brief   Get current CPU architecture mode for a given VCPU: 32-bit
 *          or 64-bit.
 *
 * \param[in] vm   The VM
 * \param[in] cpu  Which VCPU
 *
 * \retval VMSAFE_CPU_ARCH_X86
 * \retval VMSAFE_CPU_ARCH_X64
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_INVALID_CPU_ID
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 * \retval VMSAFE_ERROR_CPU_RUNNING
 * \retval VMSAFE_ERROR_GENERIC
 *
 ***********************************************************************
 */
EXTERN int
VMsafe_GetCpuArchType(VMsafeVm    *vm,  // IN
                      VMsafeCpuId cpu); // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_cpu_inspection
 * \brief   Get current privilege level for a given VCPU.
 *
 * \param[in] vm   The VM
 * \param[in] cpu  Which VCPU
 * 
 * \return CPL value
 * \return VMSAFE_ERROR_VM_DISCONNECTED
 * \return VMSAFE_ERROR_INVALID_CPU_ID
 * \return VMSAFE_ERROR_CPU_NOT_READY
 * \return VMSAFE_ERROR_CPU_RUNNING
 * \return VMSAFE_ERROR_GENERIC
 *
 ***********************************************************************
 */
EXTERN int
VMsafe_GetCpuCurrentPrivilegeLevel(VMsafeVm    *vm,  // IN
                                   VMsafeCpuId cpu); // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_cpu_inspection
 * Check whether the VCPU is in system management mode.
 *
 * \param[in]  vm     The VM
 * \param[in]  cpu    Which VCPU
 * \param[out] inSMM  SMM status
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_INVALID_CPU_ID
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 * \retval VMSAFE_ERROR_CPU_RUNNING
 * \retval VMSAFE_ERROR_GENERIC
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_IsCpuInSystemManagementMode(VMsafeVm    *vm,     // IN
                                   VMsafeCpuId cpu,     // IN
                                   Bool        *inSMM); // OUT

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_cpu_inspection
 * \brief   Get values of specific registers.
 *
 *    The array for register values should be allocated before calling this
 *    function, and should fit at least \a nrRegisters values.
 *
 * \param[in]  vm              The VM
 * \param[in]  cpu             Which VCPU
 * \param[in]  nrRegisters     Number of registers
 * \param[in]  registerNames   Array of requested register names
 *                             (at least \a nrRegisters)
 * \param[out] registerValues  Array for register values
 *                             (at least \a nrRegisters)
 * 
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_INVALID_CPU_ID
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 * \retval VMSAFE_ERROR_CPU_RUNNING
 * \retval VMSAFE_ERROR_INVALID_REGISTER_NAME
 * \retval VMSAFE_ERROR_GENERIC
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_GetCpuRegisters(VMsafeVm                 *vm,              // IN
                       VMsafeCpuId              cpu,              // IN
                       uint32                   nrRegisters,      // IN
                       const VMsafeRegisterName *registerNames,   // IN
                       VMsafeRegisterValue      *registerValues); // OUT

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_cpu_inspection
 * \brief   Get values of specific VCPU segment registers.
 *
 *    The array \a segmentStates should be preallocated, and be able to fit
 *    at least \a nrSegments \ref VMsafeSegmentState elements.
 *
 * \param[in]  vm             The VM
 * \param[in]  cpu            Which VCPU
 * \param[in]  nrSegments     Number of segments
 * \param[in]  segmentNames   Array of segment names
 *                            (at least \a nrSegments)
 * \param[out] segmentStates  Array for segment states
 *                            (at least \a nrSegments)
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_INVALID_CPU_ID
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 * \retval VMSAFE_ERROR_CPU_RUNNING
 * \retval VMSAFE_ERROR_INVALID_SEGMENT_NAME
 * \retval VMSAFE_ERROR_GENERIC
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_GetCpuSegments(VMsafeVm                *vm,             // IN
                      VMsafeCpuId             cpu,             // IN
                      uint32                  nrSegments,      // IN
                      const VMsafeSegmentName *segmentNames,   // IN
                      VMsafeSegmentState      *segmentStates); // OUT

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_cpu_inspection
 * \brief   Get global descriptor table register value for a given VCPU.
 *
 * \param[in]  vm   The VM
 * \param[in]  cpu  Which VCPU
 * \param[out] dtr  Storage for GDT info
 * 
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_INVALID_CPU_ID
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 * \retval VMSAFE_ERROR_CPU_RUNNING
 * \retval VMSAFE_ERROR_GENERIC
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_GetCpuGlobalDescriptorTable(VMsafeVm    *vm,   // IN
                                   VMsafeCpuId cpu,   // IN
                                   VMsafeDTR   *dtr); // OUT

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_cpu_inspection
 * \brief   Get interrupt descriptor table register value for a given VCPU.
 *
 * \param[in]  vm   The VM
 * \param[in]  cpu  Which VCPU
 * \param[out] dtr  Storage for GDT info
 * 
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 * \retval VMSAFE_ERROR_CPU_RUNNING
 * \retval VMSAFE_ERROR_INVALID_CPU_ID
 * \retval VMSAFE_ERROR_GENERIC
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_GetCpuInterruptDescriptorTable(VMsafeVm    *vm,   // IN
                                      VMsafeCpuId cpu,   // IN
                                      VMsafeDTR   *dtr); // OUT

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_cpu_inspection
 * \brief   Pause all VCPUs of a protected VM.
 *
 *    While the VM is being paused, the state of every VCPU can be
 *    inspected.
 *
 *    This function has to be called from within a trigger event callback,
 *    with the requesting VCPU \a requestCpu set to be the triggering VCPU.
 *
 *    All the VCPUs will be resumed once the trigger event callback returns.
 *
 * \param[in]  vm           The VM to pause.
 * \param[in]  requestCpu   The requesting VCPU. 
 * 
 * \retval VMSAFE_SUCCESS               The VM is successfully paused.
 * \retval VMSAFE_ERROR_VM_DISCONNECTED The VM has disconnected.
 * \retval VMSAFE_ERROR_INVALID_CPU_ID  The requesting VCPU is invalid.
 * \retval VMSAFE_ERROR_CPU_NOT_READY   The requesting VCPU is not yet ready
 *                                      to serve requests.
 * \retval VMSAFE_ERROR_NOT_PERMITTED   The VM cannot be paused by the
 *                                      requesting VCPU.
 * \retval VMSAFE_ERROR_NOT_SUPPORTED   The VM does not support this operation.
 * \retval VMSAFE_ERROR_GENERIC         The VM has failed to be paused due to
 *                                      an internal error.
 *
 * \since Version 1.1.
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_PauseVm(VMsafeVm *vm, VMsafeCpuId requestCpu);   // IN


/**
 ***********************************************************************
 *
 * \ingroup vmsafe_mem_inspection
 * \brief   Translate linear/logical addresses to physical ones.
 * 
 *    Note that as some translations may fail, the caller should verify
 *    \a status in \ref VMsafeAddressTranslation for each translation.
 *
 * \param[in]     vm     The VM
 * \param[in]     cpu    Which VCPU
 * \param[in]     count  Number of addresses to translate
 * \param[in,out] trans  Array of translations
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_INVALID_CPU_ID
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 * \retval VMSAFE_ERROR_CPU_RUNNING
 * \retval VMSAFE_ERROR_GENERIC
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_LA2PA(VMsafeVm                 *vm,   // IN
             VMsafeCpuId              cpu,   // IN
             uint32                   count, // IN
             VMsafeAddressTranslation *trans);   // IN/OUT

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_mem_inspection
 * \brief   Copy specified physical pages to/from the given security agent
 *          buffer.
 *
 *    Pages contents will be contiguous in \a buf.
 *
 * \param[in]     vm         The VM
 * \param[in]     nrPages    Number of pages to copy
 * \param[in]     pgAddrs    Page-aligned physical addresses of pages to copy
 * \param[in,out] buf        Buffer of/for page contents
 * \param[in]     direction  VMSAFE_PHYSMEM_COPY_FROM_XSA or
 *                           VMSAFE_PHYSMEM_COPY_TO_XSA
 * 
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_INVALID_PAGE_COPY_DIR
 * \retval VMSAFE_ERROR_INVALID_ARG
 * \retval VMSAFE_ERROR_INACCESSIBLE_PHYSICAL_ADDRESS
 * \retval VMSAFE_ERROR_NOT_PERMITTED
 * \retval VMSAFE_ERROR_VM_IMMUTABLE
 * \retval VMSAFE_ERROR_VM_REPLAYING
 * \retval VMSAFE_ERROR_GENERIC
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_CopyPhysicalMemory(VMsafeVm              *vm,        // IN
                          VMsafePageCount       nrPages,    // IN
                          VMsafePhysicalAddress *pgAddrs,   // IN
                          uint8                 *buf,       // IN/OUT
                          uint8                 direction); // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_mem_inspection
 * \brief   Read specified linear pages in the protected VM and copy the
 *          content into the given security agent buffer.
 *
 *    Pages contents will be contiguous in \a buf.
 *
 * \param[in]     vm         The VM.
 * \param[in]     cpuid      On which VCPU to translate the linear addresses.
 * \param[in]     cr3        The CR3 register value used for linear to
 *                           physical address translation.
 * \param[in]     *nrPages   On entry, number of pages to read.
 *                           On return, number of pages read successfully.
 * \param[in]     startLPN   The starting linear page number to read.
 * \param[out]    buf        Buffer to copy page content into.
 * 
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_INVALID_CPU_ID
 * \retval VMSAFE_ERROR_INVALID_ARG
 * \retval VMSAFE_ERROR_UNMAPPED_LINEAR_ADDRESS
 * \retval VMSAFE_ERROR_INACCESSIBLE_PHYSICAL_ADDRESS
 * \retval VMSAFE_ERROR_NOT_PERMITTED
 * \retval VMSAFE_ERROR_GENERIC
 *
 * \since Version 1.1.
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_ReadLinearPages(VMsafeVm                  *vm,       // IN
                       VMsafeCpuId               cpuid,     // IN
                       VMsafePhysicalAddress     cr3,       // IN
                       VMsafePageCount           *nrPages,  // INOUT
                       VMsafeLinearPageNum       startLPN,  // IN
                       uint8                     *buf);     // OUT

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_mem_inspection
 * \brief   Write the content from the given security agent buffer into the
 *          specified linear pages in the protected VM.
 *
 *    Pages contents will be contiguous in \a buf.
 *
 * \param[in]     vm         The VM.
 * \param[in]     cpuid      On which VCPU to translate the linear addresses.
 * \param[in]     cr3        The CR3 register value used for linear to
 *                           physical address translation.
 * \param[in]     *nrPages   On entry, number of pages to write.
 *                           On return, number of pages written successfully.
 * \param[in]     startLPN   The starting linear page number to write.
 * \param[out]    buf        Buffer to copy page content from.
 * 
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_INVALID_CPU_ID
 * \retval VMSAFE_ERROR_INVALID_ARG
 * \retval VMSAFE_ERROR_UNMAPPED_LINEAR_ADDRESS
 * \retval VMSAFE_ERROR_INACCESSIBLE_PHYSICAL_ADDRESS
 * \retval VMSAFE_ERROR_NOT_PERMITTED
 * \retval VMSAFE_ERROR_VM_IMMUTABLE
 * \retval VMSAFE_ERROR_VM_REPLAYING
 * \retval VMSAFE_ERROR_GENERIC
 *
 * \since Version 1.1.
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_WriteLinearPages(VMsafeVm                  *vm,      // IN
                        VMsafeCpuId               cpuid,    // IN
                        VMsafePhysicalAddress     cr3,      // IN
                        VMsafePageCount           *nrPages, // INOUT
                        VMsafeLinearPageNum       startLPN, // IN
                        const uint8               *buf);    // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_vm_data
 * \brief   Get the current API version used for the given virtual machine.
 *
 * \param[in]   vm               The VM
 * \param[out]  outVersionMajor  The API major version used for the given VM.
 * \param[out]  outVersionMinor  The API minor version used for the given VM.
 * 
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 *
 * \since  Version 1.1.
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_GetVmApiVersion(VMsafeVm *vm,               // IN
                       uint32   *outVersionMajor,  // OUT
                       uint32   *outVersionMinor); // OUT

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_trigger_setup
 * \brief   Set the periodic timer interval (in seconds) and enable the
 *          periodic timer.
 * 
 *    If \a interval is zero, the periodic timer will be turned off. 
 *    Otherwise, the callback set by \ref VMsafe_SetPeriodicTimerCallback
 *    will be invoked periodically at the specified interval.
 *
 * \param[in] vm        The VM
 * \param[in] interval  Interval (in seconds) of the periodic timer.
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_CALLBACK_NOT_SET
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 *
 ***********************************************************************
 */
EXTERN VMsafeStatus
VMsafe_SetPeriodicTimer(VMsafeVm  *vm,        // IN
                        uint32    interval);  // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_trigger_setup
 * \brief   Turn off the periodic timer.
 *
 * \param[in] vm  The VM
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_CALLBACK_NOT_SET
 * \retval VMSAFE_ERROR_CPU_NOT_READY
 *
 ***********************************************************************
 */
static INLINE VMsafeStatus
VMsafe_StopPeriodicTimer(VMsafeVm *vm)   // IN
{
   return VMsafe_SetPeriodicTimer(vm, 0);
}


/**
 ***********************************************************************
 *
 * \ingroup vmsafe_vm_data
 * \brief   Retrieve the virtual machine's vCenter instance UUID in binary
 *          format.
 *
 * \param[in]  vm       The VM
 * \param[out] uuid     The VM's vCenter UUID in binrary format.
 *
 * \retval VMSAFE_SUCCESS
 * \retval VMSAFE_ERROR_VM_DISCONNECTED
 * \retval VMSAFE_ERROR_NOT_SUPPORTED
 * \retval VMSAFE_ERROR_NOT_FOUND
 * \retval VMSAFE_ERROR_GENERIC
 *
 * \since Version 1.2.
 *
 ***********************************************************************
 */
VMsafeStatus
VMsafe_GetVcUUID(VMsafeVm *vm, uint8 uuid[VMSAFE_UUID_SIZE]);


/**
 ***********************************************************************
 *
 * \ingroup vmsafe_vm_data
 * \brief   Convert UUID from binary format to a text form string.
 *
 *    The converted UUID string is in the form like
 *    "12 34 56 78 ab cd 12 34-cd ef 12 34 56 78 9a bc".  It is stored
 *    in the buffer \a text allocated by the caller.
 *
 * \param[in]  uuid     UUID in binrary format to be converted.
 * \param[out] text     Buffer to store the converted UUID string.
 * \param[in]  textLen  Size of \a text in bytes.
 *
 * \retval VMSAFE_SUCCESS               Conversion succeeds.
 * \retval VMSAFE_ERROR_SIZE_TOO_SMALL  Size of \a text is too small to
 *                                      store the converted UUID string.
 *
 ***********************************************************************
 */
VMsafeStatus
VMsafe_UUIDToText(const uint8 uuid[VMSAFE_UUID_SIZE],  // IN
                  char        *text,                   // OUT
                  int         textLen);                // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_vm_data
 * \brief   Convert UUID from binary format to a packed text form string.
 *
 *    The converted UUID string is in the form like
 *    "12345678-abcd-1234-cdef-123456789abc". It is stored in the buffer
 *    \a pack allocated by the caller.
 *
 * \param[in]  uuid     UUID in binrary format to be converted.
 * \param[out] pack     Buffer to store the converted packed UUID string.
 * \param[in]  packLen  Size of \a pack in bytes.
 *
 * \retval VMSAFE_SUCCESS               Conversion succeeds.
 * \retval VMSAFE_ERROR_SIZE_TOO_SMALL  Size of \a pack is too small to
 *                                      store the converted UUID string.
 *
 ***********************************************************************
 */
VMsafeStatus
VMsafe_UUIDToPackedText(const uint8 uuid[VMSAFE_UUID_SIZE],  // IN
                        char        *pack,                   // OUT
                        int         packLen);                // IN

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_vm_data
 * \brief   Return the protected virtual machine's memory size in bytes.
 * 
 *    The argument \a info must have already been populated by a previous
 *    call to \ref VMsafe_GetVmInfo.
 * 
 * \param[in] info  VMsafeVmInfo of the given VM
 *
 * \return Memory size in bytes
 *
 ***********************************************************************
 */
static INLINE VMsafePhysicalAddress
VMsafe_MemSizeInBytes(const VMsafeVmInfo *info)  // IN
{
   return (VMsafePhysicalAddress)info->memSizeInMBs << 20;
}

/**
 ***********************************************************************
 *
 * \ingroup vmsafe_vm_data
 * \brief   Return the protected virtual machine's memory size in pages.
 * 
 *    The argument \a info must have already been populated by a previous
 *    call to \ref VMsafe_GetVmInfo.
 * 
 * \param[in] info  VMsafeVmInfo of the given VM
 *
 * \return Memory size in pages
 *
 ***********************************************************************
 */
static INLINE VMsafePageCount
VMsafe_MemSizeInPages(const VMsafeVmInfo *info)  // IN
{
   return (VMsafePageCount)info->memSizeInMBs << (20 - VMSAFE_PAGE_SHIFT);
}

#ifdef __cplusplus
}
#endif

#endif  /* _VMSAFE_XSALIB_H_ */

