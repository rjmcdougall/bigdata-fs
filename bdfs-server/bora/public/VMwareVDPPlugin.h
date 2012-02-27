/* **********************************************************
 * Copyright (C) 2008 VMware, Inc.
 * All Rights Reserved
 * **********************************************************/

/*
 * VMwareVDPPlugin.h --
 *
 * ChangeLog:
 *
 *      1.00 (10/06/2008) Ramesh Dharan <rrdharan@vmware.com>
 *         - Initial version
 *
 *      1.01 (11/08/2008) Ramesh Dharan <rrdharan@vmware.com>
 *         - Tweaked config variable semantics and documentation
 *         - Added VDP_API to specify __cdecl explicitly
 *         - Changed pollDevice flag constants
 *         - moved context variables into the exchanged structures.
 *
 *      1.02 (11/20/2008) Ramesh Dharan <rrdharan@vmware.com>
 *         - Tweaked showCursor in host API
 *         - removed copy and fill notifications from host API
 *         - added useAbsoluteMouse to host API
 *
 *      1.03 (5/20/2008) Dustin Byford <dbyford@vmware.com>
 *         - renamed showCursor to updateCursorPosition
 *         - added setCursorVisibility
 *         - deprecated hideCursor
 *         - deprecated defineCursor
 *         - defineVDPCursor calls affect the cursor immediately
 *
 *      1.04 (5/22/2008) Dan Phung <phung@vmware.com>
 *         - added SetVolume and SetMute
 *         - added clipboard support: VDPClipboardPacket and SendSelection (from
 *           host to guest), and setSelection (from guest to host).
 *
 *      1.05 (8/1/2009) Dan Phung <phung@vmware.com>
 *         - Removed the clipboard related API and structures.
 *
 *      1.06 (8/12/2009) Dan Phung <phung@vmware.com>
 *         - Added keyboard VDPKeyboardStatePacket and get/set methods.
 *
 *      1.07 (8/25/2009) Dan Phung <phung@vmware.com>
 *         - Changed input type for SetVolume function.
 *
 *      1.08 (9/16/2009) Dan Phung <phung@vmware.com>
 *         - Added comments pertaining to special usage of the certain audio calls.
 *
 *      1.09 (12/21/2009) Anurag Katiyar <katiyara@vmware.com>
 *         - Added new VDPConnectionResult for VDP connection state reason.
 *
 *      1.10 (1/14/2010) Anurag Katiyar <katiyara@vmware.com>
 *         - Changed typematic delay and typematic period from MAX_INT
 *           to 65535000 milliseconds.
 *
 *      1.11 (3/5/2010) Anurag Katiyar <katiyara@vmware.com>
 *         - Added 4 new errors to VDPConnectionResult (session expired,
 *           manual logout, admin disconnect, disconnect for reconnect).
 *
 *      1.12 (3/8/2010) Anurag Katiyar <katiyara@vmware.com>
 *         - Changed this ChangeLog to switch the revision scheme from 1.x0
 *           (x = 0 to x = 9) to 1.xx (xx = 00 to x = 99).
 *
 *      1.13 (3/23/2010) Anurag Katiyar <katiyara@vmware.com>
 *         - Added VDPCONNECT_SERVER_SVGA_DRIVER_INCOMPATIBLE to
 *           VDPConnectionResult.
 *
 *      1.14 (4/8/2010) Anurag Katiyar <katiyara@vmware.com>
 *         - Added VDPCONNECT_TERA_DISCONNECT_HOST_DRIVER_MANUAL_USER_DISCONNECT and
 *           VDPCONNECT_TERA_DISCONNECT_HOST_DRIVER_INCOMPATIBLE_DRIVER_VERSION to
 *           VDPConnectionResult.
 *
 *      1.14 (6/10/2010) Anurag Katiyar <katiyara@vmware.com>
 *         - Added VDPCONNECT_ENCRYPTION_MISMATCH to
 *           VDPConnectionResult.
 *
 * Introduction
 * ------------
 *
 *      The MKS (Mouse/Keyboard/Screen) is the VMware component responsible for
 *      rendering video and handling user input for a virtual machine. The MKS
 *      component is always connected to and used in concert with a peer
 *      responsible for providing the incoming video/graphics requests and
 *      consuming the captured input device events. The peer could be any of
 *      the following:
 *
 *          (a) The virtual hardware layer of a hypervisor running on
 *              the same machine
 *          (b) A remote control server running inside the hypervisor on a
 *              remote system
 *          (c) A remote control server running as an application inside a
 *              guest virtual machine on a remote system
 *
 *
 * VDP Plugins
 * -----------
 *
 *     A VDP plugin is a dynamically loadable library which acts as an
 *     intermediary between the MKS and its peer. The primary use case for
 *     the VDP plugin infrastructure is to allow a third-party to provide
 *     an alternative encoding and transport mechanism for the peer<->MKS
 *     connection, such as a new network protocol to reduce bandwidth,
 *     while leveraging the MKS video rendering and user input
 *     functionality.
 *
 *     A VDP plugin has three responsibilities:
 *
 *     Input --
 *
 *         The MKS instantiates a set of input device capture backends which
 *         are used to capture physical device (e.g. mouse and keyboard) input
 *         from the user via low-level, OS/platform-specific interfaces. The
 *         captured data is converted into a stream of platform-independent
 *         input events.
 *
 *         A VDP plugin must consume captured input events, via callbacks
 *         provided to and invoked by the MKS.
 *
 *     Rendering --
 *
 *        The VDP plugin is responsible for receiving, interpreting and
 *        rendering video content generated by its peer/server directly onto a
 *        framebuffer.
 *
 *        The memory for the framebuffer itself must be allocated
 *        using MKS-provided allocation functions, however the VDP plugin is
 *        responsible for requesting the appropriate size and other
 *        characteristics of the framebuffer (e.g.  pitch and depth).
 *
 *     Notification --
 *
 *        The VDP plugin is responsible for providing display event
 *        notifications (e.g. update, cursor position, video frame) after
 *        decoding and rendering new content onto the framebuffer.
 *        Notifications are provided by invoking callbacks supplied by the MKS.
 *
 *
 * VDP Plugin Initialization
 * -------------------------
 *
 *     See the comments for VMwareVDPPlugin_GetVersion() and
 *     VMwareVDPPlugin_Construct().
 *
 *     A VDP plugin is enabled and configured by the following VMware
 *     configuration dictionary entries:
 *
 *         mks.vdp.plugin.name = "<basename of plugin dynamic library>"
 *         mks.vdp.plugin.args = "<arg1>,<arg2>,<arg3>"
 *
 * VDP API Usage
 * ----------------------------
 *
 *     Most of the MKS Host API functions provided for use to VDP plugins may
 *     only be called from the MKS thread; other threads must use the Thunk()
 *     API to queue API calls on the MKS thread.  Due to the latency sensitive
 *     nature of audio applications, a small set of these calls can be called
 *     directly to reduce the latency overhead of the thunking mechanism.  These
 *     functions manipulate internal state and do not provide internal locking
 *     or other synchronization, and hence are not inherently
 *     thread-safe. Therefore it is the responsibility of the caller to use the
 *     audio functions in a thread-safe manner.  These functions are:
 *     - playAudio
 *     - pauseAudio
 *     - restartAudio
 */

