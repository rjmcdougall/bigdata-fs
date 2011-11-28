package org.apache.cassandra.cfs;

import fuse.*;

import java.io.File;
import java.io.UnsupportedEncodingException;
import java.nio.ByteBuffer;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.io.File;
import java.nio.BufferOverflowException;
import java.nio.CharBuffer;
import java.util.*;
import java.io.IOException;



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


import org.apache.commons.logging.LogFactory;
import org.apache.commons.logging.Log;

import org.slf4j.Logger;
import org.slf4j.LoggerFactory;

import java.net.URI;

public class CassandraFuse implements Filesystem3
{
        private String keyspace = "Keyspace1";
	private int count;
        private CassandraFileSystemThriftStore store;
        ByteBuffer crap;

        private URI                           uri;
        private Path                          workingDir;
        private long                          subBlockSize = 128 * 1024;
        private long                          blockSize = 64 * 1024 * 1024;
        // Just one output stream per file path
        private Map<ByteBuffer, CassandraOutputStream> CassandraOutputStreams = new HashMap<ByteBuffer, CassandraOutputStream>();
        // Multiple readers, One input stream per fd
        //private Stream<CassandraInputStream> CassandraInputStreams = new List<CassandraInputStream>();

        public CassandraFuse()
        {
                System.out.println("CassandraFuse(): ");
                System.out.println("main, connecting to cassandra");
                uri = URI.create("localhost:9160");
                store = new CassandraFileSystemThriftStore();	
                try
                {
                        store.initialize(uri);
                }
                catch (Exception e)
                {
                        e.printStackTrace();
                }
                System.out.println("main, done connecting to cassandra");
                crap = ByteBuffer.allocate(1024*1024);
        }

        public int getattr(String path, FuseGetattrSetter getattrSetter) throws FuseException
        {

                System.out.println("getattr: " + path);
                if (path.equals("/"))
                {
                        getattrSetter.set(1, //inode
                                        FuseFtypeConstants.TYPE_DIR | 0777, 
                                        2,
                                        0,
                                        0,
                                        0,
                                        1234,
                                        1,
                                        0,
                                        0,
                                        0);
                        return 0;
                }
                if (path.equals("/foo"))
                {
                        getattrSetter.set(2, //inode
                                        FuseFtypeConstants.TYPE_FILE | 0777, 
                                        2,
                                        0,
                                        0,
                                        0,
                                        1000000000,
                                        1,
                                        0,
                                        0,
                                        0);
                        return 0;
                }
                Path f = new Path(path);
                System.out.println("getattr: URI " + f.toUri().getPath());
                Path absolutePath = makeAbsolute(f);
                if (CassandraOutputStreams.containsKey(store.getPathKey(absolutePath)))
                {
                        getattrSetter.set(9, //inode
                                        FuseFtypeConstants.TYPE_FILE | 0777, 
                                        2,
                                        0,
                                        0,
                                        0,
                                        1000000000,
                                        1,
                                        0,
                                        0,
                                        0);
                        return 0;
                }
                System.out.println("getattr: " + f.getName() + f.getParent());
                try 
                {
                        INode inode = store.retrieveINode(absolutePath);
                        System.out.println("retieved inode");
                        if (inode == null)
                        {
                                System.out.println("getattr: inode is null");
                                //logger.warn("No inode found for: " + f);
                                return Errno.ENOENT;
                        }
                        if (inode.isFile())
                        {
                                getattrSetter.set(3, //inode
                                                FuseFtypeConstants.TYPE_FILE | 0777, 
                                                2,
                                                0,
                                                0,
                                                0,
                                                inode.getSize(),
                                                1,
                                                0,
                                                0,
                                                0);
                                return 0;
                        }
                        if (inode.isDirectory())
                        {
                                getattrSetter.set(4, //inode
                                                FuseFtypeConstants.TYPE_DIR | 0777, 
                                                2,
                                                0,
                                                0,
                                                0,
                                                1000000000,
                                                1,
                                                0,
                                                0,
                                                0);
                                return 0;
                        }
                }
                catch (IOException e)
                {
                        System.out.println("getattr: exception");
                        e.printStackTrace();
                        return Errno.ENOENT;
                }
                return Errno.ENOENT;
        }

        public int readlink(String path, CharBuffer link) throws FuseException
        {
                System.out.println("readlink: " + path);
                return 0;
        }

