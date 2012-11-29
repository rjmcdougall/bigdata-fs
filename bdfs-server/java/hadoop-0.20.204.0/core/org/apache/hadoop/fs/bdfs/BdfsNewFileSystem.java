package org.apache.hadoop.fs.bdfs;

import java.io.BufferedOutputStream;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.InetAddress;
import java.net.Socket;
import java.net.URI;
import java.security.DigestOutputStream;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;
import java.util.ArrayList;
import java.util.Iterator;
import java.util.List;
import java.util.ListIterator;

import org.apache.hadoop.conf.Configuration;
import org.apache.hadoop.examples.WordCount;
import org.apache.hadoop.fs.BufferedFSInputStream;
import org.apache.hadoop.fs.FSDataInputStream;
import org.apache.hadoop.fs.FSDataOutputStream;
import org.apache.hadoop.fs.FSInputStream;
import org.apache.hadoop.fs.FileStatus;
import org.apache.hadoop.fs.FileSystem;
import org.apache.hadoop.fs.Path;
import org.apache.hadoop.fs.permission.FsPermission;
import org.apache.hadoop.util.Progressable;

import BdfsProto.TestBdfs;

import trpc.Connection;


public class BdfsNewFileSystem extends FileSystem{
	/**
	 * @param args
	 */
	/*
	public static Connection connection;
	public static void main(String[] args) throws IOException {
		// TODO Auto-generated method stub
		System.out.println("Setting up ...");
	    InetAddress loopback = InetAddress.getByName(null);
	    Socket socket = new Socket(loopback, 8000);l
	    connection = new Connection(socket);
	    Thread clientThread = new Thread(new ClientThread(connection));
	    System.out.println("Starting the client");
	    clientThread.setName("clientThread");
	    //connection.setDefaultService(new TestService.toChannel());
	    clientThread.start();
	    socket.getChannel();
	    boolean result=false;
	    BdfsNewFileSystem bdfs = new BdfsNewFileSystem();
	    FsPermission fsPermission = new FsPermission((short) 755);
	    
	    Path f = keyToPath("rivya6");
	    
	    result = bdfs.mkdirs(f,fsPermission);
	} 
	*/
	
	TestBdfs testBdfs = new TestBdfs();
	
	//Default constructor
	  public BdfsNewFileSystem()throws IOException {
	  }
	  private Configuration conf=getConf();
	  private URI uri;
	  public BdfsNewFileSystem(URI uri, Configuration conf) throws IOException {
	          this.uri = uri;
	          this.conf = conf;
	          initialize(uri,conf);
	  }
	  public void initialize(URI uri, Configuration conf) throws IOException {
	    super.initialize(uri, conf);
	    setConf(conf);
	    //if(uri.getAuthority() != null) {
 	    this.uri = URI.create(uri.getScheme() + "://" + uri.getAuthority());
	    //} else {  
	    	//uri.create("");
	    //	this.uri = URI.create(uri.getScheme() + "://"+" ");
	    //}
	    this.workingDir = new Path("/");
	    		/*
	      new Path("/user", System.getProperty("user.name")).makeQualified(this);
	      */
	    System.out.println("skynetFS.workingDir: "+workingDir.toString());
	    String host = uri.getHost();
	    System.out.println("Skynet URI initialized: "+this.uri);
	    System.out.println("Skynet host initialized: "+host);
	   /* if (host == null) {
	        throw new IOException("Incomplete skynet URI, no host: "+ uri);
	    }*/
	  }	
	
	
	private static Path keyToPath(String key) {
	      return new Path("/" + key);
	    }
	
	/*Main class code*/
    public static class ClientThread implements Runnable {
	    private Connection connection;
	    
	    ClientThread(Connection connection) {
	      this.connection = connection;
	    }
	   
	    @Override
	    public void run() {
	      try {
	        connection.runEventLoop();
	      } catch (Throwable e) {
	       // failed = true;
	        e.printStackTrace();
	      }
	    }
	  }
	
	@Override
	public FSDataOutputStream append(Path arg0, int arg1, Progressable arg2)
			throws IOException {
		// TODO Auto-generated method stub
		return null;
	}

	@Override
	public FSDataOutputStream create(Path f, FsPermission perm,
			boolean overwrite, int buffersize, short replication, long blockSize, Progressable progress)
			throws IOException {
		// TODO Auto-generated method stub
		/*String key = makeAbsolute(f).toString();
		OutputStream os;
		Statistics stats;
		return new FSDataOutputStream(new OutputStream(
				new BdfsNewFileSystemOutputStream(os, key)),stats);
				*/
		return null;
	}

	@Override
	public boolean delete(Path arg0) throws IOException {
		// TODO Auto-generated method stub
		return false;
	}

	@Override
	public boolean delete(Path f, boolean recursive) throws IOException {
		// TODO Auto-generated method stub
		String key = makeAbsolute(f).toString();
		boolean result = false;
		result = testBdfs.deleteOp(WordCount.connection, key);
		return result;
	}
	
