/*
 * Mac OS ioctl definitions.
 *
 * We purposedly put them in a separate file to hide them from our competitors
 * who could otherwise read them as part of the source code we distribute to
 * build the Linux vmmon. It is particularly important to hide PrivSyms, as it
 * required a non-trivial effort for us to come up with it.
 *
 * Mac OS defines _IO* macros, and the core kernel code uses the size encoded
 * in the ioctl value to copy the memory back and forth (depending on the
 * direction encoded in the ioctl value) between the user and kernel address
 * spaces.
 */

#include "cpuid_info.h"
#include "x86msr.h"
#include "vmmem_shared.h"
// XXXMACOS lib/user/utilPosix.c depends on this file, but does not have access to vmx/public/vcpuset.h. So move the header to a more public area.
//#include "vcpuset.h"

/*
 * Mac OS uses an ioctl to allocate and lock pages whose physical addresses
 * have a special property.
 */

typedef union {
   uint32 numPages; // IN
   VA64 uAddr;      // OUT: User VA of the allocated memory.
} VMAllocSpecialMem;

typedef union {
   Vcpuid vcpuid; // IN
   int userCall;  // OUT
} VMRunVM;

typedef union {
   VA64 uAddr; // IN: User VA of the page.
   MPN pageCode; // OUT: See PAGE_* above.
} VMLockPage;

typedef union {
   VMMUnlockPageByMPN in; // IN
   MPN pageCode;          // OUT: See PAGE_* above.
} VMUnlockPage;

typedef union {
   Bool use64Bit;       // IN
   Bool support;        // OUT
} VMVTSupport;

/*
 * Private kernel symbols needed only for the SET_UID ioctl. We keep them
 * separate from the generic PrivSyms below because SET_UID is devel-only.
 */
typedef
#include "vmware_pack_begin.h"
struct {
   uint32 procSize; // IN

   VA64 kauth_cred_setresuid; // IN
   VA64 kauth_cred_seteuid; // IN
   VA64 kauth_cred_setsvuidgid; // IN
}
#include "vmware_pack_end.h"
VMMonSetUID;

// Private kernel symbols.
typedef
#include "vmware_pack_begin.h"
struct {
   Bool capHighMem; // IN
   uint32 vmMapSize; // IN
   uint32 vmMapEntrySize; // IN

   VA64 vm_page_wire_count; // IN
   VA64 vm_page_active_count; // IN
   VA64 vm_page_inactive_count; // IN
   VA64 vm_page_speculative_count; // IN
   VA64 kernel_memory_allocate; // IN
   VA64 vm_map_get_phys_page; // IN
   VA64 pmap_enter; // IN
   VA64 pmap_create; // IN

   // Instrumentation for bug 151304.
   VA64 vm_page_lookup; // IN

   // 64-bit VMX support.
   VA64 mach_vm_map; // IN
   VA64 mach_vm_deallocate; // IN

   // 64-bit kernel support.
   VA64 vm_page_free_count; // IN
   VA64 ipc_port_release_send; // IN

   Bool doNotPanic; // IN
}
#include "vmware_pack_end.h"
PrivSyms;


#include <sys/ioccom.h>

/*
 * Generate ioctl values.
 */

#define VMIOCTL(_cmd) \
   IOCTL_VMX86_ ## _cmd = _IO('V', IOCTLCMD_ ## _cmd),
#define VMIOCTL_I(_cmd, _type) \
   IOCTL_VMX86_ ## _cmd = _IOW('V', IOCTLCMD_ ## _cmd, _type),
#define VMIOCTL_O(_cmd, _type) \
   IOCTL_VMX86_ ## _cmd = _IOR('V', IOCTLCMD_ ## _cmd, _type),
#define VMIOCTL_IO(_cmd, _type) \
   IOCTL_VMX86_ ## _cmd = _IOWR('V', IOCTLCMD_ ## _cmd, _type),

enum IOCTLVmx86 {
#include "iocontrolsMacosTable.h"
};

#undef VMIOCTL(_cmd)
#undef VMIOCTL_I(_cmd, _type)
#undef VMIOCTL_O(_cmd, _type)
#undef VMIOCTL_IO(_cmd, _type)

/*
 * Check the size of all ioctl parameters.
 */

#define VMIOCTL(_cmd)
#define VMIOCTL_I(_cmd, _type) \
   ASSERT_ON_COMPILE(sizeof (_type) <= IOCPARM_MASK);
#define VMIOCTL_O(_cmd, _type) \
   ASSERT_ON_COMPILE(sizeof (_type) <= IOCPARM_MASK);
#define VMIOCTL_IO(_cmd, _type) \
   ASSERT_ON_COMPILE(sizeof (_type) <= IOCPARM_MASK);

static INLINE void
IoctlMacosAssertOnCompile(void)
{
#include "iocontrolsMacosTable.h"
}

#undef VMIOCTL(_cmd)
#undef VMIOCTL_I(_cmd, _type)
#undef VMIOCTL_O(_cmd, _type)
#undef VMIOCTL_IO(_cmd, _type)


enum VMMonSockOpt {
   VMMON_SO_GET_KERNEL_HANDLE,
   VMMON_SO_LINK_SOCKET,
};
