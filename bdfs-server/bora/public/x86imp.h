/* **********************************************************
 * Copyright 2009 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * x86imp.h -
 *
 *      Contains functions to report implementation-dependent
 *      behavioral differences on different x86 CPUs.  Most of these
 *      functions are based on CPUID and require a CpuidInfo pointer
 *      as the only parameter.  The ones that don't would ideally be
 *      converted after the modules that require them are converted to
 *      use a CpuidInfo pointer to cache their CPUID data.
 */

#ifndef _X86IMP_H_
#define _X86IMP_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_VMX

#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_DISTRIBUTE
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_VMMON
#include "includeCheck.h"

#include "x86cpuid.h"
#include "cpuidInfo.h"
#include "cpuidInfoFuncs.h"
#include "community_source.h"
#include "x86_basic_defs.h"


/*
 *----------------------------------------------------------------------
 *
 * X86Imp_FullyWritableTSC --
 *
 *      Returns TRUE iff the cpuid given allows all 64 bits of the TSC
 *      to be written.  On AMD chips before Opteron and Intel chips
 *      before P4 model 3, WRMSR(TSC) clears the upper half of the
 *      TSC instead of using %edx.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
X86Imp_FullyWritableTSC(const CpuidInfo *info)
{
   /*
    * Returns FALSE if:
    *   - Intel && P6 (pre-core uarch) or
    *   - Intel && P4 (model < 3) or
    *   - AMD && pre-K8 Opteron
    * Otherwise, returns TRUE (including for Via Nano).
    */

   const CpuidVendor vendor = CpuidInfo_Vendor(info);
   const uint32 v = CpuidInfo_Version(info);

   ASSERT(CpuidInfo_HasLevel(info, 0) &&
          CpuidInfo_HasLevel(info, 1) &&
          vendor != CPUID_VENDOR_UNKNOWN);

   return !((vendor == CPUID_VENDOR_INTEL &&
             ((CPUID_FAMILY_IS_P6(v) &&
               CPUID_EFFECTIVE_MODEL(v) < CPUID_MODEL_PM_0E) ||
              (CPUID_FAMILY_IS_PENTIUM4(v) &&
               CPUID_EFFECTIVE_MODEL(v) < 3))) ||
            (vendor == CPUID_VENDOR_AMD &&
             CPUID_FAMILY(v) < CPUID_FAMILY_K8));
}


/*
 *----------------------------------------------------------------------
 *
 * X86Imp_CountsCPUIDAsBranch --
 *
 *      Returns TRUE iff the cpuid given counts CPUID as a branch
 *      (i.e. is a pre-Merom E Intel CPU).
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
X86Imp_CountsCPUIDAsBranch(const CpuidInfo *info)
{
   /* 
    * CPUID no longer a branch starting with Merom E. Bug 148411.
    * Penryn (Extended Model: 1) also has this fixed.
    *
    * Merom E is: CPUID.1.eax & 0xfff = 0x6f9
    */

   const uint32 v = CpuidInfo_Version(info);

   ASSERT(CpuidInfo_HasLevel(info, 0) &&
          CpuidInfo_HasLevel(info, 1) &&
          CpuidInfo_VendorIsIntel(info));

   return !(CPUID_FAMILY_IS_P6(v) &&
            (CPUID_EFFECTIVE_MODEL(v) > CPUID_MODEL_CORE_0F ||
             (CPUID_EFFECTIVE_MODEL(v) == CPUID_MODEL_CORE_0F &&
              CPUID_STEPPING(v) >= 9)));
}


