/* **********************************************************
 * Copyright (c) 2009 VMware, Inc.  All rights reserved.
 * **********************************************************/

/**
 * @file vmioplugin.h
 *
 * @brief
 * Interface definitions for the core vmioplugin API.
 */

/**
 * @mainpage vmioplugin
 *
 * The vmioplugin API is a general purpose interface for providing
 * dynamically loadable I/O plugins for use in a virtualization
 * environment. The core vmioplugin API is intended to be independent
 * of virtualization environment and operating system, and also
 * independent of problem domain.
 *
 * In the vmioplugin architecture, modules communicate via unique and
 * versioned interfaces. Once an interface is published, its ABI and
 * semantics are guaranteed not to change. Extensibility is achieved
 * by adding new interfaces, which could represent unique functionality
 * or an incremental enhancement to an existing interface.
 *
 * This guaranteed interface compatibility is designed to allow both
 * forward- and backward-compatibility, in order to decouple the
 * release cycles of plugins from that of the virtualization
 * environment itself. It also allows individual vendors to provide
 * their own value-added functionality by defining new interfaces
 * which may not be part of the official vmioplugin specification.
 *
 * For the best portability and versioning, we never make direct
 * function calls into or out of a plugin. The plugin is bootstrapped
 * via its vmiop_plugin_t structure, where it is initialized and given
 * a reference to the root interface. The plugins can use the root
 * interface to find other interfaces, or provide interfaces that are
 * used by other plugins.
 *
 * This plugin architecture is designed to support plugins which run
 * in userspace, and which handle at most one virtual machine per
 * process. Note that plugins still must be trusted, since it's
 * possible that the I/O emulation process has elevated privilege.
 */

#ifndef _VMIOPLUGIN_H_
#define _VMIOPLUGIN_H_

#include "vm_basic_types.h"


/**********************************************************************/
/**
 * @defgroup CommonTypes     Common type definitions.
 */
/**********************************************************************/
/*@{*/

/**
 * Default NULL pointer value.
 */
#ifndef NULL
#define NULL ((void *) 0)
#endif /* NULL */

/**
 *  Standard error codes for plugin interfaces. Codes defined here
 *  have a consistent meaning in all plugins. Vendor-specific
 *  interfaces can use error numbers vmiop_error_vendor and higher for
 *  their own purposes.
 */

typedef enum vmiop_error_e {
   vmiop_success = 0,                   /*!< successful completion */
   vmiop_error_none = 0,
   vmiop_error_inval = 1,               /*!< invalid parameters */
   vmiop_error_resource = 2,            /*!< resource unavailable */
   vmiop_error_range = 3,               /*!< offset or length range */
   vmiop_error_read_only = 4,           /*!< write to read-only location */
   vmiop_error_not_found = 5,           /*!< object not found */
   vmiop_error_no_address_space = 6,    /*!< not enough address space */
   vmiop_error_timeout = 7,             /*!< wait time expired */

   vmiop_error_vendor = 0x10000         /*!< first vendor-specific error */
} vmiop_error_t;

/**
 * Reference to an opaque object owned by the virtualization
 * environment or another plugin.
 */

typedef uintptr_t vmiop_handle_t;

/**
 * Reserved value to indicate a vmiop_handle_t which never refers
 * to an object.
 */

#define VMIOP_HANDLE_NULL ((vmiop_handle_t) 0)

/**
 * Boolean type.
 */

typedef enum vmiop_bool_e {
   vmiop_false = 0,        /*!< Boolean false */
   vmiop_true = 1          /*!< Boolean true */
} vmiop_bool_t;

