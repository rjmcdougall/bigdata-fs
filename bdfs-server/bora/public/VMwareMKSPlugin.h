/* **********************************************************
 * Copyright (C) 2007 VMware, Inc.
 * All Rights Reserved
 * **********************************************************/

#ifndef _VMWAREMKSPLUGIN_H_
#define _VMWAREMKSPLUGIN_H_

/*
 * VMwareMKSPlugin.h --
 *
 * ChangeLog:
 *
 *      1.00 (03/20/2007) Dustin Byford <dbyford@vmware.com>
 *         - Initial version
 *      1.01 (01/28/2008) Kurt Daverman <krd@vmware.com>
 *         - Added videoFlush interface.
 *      1.02 (02/04/2008) Micah Dowty <micah@vmware.com>
 *         - Added guest memory access APIs.
 *
 * Description:
 *
 *      The MKS (Mouse/Keyboard/Screen) is the VMware component
 *      responsible for rendering guest video and handling user input.
 *
 *      VMware SVGA --
 *
 *         The VMware SVGA device is the virtual video hardware exposed
 *         to the guest operating system.  The device's VRAM and command
 *         FIFO are physically backed by the host's system memory.  The
 *         guest performs updates to the framebuffer and sends
 *         accelerated drawing commands over the FIFO to a VMware
 *         process on the host.
 *
 *      HostOps --
 *
 *         MKS HostOps is responsible for receiving drawing commands
 *         from the guest (update, fill, copy, setMode, etc...) and
 *         rendering video on the host display or remote console.
 *         HostOps consists of a tree of backend nodes separated into
 *         three classes: primary, filter, and chained backends.
 *
 *         Primary Backends --
 *
 *         The primary backend owns, manages, and draws to the
 *         guest-visible framebuffer.  A primary backend takes a hostOps
 *         command such as fill(color, x, y, w, h) and performs the
 *         operation on the framebuffer.
 *
 *         Typically the primary backend is the emulate backend which
 *         draws to the framebuffer by performing accelerated operations
 *         in software.  If one of its children does not support an
 *         accelerated command such as fill(), it converts the command
 *         into a simple update and forwards that update() to the child
 *         backend.
 *
 *         Chained Backends --
 *
 *         Chained backends own, manage and draw to a frontbuffer.  The
 *         MKSPlugin backend is a chained backend.
 *
 *         Filter Backends --
 *
 *         A filter backend maintains an intermediate framebuffer.  It
 *         looks like a chained backend to its parent, and a primary
 *         backend to its children.  They are designed to sit above a
 *         set of chained backends and perform some common filtering for
 *         all their children.
 *
 *      MKS Plugins --
 *
 *         A MKS plugin is a dynamically loadable library that exports
 *         some or all of the functionality defined by this header file.
 *         The MKS will load the plugin, exchange a pair of function
 *         tables with version information, and insert a hostOps node on
 *         behalf of the plugin.
 *
 *         Plugin Initialization:
 *
 *         See the comments for VMwareMKSPlugin_GetVersion() and
 *         VMwareMKSPlugin_Construct().
 *
 * To Enable MKS Plugins:
 *
 *      Plugins are enabled and configured by the following VMX config
 *      entries:
 *
 *         mks.plugin.enable = TRUE
 *         mks.plugin.<n> = "<plugin name>,<arg1>,<arg2>,<arg3>"
 *
 *      It is possible to maintain separate host and user configurations
 *      using the additional entries:
 *
 *         mks.plugin.host.<n> = "<plugin name>,<arg1>,<arg2>,<arg3>"
 *         mks.plugin.user.<n> = "<plugin name>,<arg1>,<arg2>,<arg3>"
 *
 *      The plugin libraries will be loaded from the VMware product
 *      install directory under the subdirectory "lib/mksPlugins/" on
 *      non-Windows platforms, and "mksPlugins/" on Windows.
 *
 */
#include "vm_basic_types.h"
#include "vm_basic_defs.h"
#include "mksScreenTypes.h"
#include "mksHostOpsTypes.h"
#include "keycodes.h"

/*
 * Guest pointers are an abstract way of referring to guest-owned
 * memory.  This data structure is defined by svga_reg.h, our
 * definition for the SVGA device protocol.
 *
 * If you are writing both an MKS plugin and guest driver code, you
 * can use this structure to provide asynchronous high-bandwidth
 * communication between the driver and the plugin.
 */

struct SVGAGuestPtr;

