/* **********************************************************
 * Copyright 2004 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * vm_bytes.h --
 *
 *	Manipulate low bytes in a 32 or 64-bit word
 */

#ifndef _VM_BASIC_FUNCS_H_
#define _VM_BASIC_FUNCS_H_

#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMMON
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_DISTRIBUTE
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"


/*
 * Extract low bytes from a word
 */

static INLINE uint32
GetBytes32(uint32 val,			// IN: original value
           unsigned size)		// IN: size in bytes
{
   uint32 mask;

   /*
    * We want to shift by size * 8.  However shifting by
    * word-size bits is undefined in C, and in fact does
    * nothing on x86.  So we shift twice by half the value.
    */

   ASSERT(size <= sizeof val);
   size *= 4;
   mask = ((uint32) 1 << size << size) - 1;

   return val & mask;
}

static INLINE uint64
GetBytes64(uint64 val,		// IN: original value
           unsigned size)       // IN: size in bytes
{
   uint64 mask;

   // see comment in GetBytes32()
   ASSERT(size <= sizeof val);
   size *= 4;
   mask = ((uint64) 1 << size << size) - 1;

   return val & mask;
}

/*
 * Extract and sign extend low bytes from a word
 */

static INLINE int32
GetSignedBytes32(uint32 val,		// IN: original value
                 unsigned size)		// IN: size in bytes
{
   if (size == 4) {
      return (int32) val;
   }
   if (size == 2) {
      return (int16) val;
   }
   if (size == 1) {
      return (int8) val;
   }
   ASSERT(size == 0);  // must support this case; see Decoder_SetImm()
   return 0;
}

static INLINE int64
GetSignedBytes64(uint64 val,		// IN: original value
                 unsigned size)		// IN: size in bytes
{
   if (size == 8) {
      return (int64) val;
   }
   if (size == 4) {
      return (int32) val;
   }
   if (size == 2) {
      return (int16) val;
   }
   if (size == 1) {
      return (int8) val;
   }
   ASSERT(size == 0);  // must support this case; see Decoder_SetImm()
   return 0;
}

/*
 * Limited version of GetSignedBytes*() that only allows
 * word-sized values (16, 32, or 64).
 * These are used when efficiency or correctness is important.
 */

static INLINE int32
GetSignedWords32(uint32 val,		// IN: original value
                 unsigned size)		// IN: size is in bytes (not words)
{
   if (size == 4) {
      return (int32) val;
   }
   ASSERT(size == 2);
   return (int16) val;
}

static INLINE int64
GetSignedWords64(uint64 val,		// IN: original value
                 unsigned size)		// IN: size is in bytes (not words)
{
   if (size == 8) {
      return (int64) val;
   }
   if (size == 4) {
      return (int32) val;
   }
   ASSERT(size == 2);
   return (int16) val;
}

/*
 * Set the low bytes in a word, preserving the other bits
 */

static INLINE uint32
PutBytes32(uint32 oldVal,		// IN: old value (keep n - size bytes)
           uint32 newVal,		// IN: new value (take size bytes)
           unsigned size)		// IN: size in bytes
{
   uint32 mask;

   // see comment in GetBytes32()
   ASSERT(size <= sizeof oldVal);
   size *= 4;
   mask = ((uint32) 1 << size << size) - 1;

   return (oldVal & ~mask) | (newVal & mask);
}

static INLINE uint64
PutBytes64(uint64 oldVal,		// IN: old value (keep n - size bytes)
           uint64 newVal,		// IN: new value (take size bytes)
           unsigned size)		// IN: size in bytes
{
   uint64 mask;

   // see comment in GetBytes32()
   ASSERT(size <= sizeof oldVal);
   size *= 4;
   mask = ((uint64) 1 << size << size) - 1;

   return (oldVal & ~mask) | (newVal & mask);
}

/*
 * Load a number of bytes from memory
 * Does not touch memory beyond what's necessary.
 */

static INLINE uint32
LoadBytes32(const void *src,            // IN: source address
            unsigned size)		// IN: size in bytes
{
   if (size == 4) {
      return *(const uint32 *)src;
   }
   if (size == 2) {
      return *(const uint16 *)src;
   }
   if (size == 1) {
      return *(const uint8 *)src;
   }
   ASSERT(size == 0);
   return 0;
}

static INLINE uint64
LoadBytes64(const void *src,		// IN: source address
            unsigned size)		// IN: size in bytes
{
   if (size == 8) {
      return *(const uint64 *)src;
   }
   if (size == 4) {
      return *(const uint32 *)src;
   }
   if (size == 2) {
      return *(const uint16 *)src;
   }
   if (size == 1) {
      return *(const uint8 *)src;
   }
   ASSERT(size == 0);
   return 0;
}

/*
 * Store a number of bytes in memory
 * Does not touch memory beyond what's necessary.
 */

static INLINE void
StoreBytes32(void *dst,			// OUT: destination address
             uint32 src,		// IN: input value
             unsigned size)		// IN: size in bytes
{
   if (size == 4) {
      *(uint32 *)dst = src;
   } else if (size == 2) {
      *(uint16 *)dst = src;
   } else if (size == 1) {
      *(uint8 *)dst = src;
   } else {
      ASSERT(size == 0);
   }
}

