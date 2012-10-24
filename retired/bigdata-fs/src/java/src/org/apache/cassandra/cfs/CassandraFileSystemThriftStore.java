/**
 * Licensed to the Apache Software Foundation (ASF) under one
 * or more contributor license agreements.  See the NOTICE file
 * distributed with this work for additional information
 * regarding copyright ownership.  The ASF licenses this file
 * to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance
 * with the License.  You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
package org.apache.cassandra.cfs;

import java.io.*;
import java.net.InetAddress;
import java.net.URI;
import java.nio.ByteBuffer;
import java.nio.MappedByteBuffer;
import java.nio.channels.FileChannel;
import java.util.*;

import org.apache.cassandra.config.DatabaseDescriptor;
import org.apache.cassandra.io.util.FileUtils;
import org.apache.cassandra.service.StorageService;
import org.apache.cassandra.thrift.*;
import org.apache.cassandra.utils.ByteBufferUtil;
import org.apache.cassandra.utils.Hex;
import org.apache.cassandra.utils.FBUtilities;
import org.apache.cassandra.utils.UUIDGen;
import org.apache.log4j.Logger;
import org.apache.thrift.TException;

/**
 * 
 * CFs schema:
 * 
 * Column Families:
 * - inode
 * - sblocks
 * 
 * -------------------
 * |      inode       |
 * -------------------
 *  {key : [<path>: <  > ], [<sentinel>: <   >], [ <datacol> : < all blocks with its subBlocks serialized>] }
 *  
 *  ------------------
 * |     sblocks      |
 *  ------------------
 *  { key(Block UUID): [<subBlockUUID> : <data>>], [<subBlockUUID> : <data>>], .......[<subBlockUUID> : <data>>] }
 */
public class CassandraFileSystemThriftStore implements CassandraFileSystemStore
{
        private final static Logger         logger        = Logger.getLogger(CassandraFileSystemThriftStore.class);

        private static final String         keySpace      = "cfs";
        private static final String         inodeCf       = "inode";
        private static final String         sblockCf       = "sblocks";

        private static final ByteBuffer     dataCol       = ByteBufferUtil.bytes("data");
        private static final ByteBuffer     pathCol       = ByteBufferUtil.bytes("path");
        private static final ByteBuffer     sentCol       = ByteBufferUtil.bytes("sentinel");

        private static final ColumnPath     sblockPath     = new ColumnPath(sblockCf);
        private static final ColumnParent   sblockParent   = new ColumnParent(sblockCf);

        private static final ColumnPath     inodePath     = new ColumnPath(inodeCf);
        private static final ColumnParent   inodeParent   = new ColumnParent(inodeCf);

        private static final ColumnPath     inodeDataPath = new ColumnPath(inodeCf).setColumn(dataCol);
        private static final ColumnPath     sblockDataPath = new ColumnPath(sblockCf).setColumn(dataCol);

        private static final SlicePredicate pathPredicate = new SlicePredicate().setColumn_names(Arrays.asList(pathCol));

        private static final ByteBuffer     sentinelValue = ByteBufferUtil.bytes("x");

        private ConsistencyLevel            consistencyLevelRead;

        private ConsistencyLevel            consistencyLevelWrite;

        private Cassandra.Iface             client;

        public CassandraFileSystemThriftStore()
        {

        }

        public void initialize(URI uri) throws IOException
        {
                System.out.println("initialize: " + uri.toString());


                String host = uri.getHost();
                int port = uri.getPort();

                if (host == null || host.isEmpty() || host.equals("null"))
                        host = FBUtilities.getLocalAddress().getHostName();

                if (port == -1)
                        port = DatabaseDescriptor.getRpcPort(); // default

                client = CassandraProxyClient.newProxyConnection(host, port, true, CassandraProxyClient.ConnectionStrategy.STICKY);

                KsDef ks = checkKeyspace();

                if (ks == null)
                        ks = createKeySpace();

                initConsistencyLevels(ks);

                try
                {
                        client.set_keyspace(keySpace);
                }
                catch (Exception e)
                {
                        throw new IOException(e);
                }
        }

        /**
         * Initialize the consistency levels for reads and writes.
         * 
         * @param ks
         *            Keyspace definition
         */
        private void initConsistencyLevels(KsDef ks)
        {
                //        consistencyLevelRead = ConsistencyLevel.LOCAL_QUORUM;
                //        consistencyLevelWrite = ConsistencyLevel.LOCAL_QUORUM;
                consistencyLevelRead = ConsistencyLevel.ONE;
                consistencyLevelWrite = ConsistencyLevel.ANY;
        }

