/*
 *  vstor.h  ---
 *
 *    Defines the basic Virtual Storage request header used to transfer SCSI
 *    packets between device servers and the vstor driver or vmount service.
 *
 *    Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 *
 */

#ifndef _VSTOR_H_
#define _VSTOR_H_

typedef enum VStorDevType {
   VSTOR_DEVTYPE_DISK,
   VSTOR_DEVTYPE_FLOPPY,
   VSTOR_DEVTYPE_CD
} VStorDevType;

#define VSTOR_DESC_STR_SIZE 32 // used for vendor and product ids

#ifndef MIN
#define MIN(_a, _b) ((_a) < (_b) ? (_a):(_b))
#endif

#ifndef MAX
#define MAX(_a, _b) ((_a) > (_b) ? (_a):(_b))
#endif

/*
 * VStor SCSI Request definitions. Closely parallel NT DDK SRB defs.
 */

#define VSTOR_REQUEST_FLAG_DATA_IN           0x01
#define VSTOR_REQUEST_FLAG_DATA_OUT          0x02

typedef struct _VStorRequestHdr {

   // Note: directions are relative to the device server

   unsigned long size;         // IN: total size needed for header and all payload
                               //     if VSTOR_REQUEST_FLAG_DATA_OUT is set
                               //     (i.e., size of header + header.dataTransferSize)
                               //
                               // OUT: total size of header and payload if
			       //      VSTOR_REQUEST_FLAG_DATA_IN is set, or
			       //      total size of header and sense data in case 
			       //      of error.

   union {
      unsigned long id;        // IN sequence number identifying request.
                               //    zero means request needs to be refetched from
			       //    driver with a larger payload
#if 0
      unsigned __int64 pIrp;   // Used by vstor to pass pointers to IRP around
                               // The field can't be defined as PIRP because
                               // it has to be 64 field when compiled to 32 bit
                               // target as well as 64 bit target
#endif
   };

   unsigned char flags;        // IN control flags
   unsigned char autosenseSize;// IN expected amount of autosense data in case of error 
   unsigned char cdbSize;      // IN
   unsigned char scsiStatus;   // OUT scsi device status

   unsigned long dataTransferSize; // IN: requested data transfer size
                                   // OUT: actual data transfer size, or zero if error

   unsigned char cdb[16];      // IN SCSI command descriptor block

} VStorRequestHdr;

/*
 * Experiments have shown that disk and FS drivers on Windows behave badly for
 * any IO packet size smaller than 64 KB. 
 */
#define VSTOR_MIN_PAYLOAD_BYTES 65536

#endif
