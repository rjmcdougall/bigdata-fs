#include <stdio.h>
#include <stdint.h> 
#include <stdlib.h> 
#include "BdfsDB.h"

using namespace std;

int main(int argc, char **argv)
{
   BdfsDB *bdfsDB = BdfsDB::GetInstance();
   bdfsDB->Connect("localhost", 9160);

   int numOids = (argc - 4) / 2;
   vector<BdfsDB::BlockId> blockIds;
   for (int i = 0; i < numOids; i++) {
      blockIds.push_back(BdfsDB::BlockId(strtol(argv[4 + i * 2], NULL, 0),
                                                strtol(argv[4 + i * 2 + 1], NULL, 0)));
   }

   bdfsDB->AddFile(argv[1], strtol(argv[2], NULL, 0), strtol(argv[3], NULL, 0), 
                   blockIds);

   BdfsDB::FileDescriptor desc;
   bdfsDB->GetFile(argv[1], desc);
   printf("File %s:\n", argv[1]);
   printf("Size %lld\n", desc.size);
   printf("BlockSize %lld\n", desc.blockSize);
   printf("NumBlocks %d\n", desc.blockIds.size());
   for (int i = 0; i < desc.blockIds.size(); i++) {
      printf("block[%d] = <%lld, %lld>\n", i, 
             desc.blockIds[i].oid, desc.blockIds[i].blockNum);
   }

   bdfsDB->AddObjectMapping("obj-test", 1234322);

   long oid = bdfsDB->LookupObjectByName("obj-test");
   printf("Looked up %lld\n", oid);

   string name = bdfsDB->LookupObjectByOid(oid);
   printf("Looked up %s\n", name.c_str());

   vector<BdfsDB::ObjectListEntry *> objList;
   bdfsDB->GetObjectList(objList);
   for (int i = 0; i < objList.size(); i++) {
      printf("%s %lld\n", objList[i]->name.c_str(), objList[i]->oid);
   }

   vector<string> fileList;
   bdfsDB->GetFileList(fileList);
   for (int i = 0; i < fileList.size(); i++) {
      printf("%s\n", fileList[i].c_str());
   }

   bdfsDB->GetFile(argv[1], desc);

   bdfsDB->DeleteFile(string(argv[1]));
}