#ifndef _VMWAREVDPPLUGIN_H_
#define _VMWAREVDPPLUGIN_H_

#include "vm_basic_types.h"
#include "vm_basic_defs.h"
#include "mksScreenTypes.h"
#include "mksInputTypes.h"

#ifndef _WIN32
#ifdef __i386__
#define VDP_API __attribute__((cdecl))
#else // __i386__
#define VDP_API
#endif // __i386__
#define VDP_EXPORT __attribute__((visibility("default")))
#else // _WIN32
#define VDP_API __cdecl
#define VDP_EXPORT __declspec(dllexport)
#endif // _WIN32

/*
 * VDP Types
 */

/*
 * VDP Cursors
 */
typedef enum VDPCursorType {
   VDPCURSOR_ALPHA,
   VDPCURSOR_COLOR,
} VDPCursorType;

/*
 * VDP Connection result
 */
typedef enum VDPConnectionResult
{
    VDPCONNECT_SUCCESS = 0,            // Successful connect/disconnect
    VDPCONNECT_FAILURE,                // Failed to connect or disconnected due to a generic failure
    VDPCONNECT_TIMEOUT,                // Failed to connect or disconnected due to a timeout
    VDPCONNECT_REJECTED,               // Connection rejected
    VDPCONNECT_NETWORK_FAILURE,        // Failed to connect or disconnected due to a network failure
    VDPCONNECT_CONNECTION_LOST,        // Disconnect due to lost connection to server
    VDPCONNECT_SERVER_DISCONNECTED,    // Server initiated generic disconnect
    VDPCONNECT_SERVER_ERROR,           // Server initiated disconnect due to a generic server error
    VDPCONNECT_DISPLAY_NOT_ENOUGH_MEM, // Client's memory is not sufficient for the required display configuration
    VDPCONNECT_RESULT_UNSPECIFIED,     // We dont know the result. We could be disconnected and yet not aware about the reason.
    VDPCONNECT_SERVER_DISCONNECTED_EXPIRED,       // Server initiated disconnect. Session expired due to timeout.
    VDPCONNECT_SERVER_DISCONNECTED_MANUAL_LOGOUT, // User initiated disconnect or logout.
    VDPCONNECT_SERVER_DISCONNECTED_ADMIN_MANUAL,  // Server initiated disconnect. Admin manually disconnected the session from admin ui.
    VDPCONNECT_SERVER_DISCONNECTED_RECONNECT,     // Server initiated disconnect as a precursor to pending reconnect.
    VDPCONNECT_SERVER_SVGA_DRIVER_INCOMPATIBLE,   // Server failed to attach to svgadevtap due to an incompatible version of svga drivers.
    VDPCONNECT_TERA_DISCONNECT_HOST_DRIVER_MANUAL_USER_DISCONNECT,      // Tera 1 host card user disconnect.
    VDPCONNECT_TERA_DISCONNECT_HOST_DRIVER_INCOMPATIBLE_DRIVER_VERSION, // Tera 1 host card driver version mismatch.
    VDPCONNECT_ENCRYPTION_MISMATCH,               // Mismatch in client/server encryption algorithms.
    VDPCONNECT_MAX = 100,                         // Add any new error before this. Marker for our connection state reason boundary value.
} VDPConnectionResult;

