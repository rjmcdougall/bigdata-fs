/* ************************************************************************
 * Copyright 2010 VMware, Inc.  All rights reserved. -- VMware Confidential
 * ************************************************************************/
/*
 * cdrom_shared.h --
 *
 *      CD-ROM definitions used by both cdromlib and vmx.
 */

#ifndef _CDROM_SHARED_H_
#define _CDROM_SHARED_H_

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

/*
 * These are the states that the CDROM driver must pass through to correctly
 * register a media change with Windows guests. We cheat and use the same state
 * machine for sense key returns and GET EVENT/STATUS NOTIFICATION (GESN)
 * responses from the GOS.
 *
 * Here is an overview of the states and their purpose:
 *
 *      .-> MEDIA_PRESENT      <---- Default state while media is connected.
 *     /        |
 *    /         v
 *   /      OPEN_REQUEST       <---- The 'user' pressed the open button on the
 *   |       |    |                  drive == notifies GOS that media change is
 *   |       |    |                  about to take place.
 * START     |    v
 *   |       | MEDIA_REMOVAL   <---- Inform GOS that tray is open. For sense key
 *   |       |    |                  replies, we wait here to make sure the GOS
 *   \       |    |                  notices, but only if we think the guest is polling.
 *    \      v    v
 *     `--> NEW_MEDIA_WAIT     <---- Looping wait state while the cdrom is not
 *              |                    connected to any new backend.
 *              v
 *          MEDIA_CHANGED      <---- Inform GOS that a new media is in the 
 *              |                    drive ready to be read.
 *              v
 *          MEDIA_PRESENT
 *
 * The two steady states are MEDIA_PRESENT and NEW_MEDIA_WAIT depending on
 * the drive's connection status.  At vmx poweron time, we need to start out
 * in the state that corresponds to the connection status for performance reasons.
 * Since the only reliable way to determine whether a device will be connected
 * is to wait until we've tried to connect it, we need to postpone this decision
 * until after Device_Finalize.  To do this, we introduce a dummy START state.
 * When we receive the first cdrom packet, we decide whether we should consider
 * ourselves in the MEDIA_PRESENT state or NEW_MEDIA_WAIT state and go from there.
 * Once this decision is made, we should never reenter the start state.
 * 
 *
 * Note: Even if the cycle has been completed by returning the appropriate sense
 *       keys, the first GESN after the change needs to return 'media changed'
 *       information. Therefore, if pendingChangeNotification is set while in
 *       MEDIA_PRESENT state, we jump ahead to the MEDIA_CHANGED state, send the
 *       new-media reply and afterwards back to MEDIA_PRESENT.
 *
 * The above state machine is tuned to work for guests that poll the device.
 * Unfortunately, there are some times, such as if hald is not running, or if
 * we are in an installer, when the guest does not poll for media change. 
 * When some installers say "Insert the next CD", they do not poll for media and
 * only send the next packet once the users clicks "OK".  In this case, they want
 * the instantaneous state of the device, and it had better not be "NOT_PRESENT",
 * which is the sense key we return while in the MEDIA_REMOVED state.
 *
 * Fortunately, MEDIA_REMOVED is the only state the installers seem to not like
 * seeing, so we do a very rough check to see if the guest is polling and
 * skip over MEDIA_REMOVED if we don't think it is (for sense keys only).
 * We simply say that if we first reach the OPEN_REQUEST state at least a few
 * seconds (config tunable) after the last disconnect operation, the guest 
 * probably isn't polling.
 *
 * This means if the user waits a few seconds before clicking "OK" in the
 * installer, it works.  If not, the installer says there is no media.
 * The experience is similar to inserting a physical CD and clicking "OK" before 
 * the tray closes or it spins up, so this seems acceptable.
 *
 * ---
 *
 * The above state machine is for virtual media changes used when we change
 * from one backend to another.  We require information about the physical
 * state of the drive (if raw) in order to fake notifications if the host
 * eats them from under us.  We reuse a subset of these states to capture
 * this.  If the tray is full, we are in MEDIA_PRESENT and if it is empty
 * we are in NEW_MEDIA_WAIT.
 *
 * We are in START on boot or checkpoint resume as well as when we are
 * connected to a non-physical backend.  Whenever we get a TUR or GESN
 * packet for a physical backend in the START state, we switch into
 * either MEDIA_PRESENT or NEW_MEDIA_WAIT depending on the drive's status
 * without faking any change in the guest.
 */

/*
 * CDROM media change state.  Do not change the order of values.
 * If you add states, please add the corresponding ASSERT_ON_COMPILE's
 * to CDROMCheckpoint to ensure consistency across architectures.
 */
typedef enum {
   CDROM_MEDIA_STATE_MUST_BE_FIRST,  // Not a valid state
   CDROM_MEDIA_STATE_MEDIA_PRESENT,
   CDROM_MEDIA_STATE_OPEN_REQUEST,
   CDROM_MEDIA_STATE_MEDIA_REMOVED,
   CDROM_MEDIA_STATE_NEW_MEDIA_WAIT,
   CDROM_MEDIA_STATE_MEDIA_CHANGED,
   CDROM_MEDIA_STATE_START,
   /* Add new states here ONLY or risk breaking checkpoint compat. */
   CDROM_MEDIA_STATE_MUST_BE_LAST,  // Not a valid state
} CDROMMediaState;


/*
 * When handling media class GESNs we differentiate between "No Change" events
 * and non-"No Change" events. The differences affect how priority is assigned
 * to events (see CDROMEventStatus in cdrom.c for details). They also manifest
 * in the physical state change machine: non-"No Change" events are critical
 * for the detection of media changes in the guest, and we go out of our way to
 * detect if they've been eaten by the host.
 */
typedef enum {
   CDROM_QUEUED_EVENT_NONE = 0,
   CDROM_QUEUED_EVENT_NEW_MEDIA,
   CDROM_QUEUED_EVENT_MEDIA_REMOVAL,
} CDROMGESNEvent;

#endif /* ifndef _CDROM_SHARED_H_ */
