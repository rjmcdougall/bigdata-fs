/* **********************************************************
 * Copyright 2006 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * spiMacOS.h --
 *
 *      Declarations for unexported types and functions used in the
 *      Mac OS UI and MKS.  These are used to pass an OpenGL surface
 *      between the UI and the MKS, so the MKS can render directly
 *      inside the UI's window.
 */

/*
 * TODO: We've been told that these calls will eventually be made
 * public, but have very little chance of being modified (having
 * stayed the same since 10.0) underneath us.
 *
 * These are correct as of Mac OS X 10.4.7.
 */

#ifndef _SPI_MACOS_H_
#define _SPI_MACOS_H_

#include <OpenGL/OpenGL.h> // for CGLContextObj
#include <ApplicationServices/ApplicationServices.h> // for CGRect
#include <CoreFoundation/CoreFoundation.h>  // CFStringRef, CFBooleanRef

typedef struct CGRect CGSRect;
typedef struct CGPoint CGSPoint;

/*
 * Unexported types.
 */
typedef int CGSConnectionID;
typedef int CGSWindowID;
typedef int CGSWindowSharingState;
typedef int CGSSurfaceCount;
typedef int CGSSurfaceID;
typedef int CGSError;
typedef int CGSWorkspaceID;
typedef int CGSSeed;
typedef char CGSBool;
typedef CGSSurfaceID *CGSSurfaceIDList;

/*
 * These names are derived from the "com.apple.coregraphics.*" names
 * in the window server's built-in cursor table.
 */
typedef enum {
   kCGLSystemArrowCursor = 0,
   kCGLSystemIBeamCursor = 1,
   kCGLSystemIBeamXORCursor = 2,
   kCGLSystemAliasCursor = 3,      // An arrow with a smaller arrow in the corner
   kCGLSystemCopyCursor = 4,       // An arrow with a plus sign in the corner
   kCGLSystemMoveCursor = 5,
   kCGLSystemArrowCtxCursor = 6,   // An arrow with a horizontal grid in the corner
   kCGLSystemWaitCursor = 7,       // Beachball, animated by the kernel!
   kCGLSystemEmptyCursor = 8,      // Hidden
} CGSSystemDefinedCursor;

#ifdef __x86_64__
typedef double CGSFloat;
#else
typedef float CGSFloat;
#endif

/*
 * Unexported constants.
 */
#define kCGSWindowSharePublic 2
#ifndef kCGLCEMPEngine
#define kCGLCEMPEngine 313
#endif

/*
 * Unexported Core Graphics functions.
 */

extern CGSError CGSSetWindowSharingState(const CGSConnectionID cid,
                                        CGSWindowID wid,
                                        CGSWindowSharingState shareState);
extern CGSConnectionID _CGSDefaultConnection();
extern CGSConnectionID CGSMainConnectionID();
extern CGSError CGSSetWindowSharingState(const CGSConnectionID cid,
                                         CGSWindowID wid,
                                         CGSWindowSharingState shareState);
extern CGSError CGSGetSurfaceCount(const CGSConnectionID cid,
                                   CGSWindowID wid,
                                   CGSSurfaceCount *cnt);
extern CGSError CGSGetSurfaceList(const CGSConnectionID cid,
                                  CGSWindowID wid,
                                  CGSSurfaceCount listCapacity,
                                  CGSSurfaceIDList list,
                                  CGSSurfaceCount *listCount);
extern CGSError CGSGetSurfaceBounds(CGSConnectionID cid,
                                    CGSWindowID wid,
                                    CGSSurfaceID sid,
                                    CGSRect *bounds);
extern CGSError CGSGetWindowBounds(CGSConnectionID cid,
                                   CGSWindowID wid,
                                   CGSRect *bounds);
extern CGSError CGSSetWindowAlpha(CGSConnectionID cid,
                                  CGSWindowID wid,
                                  float alpha);
extern CGSError CGSFindWindowByGeometry(const CGSConnectionID cid,
                                        int zero,
                                        int one,
                                        int zero2,
                                        CGSPoint *globalPoint,
                                        CGSPoint *hostWindowPoint,
                                        CGSWindowID *hostWindowId,
                                        CGSConnectionID *hostWindowCID);
extern CGSError CGSIsZoomed(CGSConnectionID cid, CGSBool *out);

extern CGSError CGSSetConnectionProperty(const CGSConnectionID cid,
                                         const CGSConnectionID cid2,
                                         CFStringRef property, CFBooleanRef value);

typedef CGSError (*CGSSetConnectionPropertyFn)(const CGSConnectionID cid,
                                               const CGSConnectionID cid2,
                                               CFStringRef property, CFBooleanRef value);

extern CGSSeed CGSCurrentCursorSeed();

typedef CGSSeed (*CGSCurrentCursorSeedFn)();

extern CGSError CGSConnectionGetPID(const CGSConnectionID cid,
                                    pid_t *pid,
                                    CGSConnectionID cid2);

// XXX: Doesn't seem to work on 64-bit
extern CGSError CGSSetCursorFromPremultipliedDataWithSeed(const CGSConnectionID cid,
                                                          uint32 *dataRGBA,
                                                          int bytesPerLine,
                                                          uint32 *data2,
                                                          int bytesPerline2,
                                                          void *unk_zero,    // Zero
                                                          void *unk_zero_2,  // Zero
                                                          CGSFloat width,
                                                          CGSFloat height,
                                                          CGSFloat hotspotX,
                                                          CGSFloat hotspotY,
                                                          int unk_32,      // Always 32
                                                          int unk_4,       // Always 4
                                                          int unk_8,       // Always 8
                                                          CGSSeed *seed);  // OUT

/*
 * Note that there is also a CGSRegisterCursorWithData2(), which takes
 * two additional parameters for supporting animated cursors. This
 * function only supports single-frame cursors.
 */