/*
 * The alpha cursor image is always 32-bit BGRA with premultiplied
 * alpha.
 */
typedef uint32 *VDPAlphaCursorData;

/*
 * The color cursor type specifies two masks.  The AND mask is bitwise
 * AND'ed with the screen then the XOR mask is XOR'ed with the screen.
 * Bits-per-pixel for each mask is specified by andBpp and xorBpp.
 * Mulit-bpp image data is in BGRX order.  Rows of image data are padded
 * to 32-bit boudaries.
 */
typedef
#include "vmware_pack_begin.h"
struct VDPColorCursorData {
   uint32 andBpp;
   uint8 *andMask;
   uint32 xorBpp;
   uint8 *xorMask;
}
#include "vmware_pack_end.h"
VDPColorCursorData;

typedef
#include "vmware_pack_begin.h"
struct VDPCursor {
   VDPCursorType type;
   uint32 width;
   uint32 height;
   uint32 hotspotX;
   uint32 hotspotY;
   union {
      VDPAlphaCursorData alphaData;
      VDPColorCursorData colorData;
   };
}
#include "vmware_pack_end.h"
VDPCursor;

/*
 * Define VDP specific keyboard state.
 */
typedef uint16 VDPKbdInputLayoutId;
typedef uint16 VDPKbdInputLangId;
#define VDPKBDINPUTLANGID_LANGUAGE_NEUTRAL 0

#define VDP_KEYBOARDSTATE_UPDATE_LEDS           0x00000001
#define VDP_KEYBOARDSTATE_UPDATE_TYPEMATIC      0x00000002
#define VDP_KEYBOARDSTATE_UPDATE_KBDLOCALE      0x00000004