        private KsDef checkKeyspace() throws IOException
        {
                try
                {
                        return client.describe_keyspace(keySpace);
                }
                catch (NotFoundException e)
                {
                        return null;
                }
                catch (InvalidRequestException e)
                {
                        throw new IOException(e);
                }
                catch (TException e)
                {
                        throw new IOException(e);
                }
        }

        public KsDef createKeySpace() throws IOException
        {
                try
                {
                        // Stagger create time so nodes don't
                        // get confused
                        Thread.sleep(new Random().nextInt(5000));

                        KsDef cfsKs = checkKeyspace();

                        if (cfsKs != null)
                                return cfsKs;

                        List<CfDef> cfs = new ArrayList<CfDef>();

                        CfDef cf = new CfDef();
                        cf.setName(inodeCf);
                        cf.setComparator_type("BytesType");
                        cf.setKey_cache_size(1000000);
                        cf.setRow_cache_size(0);
                        cf.setGc_grace_seconds(60);
                        cf.setComment("Stores file meta data");
                        cf.setKeyspace(keySpace);

                        // this is a workaround until 
                        // http://issues.apache.org/jira/browse/CASSANDRA-1278
                        //            cf.setMemtable_flush_after_mins(1);
                        //            cf.setMemtable_throughput_in_mb(128);

                        cf.setColumn_metadata(Arrays.asList(new ColumnDef(pathCol, "BytesType").setIndex_type(IndexType.KEYS)
                                                .setIndex_name("path"), new ColumnDef(sentCol, "BytesType").setIndex_type(IndexType.KEYS)
                                                .setIndex_name("sentinel")));

                        cfs.add(cf);

                        cf = new CfDef();
                        cf.setName(sblockCf);
                        cf.setComparator_type("BytesType");
                        cf.setKey_cache_size(1000000);
                        cf.setRow_cache_size(0);
                        cf.setGc_grace_seconds(60);
                        cf.setComment("Stores blocks of information associated with a inode");
                        cf.setKeyspace(keySpace);

                        // Optimization for 128 MB blocks.
                        //            cf.setMemtable_throughput_in_mb(128);
                        cf.setMin_compaction_threshold(16);
                        cf.setMax_compaction_threshold(64);

                        cfs.add(cf);

                        Map<String,String> stratOpts = new HashMap<String,String>();
                        stratOpts.put("cfs", System.getProperty("cfs.replication","1"));
                        stratOpts.put("CFS_DC", "0");

                        cfsKs = new KsDef()
                                .setName(keySpace)
                                //                    .setStrategy_class("org.apache.cassandra.locator.NetworkTopologyStrategy")
                                .setStrategy_class("org.apache.cassandra.locator.SimpleStrategy")
                                //                    .setStrategy_options(stratOpts)
                                .setReplication_factor(1)
                                .setCf_defs(cfs);

                        client.system_add_keyspace(cfsKs);
                        waitForSchemaAgreement();

                        return cfsKs;
                }
                catch (Exception e)
                {
                        throw new IOException(e);
                }

        }

        private void waitForSchemaAgreement() throws InvalidRequestException, InterruptedException, TException {
                int waited = 0;
                int versions = 0;
                while (versions != 1)
                {
                        ArrayList<String> liveschemas = new ArrayList<String>();
                        Map <String, List<String>> schema = client.describe_schema_versions();
                        for (Map.Entry<String, List<String>> entry : schema.entrySet())
                        {
                                if (!entry.getKey().equals("UNREACHABLE"))
                                        liveschemas.add(entry.getKey());
                        }
                        versions = liveschemas.size();
                        Thread.sleep(1000);
                        waited += 1000;
                        if (waited > StorageService.RING_DELAY)
                                throw new RuntimeException("Could not reach schema agreement in " + StorageService.RING_DELAY + "ms");
                }
        }

        public InputStream retrieveBlock(Block block, long byteRangeStart) throws IOException
        {
                return new CassandraSubBlockInputStream(this, block, byteRangeStart);
        }

        public InputStream retrieveSubBlock(Block block, SubBlock subBlock, long byteRangeStart) throws IOException
        {
                ByteBuffer blockId = uuidToByteBuffer(block.id);
                ByteBuffer subBlockId = uuidToByteBuffer(subBlock.id);
                System.out.println("retrieveSubBlock: block " + blockId + " subblock + " + subBlock.id);

                ColumnOrSuperColumn sblockData;

                try
                {
                        sblockData = performGet(blockId, new ColumnPath(sblockCf).setColumn(subBlockId), consistencyLevelRead);
                }
                catch (Exception e)
                {
                        throw new IOException(e);
                }

                if (sblockData == null)
                        throw new IOException("Missing block: " + subBlock.id);

                InputStream is = null;
                        is = ByteBufferUtil.inputStream(sblockData.column.value);

                return is;
        }

