
package com.vmware.bdfs;


/*
 * Server for file system clients
 */
public class BigDataFileSystemServer implements BigDataFileSystem
{

        Socket server;

	public BigDataFileSystemServer()
	{
	}

        void serve()
        {
                try {
                        client = server.accept();
                } catch (IOException e) {
                        System.out.println("Connection: accept failed");
                        System.exit(-1);
                }

                try {
                        conn = new RPC.Connection(client);
                } catch (IOException e) {
                        System.out.println("Connection: rpc.connection failed");
                        System.exit(-1);
                }
        }

        public static void main(String [] args)
        {

                try {
                        server = new ServerSocket(9999);
                } catch (IOException e) {
                        System.err.println("Connection: exception Error");
                        System.exit(-1);
                }

                while (true) {
                        serve()
                }

        }

}



