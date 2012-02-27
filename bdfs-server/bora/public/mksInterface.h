/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * mksInterface.h --
 *
 *      Interface to MKSInterface library.
 *
 *      This module encapsulates the client side of all interactions
 *      with the MKS.
 *
 *      To use:
 *
 *      Specify notify callbacks for each event in the MKSInterfaceNotifySink
 *      vtable that interests you.  Definitely register for the OnMount
 *      event, and call SetWindow when it happens (you're on your own as far
 *      as creating and managing the window for the MKS to render into).
 *      (You can also call SetWindow(0) if you want the MKS to be invisible
 *      for a while, then feed it its window again later.)
 *      Most of the rest is gravy.
 */


#ifndef _MKSINTERFACE_H_
#define _MKSINTERFACE_H_

#include "mksScreenTypes.h"

typedef struct MKSInterface MKSInterface;
typedef struct MKSInterfaceNotifySink MKSInterfaceNotifySink;


/* Types used by change notifications */
typedef enum MKSGrabState {
   MKSGS_UNGRABBED_HARD,
   MKSGS_UNGRABBED_SOFT,
   MKSGS_GRABBED,
   MKSGS_INVALID
} MKSGrabState;

typedef enum MKSWindowState {
   MKSWS_UNSET,
   MKSWS_WINDOWED,
   MKSWS_FULLSCREEN
} MKSWindowState;

typedef enum MKSGrabType {
   MKSGT_MOUSEMOVE_GRAB,
   MKSGT_MOUSECLICK_GRAB,
   MKSGT_KEYPRESS_GRAB,
   MKSGT_JUST_GRAB
} MKSGrabType;

typedef enum MKSDirectKeyboardFailureReason {
   MKSDKFR_REMOTE_ACCESS,
   MKSDKFR_OTHER           // For now, we don't care to granulate this more
} MKSDirectKeyboardFailureReason;

typedef struct MKSMessageCustomChoice {
   char *name;
   int id;
} MKSMessageCustomChoice;

typedef struct MKSMessageParams {
   // IN:
   char *msgType;        // IN: message type { info, warning, error, etc. }
   char *msgText;        // IN: message text
   char *choices;        // IN: { ok, yesno, retrycancel, retryabort, custom }
   int  iDefaultChoice;  // IN: which choice is default
   int  iCancelChoice;   // IN: which choice to cancel
   int nCustomChoices;   // IN/OPT: count of custom choices
   MKSMessageCustomChoice *customChoices; // IN/OPT: names/ids of custom choices
   // OUT:
   long choice;          // OUT: the user's choice
   long suppress;        // OUT: suppress this msg in future
   // XXX deal with data, password?
} MKSMessageParams;

/*
 * Accessors & other methods:
 *
 * Note there's no way to change client data or notify sink after
 * object instantiation.  This is semi-intentional, but could be changed
 * if anyone needs it.
 */

Bool MKSInterface_GetPresent(MKSInterface *mksif);
Bool MKSInterface_SetWindow(MKSInterface *mksif, int window);
Bool MKSInterface_SetFullScreenDesktop(MKSInterface *mksif, int desktop);
Bool MKSInterface_CheckFocus(MKSInterface *mksif);
Bool MKSInterface_SendCAD(MKSInterface *mksif);
Bool MKSInterface_GetFullScreen(MKSInterface *mksif);
Bool MKSInterface_SetFullScreen(MKSInterface *mksif, Bool fullScreen);
Bool MKSInterface_GetInputGrab(MKSInterface *mksif);
Bool MKSInterface_RequestGrab(MKSInterface *mksif, MKSGrabType reason);
Bool MKSInterface_SetInputReleased(MKSInterface *mksif, Bool release);
Bool MKSInterface_SetAllowButtonMotionUngrab(MKSInterface *mksif, Bool allow);
Bool MKSInterface_SetAllowKeyboardUngrab(MKSInterface *mksif, Bool allow);
int MKSInterface_GetVirtualScreenWidth(MKSInterface *mksif);
int MKSInterface_GetVirtualScreenHeight(MKSInterface *mksif);
Bool MKSInterface_SetClipRect(MKSInterface *mksif, int x, int y, int w, int h);
Bool MKSInterface_SetHookedKeyList(MKSInterface *mksif, const char *keylist);
long MKSInterface_SetGuestSize(MKSInterface *mksif, int w, int h);
Bool MKSInterface_GetSetGuestSizeCapability(MKSInterface* mksif);
Bool MKSInterface_SetAttemptReconnect(MKSInterface *mksif, Bool attemptReconnect);
Bool MKSInterface_Reconnect(MKSInterface *mksif, Bool sslRequired, 
                            const char *sslHostname, const char *sslThumbprint);
