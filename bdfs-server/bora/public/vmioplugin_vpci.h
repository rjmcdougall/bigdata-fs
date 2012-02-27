/* **********************************************************
 * Copyright (c) 2009 VMware, Inc.  All rights reserved.
 * **********************************************************/

/**
 * @file vmioplugin_vpci.h
 *
 * @brief
 * Definition of the vmioplugin.vpci interface.
 */

/**
 * @mainpage vmioplugin_vpci
 *
 * The vmioplug.vpci interface provides emulation support for creating
 * virtual PCI devices. These devices can map memory into the guest's
 * address space, access guest memory, and trace emulated MMIO and IO
 * regions.
 *
 * This interface is only applicable to virtual devices which attach
 * directly to a system bus (PCI, PCI express) or which are part of the
 * emulated chipset. Devices attached to secondary busses (USB, Firewire,
 * network) use separate interfaces.
 *
 * XXX: Right now many symbols in this header are clearly emulation-specific
 *      rather than PCI-specific, but as a whole the usage of this module is
 *      specific to emulating virtual PCI devices rather than emulating other
 *      devices (like USB). So, the module and the interface are labeled 'vpci',
 *      whereas many of the symbols are 'emul'. Is this difference worth
 *      reconciling? If so, how? --micah
 */

#ifndef _VMIOPLUGIN_VPCI_H_
#define _VMIOPLUGIN_VPCI_H_

#include "vmioplugin.h"


/**********************************************************************/
/**
 * @defgroup EmulationTypes   Emulation Data Types
 */
/**********************************************************************/
/*@{*/

/**
 * Address in the emulated address space (zero-extended in the high-order
 * bits if the address space is smaller than the full type).
 */

typedef uint64 vmiop_emul_addr_t;

/**
 * A Physical Page Number, a page index in the virtual machine (guest)
 * physical address space.
 */

typedef uint32 vmiop_ppn_t;

/**
 * A Machine Page Number, a page index in the host machine's physical
 * address space.
 */

typedef uint32 vmiop_mpn_t;

/**
 * Value to indicate an unmapped physical page number
 */

#define VMIOP_PAGE_NUMBER_NULL (~ ((uint32) 0u))

/**
 * Reserved value (all ones) to indicate no address is supplied on a
 * mapping request.
 */

#define VMIOP_EMUL_ADDR_NONE (~ ((vmiop_emul_addr_t) 0))

/**
 * Length of an emulated address space range or a local address
 * space range.
 */

typedef uint64 vmiop_emul_length_t;

/**
 * Access mode for mapping: read/write, read only, or none.
 */

typedef enum vmiop_access_e {
   vmiop_access_none = 0,       /*!< No access by guest */
   vmiop_access_read_write = 1, /*!< Read/write by guest */
   vmiop_access_read_only = 2   /*!< Read-only by guest */
} vmiop_access_t;

/**
 * Type of an emulated address space.
 */

typedef enum vmiop_emul_space_e {
   vmiop_emul_space_config = 0, /*!< PCI configuration space */
   vmiop_emul_space_io = 1,     /*!< I/O register space */
   vmiop_emul_space_mmio = 2    /*!< Memory-mapped I/O space */
} vmiop_emul_space_t;

/**
 * Emulation operation.
 */

typedef enum vmiop_emul_op_e {
   vmiop_emul_op_read = 0,     /*!< Read by virtual machine */
   vmiop_emul_op_write = 1     /*!< Write by virtual machine */
} vmiop_emul_op_t;

/**
 * Cacheability of data returned to emulation environment.
 */

typedef enum vmiop_emul_state_e {
   vmiop_emul_noncacheable = 0, /*!< not cacheable in emulator */
   vmiop_emul_cacheable = 1,    /*!< cacheable in emulator */
   vmiop_emul_trap = 2          /*!< signal address fault in VM */
} vmiop_emul_state_t;

/**
 * Interrupt control mode
 */

typedef enum vmiop_interrupt_mode_e {
   vmiop_intr_off = 0,    /*!< turn interrupt off */
   vmiop_intr_on = 1,     /*!< turn interrupt on */
   vmiop_intr_pulse = 2   /*!< turn interrupt on and then off (edge trigger) */
} vmiop_interrupt_mode_t;

