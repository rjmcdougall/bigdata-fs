/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * vm_uinterruptible.h --
 *
 *      A cousin of vm_atomic.h
 *
 *      Here, we provide primitives (add, compare and swap, etc.) that are
 *      guaranteed to run without being interrupted.
 *
 *      Please note that this is *not* as strong a guarantee as provided
 *      by vm_atomic.h (which also guarantees atomicity even if the vrble
 *      being operated on is shared with another CPU or Hyperthread).
 *
 *      Use routines in the file only if you're sure that the vrble being
 *      operated on is _not_ shared with another (physical) CPU or Hyperthread.
 *      If it's not shared, then there's no competing concurrent access,
 *      and the only way an operation can be non-atomic is if it
 *      gets interrupted mid-flight.  Single instructions, as we provide
 *      here, are not interrupted.
 *
 *      Routines here will be much faster than vm_atomic.h due to no lock
 *      prefix.  But again, limit use of this file to variables
 *      that aren't shared among multiple CPUs or Hyperthreads.
 *
 *      Currently, only a few spots in the monitor use this file, so we
 *      haven't bothered with MS ports.
 *
 * FAQ: The C compiler is often able to emit a single instructions for
 *      these primitives without the need for these inline asms.
 *      But compiler or instruction set quirks exist where you may not
 *      expect them (see PR 541793!), so these functions have a place.
 *
 * Guide: Every Uninterruptible_* routine has a corresponding Atomic_*
 *        in vm_atomic.h.  See that file for comments.
 *        Some Atomic_* primitives aren't currently ported to here; no
 *        inherent reason.
 */

#ifndef _VM_UNINTERRUPTIBLE_H_
#define _VM_UNINTERRUPTIBLE_H_

#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"
#include "vm_atomic.h" /* Atomic_uint32/64 */

#ifndef __GNUC__
#error vm_uninterruptible only ported to gcc so far
#endif

static INLINE uint32
Uninterruptible_Read(Atomic_uint32 const *var)
{
   return Atomic_Read(var);
}
#define Uninterruptible_Read32 Uninterruptible_Read


static INLINE void
Uninterruptible_Write(Atomic_uint32 *var, // IN
                      uint32 val)         // IN
{
   Atomic_Write(var, val);
}
#define Uninterruptible_Write32 Uninterruptible_Write


static INLINE uint32
Uninterruptible_ReadWrite(Atomic_uint32 *var, // IN
                          uint32 val)         // IN
{
   __asm__ __volatile__(
      "xchgl %0, %1"
#   if VM_ASM_PLUS
      : "=r" (val),
	"+m" (var->value)
      : "0" (val)
#   else
      : "=r" (val),
	"=m" (var->value)
      : "0" (val),
	"1" (var->value)
#   endif
   );

   return val;
}
#define Uninterruptible_ReadWrite32 Uninterruptible_ReadWrite


static INLINE uint32
Uninterruptible_ReadIfEqualWrite(Atomic_uint32 *var, // IN
                                 uint32 testOldVal,  // IN
                                 uint32 newVal)      // IN
{
   uint32 actualOldVal;

   __asm__ __volatile__(
      "cmpxchgl %2, %1"
#   if VM_ASM_PLUS
      : "=a" (actualOldVal),
	"+m" (var->value)
      : "r" (newVal),
	"0" (testOldVal)
#   else
      : "=a" (actualOldVal),
	"=m" (var->value)
      : "r" (newVal),
	"0" (testOldVal) 
     /* 
      * "1" (var->value): results in inconsistent constraints on gcc 2.7.2.3
      * when compiling enterprise-2.2.17-14-RH7.0-update.
      * The constraint has been commented out for now. We may consider doing
      * this systematically, but we need to be sure it is the right thing to
      * do. However, it is also possible that the offending use of this asm
      * function will be removed in the near future in which case we may 
      * decide to reintroduce the constraint instead. hpreg & agesen.
      */
#   endif
      : "cc"
   );

   return actualOldVal;
}
#define Uninterruptible_ReadIfEqualWrite32 Uninterruptible_ReadIfEqualWrite


#if defined(__x86_64__)
static INLINE uint64
Uninterruptible_ReadIfEqualWrite64(Atomic_uint64 *var, // IN
                                   uint64 oldVal,      // IN
                                   uint64 newVal)      // IN
{
   uint64 val;

   __asm__ __volatile__(
      "cmpxchgq %2, %1"
      : "=a" (val),
	"+m" (var->value)
      : "r" (newVal),
	"0" (oldVal)
      : "cc"
   );

   return val;
}
#endif


