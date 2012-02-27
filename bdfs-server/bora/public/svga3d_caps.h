/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * svga3d_caps.h --
 *
 *       SVGA 3d hardware definitions
 */

#ifndef _SVGA3D_CAPS_H_
#define _SVGA3D_CAPS_H_

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_USERLEVEL

#include "includeCheck.h"


#define SVGA_FIFO_3D_CAPS_SIZE   (SVGA_FIFO_3D_CAPS_LAST - \
                                  SVGA_FIFO_3D_CAPS + 1)


/*
 * SVGA3dCapsRecordType
 *
 *    Record types that can be found in the caps block.
 *    Related record types are grouped together numerically so that
 *    SVGA3dCaps_FindRecord() can be applied on a range of record
 *    types.
 */

typedef enum {
   SVGA3DCAPS_RECORD_UNKNOWN        = 0,
   SVGA3DCAPS_RECORD_DEVCAPS_MIN    = 0x100,
   SVGA3DCAPS_RECORD_DEVCAPS        = 0x100,
   SVGA3DCAPS_RECORD_DEVCAPS_MAX    = 0x1ff,
} SVGA3dCapsRecordType;


/*
 * SVGA3dCapsRecordHeader
 *
 *    Header field leading each caps block record. Contains the offset (in
 *    register words, NOT bytes) to the next caps block record (or the end
 *    of caps block records which will be a zero word) and the record type
 *    as defined above.
 */

typedef
#include "vmware_pack_begin.h"
struct SVGA3dCapsRecordHeader {
   uint32 length;
   SVGA3dCapsRecordType type;
}
#include "vmware_pack_end.h"
SVGA3dCapsRecordHeader;


/*
 * SVGA3dCapsRecord
 *
 *    Caps block record; "data" is a placeholder for the actual data structure
 *    contained within the record; for example a record containing a D3DCAPS9
 *    structure would be of size "sizeof(SVGA3dCapsRecordHeader) +
 *    sizeof(D3DCAPS9)".
 */

typedef
#include "vmware_pack_begin.h"
struct SVGA3dCapsRecord {
   SVGA3dCapsRecordHeader header;
   uint32 data[1];
}
#include "vmware_pack_end.h"
SVGA3dCapsRecord;


typedef uint32 SVGA3dCapPair[2];


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dCaps_InitCapsBlock
 *
 *    Initializes the caps block.
 *
 *----------------------------------------------------------------------
 */

static INLINE void
SVGA3dCaps_InitCapsBlock(uint32 *capsBlock)
{
#ifdef VMX86_DEBUG
   /*
    * Fill the block with a "pattern" for debugging purposes.
    */
   memset(capsBlock, 0x42, SVGA_FIFO_3D_CAPS_SIZE * sizeof(uint32));
#endif
   capsBlock[0] = 0;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dCaps_WriteRecord
 *
 *    Writes a record into the caps block. The record header's "nextOffset"
 *    field should be set to the size of the record (including the header),
 *    in uint32 words.
 *
 *----------------------------------------------------------------------
 */

static INLINE void
SVGA3dCaps_WriteRecord(uint32 *capsBlock,
                       SVGA3dCapsRecord *record)
{
   uint32 offset;

   ASSERT(capsBlock && record && record->header.length > 0);
   /*
    * Go to the end of existing records.
    */
   for (offset = 0; capsBlock[offset] != 0; offset += capsBlock[offset]) {
      /* Make sure we haven't walked off the end of the caps block. */
      ASSERT(offset < SVGA_FIFO_3D_CAPS_SIZE);
   }
   /* Make sure there's room for the new caps record. */
   ASSERT(offset + record->header.length < SVGA_FIFO_3D_CAPS_SIZE);

   /*
    * Copy the new record into the caps block.
    */
   memcpy(capsBlock + offset, record,
          record->header.length * sizeof(uint32));

   /*
    * Write a new end marker.
    */
   capsBlock[offset + record->header.length] = 0;
}


/*
 *----------------------------------------------------------------------
 *
 * SVGA3dCaps_FindRecord
 *
 *    Finds the record with the highest-valued type within the given range
 *    in the caps block.
 *
 *    Result: pointer to found record, or NULL if not found.
 *
 *----------------------------------------------------------------------
 */

static INLINE SVGA3dCapsRecord *
SVGA3dCaps_FindRecord(const uint32 *capsBlock,
                      SVGA3dCapsRecordType recordTypeMin,
                      SVGA3dCapsRecordType recordTypeMax)
{
   SVGA3dCapsRecord *record, *found = NULL;
   uint32 offset;

   /*
    * Search linearly through the caps block records for the specified type.
    */
   for (offset = 0; capsBlock[offset] != 0; offset += capsBlock[offset]) {
      ASSERT(offset < SVGA_FIFO_3D_CAPS_SIZE);
      record = (SVGA3dCapsRecord *) (capsBlock + offset);
      if ((record->header.type >= recordTypeMin) &&
          (record->header.type <= recordTypeMax) &&
          (!found || (record->header.type > found->header.type))) {
         found = record;
      }
   }

   return found;
}


#endif // _SVGA3D_CAPS_H_