/*
 *----------------------------------------------------------------------
 *
 * X86Imp_FaultOnNPReservedPDPTE --
 *
 *      On Merom and later Intel chips, not present PDPTEs with
 *      reserved bits set do not fault with a #GP.  See PR 109120.
 *      Returns TRUE if this CPU should #GP in this case.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
X86Imp_FaultOnNPReservedPDPTE(const CpuidInfo *info)
{
   const uint32 v = CpuidInfo_Version(info);

   ASSERT(CpuidInfo_HasLevel(info, 0) &&
          CpuidInfo_HasLevel(info, 1) &&
          CpuidInfo_Vendor(info) != CPUID_VENDOR_UNKNOWN);

   return !(CpuidInfo_VendorIsIntel(info) &&
            CPUID_FAMILY_IS_P6(v) &&
            CPUID_EFFECTIVE_MODEL(v) >= CPUID_MODEL_CORE_0F);
}



/*
 *----------------------------------------------------------------------
 *
 * X86Imp_HasSysenterLM --
 *
 *      Intel and VIA support sysenter/sysexit in long mode. AMD does
 *      not.  Returns TRUE for CPUs that support sysenter/sysexit in
 *      long mode.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
X86Imp_HasSysenterLM(const CpuidInfo *info)
{
   ASSERT(CpuidInfo_HasLevel(info, 0) &&
          CpuidInfo_Vendor(info) != CPUID_VENDOR_UNKNOWN);

   return !CpuidInfo_VendorIsAMD(info);
}


/*
 *----------------------------------------------------------------------
 *
 * X86Imp_LoadingNullFlattensSeg --
 *
 *      Intel and VIA clear the base and set the limit to all 1's,
 *      essentially making it a flat segment. AMD leaves them unchanged.
 *      Returns TRUE for CPUs that flatten the segment when loading a
 *      null selector.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
X86Imp_LoadingNullFlattensSeg(const CpuidInfo *info)
{
   ASSERT(CpuidInfo_HasLevel(info, 0) &&
          CpuidInfo_Vendor(info) != CPUID_VENDOR_UNKNOWN);

   return !CpuidInfo_VendorIsAMD(info);
}


/*
 *----------------------------------------------------------------------
 *
 * X86Imp_JMP64IgnoresOpsz --
 *
 *      Intel and VIA ignore <op> override prefix on 64 bit JMPs.
 *      Returns TRUE for these CPUs.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
X86Imp_JMP64IgnoresOpsz(CpuidVendor vendor)
{
   ASSERT(vendor != CPUID_VENDOR_UNKNOWN);
   return vendor != CPUID_VENDOR_AMD;
}


/*
 *----------------------------------------------------------------------
 *
 * X86Imp_CallGateReadParamAtCPL0 --
 *
 *      AMD reads call-gate parameters at CPL0 for inter-privilege
 *      level calls.
 *      Returns TRUE for these CPUs.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
X86Imp_CallGateReadParamAtCPL0(const CpuidInfo *info)
{
   ASSERT(CpuidInfo_HasLevel(info, 0) &&
          CpuidInfo_Vendor(info) != CPUID_VENDOR_UNKNOWN);

   return CpuidInfo_VendorIsAMD(info);
}


/*
 *----------------------------------------------------------------------
 *
 * X86Imp_HypercallIsVMCall --
 *
 *     Hardware-assisted virtualization supports one of two
 *     hypercalls: VMCALL for VT-x implementations (Intel or VIA) and
 *     VMMCALL for AMD-V implementations (AMD).  Returns TRUE for
 *     CPUs that implement VMCALL.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
X86Imp_HypercallIsVMCall(const CpuidInfo *info)
{
   ASSERT(CpuidInfo_HasLevel(info, 0) &&
          CpuidInfo_Vendor(info) != CPUID_VENDOR_UNKNOWN);

   return !CpuidInfo_VendorIsAMD(info);
}


/*
 *----------------------------------------------------------------------
 *
 * X86Imp_Push16BitSelectors --
 *
 *     Segment selectors are pushed as 16-bit values on Intel but 32-bit on AMD. 
 *     See Bug 181975 for details.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
X86Imp_Push16BitSelectors(const CpuidInfo *info, unsigned opSize)
{
   return CpuidInfo_VendorIsIntel(info) && opSize == SIZE_32BIT;
}


/*
 *----------------------------------------------------------------------
 *
 * X86Imp_NonDetermFopcode --
 *
 *     Return TRUE if the CPU can update the fopcode field in the FPU
 *     non-deterministically. According to Intel's SDM Vol.1 March 2009,
 *     Sec. 8.1.9.1 (Fopcode Compatibility Sub-mode), the fopcode field
 *     is nondeterministic unless the last non-control FPU instruction
 *     had an unmasked FPU exception or bit 2 of the MISC_ENABLE_MSR is
 *     set. Frobos test 152145-fxsave suggests that P4 is affected.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
X86Imp_NonDetermFopcode(const CpuidInfo *info)
{
   return CpuidInfo_VendorIsIntel(info) &&
          (CpuidInfo_FamilyIsP4(info)
#ifdef COMMUNITY_SOURCE_INTEL_SECRET /* { */
           || CpuidInfo_UArchIsSandyBridge(info) /* PR 529997 */
