/* **********************************************************
 * Copyright (C) 2007 VMware, Inc.
 * All Rights Reserved
 * **********************************************************/

/*
 * vm_windefs.h --
 *
 *      Header containing just enough definitions to compile
 *      Interception Library on Linux. We do not need to use it
 *      in released products - <windows.h> is to be used instead.
 *
 */

#ifndef _VM_WINDEFS_H_
#define _VM_WINDEFS_H_

#ifdef _WIN32

#if (_WIN32_WINNT < 0x0500)  // While it is not global (Tools build)
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0500
#endif

#include <windows.h>
#include <winternl.h>

#pragma warning(push)
#pragma warning(disable: 4005) // macro redefinition
#include <ntstatus.h> // SDK has its own copy of this WDK file
#pragma warning(pop)

#define DEF_PTYPE(type) typedef type * P##type

DEF_PTYPE(DEBUG_EVENT);
DEF_PTYPE(STARTUPINFOA);
DEF_PTYPE(STARTUPINFOW);

#else

#include <sys/mman.h>
#include <sys/types.h>
#include <unistd.h>

/* Not relevant in the happy Linux land. */
#define NTAPI
#define WINAPI
#define IN
#define OUT
#define OPTIONAL

#define FALSE                   0
#define TRUE                    1

#define INVALID_HANDLE_VALUE ((HANDLE)(long)-1)

#define MAX_PATH                260

#define STATUS_SUCCESS                   ((NTSTATUS)0x00000000L)
#define STATUS_NOT_IMPLEMENTED           ((NTSTATUS)0xC0000002L)
#define STATUS_BUFFER_TOO_SMALL          ((NTSTATUS)0xC0000023L)

#define DBG_CONTROL_C                    ((DWORD)0x40010005L)
#define DBG_PRINTEXCEPTION_C             ((DWORD)0x40010006L)
#define DBG_RIPEXCEPTION                 ((DWORD)0x40010007L)

#define WM_APP                  100

#define DLL_PROCESS_ATTACH      1
#define DLL_THREAD_ATTACH       2
#define DLL_THREAD_DETACH       3
#define DLL_PROCESS_DETACH      0

#define PAGE_EXECUTE_READWRITE   0x40

#define TLS_OUT_OF_INDEXES       ((DWORD)0xFFFFFFFF)

#define MAXIMUM_SUSPEND_COUNT    0x7F

#define DEFTYPE(_type, _name)                         \
   typedef _type _name;                               \
   typedef _type * P ## _name, * LP ## _name;         \
   typedef const _type * PC ## _name, * LPC ## _name;

DEFTYPE(void, VOID)
DEFTYPE(char, STR)
DEFTYPE(unsigned char, BYTE)
DEFTYPE(unsigned short, WORD)
DEFTYPE(int, BOOL)
DEFTYPE(unsigned int, UINT)
/*
 * Note: We should use uint32, uint64, ... to ensure
 * the correct size on all platforms.
 */
DEFTYPE(unsigned int, DWORD)
DEFTYPE(unsigned long long, DWORD64)
DEFTYPE(long, LONG)
DEFTYPE(unsigned long, ULONG)
DEFTYPE(unsigned long, ULONG_PTR)
DEFTYPE(unsigned long long, ULONGLONG)
DEFTYPE(long, LRESULT)
DEFTYPE(unsigned int, WPARAM)
DEFTYPE(unsigned int, LPARAM)
DEFTYPE(int, INT_PTR)
DEFTYPE (void *, HANDLE)
DEFTYPE (HANDLE, HINSTANCE)
DEFTYPE (HANDLE, HWND)
DEFTYPE (HANDLE, HMODULE)
DEFTYPE(unsigned long long, SIZE_T)
DEFTYPE(DWORD, NTSTATUS)

/* No Unicode in the testing environment. */
DEFTYPE(char, WSTR)

typedef DWORD (WINAPI *PTHREAD_START_ROUTINE)(LPVOID);
typedef PTHREAD_START_ROUTINE LPTHREAD_START_ROUTINE;

#define MAXIMUM_SUPPORTED_EXTENSION  512
#define SIZE_OF_80387_REGISTERS      80

