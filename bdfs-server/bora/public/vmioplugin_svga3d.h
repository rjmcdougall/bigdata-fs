/* **********************************************************
 * Copyright (c) 2010 VMware, Inc.  All rights reserved.
 * **********************************************************/

/**
 * @file vmioplugin_svga3d.h
 *
 * @brief
 * Definition of the vmioplugin.svga3d interface.
 */

/**
 * @mainpage vmioplugin_svga3d
 *
 * The vmioplugin.svga3d interface abstracts a SVGA3D renderer to the SVGA vGPU.
 */

#ifndef _VMIOPLUGIN_SVGA3D_H_
#define _VMIOPLUGIN_SVGA3D_H_

#include "vmioplugin.h"
#include "vm_basic_types.h"
#include "svga3d_reg.h"

/**********************************************************************/
/**
 * @defgroup Svga3DTypes        SVGA3D Renderer Types
 */
/**********************************************************************/
/*@{*/

/**
 * SVGA3D Port
 */

typedef struct vmiop_svga3d_port_s {

   /**
    * Copy from a Guest Memory Region (GMR).
    *
    * @param[out] dest  Pointer to received the copy of the GMR content.
    * @param[in]  src   Source GMR ID and offset.
    * @param[in]  size  Number of bytes to copy.
    * @returns Success
    */
   Bool
   (*copy_from_guest)(void *dest,
                      SVGAGuestPtr *src,
                      uint32 size);

   /**
    * Copy to a Guest Memory Region (GMR).
    *
    * @param[out] dest  Destination GMR ID and offset to copy into.
    * @param[in]  src   Pointer to source data.
    * @param[in]  size  Number of bytes to copy.
    * @returns Success
    */
   Bool
   (*copy_to_guest)(SVGAGuestPtr *dest,
                    const void *src,
                    uint32 size);

   /**
    * Map a Guest Memory Region (GMR).
    *
    * @param[in]  ptr   Destination GMR ID and offset to copy into.
    * @param[in]  size  Number of bytes to map.
    * @param[in]  flags flags for map.
    * @returns pointer to mapping.
    */
   void *
   (*map_guest_ptr)(SVGAGuestPtr *ptr,
                    uint32 size,
                    uint32 mapFlags);

   /**
    * Unmap a Guest Memory Region (GMR).
    *
    * @returns nothing.
    */
   void
   (*unmap_guest_ptr)(void);

} vmiop_svga3d_port_t;



/**********************************************************************/
/**
 * @defgroup Svga3DInterface    SVGA3D Renderer Interface
 */
/**********************************************************************/
/*@{*/

/**
 * Interface name for the current version of the SVGA3D renderer interface, as
 * defined in this header file.
 */

#define VMIOP_IF_SVGA3D_NAME   "vmioplugin.svga3d.1"

/**
 * Convenience macro: Given an interface, cast that interface's
 * vtable to vmiop_if_svga3d_vtable_s and return it. The interface
 * name must be VMIOP_IF_SVGA3D_NAME.
 */

#define VMIOP_IF_SVGA3D(intf)  ((vmiop_if_svga3d_vtable_t *)(intf)->vtable)

/**
 * Interface vtable definition for the current version of the
 * vmioplugin system interface. (vmioplugin.svga3d.1)
 *
 * This is a singleton interface, so its members do not take a 'self' pointer.
 */

typedef struct vmiop_if_svga3d_vtable_s {

   /**
    * Process one SVGA3D FIFO command.
    *
    * @param[in] port  SVGA3D port.
    * @param[in] id    SVGA3D FIFO command ID.
    * @param[in] size  Size of the command data in bytes.
    * @param[in] data  Pointer to the command data.
    */
   void
   (*process_command)(vmiop_svga3d_port_t *port,
                      uint32 id,
                      uint32 size,
                      const void *data);


   /*
    * DEPRECATED!
    */
   vmiop_error_t
   (*blit_surface_to_bgra)(const SVGA3dSurfaceImageId *pSrcImage,
                           const SVGASignedRect *pSrcRect,
                           uint32 *dstBuffer,
                           uint32 dstStride);

   /**
    *
    * Get the surfaces total length for allocation storage backing.
    *
    * @param[in]  id      ID of the source image.
    * @param[out] length  total surface length.
    * @returns Error code:
    * -            vmiop_success:          success
    * -            vmiop_error_inval:      Invalid parameters
    */
   vmiop_error_t
   (*get_surface)(const uint32 id,
                  uint32 *length);

   /**
    *
    * Get the surface data.
    *
    * @param[in]  id         ID of the source image.
    * @param[out] dstBuffer  buffer which surface data will land.
    * @param[in]  transfer   direction of the transfer.
    * @returns Error code:
    * -            vmiop_success:          success
    * -            vmiop_error_inval:      Invalid parameters
    */
   vmiop_error_t
   (*surface_data)(const uint32 id,
                   uint8 *dstBuffer,
                   SVGA3dTransferType transfer);

   /**
    *
    * Retrieve capabilities.
    *
    * @param[in]  index      ID of the capability
    * @param[out] result     result of capability.
    * @param[out] status     status of capability.
    * @returns Error code:
    * -            vmiop_success:          success
    * -            vmiop_error_inval:      Invalid parameters
    */
   vmiop_error_t
   (*get_capability)(SVGA3dDevCapIndex index,
                     SVGA3dDevCapResult *result,
                     SVGA3dBool *status);

   /**
    * Map the surface which should be in BGRA format.
    *
    * @param[in]  pSrcImage   ID, face, and mipmap level of the desired surface.
    * @param[in]  pSrcRect    Rectangle to map.
    * @param[out] outBuffer   Pointer to the destination buffer.
    * @param[out] outStride   Stride in bytes of the destination buffer.
    * @param[out] outHasAlpha Has the destination buffer got alpha ?.
    * @returns Error code:
    * -            vmiop_success:          Map was succesful
    * -            vmiop_error_inval:      Invalid parameters
    */
   vmiop_error_t
   (*map_surface)(const SVGA3dSurfaceImageId *pSrcImage,
                  const SVGASignedRect *pSrcRect,
                  uint8 **outBuffer,
                  uint32 *outStride,
                  uint8 *outHasAlpha);

   /**
    * Unmap the surface.
    *
    * @param[in]  pSrcImage   ID, face, and mipmap level of the desired surface.
    * @returns Error code:
    * -            vmiop_success:          Unmap was succesful
    * -            vmiop_error_inval:      Invalid parameters
    */
   vmiop_error_t
   (*unmap_surface)(const SVGA3dSurfaceImageId *pSrcImage);

} vmiop_if_svga3d_vtable_t;

/*@}*/

#endif /* _VMIOPLUGIN_SVGA3D_H_ */

/*
  ;; Local Variables: **
  ;; mode:c **
  ;; c-basic-offset:4 **
  ;; tab-width:4 **
  ;; indent-tabs-mode:nil **
  ;; End: **
*/