/**
 * This type defines the callback function called by the emulation
 * environment when a PCI configuration space, ioport, or MMIO read or
 * write is issued for the registered device.
 *
 * @param[in] private_object Pointer private to the plugin,
 *            provided on registration and passed
 *            to the callback routine unchanged on every call.
 * @param[in] emul_op   Operation type (read or write)
 * @param[in] address_space Address space of operation
 * @param[in] data_offset Offset to the required data (from base of registered block)
 * @param[in] data_width Width of the required data in bytes
 * @param[in,out] data_p Pointer to data to be written or to a buffer to
 *                       receive the data to be read. The content of the data
 *                       buffer is left unchanged after a write.  It is
 *                       undefined after a read which fails.
 * @param[in,out] cacheable_p Reference to a variable to receive an
 *                            indication of whether the caller may
 *                            cache all of the returned data for all
 *                            future calls, or if the reference should
 *                            fault in the virtual machine.  Data
 *                            should be marked cacheable only if it
 *                            will never change in the life of the
 *                            registration. If state is set to
 *                            vmiop_state_trap after a read, the
 *                            content of the data buffer is left
 *                            unchanged.
 * @returns Error code:
 * -            vmiop_success:         successful read or write
 * -            vmiop_error_inval:     NULL data_p or cacheable_p
 * -            vmiop_error_range:     data_offset+data_length too large
 * -            vmiop_error_read_only: Write to read-only location
 * -            vmiop_error_resource:  No memory or other resource unavailable
 */
typedef vmiop_error_t
(*vmiop_emul_callback_t)(void *private_object,
                         vmiop_emul_op_t emul_op,
                         vmiop_emul_space_t address_space,
                         vmiop_emul_addr_t data_offset,
                         vmiop_emul_length_t data_width,
                         void *data_p,
                         vmiop_emul_state_t *cacheable_p);


/*@}*/

/**********************************************************************/
/**
 * @defgroup VPCIInterface    Virtual PCI Device Interface
 */
/**********************************************************************/
/*@{*/

/**
 * Interface name for the current version of the VPCI interface, as
 * defined in this header file.
 */

#define VMIOP_IF_VPCI_NAME   "vmioplugin.vpci.1"

/**
 * Convenience macro: Given an interface, cast that interface's
 * vtable to vmiop_if_vpci_vtable_s and return it. The interface
 * name must be VMIOP_IF_VPCI_NAME.
 */

#define VMIOP_IF_VPCI(intf)  ((vmiop_if_vpci_vtable_t *)(intf)->vtable)

/**
 * Interface vtable definition for the current version of the
 * vmioplugin vpci interface. (vmioplugin.vpci.1)
 *
 * This is a singleton interface, so its members do not take a 'self'
 * pointer.  (This interface represents one provider of virtual PCI
 * emulation functionality, not one virtual PCI device.)
 */