#define CONTEXT_i386    0x00010000
#define CONTEXT_CONTROL         (CONTEXT_i386 | 0x00000001L) // SS:SP, CS:IP, FLAGS, BP
#define CONTEXT_INTEGER         (CONTEXT_i386 | 0x00000002L) // AX, BX, CX, DX, SI, DI
#define CONTEXT_SEGMENTS        (CONTEXT_i386 | 0x00000004L) // DS, ES, FS, GS
#define CONTEXT_FLOATING_POINT  (CONTEXT_i386 | 0x00000008L) // 387 state
#define CONTEXT_DEBUG_REGISTERS (CONTEXT_i386 | 0x00000010L) // DB 0-3,6,7
#define CONTEXT_EXTENDED_REGISTERS  (CONTEXT_i386 | 0x00000020L) // cpu specific extensions

typedef struct WinDefsFloatingSaveArea {
   DWORD   ControlWord;
   DWORD   StatusWord;
   DWORD   TagWord;
   DWORD   ErrorOffset;
   DWORD   ErrorSelector;
   DWORD   DataOffset;
   DWORD   DataSelector;
   BYTE    RegisterArea[SIZE_OF_80387_REGISTERS];
   DWORD   Cr0NpxState;
} FLOATING_SAVE_AREA;

typedef struct WinDefsContext {
   DWORD ContextFlags;
   DWORD   Dr0;
   DWORD   Dr1;
   DWORD   Dr2;
   DWORD   Dr3;
   DWORD   Dr6;
   DWORD   Dr7;
   FLOATING_SAVE_AREA FloatSave;
   DWORD   SegGs;
   DWORD   SegFs;
   DWORD   SegEs;
   DWORD   SegDs;

   DWORD   Edi;
   DWORD   Esi;
   DWORD   Ebx;
   DWORD   Edx;
   DWORD   Ecx;
   DWORD   Eax;

   DWORD   Ebp;
   DWORD   Eip;
   DWORD   SegCs;
   DWORD   EFlags;
   DWORD   Esp;
   DWORD   SegSs;
   BYTE    ExtendedRegisters[MAXIMUM_SUPPORTED_EXTENSION];
} WinDefsContext;

DEFTYPE(WinDefsContext, CONTEXT)

typedef struct WinDefsSecurityAttributes {
   DWORD   nLength;
   LPVOID  lpSecurityDescriptor;
   BOOL    bInheritHandle;
} WinDefsSecurityAttributes;

DEFTYPE(WinDefsSecurityAttributes, SECURITY_ATTRIBUTES)

typedef struct WinDefsStartupInfoA {
   DWORD   cb;
   LPSTR   lpReserved;
   LPSTR   lpDesktop;
   LPSTR   lpTitle;
   DWORD   dwX;
   DWORD   dwY;
   DWORD   dwXSize;
   DWORD   dwYSize;
   DWORD   dwXCountChars;
   DWORD   dwYCountChars;
   DWORD   dwFillAttribute;
   DWORD   dwFlags;
   WORD    wShowWindow;
   WORD    cbReserved2;
   LPBYTE  lpReserved2;
   HANDLE  hStdInput;
   HANDLE  hStdOutput;
   HANDLE  hStdError;
} WinDefsStartupInfoA;

DEFTYPE(WinDefsStartupInfoA, STARTUPINFOA)

typedef struct WinDefsStartupInfoW {
   DWORD   cb;
   LPWSTR  lpReserved;
   LPWSTR  lpDesktop;
   LPWSTR  lpTitle;
   DWORD   dwX;
   DWORD   dwY;
   DWORD   dwXSize;
   DWORD   dwYSize;
   DWORD   dwXCountChars;
   DWORD   dwYCountChars;
   DWORD   dwFillAttribute;
   DWORD   dwFlags;
   WORD    wShowWindow;
   WORD    cbReserved2;
   LPBYTE  lpReserved2;
   HANDLE  hStdInput;
   HANDLE  hStdOutput;
   HANDLE  hStdError;
} WinDefsStartupInfoW;

DEFTYPE(WinDefsStartupInfoW, STARTUPINFOW)

