#include "vm_basic_asm.h"
#include "bdfs_filter3_int.h"

#define FULL_BITMAP_BLOCK       0xffffffff

void 
BitmapFree(BdfsBitmap *bm)
{
   if (bm->bitmap != NULL) {
      Bdfs_Free(bm->bitmap);
   }
}

BdfsBitmap *
BitmapAlloc(int numBlocks)
{

   int numBitmapBlocks = 
      (numBlocks + BLOCKS_PER_BITMAP_BLOCK - 1) / BLOCKS_PER_BITMAP_BLOCK;
   if (numBitmapBlocks > BLOCKS_PER_BITMAP_BLOCK * BLOCKS_PER_BITMAP_BLOCK) {
      Log("Too many bitmap blocks (%d > %d)", numBitmapBlocks,
          (int)(BLOCKS_PER_BITMAP_BLOCK * BLOCKS_PER_BITMAP_BLOCK));
      return FALSE;
   }
   int bitmapSize = sizeof(BitmapBlock) * numBitmapBlocks;
   int totalSize = ROUNDUP(sizeof(BdfsBitmap) + bitmapSize, SECTOR_SIZE);
   BdfsBitmap *bm = (BdfsBitmap *)malloc(totalSize);
   bm->onDiskSize = totalSize;
   bm->bitmapBlockCount = numBitmapBlocks;
   bm->topMap = FULL_BITMAP_BLOCK;
   memset(bm->secondMap, 0xff, sizeof(bm->secondMap));
   memset(bm->bitmap, 0xff, bitmapSize);

   return bm;
}

void
BitmapBitToBits(uint32 bit, uint32 *topMapBit, uint32 *secondMapBit, uint32 *bitmapBit)
{
   *topMapBit = bit / (BLOCKS_PER_BITMAP_BLOCK * BLOCKS_PER_BITMAP_BLOCK);
   *secondMapBit = (bit - *topMapBit * BLOCKS_PER_BITMAP_BLOCK * BLOCKS_PER_BITMAP_BLOCK) /
      BLOCKS_PER_BITMAP_BLOCK;
   *bitmapBit = bit - *topMapBit * BLOCKS_PER_BITMAP_BLOCK * BLOCKS_PER_BITMAP_BLOCK -
               *secondMapBit * BLOCKS_PER_BITMAP_BLOCK;
}

Bool
BitmapClearBit(BdfsBitmap *bm, uint32 bit)
{
   uint32 topMapBit, secondMapBit, bitmapBit;
   BitmapBitToBits(bit, &topMapBit, &secondMapBit, &bitmapBit);

   if (bitmapBit >= bm->bitmapBlockCount * BLOCKS_PER_BITMAP_BLOCK) {
      return FALSE;
   }                  
   bm->bitmap[topMapBit * BLOCKS_PER_BITMAP_BLOCK + secondMapBit] &= ~(1 << bitmapBit);
   if (bm->bitmap[topMapBit * BLOCKS_PER_BITMAP_BLOCK + secondMapBit] == 0) {
      bm->secondMap[topMapBit] &= ~(1 << secondMapBit);
      if (bm->secondMap[topMapBit] == 0) {
         bm->topMap &= ~(1 << topMapBit);
      }
   }

   return TRUE;
}

Bool
BitmapSetBit(BdfsBitmap *bm, uint32 bit)
{
   uint32 topMapBit, secondMapBit, bitmapBit;
   BitmapBitToBits(bit, &topMapBit, &secondMapBit, &bitmapBit);

   if (bitmapBit >= bm->bitmapBlockCount * BLOCKS_PER_BITMAP_BLOCK) {
      return FALSE;
   }                  

   bm->bitmap[topMapBit * BLOCKS_PER_BITMAP_BLOCK + secondMapBit] |= 1 << bitmapBit;
   bm->secondMap[topMapBit] |= 1 << secondMapBit;
   bm->topMap |= 1 << topMapBit;

   return TRUE;
}

int32
BitmapFindSetBit(BdfsBitmap *bm)
{
   int topMapBit = lssb32_0(bm->topMap);
   if (topMapBit == -1) {
      Log("BitmapFindSetBit: topMapBit == -1\n");
      return -1;
   }

   int secondMapBit = lssb32_0(bm->secondMap[topMapBit]);
   if (secondMapBit == -1) {
      Log("No space at secondMap left!");
      ASSERT(0);
      return -1;
   }

   if (secondMapBit > bm->bitmapBlockCount) {
      Log("Out of space!");
      return -1;
   }

   int bitmapBit = lssb32_0(bm->bitmap[secondMapBit]);
   return topMapBit * BLOCKS_PER_BITMAP_BLOCK * BLOCKS_PER_BITMAP_BLOCK + 
          secondMapBit * BLOCKS_PER_BITMAP_BLOCK +
          bitmapBit;
}

Bool 
BitmapIsBitSet(BdfsBitmap *bm, uint32 bit)
{
   uint32 topMapBit, secondMapBit, bitmapBit;
   BitmapBitToBits(bit, &topMapBit, &secondMapBit, &bitmapBit);

   if (bitmapBit >= bm->bitmapBlockCount * BLOCKS_PER_BITMAP_BLOCK) {
      return FALSE;
   }                  

   return (bm->bitmap[topMapBit * BLOCKS_PER_BITMAP_BLOCK + secondMapBit] & (1 << bitmapBit)) ? 
            TRUE : FALSE;
}

void
BitmapDump(BdfsBitmap *bm)
{
   int i;
   Log("\ntopMap=0x%x ", bm->topMap);
   for (i = 0; i < BLOCKS_PER_BITMAP_BLOCK; i++) {
      if (bm->secondMap[i] != 0xffffffff) {
         Log("b2[%d] 0x%x ", i, bm->secondMap[i]);
      }
   }
   for (i = 0; i < bm->bitmapBlockCount; i++) {
      if (bm->bitmap[i] != 0xffffffff) {
         Log("3[%d]: 0x%x ", i, bm->bitmap[i]);
      }
   }
}
