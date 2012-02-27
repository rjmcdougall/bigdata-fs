/* **********************************************************
 * Copyright 2004 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/
/*
 *  vmount logging
*/

#ifndef _VMOUNTLOG_H_
#define _VMOUNTLOG_H_

#define LOG_FIRST   0
#define LOG_STATUS  0   // Global status messages. Goes into system event log.
#define LOG_ERROR   1
#define LOG_WARNING 2
#define LOG_INFO    3   // high-level debugging (eg: per-disk open, close, shutdown)
#define LOG_DEBUG   4   // low-level debugging (eg: per-IO operations)
#define LOG_TRACE   5   // very detailed per-IO operations
#define LOG_LAST    5


/*
 * Flags for LPVMOUNT_LOG_FN 
 */
#define LOG_TO_FILE      0x1
#define LOG_TO_EVENTLOG  0x2
#define LOG_TO_DEBUGGER  0x4
#define LOG_TO_ALL (LOG_TO_FILE | LOG_TO_EVENTLOG | LOG_TO_DEBUGGER)
#define LOG_TO_DEFAULT_TARGET (LOG_TO_FILE | LOG_TO_DEBUGGER)

// 1K max characters in a messsage
#define MAX_LOG_MESSAGE_SIZE  1024 

typedef void (*LPVMOUNT_LOG_FN)(int level, int flags, int line, LPCSTR, LPCSTR);

#ifdef __cplusplus
extern "C" {
#endif
   void InitLogger(LPCTSTR BaseLogFileName, int logLevel, BOOL bLogToStdout);

   void SetLogLevel(int logLevel);

   void VmountLogA(int logLevel, int flags,
                   int line, LPCSTR file, LPCSTR Msg);

   void VmountLogV(int logLevel, int flags,
                   int line, LPCTSTR file, LPCTSTR pFormat, va_list pArgs);

   void VmountLog(int logLevel, int flags,
                  int line, LPCTSTR file, LPCTSTR pFormat, ...);

   void VmountHexDump(int logLevel, int flags,
                      const char *prefix, unsigned char *data, int size);

   BOOL LogEnabled(int logLevel);

   void CloseLogger();

#ifndef __cplusplus
   // these functions only used in the dll's for backwards compatibility
   void Log(const char* pFormat, ...);
   void Warning(const char* pFormat, ...);
#endif

#ifdef __cplusplus
}
#endif

#define LogStatusStr(val) VmountLog(LOG_STATUS, LOG_TO_ALL, 0, NULL, val)

#define LogErr() VmountLog(LOG_ERROR, LOG_TO_ALL, __LINE__, __FILE__, "")

#define LogErrInt(val) \
VmountLog(LOG_ERROR, LOG_TO_ALL, __LINE__, __FILE__, "Error: %d", val)

#define LogErrIntSafe(val) \
VmountLog(LOG_ERROR, LOG_TO_DEBUGGER, __LINE__, __FILE__, "Error: %d", val)

#define LogErrStr(val) VmountLog(LOG_ERROR, LOG_TO_DEFAULT_TARGET, __LINE__,\
                                 __FILE__, val)

#define LogErrStrALL(val) VmountLog(LOG_ERROR, LOG_TO_ALL, __LINE__, __FILE__, val)

#define LogErrStr2(str1, str2 ) VmountLog(LOG_ERROR, LOG_TO_DEFAULT_TARGET, __LINE__,\
                                          __FILE__, _T("%s: %s"),str1,str2)
#define LogLastErr() \
VmountLog(LOG_ERROR, LOG_TO_DEFAULT_TARGET, __LINE__, __FILE__, "Last Error: 0x%x",\
          GetLastError())

#define LOG_NOT_IMPLEMENTED() \
VmountLog(LOG_ERROR, LOG_TO_ALL, __LINE__, __FILE__, "Not Implemented")

#define LogWarningInt(val) \
VmountLog(LOG_WARNING, LOG_TO_ALL, __LINE__, __FILE__, "Warning: %d", val)

#define LogWarningStr(val) VmountLog(LOG_WARNING, LOG_TO_DEFAULT_TARGET, __LINE__,\
                                     __FILE__, val)
#define LogWarningStrALL(val) VmountLog(LOG_WARNING, LOG_TO_ALL, __LINE__, __FILE__,\
                                        val)

#define LOG_NOT_TESTED() VmountLog(LOG_WARNING, 0, NULL, "Not tested at %s, %d",\
                             __FILE__, LOG_TO_ALL, __LINE__)

#define LogInfoInt(val) \
VmountLog(LOG_INFO, LOG_TO_DEFAULT_INFO_TARGET, __LINE__, __FILE__,\
         "Info Code: %d", val)

#define LogInfoStr(val) VmountLog(LOG_INFO, LOG_TO_DEFAULT_TARGET,\
                                  __LINE__, __FILE__, val)

#define LogInfoIntALL(val) \
VmountLog(LOG_INFO, LOG_TO_ALL, __LINE__, __FILE__, "Info Code: %d", val)

#define LogInfoStrALL(val) VmountLog(LOG_INFO, LOG_TO_ALL, __LINE__, __FILE__, val)

#define LogInfoStrSafe(val) VmountLog(LOG_INFO, LOG_TO_DEBUGGER, __LINE__, __FILE__, val)

#define LogDebugInt(val) \
VmountLog(LOG_DEBUG, LOG_TO_DEFAULT_TARGET, __LINE__, __FILE__, "Debug code: %d", val)

#define LogDebugStr(val) VmountLog(LOG_DEBUG, LOG_TO_DEFAULT_TARGET, __LINE__, __FILE__,\
                                   val)

#endif
