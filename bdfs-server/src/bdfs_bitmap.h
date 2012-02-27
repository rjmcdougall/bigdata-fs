#ifndef _BDFS_BITMAP_H_
#define _BDFS_BITMAP_H_

typedef uint32  BitmapBlock;
#define BLOCKS_PER_BITMAP_BLOCK (8 * sizeof(BitmapBlock))

typedef struct BdfsBitmap {
   BitmapBlock topMap;
   BitmapBlock secondMap[BLOCKS_PER_BITMAP_BLOCK];
   int         bitmapBlockCount;
   int         onDiskSize;
   BitmapBlock bitmap[0];
} BdfsBitmap;

void BitmapFree(BdfsBitmap *bm);
BdfsBitmap *BitmapAlloc(int numBlocks);
Bool BitmapClearBit(BdfsBitmap *bm, uint32 bit);
Bool BitmapSetBit(BdfsBitmap *bm, uint32 bit);
int32 BitmapFindSetBit(BdfsBitmap *bm);
Bool BitmapIsBitSet(BdfsBitmap *bm, uint32 bit);
void BitmapDump(BdfsBitmap *bm);

#endif
