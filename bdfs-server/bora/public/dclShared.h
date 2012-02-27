/*
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 *
 *
 */

/*
 * dclShared.h --
 *
 *    Definitions shared between debugStub and DCL.
 *
 *    XXX The name of this file (and that which it defines) should
 *    be named for the debugStub (rather than the DCL).
 *
 */

#ifndef _DCL_SHARED_H_
#define _DCL_SHARED_H_

typedef enum DebugStub_EventType {
   DEBUGSTUB_EVENTTYPE_UNKNOWN = 0,
   DEBUGSTUB_EVENTTYPE_UNHANDLED_EXCEPTION,
   DEBUGSTUB_EVENTTYPE_HANDLED_EXCEPTION,
   DEBUGSTUB_EVENTTYPE_DEBUG_STRING,
   DEBUGSTUB_EVENTTYPE_PROCESS_THREAD_EVENT,
   DEBUGSTUB_EVENTTYPE_BREAKPOINT,
   DEBUGSTUB_EVENTTYPE_WATCHPOINT,
   DEBUGSTUB_EVENTTYPE_STEPPING,
   DEBUGSTUB_EVENTTYPE_STOPAT,
   DEBUGSTUB_EVENTTYPE_MONITOR_BREAK,
   DEBUGSTUB_EVENTTYPE_LOAD_DLL,
   DEBUGSTUB_EVENTTYPE_UNLOAD_DLL,
   DEBUGSTUB_EVENTTYPE_LASTEVENT = 0xffffffff,
} DebugStub_EventType;

typedef enum DebugStub_DCLSignalType {
   DEBUGSTUB_DCLSIGNAL_GUEST_GOING_LIVE = 0,
   DEBUGSTUB_DCLSIGNAL_DRIVER_INCOMPATIBLE,
   DEBUGSTUB_DCLSIGNAL_EVENT_AVAILABLE,
} DebugStub_DCLSignalType;


/* Prefix defining events in strings sent to DCL. */
#define DCL_EVENT_PREFIX "VEvent;"
#define DCL_NONEVENT_READY_STRING "VNonEventReady;"
#define DCL_NONEVENT_STRING "VNonEvent;"
#define DCL_EVENT_STOPAT "VSAEvent;"
#define DCL_NOCMD_SUFFIX "NoCmd;"
#define DCL_NOCMD_STRING "q"DCL_NOCMD_SUFFIX
#define DCL_INTR_SUFFIX "Intr;"
#define DCL_INTR_STRING "q"DCL_INTR_SUFFIX
#define DCL_TEMP_GO_LIVE "int-temp-go-live"
#define DCL_TEMP_GO_LIVE_DONE "int-temp-go-live-done"

#endif /* _DCL_SHARED_H_ */