typedef struct WinDefsProcessInformation {
   HANDLE  hProcess;
   HANDLE  hThread;
   DWORD   dwProcessId;
   DWORD   dwThreadId;
} WinDefsProcessInformation;

DEFTYPE(WinDefsProcessInformation, PROCESS_INFORMATION)

typedef struct WinDefsMemoryBasicInformation {
   PVOID   BaseAddress;
   PVOID   AllocationBase;
   DWORD   AllocationProtect;
   SIZE_T  RegionSize;
   DWORD   State;
   DWORD   Protect;
   DWORD   Type;
} WinDefsMemoryBasicInformation;

DEFTYPE(WinDefsMemoryBasicInformation, MEMORY_BASIC_INFORMATION)

typedef enum WinDefsProcessInfoClass {
   ProcessBasicInformation,
   ProcessQuotaLimits,
   ProcessIoCounters,
   ProcessVmCounters,
   ProcessTimes,
   ProcessBasePriority,
   ProcessRaisePriority,
   ProcessDebugPort,
   ProcessExceptionPort,
   ProcessAccessToken,
   ProcessLdtInformation,
   ProcessLdtSize,
   ProcessDefaultHardErrorMode,
   ProcessIoPortHandlers,
   ProcessPooledUsageAndLimits,
   ProcessWorkingSetWatch,
   ProcessUserModeIOPL,
   ProcessEnableAlignmentFaultFixup,
   ProcessPriorityClass,
   ProcessWx86Information,
   ProcessHandleCount,
   ProcessAffinityMask,
   ProcessPriorityBoost,
   ProcessDeviceMap,
   ProcessSessionInformation,
   ProcessForegroundInformation,
   ProcessWow64Information,
   ProcessImageFileName,
   ProcessLUIDDeviceMapsEnabled,
   ProcessBreakOnTermination,
   ProcessDebugObjectHandle,
   ProcessDebugFlags,
   ProcessHandleTracing,
   ProcessUnusedSpare1,
   ProcessExecuteFlags,
   ProcessResourceManagement,
   ProcessCookie,
   ProcessImageInformation,
   MaxProcessInfoClass
} WinDefsProcessInfoClass;

DEFTYPE(WinDefsProcessInfoClass, PROCESSINFOCLASS)

typedef enum WinDefsThreadInfoClass {
   ThreadBasicInformation,
   ThreadTimes,
   ThreadPriority,
   ThreadBasePriority,
   ThreadAffinityMask,
   ThreadImpersonationToken,
   ThreadDescriptorTableEntry,
   ThreadEnableAlignmentFaultFixup,
   ThreadEventPair_Reusable,
   ThreadQuerySetWin32StartAddress,
   ThreadZeroTlsCell,
   ThreadPerformanceCount,
   ThreadAmILastThread,
   ThreadIdealProcessor,
   ThreadPriorityBoost,
   ThreadSetTlsArrayAddress,
   ThreadIsIoPending,
   ThreadHideFromDebugger,
   ThreadBreakOnTermination,
   MaxThreadInfoClass
} WinDefsThreadInfoClass;

DEFTYPE(WinDefsThreadInfoClass, THREADINFOCLASS)

#define EXCEPTION_MAXIMUM_PARAMETERS 15

typedef struct WinDefsExceptionRecord {
   NTSTATUS  ExceptionCode;
   ULONG     ExceptionFlags;
   struct WinDefsExceptionRecord *ExceptionRecord;
   PVOID     ExceptionAddress;
   ULONG     NumberParameters;
   ULONG_PTR ExceptionInformation[EXCEPTION_MAXIMUM_PARAMETERS];
} EXCEPTION_RECORD;

typedef struct WinDefsExceptionRecord32 {
    DWORD    ExceptionCode;
    DWORD ExceptionFlags;
    DWORD ExceptionRecord;
    DWORD ExceptionAddress;
    DWORD NumberParameters;
    DWORD ExceptionInformation[EXCEPTION_MAXIMUM_PARAMETERS];
} EXCEPTION_RECORD32, *PEXCEPTION_RECORD32;

