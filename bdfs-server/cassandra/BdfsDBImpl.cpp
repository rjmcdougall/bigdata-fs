#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>
#include <stdint.h> 

#include "BdfsDBImpl.h"

using namespace std;
using namespace org::apache::cassandra;
using namespace apache::thrift::transport;
using namespace apache::thrift::protocol;

const int BdfsDB::FileDescriptor::byteArrayChunkSize = 8192;
const int BdfsDB::FileDescriptor::byteArrayAlignmentSize = 512;

BdfsDB *BdfsDB::_instance;

BdfsDB *BdfsDB::GetInstance()
{
   if (_instance == NULL) {
      _instance = new BdfsDBImpl();
   }
   return _instance;
}

void BdfsDBImpl::Connect(const string& hostName, int port)
{
   try {
      boost::shared_ptr<TTransport> socket = 
         boost::shared_ptr<TSocket>(new TSocket(hostName, port));
      boost::shared_ptr<TTransport> tr = 
         boost::shared_ptr<TFramedTransport>(new TFramedTransport(socket));
      boost::shared_ptr<TProtocol> p = 
         boost::shared_ptr<TBinaryProtocol>(new TBinaryProtocol(tr));
      client = new CassandraClient(p);
      tr->open();
      client->set_keyspace("BDFS");
   } catch (exception& ex) {
      throw ex;
   }
}

void BdfsDBImpl::PutFileWithIds(const string& fileName, const FileDescriptor *desc,
                                int nextBlockToCommit)
{
   try {
      struct timeval tv;
      gettimeofday(&tv, NULL);
      int64_t timestamp = tv.tv_sec * 1000000 + tv.tv_usec;

      string columnFamily = "Directory";

      vector<Mutation> cols;

      Column sizeCol;
      sizeCol.name = "size";
      sizeCol.__set_value(string((const char *)&desc->size, sizeof(desc->size)));
      sizeCol.__set_timestamp(timestamp);
      ColumnOrSuperColumn sizeCosc;
      sizeCosc.__set_column(sizeCol);

      Mutation sizeMut;
      sizeMut.__set_column_or_supercolumn(sizeCosc);
      cols.push_back(sizeMut);

      Column blockSizeCol;
      blockSizeCol.name = "blockSize";
      blockSizeCol.__set_value(string((const char *)&desc->blockSize, 
                               sizeof(desc->blockSize)));
      blockSizeCol.__set_timestamp(timestamp);
      ColumnOrSuperColumn blockSizeCosc;
      blockSizeCosc.__set_column(blockSizeCol);

      Mutation blockSizeMut;
      blockSizeMut.__set_column_or_supercolumn(blockSizeCosc);
      cols.push_back(blockSizeMut);

      for (int i = 0; i < desc->blockIds.size(); i++) {
         char buf[20];
         sprintf(buf, "bn_%08x", i);
         Column blockNumCol;
         blockNumCol.name = buf;
         blockNumCol.__set_value(
            string((const char *)&desc->blockIds[i], sizeof(BlockId))
         );
         blockNumCol.__set_timestamp(timestamp);
         ColumnOrSuperColumn blockNumCosc;
         blockNumCosc.__set_column(blockNumCol);
         Mutation blockNumMut;
         blockNumMut.__set_column_or_supercolumn(blockNumCosc);
         cols.push_back(blockNumMut);
      }

      map<string, vector<Mutation> > muts;
      muts[columnFamily] = cols;

      map<string, map<string, vector<Mutation> > > mutationMap;
      mutationMap[fileName] = muts;

      client->batch_mutate(mutationMap, ConsistencyLevel::ALL);
   } catch (exception ex) {
      throw ex;
   }
}

void BdfsDBImpl::PutFileWithData(const string& fileName, const FileDescriptor *desc)
{
   try {
      struct timeval tv;
      gettimeofday(&tv, NULL);
      int64_t timestamp = tv.tv_sec * 1000000 + tv.tv_usec;

      string columnFamily = "Directory";

      vector<Mutation> cols;

      Column sizeCol;
      sizeCol.name = "size";
      sizeCol.__set_value(string((const char *)&desc->size, sizeof(desc->size)));
      sizeCol.__set_timestamp(timestamp);
      ColumnOrSuperColumn sizeCosc;
      sizeCosc.__set_column(sizeCol);

      Mutation sizeMut;
      sizeMut.__set_column_or_supercolumn(sizeCosc);
      cols.push_back(sizeMut);

      Column blockSizeCol;
      blockSizeCol.name = "blockSize";
      blockSizeCol.__set_value(string((const char *)&desc->blockSize, 
                               sizeof(desc->blockSize)));
      blockSizeCol.__set_timestamp(timestamp);
      ColumnOrSuperColumn blockSizeCosc;
      blockSizeCosc.__set_column(blockSizeCol);

      Mutation blockSizeMut;
      blockSizeMut.__set_column_or_supercolumn(blockSizeCosc);
      cols.push_back(blockSizeMut);

      int64_t bytesSeen = 0;
      for (int i = 0; i < desc->blockByteArrays.size(); i++) {
         char buf[20];
         sprintf(buf, "data_%08x", i);
         Column dataCol;
         dataCol.name = buf;
         int len;
         if (i == desc->blockByteArrays.size() - 1) {
            len = desc->size - bytesSeen;
            // ASSERT(len <= desc->blockByteArrays[i].length);
         } else {
            len = desc->blockByteArrays[i]->length;
         }
         bytesSeen += len;
         dataCol.__set_value(string((const char *)desc->blockByteArrays[i]->bytes, len));
         dataCol.__set_timestamp(timestamp);
         ColumnOrSuperColumn dataCosc;
         dataCosc.__set_column(dataCol);
         Mutation dataMut;
         dataMut.__set_column_or_supercolumn(dataCosc);
         cols.push_back(dataMut);
      }

      map<string, vector<Mutation> > muts;
      muts[columnFamily] = cols;

      map<string, map<string, vector<Mutation> > > mutationMap;
      mutationMap[fileName] = muts;

      client->batch_mutate(mutationMap, ConsistencyLevel::ALL);
   } catch (exception ex) {
      throw ex;
   }
}