static INLINE void
Uninterruptible_Add(Atomic_uint32 *var, // IN
                    uint32 val)         // IN
{
   __asm__ __volatile__(
      "addl %1, %0"
#   if VM_ASM_PLUS
      : "+m" (var->value)
      : "ri" (val)
#   else
      : "=m" (var->value)
      : "ri" (val),
        "0" (var->value)
#   endif
      : "cc"
   );
}
#define Uninterruptible_Add32 Uninterruptible_Add


#if defined(__x86_64__)
static INLINE void
Uninterruptible_Add64(Atomic_uint64 *var, // IN
                      uint64 val)         // IN
{
   __asm__ __volatile__(
      "addq %1, %0"
      : "+m" (var->value)
      : "ri" (val)
      : "cc"
   );
}
#endif


static INLINE void
Uninterruptible_Sub(Atomic_uint32 *var, // IN
                    uint32 val)         // IN
{
   __asm__ __volatile__(
      "subl %1, %0"
#   if VM_ASM_PLUS
      : "+m" (var->value)
      : "ri" (val)
#   else
      : "=m" (var->value)
      : "ri" (val),
        "0" (var->value)
#   endif
      : "cc"
   );
}
#define Uninterruptible_Sub32 Uninterruptible_Sub


#if defined(__x86_64__)
static INLINE void
Uninterruptible_Sub64(Atomic_uint64 *var, // IN
                      uint64 val)         // IN
{
   __asm__ __volatile__(
      "subq %1, %0"
      : "+m" (var->value)
      : "ri" (val)
      : "cc"
   );
}
#endif


static INLINE void
Uninterruptible_Or(Atomic_uint32 *var, // IN/OUT
                   uint32 val)         // IN
{
   __asm__ __volatile__(
      "orl %1, %0"
#   if VM_ASM_PLUS
      : "+m" (var->value)
      : "ri" (val)
#   else
      : "=m" (var->value)
      : "ri" (val),
        "0" (var->value)
#   endif
      : "cc"
   );
}
#define Uninterruptible_Or32 Uninterruptible_Or


static INLINE void
Uninterruptible_And(Atomic_uint32 *var, // IN/OUT
                    uint32 val)         // IN
{
   __asm__ __volatile__(
      "andl %1, %0"
#   if VM_ASM_PLUS
      : "+m" (var->value)
      : "ri" (val)
#   else
      : "=m" (var->value)
      : "ri" (val),
        "0" (var->value)
#   endif
      : "cc"
   );
}
#define Uninterruptible_And32 Uninterruptible_And

static INLINE void
Uninterruptible_SetBit(Atomic_uint32 *var, // IN/OUT
                       uint32 index)       // IN
{
   __asm__ __volatile__(
      "bts %1, %0"
#   if VM_ASM_PLUS
      : "+m" (var->value)
      : "ir" (index)
#   else
      : "=m" (var->value)
      : "ri" (index),
        "0" (var->value)
#   endif
      : "cc"
   );
}
#define Uninterruptible_SetBit32 Uninterruptible_SetBit

static INLINE void
Uninterruptible_ClearBit(Atomic_uint32 *var, // IN/OUT
                         uint32 index)       // IN
{
   __asm__ __volatile__(
      "btr %1, %0"
#   if VM_ASM_PLUS
      : "+m" (var->value)
      : "ir" (index)
#   else
      : "=m" (var->value)
      : "ri" (index),
        "0" (var->value)
#   endif
      : "cc"
   );
}
#define Uninterruptible_ClearBit32 Uninterruptible_ClearBit

static INLINE uint32
Uninterruptible_FetchAndAdd(Atomic_uint32 *var, // IN
                            uint32 val)         // IN
{
   __asm__ __volatile__(
      "xaddl %0, %1"
#   if VM_ASM_PLUS
      : "=r" (val),
	"+m" (var->value)
      : "0" (val)
#   else
      : "=r" (val),
	"=m" (var->value)
      : "1" (var->value),
	"0" (val)
#   endif
      : "cc"
   );

   return val;
}
#define Uninterruptible_ReadAdd32 Uninterruptible_FetchAndAdd


#if defined(__x86_64__)
static INLINE uint64
Uninterruptible_ReadAdd64(Atomic_uint64 *var, // IN
                          uint64 val)         // IN
{
   __asm__ __volatile__(
      "xaddq %0, %1"
      : "=r" (val),
	"+m" (var->value)
      : "0" (val)
      : "cc"
   );

   return val;
}
#endif


