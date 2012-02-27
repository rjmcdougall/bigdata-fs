/* **********************************************************
 * Copyright (c) 2009 VMware, Inc.  All rights reserved.
 * **********************************************************/

/**
 * @file vmioplugin_system.h
 *
 * @brief
 * Definition of the vmioplugin.system interface.
 */

/**
 * @mainpage vmioplugin_system
 *
 * The vmioplug.system interface provides standard memory management,
 * configuration, logging, and threading primitives for use by plugins.
 *
 * Note that the vmioplugin API does not allow plugins or the virtualization
 * environment to make assumptions about how the other uses threads. The
 * plugin may create threads at any time (using this interface) and it may
 * call other vmioplugin interfaces on any thread. Likewise, the virtualization
 * environment may call a plugin's interfaces on any thread. All interfaces
 * are responsible for their own thread safety.
 */

#ifndef _VMIOPLUGIN_SYSTEM_H_
#define _VMIOPLUGIN_SYSTEM_H_

#include "vmioplugin.h"


/**********************************************************************/
/**
 * @defgroup SystemTypes        System Data Types
 */
/**********************************************************************/
/*@{*/

/**
 * Reference to an initializer function for a new thread.
 * A function of this type is passed to the thread allocation
 * routine, which arranges for it to be called as the main
 * function of the thread, with the handle of the new thread
 * as an argument.  The function is passed a private argument,
 * which was supplied to the thread allocation routine by its
 * caller.
 *
 * @param[in] handle        Handle of the new thread
 * @param[in] private_object Reference to private object
 * @returns No value: thread exits on return.
 */

typedef void
(*vmiop_thread_init_t)(vmiop_handle_t handle,
                       void *private_object);

/**
 * Time in nanoseconds, from an undefined base.   Base may be assumed
 * to be small enough that time will not wrap in the life of the
 * system.
 *
 * Time is guaranteed to monotonically increase, and time must be
 * consistent across all CPUs.
 */

typedef uint64 vmiop_time_t;

/**
 * Reserved value (all ones) for vmiop_time_t, indicating that no
 * limit is desired, when passed as a time limit argument.
 */

#define VMIOP_TIME_NO_LIMIT (~ ((vmiop_time_t) 0))

/**
 * Size of an object
 */

typedef uint64 vmiop_size_t;

/**
 * Log severity level.
 */

typedef enum vmiop_log_level_e {
   vmiop_log_status = 0, /*!< normally recurring events */
   vmiop_log_notice = 1, /*!< normally occurring events */
   vmiop_log_error = 2, /*!< non-fatal errors */
   vmiop_log_fatal = 3 /*!< fatal errors */
} vmiop_log_level_t;


/*@}*/

/**********************************************************************/
/**
 * @defgroup SystemInterface    System Interface
 */
/**********************************************************************/
/*@{*/

/**
 * Interface name for the current version of the system interface, as
 * defined in this header file.
 */

#define VMIOP_IF_SYSTEM_NAME   "vmioplugin.system.1"

/**
 * Convenience macro: Given an interface, cast that interface's
 * vtable to vmiop_if_system_vtable_s and return it. The interface
 * name must be VMIOP_IF_SYSTEM_NAME.
 */

#define VMIOP_IF_SYSTEM(intf)  ((vmiop_if_system_vtable_t *)(intf)->vtable)

/**
 * Interface vtable definition for the current version of the
 * vmioplugin system interface. (vmioplugin.system.1)
 *
 * This is a singleton interface, so its members do not take a 'self' pointer.
 */

