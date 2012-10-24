
package com.vmware.bdfs;

import com.vmware.bdfs.*


/*
 * Server for file system clients
 */
public class BdfsServer implements Bdfs
{

        Socket server;

	public BdfsServer()
	{
	}

        void Serve()
        {
                try {
                        Client = ServerSocket.accept();
                } catch (IOException e) {
                        System.out.println("Connection: accept failed");
                        System.exit(-1);
                }

                try {
                        Connection = new RPC.Connection(Client);
                } catch (IOException e) {
                        System.out.println("Connection: rpc.connection failed");
                        System.exit(-1);
                }

		Server = new BdfsServiceImpl();
		Connection.SetService(Server);
		Connection.RunEventLoop();
        }

        public static void main(String [] args)
        {

                try {
                        ServerSocket = new ServerSocket(9999);
                } catch (IOException e) {
                        System.err.println("Connection: exception Error");
                        System.exit(-1);
                }

                while (true) {
                        Serve()
                }
        }
}



