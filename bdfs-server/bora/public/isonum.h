/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * isonum.h --
 *
 *      Inline functions for converting between number types mandated
 *      by the ISO 9660 standard and its other users.
 */

/*-
 * Copyright (c) 1994
 *	The Regents of the University of California.  All rights reserved.
 *
 * This code is derived from software contributed to Berkeley
 * by Pace Willisson (pace@blitz.com).  The Rock Ridge Extension
 * Support code is derived from software contributed to Berkeley
 * by Atsushi Murai (amurai@spec.co.jp).
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 4. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 */

#ifndef _ISONUM_H_
#define _ISONUM_H_

#include "vm_basic_types.h"

/* 
 *  Convert various ISO encodings to host order:
 *  711: 8-bit unsigned
 *  712: 8-bit signed
 *  721: 16-bit LSB
 *  722: 16-bit MSB
 *  723: 16-bit LSB+MSB (32-bit total)
 *  731: 32-bit LSB
 *  732: 32-bit MSB
 *  733: 32-bit LSB+MSB (64-bit total)
 */

uint32 static INLINE isonum_711(uint8 *p) {
   return p[0];
}

int32 static INLINE isonum_712(int8 *p) {
   return p[0];
}

int32 static INLINE isonum_721(uint8 *p) {
   return (p[0] | (p[1] << 8));
}

int32 static INLINE isonum_722(uint8 *p) {
   return ((p[0] << 8) | p[1]);
}

int32 static INLINE isonum_723(uint8 *p) {
   return (isonum_721(p));
}

int32 static INLINE isonum_731(uint8 *p) {
   return (p[0]
           | (p[1] << 8)
           | (p[2] << 16)
           | (p[3] << 24));
}

int32 static INLINE isonum_732(uint8 *p) {
   return (p[3]
           | (p[2] << 8)
           | (p[1] << 16)
           | (p[0] << 24));
}

int32 static INLINE isonum_733(uint8 *p) {
   return (isonum_731(p));
}

#endif /* _ISONUM_H_ */