typedef struct vmiop_if_system_vtable_s {

   /**
    * Get the current time (base not defined)
    *
    * @param[out] time_value_p Reference to variable to receive
    *                          the current time
    * @returns Error code:
    * -            vmiop_success:          Successful fetch of time
    * -            vmiop_error_inval:      NULL time_value_p
    */
   vmiop_error_t
   (*get_time)(vmiop_time_t *time_value_p);

   /**
    * Allocate general purpose local memory.
    *
    * @param[in] alloc_length  Length of memory required
    * @param[out] alloc_addr_p Reference to variable to receive
    *         address of allocated memory.  Initial value is
    *         undefined.  Receives the address of the allocated
    *         memory on success, and NULL if the allocation fails.
    * @param[in] clear_memory   If true, allocated memory is set to
    *         all zero bytes.  If false, content of allocated memory
    *         is undefined. If this memory is ever exposed to untrusted
    *         entities, the plugin is responsible for filling every
    *         byte first.
    * @returns Error code:
    * -            vmiop_success:          Successful allocation
    * -            vmiop_error_inval:      NULL alloc_addr_p
    * -            vmiop_error_resource:   Not enough memory
    */
   vmiop_error_t
   (*memory_alloc)(const vmiop_size_t alloc_length,
                   void **alloc_addr_p,
                   const vmiop_bool_t clear_memory);

   /**
    * Free memory that was allocated with memory_alloc().
    *
    * @param[in] alloc_addr    Address to free
    * @returns Error code:
    * -            vmiop_success:          Successful free
    * -            vmiop_error_inval:      Not an allocated block
    */
   vmiop_error_t
   (*memory_free)(void *alloc_addr);

   /**
    * Allocate a new thread.  Thread terminates when initial routine
    * exits.
    *
    * @param[in] private_object    Reference to private object to
    *                              pass to initial routine
    * @param[in] init_p            Reference to initial routine for thread
    * @param[out] handle_p         Reference to variable to receive handle for thread
    * @returns Error code:
    * -            vmiop_success:          Successful allocation
    * -            vmiop_error_inval:      NULL init_routine or handle_p
    * -            vmiop_error_resource:   Memory or other resource unavailable
    */
   vmiop_error_t
   (*thread_alloc)(void *private_object,
                   vmiop_thread_init_t init_p,
                   vmiop_handle_t *handle_p);

   /**
    * Allocate a thread event variable.
    *
    * @param[out] handle_p  Reference to variable to receive handle
    *                       for event variable
    * @returns Error code:
    * -            vmiop_success:          Successful initialization
    * -            vmiop_error_inval:      NULL handle_p
    * -            vmiop_error_resource:   Memory or other resource
    *                                      unavailable
    */
   vmiop_error_t
   (*event_alloc)(vmiop_handle_t *handle_p);

   /**
    * Free a thread event variable.
    *
    * @param[in] handle        Handle for the event variable to free
    * @returns Error code:
    * -            vmiop_success:          Successful release
    * -            vmiop_error_inval:      Handle is VMIOP_HANDLE_NULL
    * -            vmiop_error_not_found:  Handle does not reference
    *                                      an event variable
    */
   vmiop_error_t
   (*event_free)(vmiop_handle_t handle);

   /**
    * Wait on a thread event variable.  If the third
    * argument is true, clear the event on a successful wait.
    * A call with a time_value of 0 and a request to clear
    * the event will unconditionally leave the event cleared
    * without waiting.  A call with a variable which no
    * thread ever posts will simply wait for time.  Note
    * that time_value is an absolute time, not the amount
    * of time to wait.   A time_value value in the past is
    * the same as a time_value of 0.
    *
    *
    * @param[in] handle        Event variable handle
    * @param[in] time_value    Time to wait (VMIOP_TIME_NO_LIMIT
    *                          if no timeout, 0 to just test the
    *                          variable)
    * @param[in] clear_before_return If true, clear event before
    *                          return on success (event posted)
    * @returns Error code:
    * -            vmiop_success:          Successful wait
    * -            vmiop_error_inval:      handle is VMIOP_HANDLE_NULL
    * -            vmiop_error_not_found:  handle does not specify
    *                                      an event variable
    * -            vmiop_error_timeout:    Time expired before event
    *                                      posted
    */
   vmiop_error_t
   (*event_wait)(vmiop_handle_t handle,
                 vmiop_time_t time_value,
                 vmiop_bool_t clear_before_return);

   /**
    * Post a thread event variable (set it true, and wake one or
    * all threads waiting on the variable).  If wakeup_first is true,
    * and there are multiple waiters, the first waiter is awakened.
    * Otherwise, all waiters are awakened. The variable will be cleared
    * by the first awakened waiter who requested that the variable
    * be cleared when it is waken up. If there are no waiters,
    * the variable is left set.
    *
    * @param[in] handle        Handle for event variable
    * @param[in] wakeup_first  If true, wakeup only first waiter.
    *                          False to wakeup all.
    * @returns Error code:
    * -            vmiop_success:          Successful post
    * -            vmiop_error_inval:      handle is VMIOP_HANDLE_NULL
    * -            vmiop_error_not_found:  handle does to refer to
    *                                      an event variable
    */
   vmiop_error_t
   (*event_post)(vmiop_handle_t handle,
                 vmiop_bool_t wakeup_first);

   /**
    * Allocate a lock variable.
    *
    * @param[in] handle_p  Reference to variable to receive handle
    *                      for lock variable
    * @returns Error code:
    * -            vmiop_success:          Successful initialization
    * -            vmiop_error_inval:      NULL handle_p
    * -            vmiop_error_resource:   Memory or other resource
    *                                      unavailable
    */
   vmiop_error_t
   (*lock_alloc)(vmiop_handle_t *handle_p);

   /**
    * Free a lock variable.
    *
    * @param[in] handle    Handle for the lock variable
    * @returns Error code:
    * -            vmiop_success:          Successful release
    * -            vmiop_error_inval:      handle is VMIOP_HANDLE_NULL
    * -            vmiop_error_not_found:  handle does not refer to
    *                                      a lock variable
    */
   vmiop_error_t
   (*lock_free)(vmiop_handle_t handle);

   /**
    * Acquire a lock.
    *
    * @param[in] handle        Lock variable handle
    * @param[in] try_only      If true, try only (do not wait);
    *                          If false, wait until available
    * @returns Error code:
    * -            vmiop_success:          Lock acquired
    * -            vmiop_error_inval:      handle is VMIOP_HANDLE_NULL
    * -            vmiop_error_not_found:  handle does not refer to
    *                                      a lock variable
    * -            vmiop_error_timeout:    try_only was true and lock
    *                                      was not available
    */
   vmiop_error_t
   (*lock)(vmiop_handle_t handle,
           vmiop_bool_t try_only);

   /**
    * Release a lock.
    *
    * @param[in] handle        Lock variable handle
    * @returns Error code:
    * -            vmiop_success:          Lock released
    * -            vmiop_error_inval:      handle is VMIOP_HANDLE_NULL
    * -            vmiop_error_not_found:  handle does not refer to
    *                                      a lock variable
    */
   vmiop_error_t
   (*unlock)(vmiop_handle_t handle);

   /**
    * Allocate a spinlock variable.
    *
    * @param[in] handle_p  Reference to variable to receive handle
    *                      for lock variable
    * @returns Error code:
    * -            vmiop_success:          Successful initialization
    * -            vmiop_error_inval:      NULL handle_p
    * -            vmiop_error_resource:   Memory or other resource
    *                                      unavailable
    */
   vmiop_error_t
   (*spinlock_alloc)(vmiop_handle_t *handle_p);

   /**
    * Free a spinlock variable.
    *
    * @param[in] handle    Handle for the lock variable
    * @returns Error code:
    * -            vmiop_success:          Successful release
    * -            vmiop_error_inval:      handle is VMIOP_HANDLE_NULL
    * -            vmiop_error_not_found:  handle does not refer to
    *                                      a lock variable
    */
   vmiop_error_t
   (*spinlock_free)(vmiop_handle_t handle);

   /**
    * Acquire a spinlock.
    *
    * @param[in] handle    Lock variable handle
    * @param[in] try_only  If true, try only (do not wait);
    *                      If false, wait until available
    * @returns Error code:
    * -            vmiop_success:          Lock acquired
    * -            vmiop_error_inval:      handle is VMIOP_HANDLE_NULL
    * -            vmiop_error_not_found:  handle does not refer to
    *                                      a lock variable
    * -            vmiop_error_timeout:    try_only was true and lock
    *                                      was not available
    */
   vmiop_error_t
   (*spin_lock)(vmiop_handle_t handle,
                vmiop_bool_t try_only);

   /**
    * Release a spinlock.
    *
    * @param[in] handle    Lock variable handle
    * @returns Error code:
    * -            vmiop_success:          Lock released
    * -            vmiop_error_inval:      handle is VMIOP_HANDLE_NULL
    * -            vmiop_error_not_found:  handle does not refer to
    *                                      a lock variable
    */
   vmiop_error_t
   (*spin_unlock)(vmiop_handle_t handle);

   /**
    * Adds the message to the log stream. If the argument 1 is
    * vmiop_log_fatal, the current virtual machine is terminated
    * and the process exits.
    *
    * @param[in] log_level   Severity level of message
    * @param[in] message_p   Message format string and arguments
    * @returns Error code:
    * -            vmiop_success:          Successful logging
    */
   vmiop_error_t
   (*log)(vmiop_log_level_t log_level,
          const char *message_p,
          ...);

   /**
    * Get a unique identifier for this guest.
    *
    * @param[out] guest_id_p Unique ID of the guest
    * @returns Error code:
    * -            vmiop_success:          Successful
    * -            vmiop_error_inval:      NULL guest_id_p or unknown guest ID.
    */
   vmiop_error_t
   (*get_guest_id)(uint64 *guest_id_p);

   /**
    * Look up a configuration value. This retrieves a value from
    * a read-only key value dictionary for per-plugin options. The
    * actual storage format for this dictionary is environment-specific.
    *
    * @param[in]   key      Name of the config option.
    * @param[out]  value_p  Pointer to a variable to receive a dynamically
    *                       allocated string containing the config value.
    *                       Value is undefined on entry, and on exit it will
    *                       always be either a valid string pointer or NULL.
    *                       If non-NULL, the caller must free this string
    *                       using memory_free().
    * @returns Error code:
    * -            vmiop_success:          Successful
    * -            vmiop_error_inval:      NULL key or value_p
    * -            vmiop_error_not_found:  Config option not defined
    */
   vmiop_error_t
   (*config_get)(const char *key,
                 char **value_p);

} vmiop_if_system_vtable_t;

/*@}*/

#endif /* _VMIOPLUGIN_SYSTEM_H_ */

/*
  ;; Local Variables: **
  ;; mode:c **
  ;; c-basic-offset:4 **
  ;; tab-width:4 **
  ;; indent-tabs-mode:nil **
  ;; End: **
*/