static INLINE void
StoreBytes64(void *dst,			// OUT: destination address
             uint64 src,		// IN: input value
             unsigned size)		// IN: size in bytes
{
   if (size == 8) {
      *(uint64 *)dst = src;
   } else if (size == 4) {
      *(uint32 *)dst = src;
   } else if (size == 2) {
      *(uint16 *)dst = src;
   } else if (size == 1) {
      *(uint8 *)dst = src;
   } else {
      ASSERT(size == 0);
   }
}

/*
 * Limited version of StoreBytes*() that only allows
 * word-sized values (16, 32, or 64).
 * This is used when efficiency and correctness are both important.
 * Does not touch memory beyond what's necessary.
 */

static INLINE void
StoreWords32(void *dst,			// OUT: destination address
             uint32 src,		// IN: input value
             unsigned size)		// IN: size in bytes (not words)
{
   if (size == 4) {
      *(uint32 *)dst = src;
   } else {
      ASSERT(size == 2);
      *(uint16 *)dst = src;
   }
}

static INLINE void
StoreWords64(void *dst,			// OUT: destination address
             uint64 src,		// IN: input value
             unsigned size)		// IN: size in bytes (not words)
{
   if (size == 8) {
      *(uint64 *)dst = src;
   } else if (size == 4) {
      *(uint32 *)dst = src;
   } else {
      ASSERT(size == 2);
      *(uint16 *)dst = src;
   }
}

/*
 * Copy a number of bytes to and from memory
 * Does not touch memory beyond what's necessary.
 */

static INLINE void
CopyBytes8_16_32(void *dst,		// OUT: destination address
                 const void *src,	// IN: source address
                 unsigned size)		// IN: size in bytes
{
   if (size == 4) {
      *(uint32 *)dst = *(const uint32 *)src;
   } else if (size == 2) {
      *(uint16 *)dst = *(const uint16 *)src;
   } else {
      ASSERT(size == 1);
      *(uint8 *)dst = *(const uint8 *)src;
   }
}

static INLINE void
CopyBytes32(void *dst,			// OUT: destination address
            const void *src,		// IN: source address
            unsigned size)		// IN: size in bytes
{
   if (size == 4) {
      *(uint32 *)dst = *(const uint32 *)src;
   } else if (size == 2) {
      *(uint16 *)dst = *(const uint16 *)src;
   } else if (size == 1) {
      *(uint8 *)dst = *(const uint8 *)src;
   } else {
      ASSERT(size == 0);
   }
}

static INLINE void
CopyBytes64(void *dst,			// OUT: destination address
            const void *src,		// IN: source address
            unsigned size)		// IN: size in bytes
{
   if (size == 8) {
      *(uint64 *)dst = *(const uint64 *)src;
   } else if (size == 4) {
      *(uint32 *)dst = *(const uint32 *)src;
   } else if (size == 2) {
      *(uint16 *)dst = *(const uint16 *)src;
   } else if (size == 1) {
      *(uint8 *)dst = *(const uint8 *)src;
   } else {
      ASSERT(size == 0);
   }
}

/*
 * Limited version of CopyBytes*() that only allows
 * word-sized values (16, 32, or 64).
 * This is used when efficiency and correctness are both important.
 * Does not touch memory beyond what's necessary.
 */

static INLINE void
CopyWords32(void *dst,			// OUT: destination address
            const void *src,		// IN: source address
            unsigned size)		// IN: size in bytes (not words)
{
   if (size == 4) {
      *(uint32 *)dst = *(const uint32 *)src;
   } else {
      ASSERT(size == 2);
      *(uint16 *)dst = *(const uint16 *)src;
   }
}

static INLINE void
CopyWords64(void *dst,			// OUT: destination address
            const void *src,		// IN: source address
            unsigned size)		// IN: size in bytes (not words)
{
   if (size == 8) {
      *(uint64 *)dst = *(const uint64 *)src;
   } else if (size == 4) {
      *(uint32 *)dst = *(const uint32 *)src;
   } else {
      ASSERT(size == 2);
      *(uint16 *)dst = *(const uint16 *)src;
   }
}

/* 
 * Compare the low bytes from a word
 */

static INLINE Bool
CompareBytes32(uint32 val1,		// IN: value to compare
               uint32 val2,		// IN: value to compare
               unsigned size)		// IN: size in bytes
{
   uint32 mask;

   // see comment in GetBytes().
   ASSERT(size <= sizeof val1);
   size *= 4;
   mask = ((uint32) 1 << size << size) - 1;

   return ((val1 ^ val2) & mask) == 0;
}

static INLINE Bool
CompareBytes64(uint64 val1,		// IN: value to compare
               uint64 val2,		// IN: value to compare
               unsigned size)		// IN: size in bytes
{
   uint64 mask;

   // see comment in GetBytes32()
   ASSERT(size <= sizeof val1);
   size *= 4;
   mask = ((uint64) 1 << size << size) - 1;

   return ((val1 ^ val2) & mask) == 0;
}


#endif // ifndef _VM_BASIC_FUNCS_H_