typedef struct WinDefsExceptionRecord64 {
    DWORD    ExceptionCode;
    DWORD ExceptionFlags;
    DWORD64 ExceptionRecord;
    DWORD64 ExceptionAddress;
    DWORD NumberParameters;
    DWORD __unusedAlignment;
    DWORD64 ExceptionInformation[EXCEPTION_MAXIMUM_PARAMETERS];
} EXCEPTION_RECORD64, *PEXCEPTION_RECORD64;


typedef struct WinDefsExceptionDebugInfo {
   EXCEPTION_RECORD ExceptionRecord;
   DWORD     dwFirstChance;
} EXCEPTION_DEBUG_INFO;

typedef struct WinDefsCreateThreadDebugInfo {
   HANDLE    hThread;
   LPVOID    lpThreadLocalBase;
   LPTHREAD_START_ROUTINE lpStartAddress;
} CREATE_THREAD_DEBUG_INFO;

typedef struct WinDefsCreateProcessDebugInfo {
   HANDLE    hFile;
   HANDLE    hProcess;
   HANDLE    hThread;
   LPVOID    lpBaseOfImage;
   DWORD     dwDebugInfoFileOffset;
   DWORD     nDebugInfoSize;
   LPVOID    lpThreadLocalBase;
   LPTHREAD_START_ROUTINE lpStartAddress;
   LPVOID    lpImageName;
   WORD      fUnicode;
} CREATE_PROCESS_DEBUG_INFO;

typedef struct WinDefsExitThreadDebugInfo {
    DWORD    dwExitCode;
} EXIT_THREAD_DEBUG_INFO;

typedef struct WinDefsExitProcessDebugInfo {
   DWORD     dwExitCode;
} EXIT_PROCESS_DEBUG_INFO;

typedef struct WinDefsLoadDllDebugInfo {
   HANDLE    hFile;
   LPVOID    lpBaseOfDll;
   DWORD     dwDebugInfoFileOffset;
   DWORD     nDebugInfoSize;
   LPVOID    lpImageName;
   WORD      fUnicode;
} LOAD_DLL_DEBUG_INFO;

typedef struct WinDefsUnloadDllDebugInfo {
   LPVOID    lpBaseOfDll;
} UNLOAD_DLL_DEBUG_INFO;

typedef struct WinDefsOutputDebugStringInfo {
   LPSTR     lpDebugStringData;
   WORD      fUnicode;
   WORD      nDebugStringLength;
} OUTPUT_DEBUG_STRING_INFO;

typedef struct WinDefsRipInfo {
   DWORD     dwError;
   DWORD     dwType;
} RIP_INFO;

#define IMAGE_DOS_SIGNATURE                 0x5A4D

typedef struct _IMAGE_DOS_HEADER {
   WORD   e_magic;
   WORD   e_cblp;
   WORD   e_cp;
   WORD   e_crlc;
   WORD   e_cparhdr;
   WORD   e_minalloc;
   WORD   e_maxalloc;
   WORD   e_ss;
   WORD   e_sp;
   WORD   e_csum;
   WORD   e_ip;
   WORD   e_cs;
   WORD   e_lfarlc;
   WORD   e_ovno;
   WORD   e_res[4];
   WORD   e_oemid;
   WORD   e_oeminfo;
   WORD   e_res2[10];
   LONG   e_lfanew;
} IMAGE_DOS_HEADER, *PIMAGE_DOS_HEADER;

#define IMAGE_FILE_MACHINE_I386              0x014c
#define IMAGE_FILE_MACHINE_AMD64             0x8664

typedef struct _IMAGE_FILE_HEADER {
   WORD    Machine;
   WORD    NumberOfSections;
   DWORD   TimeDateStamp;
   DWORD   PointerToSymbolTable;
   DWORD   NumberOfSymbols;
   WORD    SizeOfOptionalHeader;
   WORD    Characteristics;
} IMAGE_FILE_HEADER, *PIMAGE_FILE_HEADER;

typedef struct _IMAGE_DATA_DIRECTORY {
   DWORD   VirtualAddress;
   DWORD   Size;
} IMAGE_DATA_DIRECTORY, *PIMAGE_DATA_DIRECTORY;

#define IMAGE_NUMBEROF_DIRECTORY_ENTRIES    16