void BdfsDBImpl::AddDirectory(const string& dirName)
{
   try {
      struct timeval tv;
      gettimeofday(&tv, NULL);
      int64_t timestamp = tv.tv_sec * 1000000 + tv.tv_usec;

      string columnFamily = "Directory";

      vector<Mutation> cols;

      Column dirCol;
      dirCol.name = "isDir";
      dirCol.__set_value(string("Yes"));
      dirCol.__set_timestamp(timestamp);
      ColumnOrSuperColumn dirCosc;
      dirCosc.__set_column(dirCol);

      Mutation dirMut;
      dirMut.__set_column_or_supercolumn(dirCosc);
      cols.push_back(dirMut);

      map<string, vector<Mutation> > muts;
      muts[columnFamily] = cols;

      map<string, map<string, vector<Mutation> > > mutationMap;
      mutationMap[dirName] = muts;

      client->batch_mutate(mutationMap, ConsistencyLevel::ALL);
   } catch (exception ex) {
      throw ex;
   }
}

void BdfsDBImpl::GetFile(const string& fileName, BdfsDBImpl::FileDescriptor& desc)
{
   int rowsReturned = 0;
   bool lastRecord = false;

   try {
      string columnFamily = "Directory";
      ColumnParent columnParent;
      columnParent.column_family = columnFamily;

      SlicePredicate predicate;
      SliceRange range;
      vector<ColumnOrSuperColumn> columnsByKey;
      range.start = "";
      range.count = 100;
      while (lastRecord == false) {
         range.finish = "";
         predicate.__set_slice_range(range);
         client->get_slice(columnsByKey, fileName, columnParent, predicate, 
                           ConsistencyLevel::ALL);

         desc.isDirectory = false;

         rowsReturned = columnsByKey.size();
         if (rowsReturned == 0) {
            throw Exception("Not found");
         }
         if (rowsReturned < range.count) {
            lastRecord = true;
         }

         for (int i = 0; i < rowsReturned; i++) {
            Column col = columnsByKey[i].column;
            string name = col.name;
            if (range.start == name) {
               continue;
            }
            range.start = col.name;
            string value = col.value;
            if (name.compare("isDir") == 0) {
               desc.isDirectory = true;
               lastRecord = true;
               break;
            } else if (name.compare("size") == 0) {
               desc.size = *((int64_t *)value.c_str());
            } else if (name.compare("blockSize") == 0) {
               desc.blockSize = *((int64_t *)value.c_str());
            } else if (name.compare(0, 3, "bn_") == 0) {
               desc.blockIds.push_back(BlockId(*((int64_t *)value.c_str()),
                        *((int64_t *)(value.c_str() + 8))));
            } else if (name.compare(0, 5, "data_") == 0) {
               if (value.length() > FileDescriptor::byteArrayChunkSize) {
                  fprintf(stderr, "Block byte array of size %d in DB > chunk size %d\n",
                          value.length(), FileDescriptor::byteArrayChunkSize);
                  throw Exception("ByteArray element too large");
               }
               ByteArray *bytes = desc.AppendBlockByteArray();
               memcpy(bytes->bytes, value.c_str(), value.length());
            } else {
               fprintf(stderr, "Unexpected column name %s", name.c_str());
            }
         }
      }
      if (desc.blockIds.size() > 0) {
         desc.dataInDB = false;
         desc.ClearBlockByteArrays();
      } else {
         desc.dataInDB = true;
      }
   } catch (exception& ex) {
      throw ex;
   }
}

void BdfsDBImpl::AddObjectMapping(const string& objectName, long oid)
{
   try {
      struct timeval tv;
      gettimeofday(&tv, NULL);
      int64_t timestamp = tv.tv_sec * 1000000 + tv.tv_usec;

      string columnFamily = "ObjectNameToOid";
      Column oidCol;
      oidCol.name = "Oid";
      oidCol.__set_value(string((const char *)&oid, sizeof(oid)));
      oidCol.__set_timestamp(timestamp);
      ColumnParent columnParent;
      columnParent.column_family = columnFamily;
      client->insert(objectName, columnParent, oidCol, ConsistencyLevel::ALL) ;

      columnFamily = "OidToObjectName";
      Column nameCol;
      nameCol.name = "Name";
      nameCol.__set_value(objectName);
      nameCol.__set_timestamp(timestamp);
      columnParent.column_family = columnFamily;
      char key[20];
      sprintf(key, "%x", oid);
      client->insert(key, columnParent, nameCol, ConsistencyLevel::ALL) ;
   } catch (exception ex) {
      throw ex;
   }
}