/*
 * Headers for the MKS plugin API and dispatch tables.  These act like
 * abstract base classes for individual versions of the API and the
 * plugin dispatch interface. Each individual version must begin with
 * these structures.
 *
 * A single version number is effectively a defined meaning for each
 * valid offset within the structure. We guarantee that the meaning of
 * an existing function will not be changed within the same version.
 *
 * We are free, however, to add additional APIs without changing the
 * version number. The 'size' field identifies the number of APIs or
 * dispatch functions that a particular instance supports.
 *
 * Before using a plugin API, be sure to check the API's size to
 * ensure that it's supported by the version of the MKS your plugin is
 * being used with.
 */

typedef struct VMwareMKSPluginAPI {
   uint32 version;
   uint32 size;
} VMwareMKSPluginAPI;

typedef struct VMwareMKSPlugin {
   uint32 version;
   uint32 size;
} VMwareMKSPlugin;

/*
 * MKS Plugin API Table
 */
typedef struct VMwareMKSPluginAPIV1 {
   /*
    * version and size --
    *
    *    Header information to negotiate the subsequent fields.
    */
   uint32 version;
   uint32 size;

   /*
    * Log --
    *
    *    A printf-style logging function that writes to "vmware.log"
    */
   void (*log)(const char *fmt, ...);

   /*
    * SendMouseEvent --
    *
    *    Called by the plugin to insert a mouse event into the guest's
    *    input queue.  This should not be called from a thread created
    *    by the plugin.
    */
   void (*sendMouseEvent)(int32 x, int32 y, int32 dx, int32 dy, int32 dz,
                          Bool down1, Bool down2,
                          Bool down3, Bool down4,
                          Bool down5, Bool down6);

   /*
    * SendKeyEvent --
    *
    *    Called by the plugin to insert a key event into the guest's
    *    input queue.  This should not be called from a thread created
    *    by the plugin.
    */
   void (*sendKeyEvent)(VScancode key, Bool down);

   /*
    * vmConfigFilePath --
    *
    *    Supplies the path to the configuration file for this VM.  Can be
    *    used to distinguish this instance of the plugin from others.  May
    *    be NULL in the remote MKS.
    */
   const char *vmConfigFilePath;

   /*
    * CopyToGuestPtr --
    *
    *    Copy a memory block from the plugin's address space to a generic
    *    pointer in guest memory. If the copy's size and addresses are all
    *    32-bit aligned, each word will be copied atomically. Returns TRUE
    *    on success, FALSE if there is an access violation or the guest
    *    pointer is bad.
    */
   Bool (*copyToGuestPtr)(struct SVGAGuestPtr *dest, const void *src, uint32 size);

   /*
    * CopyFromGuestPtr --
    *
    *    The inverse of CopyToGuestPtr: Copies from guest memory back to
    *    the plugin's address space.
    */
   Bool (*copyFromGuestPtr)(void *dest, struct SVGAGuestPtr *src, uint32 size);

} VMwareMKSPluginAPIV1;


/*
 * MKS Plugin Dispatch Table
 */