#define VDP_KEYBOARDSTATE_SCROLL_LOCK_ON        0x00000001
#define VDP_KEYBOARDSTATE_NUM_LOCK_ON           0x00000002
#define VDP_KEYBOARDSTATE_CAPS_LOCK_ON          0x00000004
#define VDP_KEYBOARDSTATE_KANA_LOCK_ON          0x00000008

#define VDP_KEYBOARDSTATE_TYPEMATIC_PERIOD_INFINITE 65535000 // 2^16-1
#define VDP_KEYBOARDSTATE_TYPEMATIC_DELAY_INFINITE  65535000 // 2^16-1

#define VDP_KEYBOARD_PACKET_KEY_UP           0x00
#define VDP_KEYBOARD_PACKET_KEY_DOWN         0x01
/* Scan code represents a UTF16 unicode value*/
#define VDP_KEYBOARD_PACKET_UNICODE_SCANCODE 0x02


typedef
#include "vmware_pack_begin.h"
struct VDPKeyboardStatePacket {
   int                  leds;
   int                  typematicDelay;
   int                  typematicPeriod;
   VDPKbdInputLayoutId  layoutId;
   VDPKbdInputLangId    langId;
}
#include "vmware_pack_end.h"
VDPKeyboardStatePacket;

/*
 * Headers for the VDP plugin host API (plugin->MKS) and dispatch (MKS->plugin)
 * tables.  These act like abstract base classes for individual versions of the
 * API and the plugin dispatch interface. Each individual version must begin
 * with these structures.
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

typedef
#include "vmware_pack_begin.h"
struct VMwareVDPPluginHostAPI {
   uint32 version;
   uint32 size;
   void *context;
}
#include "vmware_pack_end.h"
VMwareVDPPluginHostAPI;

typedef
#include "vmware_pack_begin.h"
struct VMwareVDPPluginDispatch {
   uint32 version;
   uint32 size;
   void *context;
}
#include "vmware_pack_end.h"
VMwareVDPPluginDispatch;

/*
 * VDP Plugin Dispatch Table
 *
 *    Declares the functions supplied by the plugin and invoked by the MKS. All
 *    functions will be invoked on the main MKS thread (which also creates and
 *    initializes the plugin).
 */

typedef
#include "vmware_pack_begin.h"
struct VMwareVDPPluginDispatchV1 {
   /*
    * version and size --
    *
    *    Header information to negotiate the subsequent fields.
    */
   uint32 version;
   uint32 size;

   /*
    * context --
    *
    *    Context variable to be passed when invoking plugin functions.
    */
   void *context;

   /*
    * Connect --
    *
    *    Called by the MKS to initialize the plugin's association with a peer.
    *    The format of the connection target string is plugin-specific.
    */
   void (VDP_API *connect)(void *pluginContext, const char *target);

   /*
    * Disconnect --
    *
    *    Called by the MKS to sever the plugin's association with a peer.
    */
   void (VDP_API *disconnect)(void *pluginContext);

   /*
    * Visible --
    *
    *    Called by the MKS to report frontbuffer visibility and focus changes
    *    to the plugin.
    */
   void (VDP_API *visible)(void *pluginContext, Bool visible, Bool focus);

   /*
    * SendMouseEvent --
    *
    *    Called by the MKS to supply a new mouse event to the plugin for
    *    upstream transmission.
    */
   void (VDP_API *sendMouseEvent)(void *pluginContext, const MKSMousePacket *mousePacket);

   /*
    * SendKeyEvent --
    *
    *    Called by the MKS to supply a new key event to the plugin for upstream
    *    transmission.
    */
   void (VDP_API *sendKeyEvent)(void *pluginContext, const MKSKeyboardPacket *keyboardPacket);

   /*
    * AudioFinished --
    *
    *    Called by the MKS to notify you that a set of samples queued with playAudio
    *    has just finished playing.  The 'token' parameter passed in the specific
    *    playAudio call which has finished will be returned in this call.
    */
   void (VDP_API *audioFinished)(void *pluginContext, void *token);