typedef struct vmiop_if_vpci_vtable_s {

   /**
    * Register a new emulated PCI device.
    *
    * Registration must not take place before the plugin's power_on()
    * entry point is called. If registration takes place during
    * power_on, the device will appear in the initial configuration
    * of the virtual machine.  Later registrations and unregistrations
    * will appear as PCI hotplug events.  This implies that IO and MMIO
    * address ranges should be registered before the configuration space
    * is registered, and that the latter should be unregistered first.
    *
    * The configuration space callback is executed synchronously
    * with respect to the virtual CPU that issued the config space
    * operation. Virtual CPU execution must halt until the callback
    * returns.  The  virtualization environment may or may not halt
    * other VCPUs.
    *
    * @param[in] private_object Pointer private to the caller, which will be
    *        passed to the callback routine on any call.
    * @param[in] emul_callback Pointer to a callback routine, which will be
    *        called on configuration space access.
    * @param[in] object_label Pointer to text string, representing a
    *        label for the registration instance, or NULL, if none.  May
    *        be used to select an optional configured PCI configuration
    *        address from a configuration database.  If not supplied, or
    *        no match, environment to select an unused address of its
    *        choice.
    * @param[in] handle_p Reference to variable to receive a handle, private
    *        to the environment, for the registration, to be supplied when
    *        removing the registration.  Content of referenced variable
    *        is undefined on entry, and will be set to NULL on any error.
    * @returns Error code:
    * -            vmiop_success:          Successful registration
    * -            vmiop_error_inval:      NULL handle_p
    * -            vmiop_error_resource:   No memory or other resource unavailable
    */
   vmiop_error_t
   (*register_emulation)(void *private_object,
                         vmiop_emul_callback_t emul_callback,
                         const char *object_label,
                         vmiop_handle_t *handle_p);

   /**
    * Remove a registration previously made. If called prior to
    * power_off(), this will trigger a hotplug event in the virtual
    * machine, if the virtual machine is running and the space is
    * vmiop_emul_space_config.
    *
    * @param[in] handle Handle of registration to remove (as returned on registration).
    * @return Error code:
    * -            vmiop_success:          Successful unregistration
    * -            vmiop_error_inval:      handle is VMIOP_HANDLE_NULL
    * -            vmiop_error_not_found:  Handle does not refer to a
    *                                      registration.
    */
   vmiop_error_t
   (*unregister_emulation)(vmiop_handle_t handle);

   /**
    * Control device interrupt
    *
    * @param[in] handle  Emulated device handle from register_emulation()
    * @param[in] irq   Interrupt number
    * @param[in] mode  Interrupt mode (on, off, pulse)
    * @returns Error code:
    * -                vmiop_success          Successful completion
    * -                vmiop_error_inval      Not a PCI configuration space handle
    *                                         or irq out of range
    * -                vmiop_error_not_found  Handle not found
    */
   vmiop_error_t
   (*control_interrupt)(vmiop_handle_t handle,
                        uint32 irq,
                        vmiop_interrupt_mode_t mode);

   /**
    * Map a contiguous section of the guest's physical address space
    * into an address range visible to the plugin.
    *
    * This function may only map portions of guest physical memory
    * which are backed by main memory. Addresses backed by emulated
    * devices or addresses with no backing may not be mapped with
    * this function.
    *
    * @param[in] range_base    Address in guest domain to map
    * @param[in] range_length  Length of address range to map
    * @param[in,out] local_address_p Pointer to variable to receive
    *         address of mapping visible to the caller.
    *         Variable should be NULL or a suggested address on
    *         entry.  Variable will be set to NULL on any error and
    *         to the selected address on return.
    * @param[in] map_read_only False if map read/write, true if read-only
    * @param[out] handle_p     Pointer to variable to receive handle
    *         for mapping. Initial value is undefined.
    *         Variable will be set to VMIOP_HANDLE_NULL on error.
    * @returns  Error code:
    * -            vmiop_success:          Successful mapping
    * -            vmiop_error_inval:      NULL local_address_p or
    *                                      handle_p or zero range_length
    * -            vmiop_error_no_address_space: Not enough local address
    *                                      space
    * -            vmiop_error_not_found:  Memory region is not backed by
    *                                      main memory. One or more pages
    *                                      are outside of mainmem or refer
    *                                      to device-backed memory.
    */
   vmiop_error_t
   (*map_guest_memory)(vmiop_emul_addr_t range_base,
                       vmiop_emul_length_t range_length,
                       void **local_address_p,
                       vmiop_bool_t map_read_only,
                       vmiop_handle_t *handle_p);

   /**
    * Map a list of guest physical page numbers into a contiguous
    * address range visible to the plugin.
    *
    * This function may only map portions of guest physical memory
    * which are backed by main memory. Addresses backed by emulated
    * devices or addresses with no backing may not be mapped with
    * this function.
    *
    * @param[in] ppn_list      Reference to array of uint32 elements
    *                          each containing a guest physical page number
    * @param[in] ppn_count     Count of elements in page_list
    * @param[in,out] local_address_p Pointer to variable to receive
    *         address of mapping visible to the caller.
    *         Variable should be NULL or a suggested address on
    *         entry.  Variable will be set to NULL on any error and
    *         to the selected address on return.
    * @param[in] map_read_only False if map read/write, true if read-only
    * @param[out] handle_p     Pointer to variable to receive handle
    *         for mapping. Initial value is undefined.
    *         Variable will be set to VMIOP_HANDLE_NULL on error.
    * @returns  Error code:
    * -            vmiop_success:          Successful mapping
    * -            vmiop_error_inval:      NULL local_address_p or
    *                                      handle_p or zero ppn_count
    * -            vmiop_error_no_address_space: Not enough local address
    *                                      space
    * -            vmiop_error_not_found:  Memory region is not backed by
    *                                      main memory. One or more pages
    *                                      are outside of mainmem or refer
    *                                      to device-backed memory.
    */
   vmiop_error_t
   (*map_guest_memory_pages)(vmiop_ppn_t *ppn_list,
                             uint32 ppn_count,
                             void **local_address_p,
                             vmiop_bool_t map_read_only,
                             vmiop_handle_t *handle_p);

   /**
    * Unmap a prior mapping from map_guest_memory() or map_guest_memory_pages().
    *
    * @param[in] handle        Mapping to unmap
    * @returns Error code:
    * -            vmiop_success:          Successful unmapping
    * -            vmiop_error_not_found:  Not a guest mapping
    */
   vmiop_error_t
   (*unmap_guest_memory)(vmiop_handle_t handle);


   /**
    * Define a region of guest pseudo-physical address space within which
    * later mappings may be made.
    *
    * @param[in] range_length  Length of address range to define
    * @param[in] emul_callback Pointer to a callback routine, which will be
    *        called on any read or write to the range. If null, the region
    *        is meant to direct-mapped into guest pseudo-physical address space.
    * @param[in] private_object Pointer private to the caller, which will be
    *        passed to the callback routine on any call.
    * @param[in] address_space Emulation space type (MMIO space or I/O register space)
    * @param[out] handle for region
    * @returns Error code:
    * -            vmiop_success:          Successful allocation
    * -            vmiop_error_inval:      Zero range_length
    * -            vmiop_error_no_address_space:  Specified range not available
    *                                      in the guest.
    */
   vmiop_error_t
   (*create_guest_region)(vmiop_emul_length_t range_length,
                          vmiop_emul_callback_t emul_callback,
                          void *private_object,
                          const vmiop_emul_space_t address_space,
                          vmiop_handle_t *region_handle_p);

   /**
    * Relocate a region of guest pseudo-physical address space.
    *
    * The region and all its mappings are hidden from the guest address space
    * if the range_base is VMIOP_EMUL_ADDR_NONE, or relocated in the guest
    * address space.
    *
    * @param[in] handle for region
    * @param[in] range_base  Pseudo-physical address in the guest domain at
    *         which to start the mapping, or VMIOP_EMUL_ADDR_NONE.
    * @returns Error code:
    * -            vmiop_success:          Successful mapping
    * -            vmiop_error_inval:      Null region handle
    * -            vmiop_error_no_address_space:  Specified range not available
    *                                      in the guest.
    */
   vmiop_error_t
   (*relocate_guest_region)(vmiop_handle_t region_handle,
                            vmiop_emul_addr_t range_base);

   /**
    * Map or unmap a region of the guest's physical address space (physical
    * pages).  If access_mode is read/write or read-only, the guest physical
    * addresses will be backed by specified section of host physical address
    * space (machine pages).  This can be used to expose a physical MMIO
    * device directly to a virtual machine.  If the access_mode is none,
    * the mapping is removed, and the physical_address is effectively ignored.
    *
    * Any prior mapping of the guest pseudo-physical address range is
    * completely replaced.
    *
    * @param[in] region_handle  Handle for mapping region
    * @param[in] machine_physical_address Machine physical address to be
    *          mapped into guest domain
    * @param[in] range_length  Length of address range to map
    * @param[in] range_base  Pseudo-physical address in the guest domain at
    *         which to start the mapping.
    * @param[in] access_mode Access mode (none, read/write, read-only)
    * @returns Error code:
    * -            vmiop_success:          Successful mapping
    * -            vmiop_error_inval:      Zero range_length, or
    *                                      vmiop_access_read_only specified
    *                                      and not supported
    * -            vmiop_error_not_found:  Region handle not found, or
    *                                      region not valid for mapping.
    * -            vmiop_error_no_address_space:  Specified range not available
    *                                      in the guest.
    */
   vmiop_error_t
   (*map_guest_region)(vmiop_handle_t region_handle,
                       vmiop_emul_addr_t machine_physical_address,
                       vmiop_emul_length_t range_length,
                       vmiop_emul_addr_t range_base,
                       vmiop_access_t access_mode);

   /**
    * Pin a set of guest physical pages (PPNs) and return their associated
    * machine physical pages (MPNs).
    *
    * @param[in] ppn_list  Reference to array of guest physical page numbers.
    * @param[out] mpn_list Reference to array of machine physical page numbers.
    *                      Element set to VMIOP_PAGE_NUMBER_NULL if corresponding
    *                      guest PPN is not mapped on the host.
    *                      ppn_list and mpn_list may refer to the same array.
    * @param[in] page_count Count of elements in each array.
    * @param[out] handle for pin request.
    * @returns Error code:
    * -        vmiop_success:      Successful completion
    * -        vmiop_error_inval:  NULL addr_list
    * -        vmiop_error_range:  Table too large
    * -        vmiop_error_not_allowed_in_callback: Cannot pin
    *                              from emulation callback routine.
    */
   vmiop_error_t
   (*pin_guest_pages)(vmiop_ppn_t *ppn_list,
                      vmiop_mpn_t *mpn_list,
                      uint32 page_count,
                      vmiop_handle_t *pin_handle_p);

   /**
    * Unpin a set of guest physical pages (PPNs).
    *
    * All pages from previous pin request are unpinned.  The pin handle
    * is invalidated and any associated structures are removed.
    *
    * @param[in] handle from previous pin request.
    * @returns Error code:
    * -        vmiop_success   Successful completion.
    * -        vmiop_error_not_found:  Handle not found.
    * -        vmiop_error_not_allowed_in_callback: Cannot unpin
    *                          from emulation callback routine.
    */
   vmiop_error_t
   (*unpin_guest_pages)(vmiop_handle_t pin_handle);

} vmiop_if_vpci_vtable_t;

/*@}*/

#endif /* _VMIOPLUGIN_VPCI_H_ */

/*
  ;; Local Variables: **
  ;; mode:c **
  ;; c-basic-offset:4 **
  ;; tab-width:4 **
  ;; indent-tabs-mode:nil **
  ;; End: **
*/
