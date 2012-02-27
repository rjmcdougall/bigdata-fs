/* **********************************************************
 * Copyright (c) 2009 VMware, Inc.  All rights reserved.
 * **********************************************************/

/**
 * @file vmioplugin_screen.h
 *
 * @brief
 * Definition of the vmioplugin.display and screen
 * interfaces for VMIO plugins.  This interface uses the
 * SWB layer and it must be intialized after that layer
 * in the MKS.
 */

/**
 * @mainpage vmioplugin_screen
 *
 * The vmioplug.vpci interface provides emulation support for displaying
 * pixel data from a VMIO Plugin.
 *
 */

#ifndef _VMIOPLUGIN_SCREEN_H_
#define _VMIOPLUGIN_SCREEN_H_

#include "vm_basic_types.h"
#include "vmioplugin.h"
#include "swb.h"
#include "swbMessageCommon.h"
#include "swbAnnotation.h"


/**********************************************************************/
/**
 * @defgroup PresentationTypes   Presentation Data Types
 */
/**********************************************************************/
/*@{*/

/**********************************************************************/
/**
 * @defgroup ScreenInterface    Screen Interface
 */
/**********************************************************************/
/*@{*/

/**
 * Interface name for the current version of the VPCI interface, as
 * defined in this header file.
 */

#define VMIOP_IF_SCREEN_NAME   "vmioplugin.screen.1"

/**
 * Convenience macro: Given an interface, cast that interface's
 * vtable to vmiop_if_screen_vtable_s and return it. The
 * interface name must be VMIOP_IF_SCREEN_NAME.
 */

#define VMIOP_IF_SCREEN(intf) \
   ((vmiop_if_screen_vtable_t *)(intf)->vtable)

/**
 * Interface vtable definition for the current version of the
 * vmioplugin screen interface. (vmioplugin.screen.1)
 *
 * This is a singleton interface, so its members do not take a 'self'
 * pointer.  (This interface represents one provider of virtual PCI
 * emulation functionality, not one virtual PCI device.)
 */

typedef struct vmiop_if_screen_vtable_s {
   /**
    * Define a new screen ID for the caller and return a handle
    * back to the caller for future reference.
    *
    * @param[in] bounds   Rectangle for maximum extent of the screen.
    * @param[in] handle_p Reference to variable to receive a handle, private
    *        to the environment, for the registration, to be supplied when
    *        removing the registration.  Content of referenced variable
    *        is undefined on entry, and will be set to NULL on any error.
    * @return Error code:
    * -            vmiop_success:          Successful creation.
    * -            vmiop_error_inval:      NULL handle_p
    * -            vmiop_error_not_found:  screenId is not valid.
    */
   vmiop_error_t
   (*define_screen)(VMRect *bounds, vmiop_handle_t *handle_p);

   /**
    * Destroy a screen previously defined.
    *
    * @param[in] handle Handle of screen to destroy (as returned on define_screen).
    * @return Error code:
    * -            vmiop_success:          Successful unregistration
    * -            vmiop_error_inval:      handle is VMIOP_HANDLE_NULL
    * -            vmiop_error_not_found:  Handle does not refer to a
    *                                      valid screen.
    */
   vmiop_error_t
   (*destroy_screen)(vmiop_handle_t handle);

   /**
    * Send the message to the window and compositiing layer.
    *
    * @param[in] handle    Handle from define screen call.
    * @param[in] msg       SWB message.
    *
    * @return Error code:
    * -            vmiop_success:          Successful unregistration
    * -            vmiop_error_not_found:  screenId is not valid.
    */
   vmiop_error_t
   (*deliver_message)(vmiop_handle_t handle, SWBMessage *msg);

   /**
    * Change the visible screens in the backend.  This can make
    * the plugin screens visible or hidden.
    *
    * @param[in] handle    Handle from define screen call.  If this is
    *                      VMIOP_HANDLE_NULL then we turn off this
    *                      display and go back to VGA or default.
    * @param[in] visible   TRUE if SWB will display the screen.
    *                      FALSE if SWB will display VGA or some
    *                      other screen.
    * @return Error code:
    * -            vmiop_success:          Successful unregistration
    * -            vmiop_error_not_found:  screenId is not valid.
    */
   vmiop_error_t
   (*update_visibility)(vmiop_handle_t handle, Bool visible);

   /**
    * Send an end frame message to the backend.
    *
    * @param[in] handle    Handle from define screen call.
    * @param[in] msg       MKSSMT_END_FRAME SWB message header.
    * @return Error code:
    * -            vmiop_success:          Successful unregistration
    * -            vmiop_error_not_found:  screenId is not valid.
    */
   vmiop_error_t
   (*end_frame)(vmiop_handle_t handle, SWBMsgEndFrame *msg);
} vmiop_if_screen_vtable_t;


#endif /* _VMIOPLUGIN_SCREEN_H_ */

/*
  ;; Local Variables: **
  ;; mode:c **
  ;; c-basic-offset:4 **
  ;; tab-width:4 **
  ;; indent-tabs-mode:nil **
  ;; End: **
*/