extern CGSError CGSRegisterCursorWithData(const CGSConnectionID cid,
                                          const char *cursorName,
                                          CGSBool unk_bool_false,
                                          CGSBool makeCursorCurrent,
                                          CGSBool unk_bool_true,
                                          const void *data1,
                                          int pitch1,
                                          const void *data2,          // All zeroes
                                          int pitch2,
                                          CGSFloat width,
                                          CGSFloat height,
                                          CGSFloat width2,
                                          CGSFloat height2,
                                          CGSFloat hotx,
                                          CGSFloat hoty,
                                          int unk_32,                 // Always 32
                                          int unk_4,                  // Always 4
                                          int unk_8,                  // Always 8
                                          CGSSeed *seed);             // OUT

typedef CGSError (*CGSRegisterCursorWithDataFn)(const CGSConnectionID cid,
                                                const char *cursorName,
                                                CGSBool unk_bool_false,
                                                CGSBool makeCursorCurrent,
                                                CGSBool unk_bool_true,
                                                const void *data1,
                                                int pitch1,
                                                const void *data2,
                                                int pitch2,
                                                CGSFloat width,
                                                CGSFloat height,
                                                CGSFloat width2,
                                                CGSFloat height2,
                                                CGSFloat hotx,
                                                CGSFloat hoty,
                                                int unk_32,
                                                int unk_4,
                                                int unk_8,
                                                CGSSeed *seed);

CGSError CGSSetSystemDefinedCursorWithSeed(const CGSConnectionID cid,
                                           CGSSystemDefinedCursor cursor,
                                           CGSSeed *seed);  // OUT

typedef CGSError (*CGSSetSystemDefinedCursorWithSeedFn)(const CGSConnectionID cid,
                                                        CGSSystemDefinedCursor cursor,
                                                        CGSSeed *seed);  // OUT


/*
 * Unexported OpenGL functions.
 */

extern CGLError CGLSetSurface(const CGLContextObj ctx,
                              const CGSConnectionID cid,
                              CGSWindowID wid,
                              CGSSurfaceID sid);
extern CGLError CGLGetSurface(const CGLContextObj ctx,
                              void *unused,
                              CGSWindowID *wid,
                              CGSSurfaceID *sid);
extern CGLError CGLUpdateContext(const CGLContextObj ctx);

extern CGSError CGSGetWorkspace(const CGSConnectionID cid,
                                CGSWorkspaceID *workspace);
extern CGSError CGSGetWindowWorkspace(const CGSConnectionID cid,
                                      CGSWindowID wid,
                                      CGSWorkspaceID *workspace);
extern CGSError CGSMoveWorkspaceWindowList(const CGSConnectionID cid,
                                           CGSWindowID *wids,
                                           int count,
                                           CGSWorkspaceID workspace);

/*
 * The following CGSConnectionNotifyEvent values were seen when
 * implementing the Spaces change notification callback.  Not all of
 * them are understood.
 */
typedef enum {
  CGSScreenResolutionChangedEvent = 100,
  CGSConnectionNotifyEventUnknown2 = 101,
  CGSConnectionNotifyEventUnknown3 = 102,
  CGSConnectionNotifyEventUnknown4 = 103,
  CGSClientEnterFullscreen = 106,
  CGSClientExitFullscreen = 107,
  CGSConnectionNotifyEventUnknown7 = 750,
  CGSConnectionNotifyEventUnknown8 = 751,
  // Seems to occur when objects are removed (rows/columns), or disabled
  CGSWorkspaceConfigurationDisabledEvent = 761,
  // Seems to occur when objects are added (rows/columns), or enabled
  CGSWorkspaceConfigurationEnabledEvent = 762,
  CGSConnectionNotifyEventUnknown9 = 763,
  CGSConnectionNotifyEventUnknown10 = 764,
  CGSConnectionNotifyEventUnknown11 = 806,
  CGSConnectionNotifyEventUnknown12 = 807,
  /*
   * Seems to occur when applications are launched/quit. Is this a
   * connection being created/destroyed by the application to the
   * window server?
   */
  CGSConnectionNotifyEventUnknown13 = 1201,
  CGSWorkspaceChangedEvent = 1401,
  CGSConnectionNotifyEventUnknown14 = 1409,
  CGSConnectionNotifyEventUnknown15 = 1410,
  CGSConnectionNotifyEventUnknown16 = 1411,
  CGSConnectionNotifyEventUnknown17 = 1412,
  CGSConnectionNotifyEventUnknown18 = 1500,
  CGSConnectionNotifyEventUnknown19 = 1501,
  CGSConnectionNotifyEventUnknown20 = 1700
} CGSConnectionNotifyEvent;

/*
 * Prototype for the Spaces change notification callback.
 *
 * data1 -- returns whatever value is passed to data1 parameter in
 *    CGSRegisterConnectionNotifyProc
 * data2 -- indeterminate (always a large negative integer; seems to
 *    be limited to a small set of values)
 * data3 -- indeterminate (always returns the number '4' for me)
 * userParameter -- returns whatever value is passed to userParameter
 *    in CGSRegisterConnectionNotifyProc
 */

typedef void (*CGConnectionNotifyProc)(int data1,
                                       int data2,
                                       int data3,
                                       void *userParameter);

extern CGSError CGSRegisterConnectionNotifyProc(
   const CGSConnectionID cid,
   CGConnectionNotifyProc function,
   CGSConnectionNotifyEvent event,
   void *userParameter);

extern CGSError CGSRemoveConnectionNotifyProc(
   const CGSConnectionID cid,
   CGConnectionNotifyProc function,
   CGSConnectionNotifyEvent event,
   void *userParameter);

#endif _SPI_MACOS_H_
