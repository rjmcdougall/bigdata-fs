
package Bdfs;

import java.net.InetAddress;
import java.net.Socket;

import BdfsProto.Bdfs.*;
import trpc.*;
//import BdfsProto.Bdfs.ListStatusRequest;
//import BdfsProto.Bdfs.BdfsResponse;
//import BdfsProto.Bdfs.BdfsService;

final class jBDFS {
  private static boolean failed = false;

  private static class ClientThread implements Runnable {
    private Connection connection;

    ClientThread(Connection connection) {
      this.connection = connection;
    }

    @Override
    public void run() {
      try {
        connection.runEventLoop();
      } catch (Throwable e) {
        failed = true;
        e.printStackTrace();
      }
    }
  }

  public static void main(String[] args) throws Exception {
    System.out.println("Setting up...");

    InetAddress loopback = InetAddress.getByName(null);

    int port = 8002;

    Socket socket = new Socket(loopback, port);
    Connection connection = new Connection(socket);
    BdfsService_Stub BdfsService =
        BdfsService_Stub(connection.getDefaultService());
    Thread clientThread = new Thread(new ClientThread(connection));
    clientThread.setName("clientThread");
    clientThread.start();

    doListBdfs(BdfsService);

    System.out.println("Shutting down...");
    socket.shutdownOutput();

    clientThread.join();

    if (failed) {
      System.err.println("FAILED");
      System.exit(1);
    } else {
      System.out.println("PASSED");
    }
  }

  private static void doListBdfs(BdfsService BdfsService)
      throws ServiceException {
    System.out.println("Calling hello()...");
    BdfsResponse response = BdfsService.ListStatus(new RpcContext(),
        ListStatusRequest.newBuilder().setCount(123).build());

    if (!response.getMessage().equals("count: 123")) {
      failed = true;
      System.err.println("Bad HelloResponse: " + response);
    }
  }

}