/**
 * An interface name.
 *
 * Interfaces are identified by a printable C string. These interface
 * identifiers are opaque, though this specification mandates that
 * they fit into one of the following three namespaces:
 *
 *   1. Official interfaces which are part of the vmioplugin
 *      specification are a dotted tuple beginning with "vmioplugin"
 *      and ending with an interface revision number.
 *
 *      Example: "vmioplugin.system.1"
 *
 *   2. Public vendor-specific interfaces are prefixed in reverse-DNS style.
 *      The remainder of the interface name is vendor-specific, but it
 *      is recommended that these interfaces end with a revision number.
 *
 *      Examples:
 *      "com.vmware.widget-wrangler.15"
 *      "com.nvidia.fluxCapacitor.5"
 *
 *   3. Private interfaces may be specified using a UUID string. This
 *      provides uniqueness without disclosing the nature of the interface
 *      to any third parties.
 *
 *      Example: "4ad4315f-470c-45d2-9cc8-7aaa022f3c03"
 */

typedef const char vmiop_interface_name_t;

/**
 * An interface instance.
 *
 * This is a concrete instance of an interface. Multiple instances
 * of an interface may be registered by one plugin or distinct plugins.
 *
 * As an example, consider a plugin which acts as a driver for a piece
 * of physical hardware. It will have a single interface name which
 * identifies a particular API for access that hardware. For each
 * instance of that device that exists on the physical computer, it
 * will register a new interface instance. Each instance will have the
 * same class name and it may have the same vtable, but the distinct
 * interface pointers can refer to distinct sets of private data
 * within that plugin.
 *
 * This structure is designed to be used as a header in plugin-managed
 * data structures. Only the vmiop_interface_t itself is visible
 * outside the plugin, but the plugin itself may cast the interface
 * pointer into a pointer to its own private data, which contains a
 * vmiop_interface_t as its first member.
 *
 * Every function in an interface's vtable is encouraged to take a
 * pointer to that interface as the first parameter. This should be
 * a vmiop_interface_t* named "self". As an exception, singleton
 * interfaces need not take this parameter.
 */

typedef struct vmiop_interface_s {
   /**
    * Function pointer table for this interface. Its format and
    * semantics are uniquely identified by this interface's name.
    *
    * (This is the first structure member in order to reduce the
    * function call overhead associated with calling an interface
    * method.)
    */
   void *vtable;

   /**
    * The interface name. This is an ASCII string which follows the
    * naming conventions outlined in the definition of
    * vmiop_interface_name_t.
    */
   vmiop_interface_name_t *name;

   /**
    * For interfaces created by a plugin, this will be the plugin's
    * handle. (Every plugin is assigned a unique handle by the system,
    * and this handle is provided to the plugin at initialization.)
    * For interfaces which were created by the system, this will be
    * VMIOP_HANDLE_NULL.
    */
   vmiop_handle_t plugin;

} vmiop_interface_t;

/**
 * Generic data 'put' callback routine.
 *
 * This type defines a reference to a callback routine which may be called
 * to put (write) data, as when saving the state of a virtual machine.
 *
 * @param[in] private_object    Reference to private object passed with
 *                              the callback routine reference.
 * @param[out] buf_p            Reference to buffer containing data to
 *                              be put.
 * @param[in] data_len          Length of data in buffer.
 * @returns Error code:
 * -            vmiop_success   Successful completion.
 * -            vmiop_error_resource Insufficient resources to complete put.
 */
typedef vmiop_error_t
(*vmiop_put_data_t)(void *private_object,
                    void *buf_p,
                    uint32 data_len);

/**
 * Generic data 'get' callback routine.
 *
 * This type defines a reference to a callback routine which may be called
 * to get (read) data, as when restoring the state of a virtual machine.
 *
 * @param[in] private_object    Reference to private object passed with
 *                              the callback routine reference.
 * @param[out] buf_p            Reference to buffer containing data to
 *                              be put.
 * @param[in] buf_len           Length of buffer
 * @param[out] data_len_p       Reference to variable to receive length of
 *                              data read.   A length of zero on a successful
 *                              return indicates end of data.
 * @returns Error code:
 * -            vmiop_success   Successful completion.
 * -            vmiop_error_resource Insufficient resources to complete get.
 */
typedef vmiop_error_t
(*vmiop_get_data_t)(void *private_object,
                    void *buf_p,
                    uint32 buf_len,
                    uint32 *data_len_p);