        public INode retrieveINode(Path path) throws IOException
        {
                ByteBuffer pathKey = getPathKey(path);

                System.out.println("retrieveINode: " + path.toString());
                System.out.println("retrieveINode: " + pathKey.array().toString());


                ColumnOrSuperColumn pathInfo;

                pathInfo = performGet(pathKey, inodeDataPath, consistencyLevelRead);

                // If not found and I already tried with CL= ONE, retry with higher CL.
                if (pathInfo == null && consistencyLevelRead.equals(ConsistencyLevel.ONE))
                {
                        pathInfo = performGet(pathKey, inodeDataPath, ConsistencyLevel.QUORUM);          
                }

                if (pathInfo == null)
                {
                        // Now give up and return null.
                        return null;
                }

                return INode.deserialize(ByteBufferUtil.inputStream(pathInfo.column.value), pathInfo.column.getTimestamp());
        }

        private ColumnOrSuperColumn performGet(ByteBuffer key, ColumnPath cp, ConsistencyLevel cl) throws IOException {
                ColumnOrSuperColumn result;
                if (client == null)
                {
                        System.out.println("client is null: " );
                }

                try
                {
                        System.out.println("performget client: " + client.describe_cluster_name() );
                }
                catch (Exception e)
                {
                        throw new IOException(e);
                }
                System.out.println("performget: " + cp.column_family);
                try 
                {
                        result = client.get(key, cp, cl);
                }
                catch (NotFoundException e)
                {
                        return null;
                }
                catch (Exception e)
                {
                        throw new IOException(e);
                }

                return result;
        }

        /**
         * {@inheritDoc}
         */
        public void storeSubBlock(UUID parentBlockUUID, SubBlock sblock, ByteArrayOutputStream os) throws IOException
        {
                System.out.println("storeSubBlock parentblockid " + parentBlockUUID);
                assert parentBlockUUID != null;

                // Row key is the Block id to which this SubBLock belongs to.
                ByteBuffer parentBlockId = uuidToByteBuffer(parentBlockUUID);

                ByteBuffer data = ByteBuffer.wrap(os.toByteArray());

                if (logger.isDebugEnabled()) {
                        logger.debug("Storing " + sblock);
                }

                // Row Key: UUID of SubBLock Block parent
                // Column name: Sub Block UUID
                // Column value: Sub Block Data.

                try
                {
                        client.insert(
                                        parentBlockId, 
                                        sblockParent, 
                                        new Column().setName(uuidToByteBuffer(sblock.id)).setValue(data).setTimestamp(System.currentTimeMillis()), 
                                        consistencyLevelWrite);
                }
                catch (Exception e)
                {
                        throw new IOException(e);
                }
        }

        public void storeINode(Path path, INode inode) throws IOException
        {
                if (client == null)
                {
                        System.out.println("client is null: " );
                }
                try
                {
                        System.out.println("storeinode client: " + client.describe_cluster_name() );
                }
                catch (Exception e)
                {
                        throw new IOException(e);
                }

                if (logger.isDebugEnabled() && inode.getBlocks() != null) {
                        logger.debug("Writing inode to: " + path);
                        printBlocksDebug(inode.getBlocks());
                }

                // Inode row key
                ByteBuffer pathKey = getPathKey(path);
                System.out.println("storeINode: " + pathKey.array().toString());

                ByteBuffer data = inode.serialize();

                Map<ByteBuffer, Map<String, List<Mutation>>> mutationMap = new HashMap<ByteBuffer, Map<String, List<Mutation>>>();
                Map<String, List<Mutation>> pathMutations = new HashMap<String, List<Mutation>>();
                List<Mutation> mutations = new ArrayList<Mutation>();

                // setup mutation map
                pathMutations.put(inodeCf, mutations);
                mutationMap.put(pathKey, pathMutations);

                long ts = System.currentTimeMillis();

                // file name
                mutations.add(new Mutation().setColumn_or_supercolumn(new ColumnOrSuperColumn().setColumn(new Column().setName(
                                                        pathCol).setValue(ByteBufferUtil.bytes(path.toUri().getPath())).setTimestamp(ts))));

                // sentinal
                mutations.add(new Mutation().setColumn_or_supercolumn(new ColumnOrSuperColumn().setColumn(new Column().setName(
                                                        sentCol).setValue(sentinelValue).setTimestamp(ts))));

                // serialized inode
                mutations.add(new Mutation().setColumn_or_supercolumn(new ColumnOrSuperColumn().setColumn(new Column().setName(
                                                        dataCol).setValue(data).setTimestamp(ts))));

                try
                {
                        client.batch_mutate(mutationMap, consistencyLevelWrite);
                }
                catch (Exception e)
                {
                        throw new IOException(e);
                }
        }