	private static String pathToKey(Path path) {
	    if (path.toUri().getScheme() != null && "".equals(path.toUri().getPath())) {
	      // allow uris without trailing slash after bucket to refer to root,
	      return "";
	    }
	    if (!path.isAbsolute()) {
	      throw new IllegalArgumentException("Path must be absolute: " + path);
	    }
	    String ret = path.toUri().getPath().substring(1); // remove initial slash
	    if (ret.endsWith("/") && (ret.indexOf("/") != ret.length() - 1)) {
	      ret = ret.substring(0, ret.length() -1);
	    }
	    return ret;
	  }
	
	private FileStatus newDirectory(Path path) {
        return new FileStatus(0, true, 1, 0, 0, path.makeQualified(this));
      }	    
	@Override
	public FileStatus getFileStatus(Path f) throws IOException {
		// TODO Auto-generated method stub
		Path absolutePath = makeAbsolute(f);
	    //String key = pathToKey(absolutePath);
	    //Path absolutePath = makeAbsolute(f);
		String key = absolutePath.toString();
	    if (key.length() == 0) { // root always exists
	      return newDirectory(absolutePath);
	    }
	    LOG.debug("getFileStatus could not find key '" + key + "'");
	    return newDirectory(absolutePath);
	}
	
	//URI uri = "bdfs:///";
	@Override
	public URI getUri() {
		// TODO Auto-generated method stub
		return uri;
	}

	@Override
	public Path getWorkingDirectory() {
		// TODO Auto-generated method stub
		return workingDir;
	}

	@Override
	public FileStatus[] listStatus(Path f) throws IOException {
		// TODO Auto-generated method stub
		//Path absolutePath = makeAbsolute(f);
		String dirName =f.toString();
		List<String> list;
		//list = testBdfs.listStatusOp(dirName, WordCount.connection);
		
		//for(int i=0; i<list.size();i++){
		//	list.get(i);
		//}
		/*public FileStatus(long length, boolean isdir, int block_replication,
                long blocksize, long modification_time, Path path) */
		FileStatus fs = new FileStatus(1024, true, 0, 512, 1200, f);
		FileStatus [] fsArray = {fs};
		System.out.println("BdfsNewFileSystem, listStatus called");
		return fsArray;
	}

	@Override
	public boolean mkdirs(Path f, FsPermission permission) throws IOException {
		// TODO Auto-generated method stub
		Path absolutePath = makeAbsolute(f);
		String dirName =f.toString();
	      List<Path> paths = new ArrayList<Path>();
	      boolean result = true;
	      //String dirName = absolutePath.getName();
	      Short s = permission.toShort();
	      long lPerm = (long) s;
	      
	      //Long lPerm = new Long(perm);
	      System.out.println("Long perm value: "+ lPerm);
	      TestBdfs tBdfs = new TestBdfs();
          /*
	      result = tBdfs.mkDirOp(dirName, 
	    		  				Bdfs.FsPermission.getDefaultInstance().toBuilder()
	    		  				.setPerm(lPerm).build(), connection);
	   */
	      return result;
	}
	private Path workingDir;
	 private Path makeAbsolute(Path path) {
	      if (path.isAbsolute()) {
	        return path;
	      }
	      return new Path(workingDir, path);
	    }
	@Override
	public FSDataInputStream open(Path f,int bufferSize) throws IOException {
		// TODO Auto-generated method stub
		
		System.out.println("BdfsNewFs, Check 1 open");
		
		Path absolutePath = makeAbsolute(f);
		System.out.println("AbsolutePath: "+ absolutePath.toString());
		//String key = absolutePath.toString();
		String key = "/"+pathToKey(absolutePath);
		System.out.println("key: "+key);
		InputStream is = testBdfs.readOp(key, WordCount.connection);
		System.out.println("BdfsNewFileSystem, open after is is received");
		return new FSDataInputStream(new BufferedFSInputStream(
									new BdfsNewFileSystemInputStream(is, key),bufferSize));
	}

	@Override
	public boolean rename(Path arg0, Path arg1) throws IOException {
		// TODO Auto-generated method stub
		return false;
	}

	@Override
	public void setWorkingDirectory(Path newDir) {
		// TODO Auto-generated method stub
		
		workingDir = newDir;
		
	}
	
	static class BdfsNewFileSystemInputStream extends FSInputStream {
	    