typedef struct VMwareMKSPluginV1 {
   /*
    * version and size --
    *
    *    Header information to negotiate the subsequent fields.
    */
   uint32 version;
   uint32 size;

   /*
    * GetChainedProperties --
    *    Optional.
    *
    *    Called to get the properties structure for a plugin that wishes
    *    to be "chained" under hostOps filter backends.  If left
    *    unimplemented, the plugin's hostOps backend will be placed
    *    directly under the primary backend.  If implemented, the plugin
    *    can request hostOps to perform depth conversion and scaling.
    */
   ChainedProperties (*getChainedProperties)(void *context);

   /*
    * Destroy --
    *    Optional.
    *
    *    Called as a destructor.
    */
   void (*destroy)(void *context);

   /*
    * Update --
    *    Optional.
    *
    *    Called to inform the plugin that an area on the screen has
    *    changed.
    */
   void (*update)(void *context, int xMin, int yMin, int xMax, int yMax);

   /*
    * Flush --
    *    Optional.
    *
    *    Called when the plugin should flush any pending operations.
    */
   void (*flush)(void *context);

   /*
    * SetFB --
    *    Optional.
    *
    *    Called to inform the plugin about the location and size of the
    *    framebuffer.
    */
   void (*setFB)(void *context, FBDesc fbDesc);

   /*
    * SetMode --
    *    Optional.
    *
    *    Called on every mode change to describe the geometry and offset
    *    of the screen.
    */
   void (*setMode)(void *context, MKSDisplayMode *mode);

   /*
    * Hardware Cursor Support
    *
    * DefineCursor --
    *    Optional. 
    *
    *    Set a new cursor shape.  HostOps will insure that the cursor
    *    variable is valid until the next DefineCursor call with a new
    *    cursor or power off (i.e. you don't have to copy it).  Defining
    *    a cursor won't update the visible cursor until it is reshown.
    *
    * ShowCursor --
    *    Optional. 
    *
    *    Show the cursor.  The plugin should update its primary surface.
    *    There will be one showCursor call each time the cursor moves.
    *    If the plugin is capable of erasing the previous cursor
    *    position by itself, it should set the CAP_CURSOR_AUTOERASE
    *    capability bit.  Otherwise, hostOps will use an update to erase
    *    the previous cursor position before the next call to
    *    showCursor.
    *
    * HideCursor --
    *    Optional. 
    *
    *    Hide the cursor.  Plugins that implement showCursor don't
    *    necessarily have to implement hideCursor.  If they do not,
    *    they'll get an update for the cursor box region whenever the
    *    cursor needs to be erased.
    */
   void (*defineCursor)(void *context, MKSCursor *cursor);
   void (*showCursor)(void *context, MKSCursorBox bounds);
   void (*hideCursor)(void *context, MKSCursorBox bounds);

   /*
    * Accelerated Drawing
    *
    * RectROPCopy --
    * RectROPFill --
    *    Optional. 
    *
    *    Called to issue accelerated drawing operations.  If the plugin
    *    returns FALSE, hostOps will convert the accelerated operation
    *    into an update.
    *
    *    Raster op codes use the same encoding as X11, for reference:
    *       clear          0x00     // 0
    *       and            0x01     // src AND dst
    *       and_reverse    0x02     // src AND NOT dst
    *       copy           0x03     // src
    *       and_inverted   0x04     // NOT src AND dst
    *       noop           0x05     // dst
    *       xor            0x06     // src XOR dst
    *       or             0x07     // src OR dst
    *       nor            0x08     // NOT src AND NOT dst
    *       equiv          0x09     // NOT src XOR dst
    *       invert         0x0a     // NOT dst
    *       or_reverse     0x0b     // src OR NOT dst
    *       copy_inverted  0x0c     // NOT src
    *       or_inverted    0x0d     // NOT src OR dst
    *       nand           0x0e     // NOT src OR NOT dst
    *       set            0x0f     // 1
    */
   Bool (*rectROPFill)(void *context, uint32 offset, uint32 pitch,
                       uint32 color, uint32 rop,
                       uint32 x, uint32 y, uint32 w, uint32 h);
   Bool (*rectROPCopy)(void *context, uint32 srcOffset, uint32 srcPitch,
                       uint32 srcx, uint32 srcy, uint32 rop,
                       uint32 dstOffset, uint32 dstPitch,
                       uint32 x, uint32 y, uint32 w, uint32 h);

   /*
    * Timer --
    *    Optional. 
    *
    *    The MKS will insert this function as a poll calback on behalf
    *    of the plugin.  The callback function should return an integer
    *    representing the number of microseconds before the next
    *    callback should fire.  If the function returns -1, the MKS will
    *    stop registering new callbacks. 
    */
   int32 (*timer)(void *context);

   /*
    * Escape --
    *    Optional.
    *
    * SVGA escape is primarily designed to allow 3rd party guest drivers
    * to pass arbitrary data over the SVGA command FIFO and down to the
    * hostOps backends.
    */
   void (*escape)(void *context, uint32 nsID, uint32 size, void *data);

   /*
    * VideoFlush --
    *    Optional.
    *
    *    Called to accelerate video presented in YUV format.  If not
    *    implemented, the video will be converted into 2D updates.
    */
   Bool (*videoFlush)(void *context, MKSVideoData *videoData);

} VMwareMKSPluginV1;


/*
 * The remaining functions are exported by the plugin.
 */

/*
 * VMwareMKSPlugin_Init --
 *    Optional, called at load.
 *
 * void VMwareMKSPlugin_Init(void);
 */

/*
 * VMwareMKSPlugin_Exit --
 *    Optional, called at unload.
 *
 * void VMwareMKSPlugin_Exit(void);
 */
 
/*
 * API/Dispatch Table Exchange:
 *
 * VMwareMKSPlugin_GetVersion --
 * VMwareMKSPlugin_Construct --
 *    Required.
 *
 *    The MKS will call VMwareMKSPlugin_GetVersion(), followed by
 *    VMwareMKSPlugin_Construct() with the plugin's arguments specified in
 *    the config file and the API table at the version requested by the
 *    plugin.
 *
 *    The plugin must return a dispatch table and a parameter
 *    (void *context) that will be passed to each function in the
 *    dispatch table as events occur.
 *
 * unsigned int VMwareMKSPlugin_GetVersion(const char *args);
 * Bool VMwareMKSPlugin_Construct(const char *args,               // IN - from config file
 *                                const VMwareMKSPluginAPI *api,  // IN - from MKS
 *                                VMwareMKSPlugin **dispatch,     // OUT
 *                                void **context);                // OUT
 */

#endif /* _VMWAREMKSPLUGIN_H_ */