typedef struct _IMAGE_OPTIONAL_HEADER {
   WORD    Magic;
   BYTE    MajorLinkerVersion;
   BYTE    MinorLinkerVersion;
   DWORD   SizeOfCode;
   DWORD   SizeOfInitializedData;
   DWORD   SizeOfUninitializedData;
   DWORD   AddressOfEntryPoint;
   DWORD   BaseOfCode;
   DWORD   BaseOfData;
   DWORD   ImageBase;
   DWORD   SectionAlignment;
   DWORD   FileAlignment;
   WORD    MajorOperatingSystemVersion;
   WORD    MinorOperatingSystemVersion;
   WORD    MajorImageVersion;
   WORD    MinorImageVersion;
   WORD    MajorSubsystemVersion;
   WORD    MinorSubsystemVersion;
   DWORD   Win32VersionValue;
   DWORD   SizeOfImage;
   DWORD   SizeOfHeaders;
   DWORD   CheckSum;
   WORD    Subsystem;
   WORD    DllCharacteristics;
   DWORD   SizeOfStackReserve;
   DWORD   SizeOfStackCommit;
   DWORD   SizeOfHeapReserve;
   DWORD   SizeOfHeapCommit;
   DWORD   LoaderFlags;
   DWORD   NumberOfRvaAndSizes;
   IMAGE_DATA_DIRECTORY DataDirectory[IMAGE_NUMBEROF_DIRECTORY_ENTRIES];
} IMAGE_OPTIONAL_HEADER32, *PIMAGE_OPTIONAL_HEADER32;

typedef struct _IMAGE_OPTIONAL_HEADER64 {
   WORD        Magic;
   BYTE        MajorLinkerVersion;
   BYTE        MinorLinkerVersion;
   DWORD       SizeOfCode;
   DWORD       SizeOfInitializedData;
   DWORD       SizeOfUninitializedData;
   DWORD       AddressOfEntryPoint;
   DWORD       BaseOfCode;
   ULONGLONG   ImageBase;
   DWORD       SectionAlignment;
   DWORD       FileAlignment;
   WORD        MajorOperatingSystemVersion;
   WORD        MinorOperatingSystemVersion;
   WORD        MajorImageVersion;
   WORD        MinorImageVersion;
   WORD        MajorSubsystemVersion;
   WORD        MinorSubsystemVersion;
   DWORD       Win32VersionValue;
   DWORD       SizeOfImage;
   DWORD       SizeOfHeaders;
   DWORD       CheckSum;
   WORD        Subsystem;
   WORD        DllCharacteristics;
   ULONGLONG   SizeOfStackReserve;
   ULONGLONG   SizeOfStackCommit;
   ULONGLONG   SizeOfHeapReserve;
   ULONGLONG   SizeOfHeapCommit;
   DWORD       LoaderFlags;
   DWORD       NumberOfRvaAndSizes;
   IMAGE_DATA_DIRECTORY DataDirectory[IMAGE_NUMBEROF_DIRECTORY_ENTRIES];
} IMAGE_OPTIONAL_HEADER64, *PIMAGE_OPTIONAL_HEADER64;

typedef struct _IMAGE_NT_HEADERS64 {
   DWORD Signature;
   IMAGE_FILE_HEADER FileHeader;
   IMAGE_OPTIONAL_HEADER64 OptionalHeader;
} IMAGE_NT_HEADERS64, *PIMAGE_NT_HEADERS64;

typedef struct _IMAGE_NT_HEADERS {
   DWORD Signature;
   IMAGE_FILE_HEADER FileHeader;
   IMAGE_OPTIONAL_HEADER32 OptionalHeader;
} IMAGE_NT_HEADERS32, *PIMAGE_NT_HEADERS32;

#define IMAGE_DIRECTORY_ENTRY_EXPORT          0

typedef struct _IMAGE_EXPORT_DIRECTORY {
   DWORD   Characteristics;
   DWORD   TimeDateStamp;
   WORD    MajorVersion;
   WORD    MinorVersion;
   DWORD   Name;
   DWORD   Base;
   DWORD   NumberOfFunctions;
   DWORD   NumberOfNames;
   DWORD   AddressOfFunctions;
   DWORD   AddressOfNames;
   DWORD   AddressOfNameOrdinals;
} IMAGE_EXPORT_DIRECTORY, *PIMAGE_EXPORT_DIRECTORY;

