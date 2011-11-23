package org.apache.cassandra.cfs;

import fuse.Filesystem3;
import fuse.FuseDirEnt;
import fuse.FuseException;
import fuse.FuseFtype;
import fuse.FuseStat;
import fuse.FuseStatfs;
import fuse.FuseMount;

import java.io.File;
import java.io.UnsupportedEncodingException;
import java.nio.ByteBuffer;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

import org.apache.cassandra.thrift.Cassandra;
import org.apache.cassandra.thrift.Column;
import org.apache.cassandra.thrift.ColumnOrSuperColumn;
import org.apache.cassandra.thrift.ColumnParent;
import org.apache.cassandra.thrift.ColumnPath;
import org.apache.cassandra.thrift.ConsistencyLevel;
import org.apache.cassandra.thrift.InvalidRequestException;
import org.apache.cassandra.thrift.Mutation;
import org.apache.cassandra.thrift.NotFoundException;
import org.apache.cassandra.thrift.SlicePredicate;
import org.apache.cassandra.thrift.SliceRange;
import org.apache.cassandra.thrift.TimedOutException;
import org.apache.cassandra.thrift.UnavailableException;
import org.apache.thrift.TException;
import org.apache.thrift.protocol.TBinaryProtocol;
import org.apache.thrift.protocol.TProtocol;
import org.apache.thrift.transport.TSocket;
import org.apache.thrift.transport.TTransport;
import org.apache.thrift.transport.TTransportException;



public class CassandraFuse implements Filesystem3
{
        private String keyspace = "Keyspace1";
	private int count;
        private CassandraFileSystemThriftStore store;


        public CassandraFuse()
        {
                this.store = new CassandraFileSystemThriftStore();	
        }

        public int chmod(String path, int mode) throws FuseException
        {
                return(1);
        }

        public int chown(String path, int uid, int gid) throws FuseException
        {
                return(1);
        }

        public FuseStat getattr(String path) throws FuseException
        {   
                System.out.println("getattr: " + path);

                FuseStat stat = new FuseStat();

                stat.atime = 3;
                stat.blocks = 3;
                stat.ctime = 3;
                stat.gid = 3;
                stat.mode = 3;
                stat.mtime = 3;
                stat.nlink = 3;
                stat.size = 3;
                stat.uid = 3;

                return stat;
        }

        public FuseDirEnt[] getdir(String path) throws FuseException
        {  
                System.out.println("getdir: " + path);
                FuseDirEnt[] dirEnts = new FuseDirEnt[1];

                File ft = new File("foo");

                FuseDirEnt dirEnt = new FuseDirEnt();
                dirEnt.mode = 0777;
                dirEnt.name = ft.getName();


                dirEnts[0] = dirEnt;
                return dirEnts;
        }

        public int link(String from, String to) throws FuseException
        {
                return(1);
        }

        public int mkdir(String path, int mode) throws FuseException
        {
                System.out.println("mkdir: " + path + " count=" + count++);
                return(1);
        }
        }

        public int mknod(String path, int mode, int rdev) throws FuseException
        {
                System.out.println("mknod: " + path + " count=" + count++);
                return(1);
        }

        public int open(String path, int flags) throws FuseException
        {
                System.out.println("open: " + path + " count=" + count++);
                return(1);
        }

        public int rename(String from, String to) throws FuseException
        {
                System.out.println("rename: " + from + " to: " + to + " count=" + count++);
                return(1);
        }

        public int rmdir(String path) throws FuseException
        {
                System.out.println("rmdir: " + path);
                return(1);
        }

        public FuseStatfs statfs() throws FuseException
        {
                System.out.println("statfs called");
                FuseStatfs statfs = new FuseStatfs();

                statfs.blocks = 100;
                statfs.blocksFree = 100;
                statfs.files = 0;
                statfs.filesFree = 0;
                statfs.blockSize = 4096;
                statfs.namelen = 1024;

                return statfs;
        }

        public int symlink(String from, String to) throws FuseException
        {
                return(1);
        }

        public int truncate(String path, long size) throws FuseException
        {
                return(1);
        }

        public int unlink(String path) throws FuseException
        {
                System.out.println("unlink: " + path + "count= " + count++);
                return(1);
        }

        public int utime(String path, int atime, int mtime) throws FuseException
        {
                System.out.println("utime: " + path);
                return(1);
        }

        public String readlink(String path) throws FuseException
        {
                System.out.println("readlink: " + path);
                return ("boo");
        }

        public int write(String path, long fh, boolean isWritepage, ByteBuffer buf, long offset) throws FuseException
        {
                System.out.println("write no path: " + path);
                return(1);
        }

        public int read(String path, long fh, ByteBuffer buf, long offset) throws FuseException
        {

                System.out.println("read::" + path);
                return(1);
        }

        public int flush(String path, long fh) throws FuseException
        {
                System.out.println("flush:" + path);
                return(1);
        }

        public int release(String path, long fh, int flags) throws FuseException
        {
                System.out.println("release:" + path);
                return(1);
        }

        public int fsync(String path, long fh, boolean isDatasync) throws FuseException
        {
                System.out.println("fsync:" + path);
                return(1);
        }

        //
        //   // Java entry point
        //
        public static void main(String[] args)
        {

                System.out.println("main, mounting");
                try
                {
                        FuseMount.mount(args, new CassandraFuse());
                }
                catch (Exception e)
                {
                        e.printStackTrace();
                }
                finally
                {
                System.out.println("main, exiting");
                }

        }
}