/*@}*/


/**********************************************************************/
/**
 * @defgroup RootInterface    Root Interface
 *
 * The Root Interface is the interface for managing interfaces. It
 * lets plugins find a single interface, register/unregister an
 * interface, and enumerate interfaces.
 */
/**********************************************************************/
/*@{*/

/**
 * Interface name for the current version of the root interface, as
 * defined in this header file.
 */

#define VMIOP_IF_ROOT_NAME   "vmioplugin.root.1"

/**
 * Flags for interface enumeration callbacks.
 */

typedef enum vmiop_if_enum_flag_e {
   vmiop_if_enum_create   = (1 << 0),     /*!< Interface was just created */
   vmiop_if_enum_destroy  = (1 << 1),     /*!< Interface is about to be destroyed */
   vmiop_if_enum_exists   = (1 << 2),     /*!< Interface already exists */
} vmiop_if_enum_flag_t;

/**
 * Callback for interface enumeration. See enum_interface in
 * vmiop_if_root_vtable_t.
 *
 * @param[in] private_object    Reference to private object passed with
 *                              the callback routine reference.
 * @param[in] interface         One interface that matches the name we're
 *                              enumerating.
 * @param[in] flags             An vmiop_if_enum_flag indicating the purpose
 *                              of this callback invocation.
 */

typedef void
(*vmiop_if_enum_callback_t)(void *private_object,
                            vmiop_interface_t *vmiop_interface,
                            vmiop_if_enum_flag_t flags);

/**
 * Convenience macro: Given an interface, cast that interface's
 * vtable to vmiop_if_root_vtable_s and return it. The interface
 * name must be VMIOP_IF_ROOT_NAME.
 */

#define VMIOP_IF_ROOT(intf)  ((vmiop_if_root_vtable_t *)(intf)->vtable)

/**
 * Interface vtable definition for the current version of the
 * vmioplugin root interface. (vmioplugin.root.1)
 *
 * This is a singleton interface, so its members do not take a 'self' pointer.
 */