#define IMAGE_SIZEOF_SHORT_NAME              8

typedef struct _IMAGE_SECTION_HEADER {
   BYTE Name[IMAGE_SIZEOF_SHORT_NAME];
   union {
      DWORD PhysicalAddress;
      DWORD VirtualSize;
   } Misc;
   DWORD VirtualAddress;
   DWORD SizeOfRawData;
   DWORD PointerToRawData;
   DWORD PointerToRelocations;
   DWORD PointerToLinenumbers;
   WORD NumberOfRelocations;
   WORD NumberOfLinenumbers;
   DWORD Characteristics;
} IMAGE_SECTION_HEADER, *PIMAGE_SECTION_HEADER;

#define EXCEPTION_DEBUG_EVENT       1
#define CREATE_THREAD_DEBUG_EVENT   2
#define CREATE_PROCESS_DEBUG_EVENT  3
#define EXIT_THREAD_DEBUG_EVENT     4
#define EXIT_PROCESS_DEBUG_EVENT    5
#define LOAD_DLL_DEBUG_EVENT        6
#define UNLOAD_DLL_DEBUG_EVENT      7
#define OUTPUT_DEBUG_STRING_EVENT   8
#define RIP_EVENT                   9

#define STATUS_BREAKPOINT                ((DWORD   )0x80000003L) 
#define STATUS_SINGLE_STEP               ((DWORD   )0x80000004L)
#define EXCEPTION_BREAKPOINT STATUS_BREAKPOINT
#define EXCEPTION_SINGLE_STEP STATUS_SINGLE_STEP

typedef struct WinDefsDebugEvent {
   DWORD dwDebugEventCode;
   DWORD dwProcessId;
   DWORD dwThreadId;
   union {
      EXCEPTION_DEBUG_INFO Exception;
      CREATE_THREAD_DEBUG_INFO CreateThread;
      CREATE_PROCESS_DEBUG_INFO CreateProcessInfo;
      EXIT_THREAD_DEBUG_INFO ExitThread;
      EXIT_PROCESS_DEBUG_INFO ExitProcess;
      LOAD_DLL_DEBUG_INFO LoadDll;
      UNLOAD_DLL_DEBUG_INFO UnloadDll;
      OUTPUT_DEBUG_STRING_INFO DebugString;
      RIP_INFO RipInfo;
   } u;
} WinDefsDebugEvent;

DEFTYPE(WinDefsDebugEvent, DEBUG_EVENT)

#undef DEFTYPE

typedef INT_PTR (WINAPI *FARPROC)();

/* SWIG does not know about inline. Gcc warns about unused non-inline funcs. */
#ifdef SWIG
#define INLINE
#else
#define INLINE inline
#endif

static INLINE DWORD TlsAlloc(void) { return 0; }
static INLINE void TlsFree(DWORD t) { }
static INLINE DWORD GetCurrentThreadId(void) { return 0; }
static INLINE HMODULE GetModuleHandle(char *moduleName) { return (HMODULE)1; }
static INLINE HMODULE LoadLibrary(char *fileName) { return (HMODULE)1; }

static INLINE FARPROC
GetProcAddress(HMODULE hModule, char *procName)
{
   /* Careful: Trap Engine will patch at the returned address. */
   static char buf[100];
   static char *buf_next = buf;
   char *p = buf_next;
   
   p[0] = 0xC3; /* ret near */
   p[1] = p[2] = p[3] = p [4] = 0x90; /* nop */
   buf_next += 5;
   return (FARPROC)p;
}

static INLINE BOOL WINAPI
VirtualProtect(LPVOID lpAddress, SIZE_T dwSize, DWORD flNewProtect,
               PDWORD lpflOldProtect)
{
   if (flNewProtect == PAGE_EXECUTE_READWRITE) {
      ULONG_PTR pageOffs = (ULONG_PTR) lpAddress & 0xFFF;
      *lpflOldProtect = 0;
      return mprotect((char *)lpAddress - pageOffs , dwSize + pageOffs,
                      PROT_READ | PROT_WRITE | PROT_EXEC) == 0;
   } else {
      return FALSE; /* Not implemented. */
   }
}