        public int getdir(String path, FuseDirFiller filler) throws FuseException
        {  
                System.out.println("getdir: " + path);

                Path f = new Path(path);
                System.out.println("getdir: URI " + f.toUri().getPath());
                Path absolutePath = makeAbsolute(f);
                System.out.println("getdir: " + f.getName() + f.getParent());
                try 
                {
                        INode inode = store.retrieveINode(absolutePath);
                        System.out.println("retieved inode");
                        if (inode == null)
                        {
                                System.out.println("getdir: inode is null");
                                //logger.warn("No inode found for: " + f);
                                return 1;
                        }
                        if (inode.isFile())
                        {
                                //logger.warn("Warning: getdir on a file: " + f);
                                //return new FileStatus[] { new CassandraFileStatus(f.makeQualified(this), inode) };
                        }
                        System.out.println("getdir: is directory");
                        //ArrayList<FileStatus> ret = new ArrayList<FileStatus>();
                        for (Path p : store.listSubPaths(absolutePath))
                        {

                                if (p.equals(f))
                                        continue;

                                try
                                {
                                        //FileStatus stat = getFileStatus(p.makeQualified(this));
                                        filler.add(p.getName(), 123, 077); 
                                        //ret.add(stat);
                                }
                                catch (Exception e)
                                {
                                        //logger.warn("No file found for: " + p);
                                }
                        }
                        //return ret.toArray(new FileStatus[0]);
                } catch (IOException e)
                {
                        return 1;
                }


                return 0;
        }

        static class NullProgress implements Progressable {
                public void progress() { }
        }

        public int mknod(String path, int mode, int rdev) throws FuseException
        {
                System.out.println("mknod " + path);
                boolean overwrite = false;
                FsPermission perms = new FsPermission(mode);
                int bufferSize = 1024 * 1024; //Need to fix this
                Progressable progress = new NullProgress();

                Path f = new Path(path);
                System.out.println("mknod: URI " + f.toUri().getPath());
                try
                {
                        INode inode = store.retrieveINode(makeAbsolute(f));
                        if (inode != null)
                        {
                                if (overwrite)
                                {
                                        //delete(file);
                                }
                                else
                                {
                                        throw new IOException("File already exists: " + f);
                                }
                        }
                        else
                        {
                                Path parent = f.getParent();
                                System.out.println("mknod: parent =  " + parent.toUri().getPath());
                                if (parent != null)
                                {
                                        if (!cfs_mkdirs(parent, perms))
                                        {
                                                throw new IOException("Mkdirs failed to create " + parent.toString());
                                        }
                                }
                                System.out.println("mknod: calling new output stream  " + f.toUri().getPath());
                                CassandraOutputStreams.put(store.getPathKey(f), new CassandraOutputStream(store, f, perms, blockSize, subBlockSize, progress, bufferSize));
                        }
                }
                catch (IOException e)
                {
                        System.out.println("mknod: exception");
                        e.printStackTrace();
                        return Errno.ENOENT;
                }

                return 0;
        }


        // Helper
        public boolean cfs_mkdirs(Path path, FsPermission permission) throws IOException
        {
                System.out.println("cfs_mkdirs: " + path.getName() + path.getParent());
                Path absolutePath = makeAbsolute(path);
                List<Path> paths = new ArrayList<Path>();
                do
                {
                        paths.add(0, absolutePath);
                        absolutePath = absolutePath.getParent();
                }
                while (absolutePath != null);

                boolean result = true;
                for (Path p : paths)
                {
                        result &= cfs_mkdir(p, permission);
                }
                return result;

        }

        public int mkdir(String path, int mode) throws FuseException
        {
                System.out.println("mkdir: " + path);
                Path p = new Path(path);
                System.out.println("mkdir: URI " + p.toUri().getPath());
                try
                {
                        cfs_mkdirs(p, new FsPermission(mode));
                }
                catch (Exception e)
                {
                        e.printStackTrace();
                }
                return 0;
        }

        private boolean cfs_mkdir(Path path, FsPermission permission) throws IOException
        {
                System.out.println("cfs_mkdir: " + path.getName() + path.getParent());
                System.out.println("cfs_mkdir: URI " + path.toUri().getPath());
                Path absolutePath = makeAbsolute(path);
                System.out.println("cfs_mkdir absolute path: " + absolutePath.getName() + absolutePath.getParent());
                //INode inode = store.retrieveINode(absolutePath);
                INode inode = null;
                if (inode == null)
                {
                        store.storeINode(absolutePath, new INode(System.getProperty("user.name", "none"), System.getProperty(
                                                        "user.name", "none"), permission, INode.FileType.DIRECTORY, null));
                }
                else if (inode.isFile())
                {
                        throw new IOException(String.format("Can't make directory for path %s since it is a file.", absolutePath));
                }
                return true;
        }

        public int unlink(String path) throws FuseException
        {
                return 0;
        }

        public int rmdir(String path) throws FuseException
        {
                return 0;
        }

        public int symlink(String from, String to) throws FuseException
        {
                return 0;
        }

        public int rename(String from, String to) throws FuseException
        {
                return 0;
        }

        public int link(String from, String to) throws FuseException
        {
                return 0;
        }

        public int chmod(String path, int mode) throws FuseException
        {
                return 0;
        }

        public int chown(String path, int uid, int gid) throws FuseException
        {
                return 0;
        }

        public int truncate(String path, long size) throws FuseException
        {
                return 0;
        }

        public int utime(String path, int atime, int mtime) throws FuseException
        {
                return 0;
        }

        private static final int BLOCK_SIZE = 512;
        private static final int NAME_LENGTH = 1024;