		private InputStream in;
    	private final String key;
    	private long pos = 0;
        
    	
    	//BdfsFileInputStream constructor
    	public BdfsNewFileSystemInputStream(InputStream in, String key){
    		this.in = in;
            this.key = key;
        } 
        @Override
        public synchronized int read() throws IOException {
        	int result = 1;
        	TestBdfs tbdfsObj = new TestBdfs();
        	tbdfsObj.readOp(key, WordCount.connection);
        	/*
        	try {
        		result = in.read();
        	} catch (IOException e) {
            	//LOG.info("Received IOException while reading '" + key + "', attempting to reopen.");
            	// seek(pos);
            	result = in.read();
        	} 
           if (result != -1) {
        	   pos++;
           }
           */
          return result;
        }
        @Override
        public synchronized int read(byte[] b, int off, int len)
          throws IOException {
        	int result = -1;
        	try {
        		result = in.read(b, off, len);
        	} catch (IOException e) {
        	//	LOG.info("Received IOException while reading '" + key + "', attempting to reopen.");
        		//seek(pos);
        		result = in.read(b, off, len);
        	}
        	if (result > 0) {
        		pos += result;
        	}
         	return result;
        }

        @Override
        public void close() throws IOException {
          in.close();
        }
        /* Commented for now, need to implement for random write() and read()
        @Override
        public synchronized void seek(long pos) throws IOException {
          in.close();
          LOG.info("Opening key '" + key + "' for reading at position '" + pos + "'");
          //retrieve(key, pos) TBDefined,need  
          //to overload the retrieve(key) for it
          in = retrieve(key, pos);
          this.pos = pos;
        } */
        
        @Override
        public synchronized long getPos() throws IOException {
          return pos;
        }
        @Override
        public boolean seekToNewSource(long targetPos) throws IOException {
          return false;
        }
    	@Override
    	public void seek(long pos) throws IOException {
    		// TODO Auto-generated method stub
    	}
      }//EOInner class

	/*Create inner class for BdfsFile OutputStream*/
	 
    public class BdfsNewFileSystemOutputStream extends OutputStream {
      
      private Configuration conf;
      private String key;
      private File backupFile;
      private OutputStream backupStream;
      private MessageDigest digest;
      private boolean closed;
         
      //SkynetFsOutputStream constructor,
      //creates a tmp output file on the local
      public BdfsNewFileSystemOutputStream(Configuration conf,String key,
              int bufferSize)  throws IOException {
      	this.conf = conf;
          this.key = key;
          this.backupFile = newBackupFile();
         // LOG.info("OutputStream for key '" + key + "' writing to tempfile '" + this.backupFile + "'");
          try {
              this.digest = MessageDigest.getInstance("MD5");
              this.backupStream = new BufferedOutputStream(new DigestOutputStream(
                  new FileOutputStream(backupFile), this.digest));
            } catch (NoSuchAlgorithmException e) {
            //  LOG.warn("Cannot load MD5 digest algorithm," +
            //      "skipping message integrity check.", e);
              this.backupStream = new BufferedOutputStream(
                  new FileOutputStream(backupFile));
            }
      }

      OutputStream os;
      public BdfsNewFileSystemOutputStream(OutputStream os,String key)  throws IOException {
      	this.os = os;
          this.key = key;
          
         // LOG.info("OutputStream for key '" + key + "' writing to tempfile '" + this.backupFile + "'");
          try {
              this.digest = MessageDigest.getInstance("MD5");
              this.os = new BufferedOutputStream(new DigestOutputStream(
                  new FileOutputStream(backupFile), this.digest));
            } catch (NoSuchAlgorithmException e) {
            //  LOG.warn("Cannot load MD5 digest algorithm," +
            //      "skipping message integrity check.", e);
              this.backupStream = new BufferedOutputStream(
                  new FileOutputStream(backupFile));
            }
      }
      
      private File newBackupFile() throws IOException {
        //extracts the value of property from core.xml
        File dir = new File(conf.get("fs.bdfs.buffer.dir"));
        if (!dir.mkdirs() && !dir.exists()) {
          throw new IOException("Cannot create bdfs buffer directory: " + dir);
        }
        File result = File.createTempFile("output-", ".tmp", dir);
        result.deleteOnExit();
        return result;
      }
      
      @Override
      public void flush() throws IOException {
        backupStream.flush();
      }
      
      @Override
      public synchronized void close() throws IOException {
        if (closed) {
          return;
        }

        backupStream.close();
       // LOG.info("OutputStream for key '" + key + "' closed. Now beginning upload");
        
        try {
          byte[] md5Hash = digest == null ? null : digest.digest();
          // commented the storeFile() call as we do not store the
          //outptut on the Blobstore
          /* storeFile(key, backupFile, md5Hash); */
          System.out.println("Closing the connection");
        } finally {
      	  if (!backupFile.delete()) {
      	//	  LOG.warn("Could not delete temporary s3n file: " + backupFile);
            }
            super.close();
            closed = true;
        } 
        //	LOG.info("OutputStream for key '" + key + "' upload complete");
      }

      @Override
      public void write(int b) throws IOException {
        backupStream.write(b);
      }

      @Override
      public void write(byte[] b, int off, int len) throws IOException {
        backupStream.write(b, off, len);
      }
    }// end of BdfsOutputStream class
}
