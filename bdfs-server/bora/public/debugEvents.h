/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * debugEvents.h --
 *
 *	Header file defines event data structure which will be used
 *      across guest vmdebug driver, winstub & DCL.
 */

#ifndef _DEBUGEVENTS_H_
#define _DEBUGEVENTS_H_

typedef struct _EXCEPTION_DEBUG_INFO64 {
   EXCEPTION_RECORD64 ExceptionRecord;
   DWORD dwFirstChance;
   DWORD unusedAlignment;
} EXCEPTION_DEBUG_INFO64, *LPEXCEPTION_DEBUG_INFO64;

typedef struct _CREATE_THREAD_DEBUG_INFO64 {
   DWORD64 hThread;
   DWORD64 lpThreadLocalBase;
   DWORD64 lpStartAddress;
} CREATE_THREAD_DEBUG_INFO64, *LPCREATE_THREAD_DEBUG_INFO64;

typedef struct _CREATE_PROCESS_DEBUG_INFO64 {
   DWORD64 hFile;
   DWORD64 hProcess;
   DWORD64 hThread;
   DWORD64 lpBaseOfImage;
   DWORD dwDebugInfoFileOffset;
   DWORD nDebugInfoSize;
   DWORD64 lpThreadLocalBase;
   DWORD64 lpStartAddress;
   DWORD64 lpImageName;
   WORD fUnicode;
} CREATE_PROCESS_DEBUG_INFO64, *LPCREATE_PROCESS_DEBUG_INFO64;

typedef struct _LOAD_DLL_DEBUG_INFO64 {
   DWORD64 hFile;
   DWORD64 lpBaseOfDll;
   DWORD dwDebugInfoFileOffset;
   DWORD nDebugInfoSize;
   DWORD64 lpImageName;
   WORD fUnicode;
} LOAD_DLL_DEBUG_INFO64, *LPLOAD_DLL_DEBUG_INFO64;

typedef struct _UNLOAD_DLL_DEBUG_INFO64 {
   DWORD64 lpBaseOfDll;
} UNLOAD_DLL_DEBUG_INFO64, *LPUNLOAD_DLL_DEBUG_INFO64;

typedef struct _OUTPUT_DEBUG_STRING_INFO64 {
   DWORD64 lpDebugStringData;
   WORD fUnicode;
   WORD nDebugStringLength;
} OUTPUT_DEBUG_STRING_INFO64, *LPOUTPUT_DEBUG_STRING_INFO64;

typedef struct _EXIT_THREAD_DEBUG_INFO64 {
   DWORD dwExitCode;
} EXIT_THREAD_DEBUG_INFO64, *LPEXIT_THREAD_DEBUG_INFO64;

typedef struct _EXIT_PROCESS_DEBUG_INFO64 {
   DWORD dwExitCode;
} EXIT_PROCESS_DEBUG_INFO64, *LPEXIT_PROCESS_DEBUG_INFO64;

typedef struct _RIP_INFO64 {
   DWORD dwError;
   DWORD dwType;
} RIP_INFO64, *LPRIP_INFO64;

typedef struct _VMDEBUG_EVENT64 {
   DWORD dwDebugEventCode;
   DWORD dwProcessId;
   DWORD dwThreadId;
   DWORD unusedAlignment1;
   union {
      EXCEPTION_DEBUG_INFO64 Exception;
      CREATE_THREAD_DEBUG_INFO64 CreateThread;
      CREATE_PROCESS_DEBUG_INFO64 CreateProcessInfo;
      EXIT_THREAD_DEBUG_INFO64 ExitThread;
      EXIT_PROCESS_DEBUG_INFO64 ExitProcess;
      LOAD_DLL_DEBUG_INFO64 LoadDll;
      UNLOAD_DLL_DEBUG_INFO64 UnloadDll;
      OUTPUT_DEBUG_STRING_INFO64 DebugString;
      RIP_INFO64 RipInfo;
   } u;
} VMDEBUG_EVENT64, *LPVMDEBUG_EVENT64;

/* Wrapper to VMDEBUG event structure to accomodate extra information */

typedef struct _VMDEBUG_EVENT_EX64 {
   VMDEBUG_EVENT64 event;
   struct {
      uint64 address;      
      uint64 size;      
   } procName;
} VMDEBUG_EVENT_EX64, *LPVMDEBUG_EVENT_EX64;

#endif	/* _DEBUGEVENTS_H_ */
