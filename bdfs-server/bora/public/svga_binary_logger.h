/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * svga_binary_logger.h --
 *
 *    Public definitions for SVGA Binary Logger using the FIFO ESCAPE mechanism.
 */

#ifndef _SVGA_BINARY_LOGGER_H_
#define _SVGA_BINARY_LOGGER_H_

#define SVGA_ESCAPE_VMWARE_LOG         0x00010000

#define SVGA_ESCAPE_VMWARE_LOG_BEGIN   0x00010001
         /* FIFO escape layout:
            Type, timestamp (uint64), NUL-terminated tag string */

#define SVGA_ESCAPE_VMWARE_LOG_END     0x00010002
         /* FIFO escape layout:
            Type, timestamp (uint64) */

#define SVGA_ESCAPE_VMWARE_LOG_ATTR    0x00010003
         /* FIFO escape layout:
            Type, NUL-terminated type, NUL-terminated name, data */

#define SVGA_ESCAPE_VMWARE_LOG_FBDATA  0x00010004
         /* FIFO escape layout:
            Type, offset, width, height, pitch */

#define SVGA_ESCAPE_VMWARE_LOG_MSG     0x00010005
         /* FIFO escape layout:
            Type, timestamp (uint64), string */

#define SVGA_ESCAPE_VMWARE_LOG_SHM     0x00010006
         /* FIFO escape layout:
            Type, Framebuffer offset to SVGABinlogSharedMemory (uint32)
            Offset 0 indicates that shared memory is disabled. */

#define SVGA_ESCAPE_VMWARE_LOG_FLUSH   0x00010007
         /* FIFO escape layout:
            Type. */

typedef struct SVGABinlogSharedMemory {
   uint32 structSize;        // For backward-compatibility

   uint32 blogFlags;         // Current BLOG_FLAG_* mask
   uint32 blogHideCounter;   // Counter for BLOG_HIDE/BLOG_SHOW

   uint32 oneshotFlags;      // Alternate flags for one-shot mode
   uint32 oneshotMode;       // SVGA_BLOG_ONESHOT_*
   uint32 oneshotFrames;     // How many frames are left in the one shot blog
   uint32 oneshotTotalFrames;// How many frames are grabbed per one shot blog.

   // Always add new members at the end, without reordering existing members.
} SVGABinlogSharedMemory;

#define SVGA_BLOG_ONESHOT_IDLE      0
#define SVGA_BLOG_ONESHOT_PENDING   1      // Will enable one-shot flags next frame
#define SVGA_BLOG_ONESHOT_ACTIVE    2      // Will disable one-shot at next Present

#endif // _SVGA_BINARY_LOGGER_H_

