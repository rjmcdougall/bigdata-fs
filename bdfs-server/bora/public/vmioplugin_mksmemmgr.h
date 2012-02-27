/* **********************************************************
 * Copyright (c) 2010 VMware, Inc.  All rights reserved.
 * **********************************************************/

/**
 * @file vmioplugin_mksmemmgr.h
 *
 * @brief
 * Definition of the vmioplugin.mksmemmgr interface.
 */

/**
 * @mainpage vmioplugin_mksmemmgr
 *
 * The vmioplugin.mksmemmgr interface exposes the MKS memory manager facilities
 * to vmioplugins, in particular the renderer vmioplugin.
 */

#ifndef _VMIOPLUGIN_MKSMEMMGR_H_
#define _VMIOPLUGIN_MKSMEMMGR_H_

#include "vmioplugin.h"
#include "vmioplugin_system.h"
#include "vm_basic_types.h"


/**********************************************************************/
/**
 * @defgroup MksMemMgrInterface    Interface to the MKS memory manager
 */
/**********************************************************************/
/*@{*/

/**
 * Interface name for the current version of the mksMemMgr interface, as
 * defined in this header file.
 */

#define VMIOP_IF_MKSMEMMGR_NAME   "vmioplugin.mksmemmgr.1"

/**
 * Convenience macro: Given an interface, cast that interface's
 * vtable to vmiop_if_mksmemmgr_vtable_s and return it. The interface
 * name must be VMIOP_IF_MKSMEMMGR_NAME.
 */

#define VMIOP_IF_MKSMEMMGR(intf)  ((vmiop_if_mksmemmgr_vtable_t *)(intf)->vtable)

/**
 * Interface vtable definition for the current version of the
 * vmioplugin system interface. (vmioplugin.mksmemmgr.1)
 *
 * This is a singleton interface, so its members do not take a 'self' pointer.
 */

typedef struct vmiop_if_mksmemmgr_vtable_s {

   /**
    * Allocate general purpose local memory.
    *
    * @param[in] tag           tag obtained with tag_alloc()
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
    *
    * @returns Error code:
    * -            vmiop_success:          Successful allocation
    * -            vmiop_error_inval:      NULL alloc_addr_p
    * -            vmiop_error_resource:   Not enough memory
    */
   vmiop_error_t
   (*memory_alloc)(uint32 tag,
                   const vmiop_size_t alloc_length,
                   void **alloc_addr_p,
                   const vmiop_bool_t clear_memory);

   /**
    * Allocate and clear general purpose local memory.
    *
    * @param[in] tag           tag obtained with tag_alloc()
    * @param[in] alloc_count   Number of elements
    * @param[in] alloc_size    Size of one element
    * @param[out] alloc_addr_p Reference to variable to receive
    *         address of allocated memory.  Initial value is
    *         undefined.  Receives the address of the allocated
    *         memory on success, and NULL if the allocation fails.
    *
    * @returns Error code:
    * -            vmiop_success:          Successful allocation
    * -            vmiop_error_inval:      NULL alloc_addr_p
    * -            vmiop_error_resource:   Not enough memory
    */
   vmiop_error_t
   (*memory_calloc)(uint32 tag,
                    const vmiop_size_t alloc_count,
                    const vmiop_size_t alloc_length,
                    void **alloc_addr_p);

   /**
    * Grow or shrink a general purpose local memory allocation.
    *
    * @param[in] tag           tag obtained with tag_alloc()
    * @param[in] alloc_length  Length of memory required
    * @param[out] alloc_addr_p Reference to variable to receive
    *         address of allocated memory.  Initial value is
    *         pointer to old address.  Receives the address of the allocated
    *         memory on success, or no change if the allocation fails.
    *
    * @returns Error code:
    * -            vmiop_success:          Successful reallocation
    * -            vmiop_error_inval:      NULL alloc_addr_p or *alloc_addr_p
    * -            vmiop_error_resource:   Not enough memory
    */
   vmiop_error_t
   (*memory_realloc)(uint32 tag,
                     const vmiop_size_t alloc_length,
                     void **alloc_addr_p);

   /**
    * Free memory that was allocated with memory_alloc() or memory_realloc().
    *
    * @param[in] tag           tag obtained with tag_alloc()
    * @param[in] alloc_addr    Address to free
    *
    * @returns Error code:
    * -            vmiop_success:          Successful free
    * -            vmiop_error_inval:      Not an allocated block
    */
   vmiop_error_t
   (*memory_free)(uint32 tag,
                  void *alloc_addr);

   /**
    * Allocate general purpose local memory with alignment.
    *
    * @param[in] tag               tag obtained with tag_alloc()
    * @param[in] alloc_length  Length of memory required
    * @param[in] alloc_align   Alignment required
    * @param[out] alloc_addr_p Reference to variable to receive
    *         address of allocated memory.  Initial value is
    *         undefined.  Receives the address of the allocated
    *         memory on success, and NULL if the allocation fails.
    * @param[in] clear_memory   If true, allocated memory is set to
    *         all zero bytes.  If false, content of allocated memory
    *         is undefined. If this memory is ever exposed to untrusted
    *         entities, the plugin is responsible for filling every
    *         byte first.
    *
    * @returns Error code:
    * -            vmiop_success:          Successful allocation
    * -            vmiop_error_inval:      NULL alloc_addr_p
    * -            vmiop_error_resource:   Not enough memory
    */
   vmiop_error_t
   (*memory_alloc_aligned)(uint32 tag,
                           const vmiop_size_t alloc_length,
                           const vmiop_size_t alloc_align,
                           void **alloc_addr_p,
                           const vmiop_bool_t clear_memory);

   /**
    * Free memory that was allocated with memory_alloc_aligned().
    *
    * @param[in] tag           tag obtained with tag_alloc()
    * @param[in] alloc_addr    Address to free
    *
    * @returns Error code:
    * -            vmiop_success:          Successful free
    * -            vmiop_error_inval:      Not an allocated block
    */
   vmiop_error_t
   (*memory_free_aligned)(uint32 tag,
                          void *alloc_addr);

} vmiop_if_mksmemmgr_vtable_t;

/*@}*/

#endif /* _VMIOPLUGIN_MKSMEMMGR_H_ */

/*
  ;; Local Variables: **
  ;; mode:c **
  ;; c-basic-offset:4 **
  ;; tab-width:4 **
  ;; indent-tabs-mode:nil **
  ;; End: **
*/