typedef struct vmiop_if_root_vtable_s {

   /**
    * Locates an instance of the specified interface. If more than one
    * instance of the interface exists, this function picks one
    * arbitrarily.
    *
    * Use of this function is not recommended for interfaces that are
    * not singletons, or which may be registered and unregistered
    * dynamically while the VM is powered on. The caller will receive
    * no notification if the interface is unregistered, so pointers to
    * dynamically unloadable interfaces may become invalid at any
    * time.
    *
    * @param[in] name         The name of the interface to search for.
    * @param[out] interface_p Reference to variable to receive
    *                         the resulting interface instance pointer.
    *                         Variable is undefined on entry and set to NULL on error.
    * @returns Error code:
    * -            vmiop_success:          Interface found
    * -            vmiop_error_inval:      Any parameter is NULL
    * -            vmiop_error_not_found:  No instances of 'name' exist
    */
   vmiop_error_t (*find_interface)(vmiop_interface_name_t *name,
                                   vmiop_interface_t *interface_p);

   /**
    * Enumerate interfaces. For every interface that matches 'name',
    * invoke a supplied callback.
    *
    * This operation can be synchronous, asynchronous, or a mixture of
    * the two.  If 'flags' contains the vmiop_if_enum_exists bit, we
    * synchronously invoke the provided callback with the
    * vmiop_if_enum_exists flag in order to list all instances of this
    * interface which are already registered.
    *
    * If the vmiop_if_enum_create and/or vmiop_if_enum_destroy flags
    * are specified, this function begins an asynchronous enumeration
    * process. The provided callback will be invoked just after
    * creation and/or just prior to destruction, with the appropriate
    * flag.
    *
    * Asynchronous enumeration must be explicitly cancelled, by
    * passing the returned handle to cancel_enum_interfaces().
    *
    * If a plugin has an outstanding asynchronous enumeration request
    * (with the vmiop_if_enum_destroy flag set) for a particular
    * interface name, it is guaranteed to receive a corresponding
    * callback invocation before the interface instance becomes
    * invalid. Asynchronous enumeration is the only safe way to
    * support interfaces which may come and go dynamically.
    *
    * The provided callback may be executed in an arbitrary execution
    * context, as it may be called synchronously during another
    * plugin's interface registration or unregistration process.
    *
    * @param[in] name            The name of the interface to enumerate instances of.
    * @param[in] flags           The type(s) of enumeration to perform.
    * @param[in] callback        The callback to invoke for each instance found.
    * @param[in] private_object  Optional private object handle for the callback.
    * @param[out] handle_p       If non-NULL, this is a reference to a variable
    *                            where we store a handle that can be used in the
    *                            future to cancel an asynchronous enumeration
    *                            operation. If this enumeration has no asynchronous
    *                            component and handle_p is non-NULL, we store
    *                            VMIOP_HANDLE_NULL here.
    * @returns Error code:
    * -            vmiop_success:          Synchronous enumeration completed and
    *                                      asynchronous enumeration started, if
    *                                      applicable.
    * -            vmiop_error_inval:      'name', or 'callback' are NULL,
    *                                      or 'flags' has an unsupported value.
    *
    */
   vmiop_error_t (*enum_interfaces)(vmiop_interface_name_t *name,
                                    vmiop_if_enum_flag_t flags,
                                    vmiop_if_enum_callback_t callback,
                                    void *private_object,
                                    vmiop_handle_t *handle_p);

   /**
    * Cancel an asynchronous enumeration request which was begun by
    * enum_interfaces. This must be called exactly once on any
    * non-NULL handle returned by enum_interfaces.
    *
    * After this function returns, the corresponding enumeration
    * callback is guaranteed not to be called.
    *
    * @param[in] handle          An enumeration handle to cancel.
    * @returns Error code:
    * -            vmiop_success:          Enumeration was successfully cancelled.
    * -            vmiop_error_inval:      'handle' is VMIOP_HANDLE_NULL
    * -            vmiop_error_not_found:  handle does not reference an asynchronous
    *                                      enumeration request.
    */
   vmiop_error_t (*cancel_enum_interfaces)(vmiop_handle_t handle);

   /**
    * Register a new interface instance. Once the plugin has created
    * an interface instance, this function makes it available to other
    * plugins and to the virtualization environment itself.
    *
    * This function may invoke asynchronous enumeration callbacks that
    * this or other plugins have registered with enum_interfaces().
    *
    * @param[in] interface    The new interface to register. This pointer
    *                         must remain valid until a matching call to
    *                         unregister_interface().
    * @param[out] handle_p    A handle which refers to this registration
    *                         request. This must be passed to unregister_interface().
    * @returns Error code:
    * -            vmiop_success:          Registration completed.
    * -            vmiop_error_inval:      'name', or 'handle_p' are NULL,
    */
   vmiop_error_t (*register_interface)(vmiop_interface_t *vmiop_interface,
                                       vmiop_handle_t *handle_p);

   /**
    * Unregister an interface. This requires the registration handle
    * that was returned by register_interface().
    *
    * This function may invoke asynchronous enumeration callbacks that
    * this or other plugins have registered with enum_interfaces().
    *
    * @param[in] handle       The handle from register_interface()
    * @returns Error code:
    * -            vmiop_success:          Unregistration completed.
    * -            vmiop_error_inval:      'handle' is VMIOP_HANDLE_NULL
    * -            vmiop_error_not_found:  handle does not reference an interface
    *                                      registration request.
    */
   vmiop_error_t (*unregister_interface)(vmiop_handle_t handle);

} vmiop_if_root_vtable_t;

/*@}*/


/**********************************************************************/
/**
 * @defgroup PluginInterfaces Plugin Interfaces
 *
 * This section defines the top-level API for loading, initializing,
 * and finalizing plugins.
 */
/**********************************************************************/
/*@{*/

