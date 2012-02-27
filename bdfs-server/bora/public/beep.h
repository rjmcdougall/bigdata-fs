/* **********************************************************
 * Copyright 2006 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * beep.h
 *
 *	Debugging tool.
 */

#ifndef _BEEP_H_
#define _BEEP_H_


#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMMON
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_DISTRIBUTE
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"


#ifdef __GNUC__
/*
 * Make a beep with the PC speaker.
 *
 * This macro only relies on:
 * 1) The presence of PC speaker hardware
 * 2) The x86 ISA
 * It is particularly useful to debug in environments where you cannot rely on
 * any other infrastructure.
 *
 * 0 <= _frequency (Hz) < 2^16.
 * Typically 440.
 *
 * 0 < _duration (number of iterations of the busy loop) < 2^32.
 * Typically 1000000000.
 */
#define VMW_BEEP(_frequency, _duration)                                       \
   __asm__(/* Set command for counter 2, 2 byte write. */                     \
           "movb $0xB6, %%al" "\n\t"                                          \
           "outb %%al, $0x43" "\n\t"                                          \
                                                                              \
           /* Set the frequency. */                                           \
           "movw %0, %%ax"    "\n\t"                                          \
           "outb %%al, $0x42" "\n\t"                                          \
           "sarw $8, %%ax"    "\n\t"                                          \
           "outb %%al, $0x42" "\n\t"                                          \
                                                                              \
           /* Enable counter 2. */                                            \
           "inb $0x61, %%al"  "\n\t"                                          \
           "orb $0x03, %%al"  "\n\t"                                          \
           "outb %%al, $0x61" "\n\t"                                          \
                                                                              \
           /* Busily spin for the duration. */                                \
           "movl %1, %%eax"   "\n\t"                                          \
        "0: decl %%eax"       "\n\t"                                          \
           "jne 0b"           "\n\t"                                          \
                                                                              \
           /* Disable counter 2. */                                           \
           "inb $0x61, %%al"  "\n\t"                                          \
           "andb $0xFC, %%al" "\n\t"                                          \
           "outb %%al, $0x61"                                                 \
           :                                                                  \
           : "i" (_frequency), "i" (_duration)                                \
           : "cc", "eax")
#endif // ifdef __GNUC__


#endif // _BEEP_H_