static INLINE Bool
Uninterruptible_CMPXCHG64(Atomic_uint64 *var,   // IN/OUT
                          uint64 const *oldVal, // IN
                          uint64 const *newVal) // IN
{
   Bool equal;

#if defined(__x86_64__)
   uint64 dummy;
   __asm__ __volatile__(
      "cmpxchgq %3, %0" "\n\t"
      "sete %1"
      : "+m" (*var),
	"=qm" (equal),
	"=a" (dummy)
      : "r" (*newVal),
        "2" (*oldVal)
      : "cc"
   );
#else /* 32-bit version */
   int dummy1, dummy2;
   __asm__ __volatile__(
      "cmpxchg8b %0" "\n\t"
      "sete %1"
#   if VM_ASM_PLUS
      : "+m" (*var),
	"=qm" (equal),
	"=a" (dummy1),
	"=d" (dummy2)
      : "2" (((S_uint64 const *)oldVal)->lowValue),
        "3" (((S_uint64 const *)oldVal)->highValue),
        "b" (((S_uint64 const *)newVal)->lowValue),
        "c" (((S_uint64 const *)newVal)->highValue)
#   else
      : "=m" (*var),
	"=qm" (equal),
	"=a" (dummy1),
	"=d" (dummy2)
      : /*"0" (*var),*/
        "2" (((S_uint64 const *)oldVal)->lowValue),
        "3" (((S_uint64 const *)oldVal)->highValue),
        "b" (((S_uint64 const *)newVal)->lowValue),
        "c" (((S_uint64 const *)newVal)->highValue)
#   endif
      : "cc"
   );
#endif
   return equal;
} 


static INLINE Bool
Uninterruptible_CMPXCHG32(Atomic_uint32 *var,   // IN/OUT
                          uint32 oldVal, // IN
                          uint32 newVal) // IN
{
   Bool equal;

   uint32 dummy;
   __asm__ __volatile__(
      "cmpxchgl %3, %0" "\n\t"
      "sete %1"
#   if VM_ASM_PLUS
      : "+m" (*var),
	"=qm" (equal),
	"=a" (dummy)
      : "r" (newVal),
        "2" (oldVal)
#   else
      : "=m" (*var),
	"=qm" (equal),
	"=a" (dummy)
      : /*"0" (*var), */
        "r" (newVal),
        "2" (oldVal)
#   endif
      : "cc"
   );
   return equal;
} 


static INLINE uint64
Uninterruptible_Read64(Atomic_uint64 const *var) // IN
#if defined(__x86_64__)
{
   return var->value;
}
#else
{
   uint64 value;
   /* 
    * Since cmpxchg8b will replace the contents of EDX:EAX with the
    * value in memory if there is no match, we need only execute the
    * instruction once in order to atomically read 64 bits from
    * memory.  The only constraint is that ECX:EBX must have the same
    * value as EDX:EAX so that if the comparison succeeds.  We
    * intentionally don't tell gcc that we are using ebx and ecx as we
    * don't modify them and do not care what value they store.
    */
   __asm__ __volatile__(
      "mov %%ebx, %%eax"   "\n\t"
      "mov %%ecx, %%edx"   "\n\t"
      "cmpxchg8b %1"
      : "=&A" (value)
      : "m" (*var)
      : "cc"
   );
   return value;
}
#endif


static INLINE uint64
Uninterruptible_FetchAndAdd64(Atomic_uint64 *var, // IN/OUT
                              uint64 addend)      // IN
{
   uint64 oldVal;
   uint64 newVal;

   do {
      oldVal = var->value;
      newVal = oldVal + addend;
   } while (!Uninterruptible_CMPXCHG64(var, &oldVal, &newVal));

   return oldVal;
}


static INLINE uint64
Uninterruptible_ReadWrite64(Atomic_uint64 *var, // IN
                            uint64 val)         // IN
{
#if defined(__x86_64__)
   __asm__ __volatile__(
      "xchgq %0, %1"
      : "=r" (val),
	"+m" (var->value)
      : "0" (val)
   );

   return val;
#else
   uint64 oldVal;

   do {
      oldVal = var->value;
   } while (!Uninterruptible_CMPXCHG64(var, &oldVal, &val));

   return oldVal;
#endif
}


static INLINE void
Uninterruptible_Write64(Atomic_uint64 *var, // IN
                        uint64 val)         // IN
{
   /*
    * The Atomic_ version doesn't need a lock prefix, so we just use
    * that one.
    */
   Atomic_Write64(var, val);
}


#endif // ifndef _UNINTERRUPTIBLE_H_