/**
 * Signature for a vmiop_plugin_t object. This uniquely identifies a
 * particular version of the top-level plugin API. This should change
 * very rarely, as interfaces already provide a finer-grained
 * versioning mechanism.
 */

#define VMIOP_PLUGIN_SIGNATURE "VMIOP_PLUGIN_SIGNATURE_1"

/**
 * Every vmioplugin contains exactly one vmiop_plugin_t structure
 * which is loaded using a well-known symbol name. This is the only
 * symbol that a vmioplugin is guaranteed to have. Plugins should not
 * link to any symbols provided by the virtualization environment. All
 * calls into the virtualization environment or other plugins must be
 * made via interfaces.
 */

#define VMIOP_PLUGIN_SYMBOL "vmiop_plugin"

/**
 * Plugin object
 *
 * Every plugin provides exactly one of these. This structure is
 * visible to the virtualization environment, but not to other
 * plugins. All public functionality in your plugin must be provided
 * via interfaces.
 */

typedef struct vmiop_plugin_s {

   uint32 length;            /*!< Must be set to sizeof(vmiop_plugin_t). */
   const char *signature;    /*!< Pointer to VMIOP_PLUGIN_SIGNATURE string */

   /**
    * Unique name for this plugin. This may be used to identify the
    * plugin for debugging purposes, plus it is used as a unique token
    * to identify a plugin's save_state/restore_state data on disk.
    */
   const char *name;

   /**
    * Pointer to the root interface name this plugin expects.
    * (VMIOP_IF_ROOT_NAME) This provides versioning for the root
    * interface pointer passed to init().
    */
   vmiop_interface_name_t *root_if_name;

   /**
    * Plugin initialization function, called when the plugin is
    * loaded, before any virtual machines are started. This is always
    * the first function call made in a plugin, and it is only called
    * once for any particular in-memory instance of the plugin shared
    * library.
    *
    * This initialization function gives the plugin its unique handle,
    * which it will need later when it registers new interfaces.
    *
    * This function is also provided with a reference to the root
    * interface, in order to bootstrap the interface system.  The
    * plugin can specify which version of the root interface it
    * expects, using root_if_name above.
    *
    * Most plugins which provide interfaces should register those
    * interfaces during init(). If your plugin needs interfaces which
    * are provided by another plugin that may not always load before
    * your plugin, you must either use asynchronous interface
    * enumeration, or you must look for those interfaces during
    * power_on() instead of init().
    *
    * This function is required. The init pointer may not be NULL.
    *
    * @param[in] handle        Handle for this plugin
    * @param[in] root_if       Reference to the requested root interface
    * @returns Error code:
    * -            vmiop_success:          Successful initialization
    * -            vmiop_error_inval:      'handle' or 'root_if' is VMIOP_HANDLE_NULL
    * -            vmiop_error_resource:   Resource allocation error
    * -            vmiop_error_no_address_space: Insufficient address space
    */
   vmiop_error_t (*init)(vmiop_handle_t handle,
                         vmiop_interface_t *root_if);

   /**
    * Plugin shutdown function. This is called once for any
    * particular in-memory instance of the plugin shared library, and
    * it is always the last function call made on a clean shutdown of
    * the virtualization environment.
    *
    * This function is optional. If the pointer is NULL, this has the
    * same effect as a no-op function which always succeeds.
    *
    * @returns Error code:
    * -            vmiop_success:          Successful termination
    * -            vmiop_error_timeout:    Timeout waiting for
    *                                      threads to terminate
    */
   vmiop_error_t (*shutdown)(void);

   /**
    * Notify the plugin that a virtual machine is powering on. This
    * includes powering on for the first time, and powering on just
    * prior to restoring saved state.
    *
    * The plugin must only access per-VM state (such as
    * configuration, or device emulation state) during or after this
    * function is called.
    *
    * power_on and power_off are always paired, and they may be
    * called multiple times per init/shutdown pair. There is at most
    * one VM powered on at a time for a single process.
    *
    * This function is optional. If the pointer is NULL, this has the
    * same effect as a no-op function which always succeeds.
    *
    * @returns Error code:
    * -            vmiop_success:          Successful initialization
    * -            vmiop_error_resource:   Resource allocation error
    * -            vmiop_error_no_address_space: Insufficient address space
    */
   vmiop_error_t (*power_on)(void);

   /**
    * Notify the plugin that a virtual machine is powering off. This
    * function is always paired with power_on. After this function
    * exits, the plugin may not access per-VM state.
    *
    * This function is optional. If the pointer is NULL, this has the
    * same effect as a no-op function which always succeeds.
    *
    * @returns Error code:
    * -            vmiop_success:          Successful initialization
    * -            vmiop_error_timeout:    Timeout waiting for
    *                                      threads to terminate
    */
   vmiop_error_t (*power_off)(void);

   /**
    * Notify the plugin that the virtual machine is experiencing a
    * soft reset. This is a purely opportunistic callback: not all
    * virtualization environments are guaranteed to have the ability
    * to detect a soft reset in all situations, and not all plugins
    * are required to implement this callback.
    *
    * This callback is only necessary if the plugin contains state
    * which should be reset on a soft reset but which can't otherwise
    * be reset by the VM's BIOS or driver stack.
    *
    * In the event of a hard reset, the plugin will see a
    * power_off/power_on sequence instead of a soft_reset.
    *
    * This function is optional. If the pointer is NULL, this has the
    * same effect as a no-op function which always succeeds.
    *
    * @returns Error code:
    * -            vmiop_success:          Successful initialization
    */
   vmiop_error_t (*soft_reset)(void);

   /**
    * Save the state of the emulation for virtual machine suspend.
    *
    * This is called between power_on and power_off. The VM may or
    * may not be halted after saving state.
    *
    * The saved data is tagged as belonging to a plugin with the name
    * given above in the 'name' member of vmiop_plugin_t. This data
    * must remain binary-compatible across plugin versions. The
    * plugin itself is responsible for implementing a suitable
    * compatibility mechanism within its packet stream. If the plugin
    * needs information about the size or version of the saved state,
    * it is responsible for storing that information.
    *
    * Emulation state is written in a packet-oriented rather than a
    * stream-oriented fashion. Each put() in save_state must match an
    * identically sized get() in restore_state.
    *
    * The save_state/restore_state pair MUST store all guest-visible
    * state. The save_state/restore_state operation is required to be
    * invisible to the virtualized operating system.
    *
    * This function is optional. If the pointer is NULL, this has the
    * same effect as a no-op function which always succeeds.
    *
    * @param[in] put_callback      Reference to routine to put data to storage.
    * @param[in] private_object    Reference to private object to be passed
    *                              to put_callback routine.
    * @returns Error code:
    * -            vmiop_success           Successful save.
    * -            vmiop_error_resource    Insufficient resources to save.
    */
   vmiop_error_t (*save_state)(vmiop_put_data_t put_callback,
                               void *private_object);

   /**
    * Restore the state of the emulation for virtual machine resume.
    *
    * This routine will be called after all plugins have been
    * initialized, after power_on but before the virtual machine
    * resumes execution.
    *
    * This function is optional. If the pointer is NULL, this has the
    * same effect as a no-op function which always succeeds.
    *
    * @param[in] get_callback      Reference to routine to get data from
    *                              storage
    * @param[in] private_object    Reference to private object to be passed
    *                              to get_callback routine.
    * @returns Error code:
    * -            vmiop_success           Successful restore.
    * -            vmiop_error_resource    Insufficient resources to restore.
    * -            vmiop_error_inval       Invalid or unsupported state data.
    */
   vmiop_error_t (*restore_state)(vmiop_get_data_t get_callback,
                                  void *private_object);

} vmiop_plugin_t;

/*@}*/

#endif /* _VMIOPLUGIN_H_ */

/*
  ;; Local Variables: **
  ;; mode:c **
  ;; c-basic-offset:4 **
  ;; tab-width:4 **
  ;; indent-tabs-mode:nil **
  ;; End: **
*/