   /*
    * SetDisplayTopology --
    *
    *    Forwards a request from the end-user to change the topology of the display.
    *    The VDP plugin should changes its display topology to match the one
    *    passed in and notify the MKS when the topology has changed via the
    *    notifyDisplayTopology method.
    */
   void (VDP_API *setDisplayTopology)(void *pluginContext, VMRect *displays,
                                      uint32 numDisplays);

   /*
    * SendUngrabEvent --
    *
    *    Send the Ungrab event to the plugin for upstream transmission.
    */
   void (VDP_API *sendUngrabEvent)(void *pluginContext);


   /*
    * SendGrabEvent --
    *
    *    Send the Grab event to the plugin for upstream transmission.
    */
   void (VDP_API *sendGrabEvent)(void *pluginContext, int x, int y);

   /*
    * SendKeyboardState --
    *
    *    Send the KeyboardState to the plugin for upstream transmission.
    */
   void (VDP_API *sendKeyboardState)(void *pluginContext, VDPKeyboardStatePacket *kbdState);
}
#include "vmware_pack_end.h"
VMwareVDPPluginDispatchV1;


/*
 * VDP Plugin Host API Table
 *
 *    Declares the functions supplied by the MKS and invoked by the plugin.
 *    All functions must be invoked on the main MKS thread, except for thunk()
 *    which may be invoked on any thread (including the MKS thread).
 *    Response callbacks will always be fired on the main MKS thread.
 */

typedef void (VDP_API *VMwareVDPPluginHostAPIResponseFn)(void *pluginContext,
                                                         void *callbackContext);

typedef
#include "vmware_pack_begin.h"
struct VMwareVDPPluginHostAPIV1 {
   /*
    * version and size --
    *
    *    Header information to negotiate the subsequent fields.
    */
   uint32 version;
   uint32 size;

   /*
    * context --
    *
    *    Context variable passed back when plugin invokes host API functions.
    */
   void *context;

   /*
    * Thunk --
    *
    *    Request that the MKS invoke the specified function on the MKS thread.
    */
   void (VDP_API *thunk)(void *hostContext,
                         void *callbackContext,
                         VMwareVDPPluginHostAPIResponseFn responseFunction);

   /*
    * PollDevice --
    *
    *    Adds the specified device handle to the main MKS thread poll loop.
    *    Spurious wakeups are possible.
    */
   #define VDP_POLL_DEVICE_FLAG_READ      0x04
   #define VDP_POLL_DEVICE_FLAG_WRITE     0x08
   #define VDP_POLL_DEVICE_FLAG_IS_SOCKET 0x10
   void (VDP_API *pollDevice)(void *hostContext,
                              uint32 flags,
                              uintptr_t deviceHandle,  // platform-specific handle or fd
                              Bool periodic,
                              void *callbackContext,
                              VMwareVDPPluginHostAPIResponseFn responseFunction);

   /*
    * Timer --
    *
    *    Add a time-based callback to the main MKS thread poll loop.
    */
   void (VDP_API *timer)(void *hostContext,
                         Bool periodic,
                         uint64 delay,  // microseconds
                         void *callbackContext,
                         VMwareVDPPluginHostAPIResponseFn responseFunction);

   /*
    * Cancel --
    *
    *    Cancel a previously requested device poll, timer or thunk.
    */
   void (VDP_API *cancel)(void *hostContext,
                          void *callbackContext,
                          VMwareVDPPluginHostAPIResponseFn responseFunction);

   /*
    * Connected --
    *
    *    Informs the MKS of changes in the plugin's connection state. Must be
    *    invoked on the main MKS thread.
    */
   void (VDP_API *connected)(void *hostContext, Bool connected, uint32 error);

   /*
    * Frame Buffer Management
    */

   /*
    * AllocateBuffer --
    *
    *    Called to allocate a new buffer for rendering.
    */
   Bool (VDP_API *allocateBuffer)(void *hostContext, size_t size, uint8 **fb);