        public int statfs(FuseStatfsSetter statfsSetter) throws FuseException
        {
                System.out.println("statfs called");

                statfsSetter.set(
                                BLOCK_SIZE,
                                1000,
                                200,
                                180,
                                100, //nfiles
                                0,
                                NAME_LENGTH
                                );

                return 0;
        }

        // if open returns a filehandle by calling FuseOpenSetter.setFh() method, it will be passed to every method that supports 'fh' argument
        public int open(String path, int flags, FuseOpenSetter openSetter) throws FuseException
        {
                System.out.println("open " + path + " flags " + flags + " WR " + O_WRONLY + " RD " + O_RDWR);
                int fd;
                CassandraInputStream stream;

                flags &= 0x0FFF;

                if (flags == O_WRONLY)
                {
                        // No FH's for write: single writer, global stream per path 
                        return 0;
                }

                // note: 0 = RDONLY, not sure why O_RDONLY doesn't work
                if (flags == 0)
                {
                        Path f = new Path(path);
                        Path absolutePath = makeAbsolute(f);
                        System.out.println("open getting inode for: " + absolutePath.toUri().getPath());
                        try
                        {
                                INode inode = store.retrieveINode(absolutePath);
                                if (inode != null)
                                {
                                        // Manufacture a new fd;
                                        /*
                                        while (CassandraInputStreams.containsKey((fd = fd_rotator++)) == true )
                                        {
                                                System.out.println("open searching for fd = " + fd);
                                        }
                                        System.out.println("open selected fd = " + fd);
                                        CassandraInputStreams.put(fd) = new CassandraInputStream(store, inode);
                                        */
                                        stream = new CassandraInputStream(store, inode);
                                        openSetter.setFh(stream);
                                        return 0;
                                }
                        }
                        catch (IOException e)
                        {
                        }

                }
                return Errno.EIO;
        }

        //
        // fh is filehandle passed from open
        public int read(String path, Object fh, ByteBuffer buf, long offset) throws FuseException
        {
                CassandraInputStream stream = (CassandraInputStream)fh;

                Path f = new Path(path);
                Path absolutePath = makeAbsolute(f);
                System.out.println("read: " + absolutePath.toUri().getPath() + " size " + buf.capacity() + " offset " + offset);

                if (stream == null) 
                {
                        return Errno.EBADF;
                }
                byte[] bytes = new byte[buf.capacity()];

                try 
                {
                        stream.read(bytes, 0, bytes.length);
                        buf.put(bytes, 0, bytes.length);
                }
                catch (IOException e)
                {
                        e.printStackTrace();
                        return Errno.EIO;
                }

                return 0;
        }
        //
        // fh is filehandle passed from open,
        // isWritepage indicates that write was caused by a writepage
        public int write(String path, Object fh, boolean isWritepage, ByteBuffer buf, long offset) throws FuseException
        {
                CassandraOutputStream stream;

                Path f = new Path(path);
                Path absolutePath = makeAbsolute(f);
                System.out.println("write: " + absolutePath.toUri().getPath());
                stream = CassandraOutputStreams.get(store.getPathKey(absolutePath));

                if (stream == null) 
                {
                        return Errno.EBADF;
                }

                byte[] bytes = new byte[buf.capacity()];
                buf.get(bytes, 0, bytes.length);
                System.out.println("write: " + absolutePath.toUri().getPath() + bytes.length + " bytes");
                try 
                {
                        stream.write(bytes, 0, bytes.length);
                } 
                catch (IOException e)
                {
                        e.printStackTrace();
                        return Errno.EIO;
                }

                return 0;
        }
        //
        // called on every filehandle close, fh is filehandle passed from open
        public int flush(String path, Object fh) throws FuseException
        {
                return 0;
        }

        // called when last filehandle is closed, fh is filehandle passed from open
        public int release(String path, Object fh, int flags) throws FuseException
        {
                CassandraOutputStream stream;

                Path f = new Path(path);
                Path absolutePath = makeAbsolute(f);
                ByteBuffer inodekey = store.getPathKey(absolutePath);
                System.out.println("release: " + absolutePath.toUri().getPath());
                stream = CassandraOutputStreams.get(inodekey);
                CassandraOutputStreams.remove(inodekey);
                try 
                {
                        stream.close();
                }
                catch (IOException e)
                {
                        e.printStackTrace();
                        return Errno.EIO;
                }

                return 0;
        }
        //
        // Synchronize file contents, fh is filehandle passed from open,
        // isDatasync indicates that only the user data should be flushed, not the meta data
        public int fsync(String path, Object fh, boolean isDatasync) throws FuseException
        {
                return 0;
        }



        // CFS methods ------------------------------------------------------------
        private Path makeAbsolute(Path path)
        {
                if (path.isAbsolute())
                {
                        return path;
                }
                return new Path(workingDir, path);
        }


        private static final Log log = LogFactory.getLog(CassandraFuse.class);
        //
        //   // Java entry point
        //
        public static void main(String[] args)
        {
                CassandraFuse fuse = new CassandraFuse();


                fuse.workingDir = new Path("/");

                System.out.println("main, mounting");
                try
                {
                        FuseMount.mount(args, new CassandraFuse(), log);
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
