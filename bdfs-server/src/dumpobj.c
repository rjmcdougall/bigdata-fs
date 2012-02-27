#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vm_basic_types.h"
#include "vm_basic_asm.h"

#include "bdfs_filter3_int.h"
#include "bdfs_bitmap.h"
#include "bdfs_object.h"

int 
main(int argc, char **argv)
{
   if (argc < 2) {
      fprintf(stderr, "test object-name\n");
      exit(1);
   }

   StubInit();

   int i;
   for (i = 1; i < argc; i++) {
      BdfsObject *obj;
      char *objectName = argv[i];
      if (OpenObject(objectName, &obj) != VMK_OK) {
         fprintf(stderr, "OpenObject failed\n");
         exit(1);
      }

      Log("\nobject %s\n", objectName);
      Log("\tblockSize %d numBlocks %d\n", 
          obj->blockSize, obj->numBlocks);

      BdfsObjectInfo info;
      StatObject(obj, &info);
      Log("stat object %s\n", info.name);
      Log("\tblockSize %d numBlocks %d freeBlocks %d oid %lld\n",
          info.blockSize, info.numBlocks, info.freeBlocks, info.oid);

      Log("Bitmap:");
      BitmapDump(obj->bitmap);
      Log("\n");

      int nextBlock = 0;
#define BLOCK_LIST_LENGTH       4
      BdfsBlockInfo blockList[BLOCK_LIST_LENGTH];
      uint32 eof = FALSE;
      while (!eof) {
         int blockListLength = BLOCK_LIST_LENGTH;
         if (GetBlockList(obj, blockList, &blockListLength, &nextBlock, &eof) != VMK_OK) {
            fprintf(stderr, "GetBlockList failed\n");
            exit(1);
         }

         int i;
         for (i = 0; i < blockListLength; i++) {
            printf("Block: blockNum %d blockSize %d oid %lld\n",
                   blockList[i].blockNum, 
		   blockList[i].blockSize,
		   blockList[i].oid);
            BdfsBlockInfo info;
            if (StatBlock(obj, blockList[i].blockNum, &info) != VMK_OK) {
               fprintf(stderr, "StatBlock failed\n");
               exit(1);
            }
            printf("Stat: blockNum %d blockSize %d oid %lld\n", 
                   info.blockNum, info.blockSize, info.oid);
         }
      }
   }

#define OBJ_LIST_LENGTH 2
   BdfsObjectInfo objList[OBJ_LIST_LENGTH];
   uint32 eof = FALSE;
   int nextObject = 0;
   while (!eof) {
      int objListLength = OBJ_LIST_LENGTH;
      if (GetObjectList(objList, &objListLength, &nextObject, &eof) != VMK_OK) {
         fprintf(stderr, "GetObjectList failed\n");
         exit(1);
      }

      int i;
      for (i = 0; i < objListLength; i++) {
         printf("Object: name %s oid %lld blockSize %d numBlocks %d freeBlocks %d\n",
               objList[i].name, objList[i].oid, objList[i].blockSize, 
	       objList[i].numBlocks, objList[i].freeBlocks);
      }
   }
}