   /*
    * FreeBuffer --
    *
    *    Called to free a previously allocated render buffer.
    */
   void (VDP_API *freeBuffer)(void *hostContext, uint8 *fb);

   /*
    * SetFB --
    *
    *    Sets the framebuffer to use for future calls to update().
    *
    *    SetFB takes ownership over the provided buffer pointer. It
    *    will be freed automatically when the plugin is unloaded, or
    *    when a different framebuffer is set.
    */
   void (VDP_API *setFrameBuffer)(void *hostContext, uint8 *fb);

   /*
    * SetMode --
    *
    *    Changes the MKS's video mode.
    */
   void (VDP_API *setMode)(void *hostContext, const MKSDisplayMode *mode);

   /*
    * Drawing Notifications
    */

   /*
    * Update --
    *
    *    Blits a rectangular area from the current framebuffer to the screen.
    */
   void (VDP_API *update)(void *hostContext, int xMin, int yMin, int xMax, int yMax);

   /*
    * Flush --
    *
    *    Marks the end of one frame of drawing. Not all MKS backends
    *    will flush automatically, so plugins must call this function
    *    at the end of every frame where some rendering took place.
    */
   void (VDP_API *flush)(void *hostContext);

   /*
    * VideoFlush --
    *
    *    Called to accelerate video presented in YUV format.  If not
    *    implemented, the video will be converted into 2D updates. The *data
    *    parameter of the videoData parameter must point to data which has been
    *    allocated via the allocateBuffer() API (see above).
    */
   Bool (VDP_API *videoFlush)(void *context, MKSVideoData *videoData);

   /*
    * Mouse and Cursor Support
    */

   /*
    * UseAbsoluteMouse --
    *
    *    Notify the MKS that the server-side can accept absolute pointing
    *    device events.
    */
   void (VDP_API *useAbsoluteMouse)(void *hostContext, Bool useAbsoluteMouse);

   /*
    * DefineCursor --
    *
    *    No longer supported. Use defineVDPCursor instead.
    */
   void (VDP_API *defineCursor)(void *hostContext, MKSCursor *cursor);

   /*
    * UpdateCursorPosition --
    *
    *    Update the cursor position.
    *
    *    This takes effect immediately, and may cause the rendering backend
    *    to flush the current frame of video and begin a new frame.
    */
   void (VDP_API *updateCursorPosition)(void *hostContext, int x, int y);

   /*
    * HideCursor --
    *
    *    No longer supported. Use setCursorVisibility instead.
    */
   void (VDP_API *hideCursor)(void *hostContext);

   /*
    * DefineVDPCursor --
    *
    *    Set a new cursor shape. The cursor can be specified as an
    *    AND/XOR mask, or as BGRA pixels with pre-multiplied alpha.
    *
    *    This takes effect immediately, and may cause the rendering backend
    *    to flush the current frame of video and begin a new frame.
    *
    *    The current cursor shape is state which depends on the
    *    current video mode. For AND/XOR mask cursors, each plane may
    *    either be monochrome (1bpp) or it may be the same color depth
    *    as the current video mode. This means that when the video
    *    mode changes, the cursor shape may become invalid.
    *
    *    Therefore, the VDP plugin is responsible for re-sending the
    *    cursor image (if necessary) after any mode change. Normally
    *    this isn't a big deal, since common windowing systems will
    *    already redefine the cursor after a mode change.
    */
   void (VDP_API *defineVDPCursor)(void *hostContext, VDPCursor *cursor);

   /*
    * OpenAudioStream --
    *
    *    Must be called to notify the MKS of the format of the audio
    *    data to be passed in the playAudio function.  samplingRate is
    *    the sampling rate of the audio, in Hz.  Sample size indicates
    *    the width of a sample in bits.  Num channels indicates the
    *    number of channels per sample (1 for audio, 2 for stereo).
    *    Block size indicates the max number of bytes which can be
    *    specified in a single playAudio command.  Queue length indicates
    *    the maximum number of blocks which can be pending at a time.
    */
   Bool (VDP_API *openAudioStream)(void *hostContext, int samplingRate,
                                   int sampleSize, int numChannels,
                                   int blockSize, int queueLength);

