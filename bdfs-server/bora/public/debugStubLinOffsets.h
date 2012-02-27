/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * linuxOffsets.h --
 *      Define the linux offsets structure. This is used by
 *      gdb-proxy and debugStub.
 */

#ifndef _DEBUGSTUBLINOFFSETS_H_
#define _DEBUGSTUBLINOFFSETS_H_

/* TODO: the 64-bit Linux spreads user tasks registers all over the kernel
 * stack for all system calls except traced ones. We do not handle it correctly
 * now, but 64-bit crash utility proves that it can be done. 32-bit is fine. */

/* TODO: DebugStubLinxxx data structures duplicated in vmss2core.h, and
 * DebugStubLinxxx functions duplicated in vmss2coreLin.c */

typedef struct DebugStubLinOffsets {
   unsigned version;                    /* E.g. 0x020400 for 2.4.0 */
   unsigned mmoffs;                     /* If ~0, whole struct is invalid. */
   unsigned nexttaskoffs;               /* If 0, use tasksoffs field. */
   unsigned tasksoffs;
   unsigned commoffs;
   unsigned pidoffs;
   unsigned threadoffs;
   unsigned pgdoffs;
   unsigned spoffs;
   unsigned fsoffs;
   unsigned threadsize;
   unsigned grouplead;
   unsigned threadgroup;
   unsigned commsize;
} DebugStubLinOffsets;

#endif // ifndef _DEBUGSTUBLINOFFSETS_H_