        /**
         * Print this List by invoking its objects' toString(); using the logger in debug mode.
         * @param blocks list of blocks to be printed
         */
        private void printBlocksDebug(Block[] blocks) {
                for (Block block : blocks) {
                        logger.debug(block);
                }
        }

        public ByteBuffer getPathKey(Path path)
        {

                ByteBuffer b = ByteBufferUtil.bytes(FBUtilities.hashToBigInteger(ByteBufferUtil.bytes(path.toUri().getPath()))
                                .toString(16));
                System.out.println("Pathkey: " + ByteBufferUtil.bytesToHex(b));
                return b;
        }


        ByteBuffer uuidToByteBuffer(UUID id)
        {
                return ByteBufferUtil.bytes(Hex.bytesToHex(UUIDGen.decompose(id)));
        }

        /**
         * {@inheritDoc}
         */
        public void deleteSubBlocks(INode inode) throws IOException
        {
                // Get all the SubBlock keys to delete.
                List<UUID> subBlockKeys = getListOfBlockIds(inode.getBlocks());
                try
                {
                        // TODO (patricioe) can we send one big batch mutation  here ?
                        for (UUID subBlocksKey : subBlockKeys) {
                                client.remove(ByteBuffer.wrap(UUIDGen.decompose(subBlocksKey)), sblockPath, System.currentTimeMillis(),
                                                consistencyLevelWrite);
                        }
                }
                catch (Exception e)
                {
                        throw new IOException(e);
                }
        }

        /**
         * Retrieves a list of UUIDs
         * @param blocks list of blocks
         * @return a list of UUID
         */
        private List<UUID> getListOfBlockIds(Block[] blocks) {
                List<UUID> blockIds = new ArrayList<UUID>(blocks.length);
                for (Block aBlock : blocks) {
                        blockIds.add(aBlock.id);
                }
                return blockIds;
        }

        /**
         * {@inheritDoc}
         */
        public void deleteINode(Path path) throws IOException
        {
                try
                {
                        client.remove(getPathKey(path), inodePath, System.currentTimeMillis(), consistencyLevelWrite);
                }
                catch (Exception e)
                {
                        throw new IOException(e);
                }
        }

        public Set<Path> listDeepSubPaths(Path path) throws IOException
        {
                String startPath = path.toUri().getPath();

                List<IndexExpression> indexExpressions = new ArrayList<IndexExpression>();

                indexExpressions.add(new IndexExpression(sentCol, IndexOperator.EQ, sentinelValue));
                indexExpressions.add(new IndexExpression(pathCol, IndexOperator.GT, ByteBufferUtil.bytes(startPath)));

                // Limit listings to this root by incrementing the last char
                if (startPath.length() > 1)
                {
                        String endPath = startPath.substring(0, startPath.length() - 1)
                                + new Character((char) (startPath.charAt(startPath.length() - 1) + 1));

                        indexExpressions.add(new IndexExpression(pathCol, IndexOperator.LT, ByteBufferUtil.bytes(endPath)));
                }

                try
                {
                        List<KeySlice> keys = client.get_indexed_slices(inodeParent, new IndexClause(indexExpressions,
                                                ByteBufferUtil.EMPTY_BYTE_BUFFER, 100000), pathPredicate, consistencyLevelRead);

                        Set<Path> matches = new HashSet<Path>(keys.size());

                        for (KeySlice key : keys)
                        {
                                for (ColumnOrSuperColumn cosc : key.getColumns())
                                {
                                        matches.add(new Path(ByteBufferUtil.string(cosc.column.value)));
                                }
                        }

                        return matches;
                }
                catch (Exception e)
                {
                        throw new IOException(e);
                }
        }

        public Set<Path> listSubPaths(Path path) throws IOException
        {
                Set<Path> allPaths = listDeepSubPaths(path);
                Set<Path> prunedPath = new HashSet<Path>();

                for (Path p : allPaths)
                {
                        if (p.depth() == (path.depth() + 1))
                        {
                                prunedPath.add(p);
                        }
                }

                return prunedPath;
        }

        public String getVersion() throws IOException
        {
                return "Cassandra FileSystem Thrift Store";
        }

}
