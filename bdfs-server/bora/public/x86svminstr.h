/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

#ifndef _X86SVMINSTR_H_
#define _X86SVMINSTR_H_

static INLINE void
CLGI(void)
{
   __asm__ __volatile__("clgi");
}

static INLINE void
INVLPGA(LA lAddr, uint32 asid)
{
   __asm__ __volatile__("invlpga" : : "a"(lAddr), "c"(asid) : "memory");
}

static INLINE void
VMLOAD(MA vmcb)
{
   ASSERT((unsigned long)vmcb == vmcb);
   __asm__ __volatile__("vmload" : : "a"((unsigned long)(vmcb)));
}

static INLINE void
VMMCALL(void)
{
   __asm__ __volatile__("vmmcall");
}

static INLINE void
VMSAVE(MA vmcb)
{
   ASSERT((unsigned long)vmcb == vmcb);
   __asm__ __volatile__("vmsave" : : "a"((unsigned long)(vmcb)) : "memory");
}

static INLINE void
STGI(void)
{
   __asm__ __volatile__("stgi");
}

#endif /* _X86SVMINSTR_H_ */