   /*
    * PlayAudio --
    *
    *    Plays a chunk of audio with the format of the last openAudioStream
    *    call.  The blockSize describes the length of the samples buffer,
    *    in bytes.  This must be <= the blockSize specified in openAudioStream.
    *    The token passed in will be returned to you in your audioFinished
    *    callback so you can identify which samples have finished playing.
    *    This call does not require thunking.
    */
   void (VDP_API *playAudio)(void *token, void *samples, int blockSize);

   /*
    * PauseAudio --
    *
    *    Pause playback of the audio stream.  This call does not require thunking.
    */
   void (VDP_API *pauseAudio)();

   /*
    * RestartAudio --
    *
    *    Resume playback of a paused audio stream.  This call does not require
    *    thunking.
    *
    */
   void (VDP_API *restartAudio)();

   /*
    * notifyDisplayTopology --
    *
    *    A notification that the topology of the guest has changed.  This
    *    should be used in addtion to setMode.  setMode should be used to
    *    define the attributes of the framebuffer (color depth, pitch, etc.).
    *    For any particular mode, the plugin can additional call
    *    notifyDisplayTopology to create logical displays within the
    *    framebuffer.  The MKS can use these hints to (for example), position
    *    its window such that each logical display lands exactly on a physical
    *    display attached to the computer.
    *
    *    Typically, each time the mode or topology changes, a plugin will
    *    send a setMode describing the bounding box of all logical displays
    *    followed by a notifyDisplayTopology call to describe the layout of
    *    the displays within that mode.
    */
   void (VDP_API *notifyDisplayTopology)(VMRect *displays, uint32 numDisplays);

   /*
    * setCursorVisibility --
    *
    *    Set the visibility of the cursor.
    */
   void (VDP_API *setCursorVisibility)(void *hostContext, Bool visible);

   /*
    * setVolume --
    *
    * Set the volume for nChannels using an array of volume levels.  A value of
    * 0xFFFF represents full volume, and a value of 0x0 is silence.
    *
    */
   void (VDP_API *setVolume)(uint32 nChannels, int32 *vols);

   /*
    * setMute --
    *
    * Set the Mute value.
    *
    */
   void (VDP_API *setMute)(Bool mute);

   /*
    * setKeyboardState --
    *
    * Set the keyboard state.
    *
    */
   void (VDP_API *setKeyboardState)(VDPKeyboardStatePacket *packet, uint32 updateMask);
}
#include "vmware_pack_end.h"
VMwareVDPPluginHostAPIV1;


/*
 * The remaining functions are exported by the plugin.
 */

/*
 * VMwareVDPPlugin_Init --
 *    Optional, called at load.
 */
VDP_EXPORT void VDP_API VMwareVDPPlugin_Init(void);

/*
 * VMwareVDPPlugin_Exit --
 *    Optional, called at unload.
 */
VDP_EXPORT void VDP_API VMwareVDPPlugin_Exit(void);

/*
 * API/Dispatch Table Exchange:
 *
 * VMwareVDPPlugin_GetVersion --
 * VMwareVDPPlugin_Construct --
 *    Required.
 *
 *    The MKS will call VMwareVDPPlugin_GetVersion(), followed by
 *    VMwareVDPPlugin_Construct() with the plugin's arguments specified in
 *    the config file and the API table at the version requested by the
 *    plugin.
 *
 *    The plugin must return a dispatch table and a parameter
 *    (void *pluginContext) that will be passed to each function in the
 *    dispatch table as events occur.
 *
 *    The plugin must pass the MKS context (void *hostContext) parameter to each
 *    MKS-supplied API function invoked.
 */

VDP_EXPORT unsigned int VDP_API VMwareVDPPlugin_GetVersion(void);

VDP_EXPORT Bool VDP_API
VMwareVDPPlugin_Construct(const char *args,                    // IN
                          const VMwareVDPPluginHostAPI *api,   // IN
                          VMwareVDPPluginDispatch **dispatch); // OUT

#endif /* _VMWAREMKSPLUGIN_H_ */
