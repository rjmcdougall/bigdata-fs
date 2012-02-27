/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved.
 * VMware Confidential
 * **********************************************************/

/*
 * svgaicd_types.h --
 *
 *      Types for SVGA FIFO client functions.  This is the
 *      basic types used by the SVGA ICD kernel interface.
 *
 */

#ifndef __SVGAICD_TYPES_H__
#define __SVGAICD_TYPES_H__

#include "vm_basic_types.h"
#include "svga_reg.h"


#ifdef __cplusplus
extern "C" {
#endif

/*
 * SVGAICD Client ID is used for all kernel calls.
 */

typedef uint64 SVGAICDClientId;
typedef uint64 SVGAICDGmrId;

#define SVGA_ICD_INVALID_CLIENT (SVGAICDClientId)-1

typedef struct _SVGAICDGmrInfo {
   SVGAGuestPtr guestPtr; /* GMR ID and offset from kernel. */
   uint32 dataSize;       /* Size of mapping from kernel. */
   union {
      void *mem;          /* VA pointer to GMR memory in the thread. */
      uint64 padding;     /* 32/64 bit size correctness. */
   };
} SVGAICDGmrInfo;

typedef struct _SVGAICDCmdMemory {
   SVGAICDClientId id;
   uint32 *buffer;
   uint32 size;
   uint32 max;
   uint32 nextCmd;      /* End of SVGA commands or next available in buffer. */
   uint32 reservedSize; /* Bytes reserved for current FIFO commands. */
   uint32 *fenceAddr;   /* Address of kernel driver fence in buffer. */
} SVGAICDCmdMemory;

#ifdef __cplusplus
};
#endif


#endif /* __SVGAICD_TYPES_H__ */
