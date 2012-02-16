
package com.vmware.bdfs;


/*
 * Server for file system clients
 */
public interface BigDataFileSystem
{

	public void initialize();

	/*
	 ****************  Core Create/Read/Append Operations ******************
	 */

	/*
	 * Create a file and open a writeable stream
	 */
	public FSDataOutputStream create(Path file, FsPermission permission, boolean overwrite, int bufferSize,
	            short replication, long blockSize) throws IOException
	{
	}

	/*
	 * Open a stream for reading
	 */
	public FSDataInputStream open(Path path, int bufferSize) throws IOException
	{
	}

	/*
	 * Open a writable stream for append
	 */
	public FSDataOutputStream append(Path f, int bufferSize) throws IOException
	{
	}

	/*
	 ****************  Path Operations ******************
	 */

	public Path getWorkingDirectory()
	{
	}

	public Path setWorkingDirectory()
	{
	}

	public Path mkdirs(Path path, FsPermission permission) throws IOException
	{
	}

	public FileStatus[] listStatus(Path f) throws IOException
	{
	}

	public FileStatus getFileStatus(Path f) throws IOException
	{
	}

	public boolean rename(Path src, Path dst) throws IOException
  	{
	}

	public boolean delete(Path path) throws IOException
	{
	}

	public boolean deleteOnExit(Path path) throws IOException
	{
	}

	public BlockLocation[] getFileBlockLocations(FileStatus file, long start, long len) throws IOException
	{
	}
	
}