#endif /* } COMMUNITY_SOURCE_INTEL_SECRET */
           );
}


#ifdef COMMUNITY_SOURCE_INTEL_SECRET /* { */
/*
 *----------------------------------------------------------------------
 *
 * X86Imp_HasXsaveDeoptMSR --
 *
 *     Return TRUE if the CPU supports an MSR to deoptimize XSAVE and
 *     XSAVEOPT.  The XSAVE optimization stores zero into the bitvector
 *     if the registers are in the init state.  The XSAVEOPT deoptimization
 *     makes it behave as an XSAVE and always store the registers.
 *     See PR 622795.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
X86Imp_HasXsaveDeoptMSR(const CpuidInfo *info)
{
   return CpuidInfo_VendorIsIntel(info)      &&
          CpuidInfo_UArchIsSandyBridge(info) &&
          CpuidInfo_IsSet(XSAVE, info);
}
#endif /* } COMMUNITY_SOURCE_INTEL_SECRET */

static INLINE Bool
X86Imp_HasErratum383(const CpuidInfo *info)
{
   return CpuidInfo_VendorIsAMD(info) && CpuidInfo_FamilyIsK8L(info);
}


/* 
 *----------------------------------------------------------------------
 *
 * X86Imp_RetAddrWritten --
 *
 *     Depending on the specific CPU implementation, near calls that
 *     take a #GP due to a segment limit violation (or non-canonical
 *     target address in 64-bit mode) may write the return address on
 *     the stack but then not change the stack pointer before
 *     faulting.  See PRs 231583 and 279594.
 *     
 *----------------------------------------------------------------------
 */
static INLINE Bool
X86Imp_RetAddrWritten(CpuidInfo const * const info)
{
   return
#ifdef COMMUNITY_SOURCE_AMD_SECRET /* { */
         (CpuidInfo_VendorIsAMD(info) && 
         !CpuidInfo_FamilyIsBulldozer(info)) || 
#else /* } COMMUNITY_SOURCE { */
         CpuidInfo_VendorIsAMD(info) ||
#endif /* } COMMUNITY_SOURCE */
#ifdef COMMUNITY_SOURCE_INTEL_SECRET /* { */
         (CpuidInfo_UArchIsSandyBridge(info) &&
          CpuidInfo_VendorIsIntel(info)) ||
#endif /* } COMMUNITY_SOURCE */
         (CpuidInfo_UArchIsNehalem(info) &&
          CpuidInfo_VendorIsIntel(info));
}


/* 
 *----------------------------------------------------------------------
 *
 * X86Imp_RotatePreservesOF --
 *
 *     On some processors some forms of rotate instructions may preserve 
 *     EFLAGS_OF.  This routine returns TRUE for those processors - 706272.
 *     
 *----------------------------------------------------------------------
 */
static INLINE Bool
X86Imp_RotateMayPreserveOF(CpuidInfo const * const info)
{
#ifdef COMMUNITY_SOURCE_INTEL_SECRET /* { */
   uint32 version = CpuidInfo_Version(info);
   return CpuidInfo_VendorIsIntel(info) && 
          CPUID_UARCH_IS_SANDYBRIDGE(version) &&
	  CPUID_EFFECTIVE_MODEL(version) == CPUID_MODEL_SANDYBRIDGE_3A;
#else /* } COMMUNITY_SOURCE { */
   return FALSE;
#endif
}

#endif