int MKSInterface_GetMKSWindow(MKSInterface *mksif, int uiWindow);
Bool MKSInterface_SetDisplayTopology(MKSInterface *mksif,
                                     VMRect displays[], uint32 numDisplays);
Bool MKSInterface_SetDisableHotKeyInsert(MKSInterface *mksif, Bool on);

/*
 * Input and grabbing preferences
 */
Bool MKSInterface_SetGrabOnKeyPress(MKSInterface *mksif, Bool on);
Bool MKSInterface_GetGrabOnKeyPress(MKSInterface *mksif);
Bool MKSInterface_SetGrabOnMouseClick(MKSInterface *mksif, Bool on);
Bool MKSInterface_GetGrabOnMouseClick(MKSInterface *mksif);
Bool MKSInterface_SetGrabOnMouseEnter(MKSInterface *mksif, Bool on);
Bool MKSInterface_GetGrabOnMouseEnter(MKSInterface *mksif);
Bool MKSInterface_SetUngrabOnMouseLeave(MKSInterface *mksif, Bool on);
Bool MKSInterface_GetUngrabOnMouseLeave(MKSInterface *mksif);
Bool MKSInterface_SetHideCursorOnUngrab(MKSInterface *mksif, Bool on);
Bool MKSInterface_GetHideCursorOnUngrab(MKSInterface *mksif);
Bool MKSInterface_IsDirectKeyboardInputAvailable(
        MKSDirectKeyboardFailureReason *reason);

/*
 * Change notification:
 */

struct MKSInterfaceNotifySink {
   void (*OnMountUnmount) (MKSInterface *mksif, void *clientData,
                           Bool present);

   void (*OnGrabStateChanged) (MKSInterface *mksif, void *clientData,
                               MKSGrabState grabState);

   void (*OnReleaseEventChanged) (MKSInterface *mksif, void *clientData,
                                  Bool release);

   void (*OnSizeChanged) (MKSInterface *mksif, void *clientData);

   void (*OnWindowStateChanged) (MKSInterface *mksif, void *clientData,
                                 MKSWindowState windowState);

   void (*OnHookedKeyPress) (MKSInterface *mksif, void *clientData,
                             char *keySpec);

   void (*OnMsg) (MKSInterface *mksif, void *clientData,
                  MKSMessageParams *messageParams);

   void (*OnSetGuestSizeResult) (MKSInterface *mksif, void *clientData, 
				 long jobId, Bool success);

   void (*OnSetGuestSizeCapChanged) (MKSInterface *mksif,
				    void *clientData,
				    Bool capable);
   void (*OnRemoteConnectedChanged) (MKSInterface *mksif,
                                     void *clientData,
                                     Bool connected);

   void (*OnRemoteCanReconnect) (MKSInterface *mksif,
                                 void *clientData,
                                 Bool canReconnect);

   void (*OnMKSWindowChanged) (MKSInterface *mksif,
                               void *clientData);

   void (*OnDisplayTopologyChanged) (MKSInterface *mksif,
                                     void *clientData,
                                     VMRect *displays,
                                     uint32 numDisplays);
};


#endif // _MKSINTERFACE_H_