static INLINE DWORD WINAPI
GetCurrentProcessId(void)
{
   return getpid();
}

static INLINE BOOL WINAPI
ProcessIdToSessionId(DWORD dwProcessId, DWORD* pSessionId)
{
   *pSessionId = 0;
   return TRUE;
}

static INLINE HANDLE WINAPI
GetCurrentProcess(void)
{
   return (HANDLE) -1; // correct pseudo handle
}


static INLINE HANDLE WINAPI
GetCurrentThread(void)
{
   return (HANDLE) -2; // correct pseudo handle
}



#define OutputDebugString(_s) Log("%s", _s)
#define stricmp strcasecmp

/*
 * Process Creation Flags (partial)
 */
 
#define DEBUG_PROCESS 0x00000001
#define DEBUG_ONLY_THIS_PROCESS 0x00000002
#define CREATE_NEW_CONSOLE 0x00000010

/*
 * Flags for ContinueDebugEvent
 */
#define DBG_CONTINUE 0x10002

/* 
 * Windows Error codes 
 */
#define ERROR_SUCCESS         0L
#define ERROR_ACCESS_DENIED   5L
#define ERROR_INVALID_HANDLE  6L
#define ERROR_GEN_FAILURE     31L
#define ERROR_NOT_SUPPORTED   50L
#define ERROR_SEM_TIMEOUT     121L
#define ERROR_SIGNAL_REFUSED  156L
#define ERROR_PARTIAL_COPY    299L
#define ERROR_NOACCESS        998L
#define ERROR_NO_MORE_FILES   18L
#define WAIT_TIMEOUT          258L


DWORD WINAPI GetLastError(void);
void WINAPI SetLastError(DWORD);

BOOL WINAPI DllMain(HINSTANCE, DWORD, LPVOID);

// from SDK's <winternl.h>
typedef enum _SYSTEM_INFORMATION_CLASS {
    SystemBasicInformation = 0,
    SystemPerformanceInformation = 2,
    SystemTimeOfDayInformation = 3,
    SystemProcessInformation = 5,
    SystemProcessorPerformanceInformation = 8,
    SystemInterruptInformation = 23,
    SystemExceptionInformation = 33,
    SystemRegistryQuotaInformation = 37,
    SystemLookasideInformation = 45
} SYSTEM_INFORMATION_CLASS;

typedef struct _UNICODE_STRING {
   WORD Length;
   WORD MaximumLength;
   char *Buffer;
} UNICODE_STRING, *PUNICODE_STRING;

#endif

/* 
 * Common defines and data types for Windows internals that don't exist
 * in SDK's <winternl.h>.
 */

// from wdm.h
typedef struct {
    HANDLE UniqueProcess;
    HANDLE UniqueThread;
} CLIENT_ID, *PCLIENT_ID;


// types for NtQueryInformationThread and NtSetInformationThread 
#define ThreadBasicInformation 0
typedef struct {
    NTSTATUS  ExitStatus;
    PVOID     TebBaseAddress;
    CLIENT_ID ClientId;
    ULONG     AffinityMask;
    LONG      Priority;
    LONG      BasePriority;
} THREAD_BASIC_INFORMATION, *PTHREAD_BASIC_INFORMATION;

/* 
 * XXX: Special Exception event. For more details please check;
 * https://wiki.eng.vmware.com/ReplayDebugging/EventStateCaching 
 */
#define MS_VC_INTERNAL_EXCEPTION 0x406D1388
#define EXCEPTION_SET_THREAD_NAME 0x1000

typedef struct _THREADNAME_INFO
{
   DWORD dwType; // must be 0x1000
   LPCSTR szName; // pointer to name (in user addr space)
   DWORD dwThreadID; // thread ID (-1=caller thread)
   DWORD dwFlags; // reserved for future use, must be zero
} THREADNAME_INFO;

// From winbase.h
#define THREAD_PRIORITY_NORMAL   0
// From ntStatus.h
#define STATUS_PENDING  ((NTSTATUS)0x00000103L)
#endif 