int64_t BdfsDBImpl::LookupObjectByName(const string& objectName)
{
   try {
      string columnFamily = "ObjectNameToOid";

      SlicePredicate predicate;
      SliceRange range;
      range.start = "";
      range.finish = "";
      predicate.__set_slice_range(range);
      ColumnParent columnParent;
      columnParent.column_family = columnFamily;
      vector<ColumnOrSuperColumn> columnsByKey;
      client->get_slice(columnsByKey, objectName, columnParent, predicate, 
                        ConsistencyLevel::ALL);
      Column col = columnsByKey[0].column;
      return *((int64_t *)(col.value.c_str()));
   } catch (exception ex) {
      throw ex;
   }
}

string BdfsDBImpl::LookupObjectByOid(int64_t oid)
{
   try {
      string columnFamily = "OidToObjectName";

      SlicePredicate predicate;
      SliceRange range;
      range.start = "";
      range.finish = "";
      predicate.__set_slice_range(range);

      ColumnParent columnParent;
      columnParent.column_family = columnFamily;
      vector<ColumnOrSuperColumn> columnsByKey;
      char key[20];
      sprintf(key, "%x", oid);
      client->get_slice(columnsByKey, key, columnParent, predicate, 
            ConsistencyLevel::ALL);
      Column col = columnsByKey[0].column;
      return col.value;
   } catch (exception ex) {
      throw ex;
   }
}

void BdfsDBImpl::GetObjectList(vector<BdfsDBImpl::ObjectListEntry *>& objList) 
{
   try {
      string columnFamily = "ObjectNameToOid";

      SlicePredicate predicate;
      SliceRange range;
      range.start = "";
      range.finish = "";
      predicate.__set_slice_range(range);

      ColumnParent columnParent;
      columnParent.column_family = columnFamily;

      KeyRange keyRange;
      keyRange.__set_start_key("");
      keyRange.__set_end_key("");

      vector<KeySlice> keySlices;

      client->get_range_slices(keySlices, columnParent, 
            predicate, keyRange, ConsistencyLevel::ONE);
      for (int i = 0; i < keySlices.size(); i++) {
         for (int j = 0; j < keySlices[i].columns.size(); j++) {
            Column& col = keySlices[i].columns[j].column;
            objList.push_back(new ObjectListEntry(keySlices[i].key,
                     *((int64_t *)col.value.c_str())));
         }
      }
   } catch (exception& ex) {
      throw ex;
   }
}

void BdfsDBImpl::GetFileList(vector<string>& fileList) 
{
   int rowsReturned = 0;
   bool lastRecord = false;
   int rowCount = 100;
   try {
      string columnFamily = "Directory";

      SlicePredicate predicate;
      SliceRange range;
      range.start = "";
      range.finish = "";
      KeyRange keyRange;
      keyRange.__set_start_key("");
      while (lastRecord == false) {
         predicate.__set_slice_range(range);

         ColumnParent columnParent;
         columnParent.column_family = columnFamily;

         keyRange.__set_end_key("");
         keyRange.__set_count(rowCount);

         vector<KeySlice> keySlices;

         client->get_range_slices(keySlices, columnParent, 
               predicate, keyRange, ConsistencyLevel::ONE);

         rowsReturned = keySlices.size();
         if (rowsReturned == 0) {
            break;
         } else if (rowsReturned < rowCount) {
            lastRecord = true;
         }

        int i;
         for (i = 0; i < rowsReturned; i++) {
            if (range.start == keySlices[i].key) {
               continue;
            }
            range.start = keySlices[i].key;
            if (keySlices[i].columns.size() > 0) {
               fileList.push_back(keySlices[i].key);
            }
         }
         keyRange.__set_start_key(keySlices[i - 1].key);
      }
   } catch (exception& ex) {
      throw ex;
   }
}

void BdfsDBImpl::DeleteFile(string path)
{

   struct timeval tv;
   gettimeofday(&tv, NULL);
   int64_t timestamp = tv.tv_sec * 1000000 + tv.tv_usec;

   try {
      ColumnPath columnPath;
      columnPath.__set_column_family("Directory");
      client->remove(path, columnPath, timestamp, ConsistencyLevel::ALL);
   } catch (exception& ex) {
      throw ex;
   }
}

BdfsDB::ByteArray *
BdfsDB::FileDescriptor::AppendBlockByteArray()
{
   void *alignedData;
   posix_memalign(&alignedData, byteArrayAlignmentSize, byteArrayChunkSize);
   ByteArray *bytes = new ByteArray((unsigned char *)alignedData, byteArrayChunkSize);
   blockByteArrays.push_back(bytes);
   return bytes;
}
