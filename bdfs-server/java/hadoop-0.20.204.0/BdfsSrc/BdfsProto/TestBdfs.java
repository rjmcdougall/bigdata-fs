package BdfsProto;

import java.io.ByteArrayInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.InetAddress;
import java.net.ServerSocket;
import java.net.Socket;
import java.nio.ByteBuffer;
import java.util.Enumeration;
import java.util.Iterator;
import java.util.List;
import java.util.ListIterator;

import org.apache.hadoop.fs.FSInputStream;

import trpc.Connection;
import trpc.RpcCallbackImpl;
import trpc.RpcChannelImpl;
import BdfsProto.Bdfs.BdfsResponse;
import BdfsProto.Bdfs.CloseRequest;
import BdfsProto.Bdfs.CreateFileRequest;
import BdfsProto.Bdfs.DeleteFileRequest;
import BdfsProto.Bdfs.FsPermission;
import BdfsProto.Bdfs.ListStatusRequest;
import BdfsProto.Bdfs.MkdirRequest;
import BdfsProto.Bdfs.OpenRequest;
import BdfsProto.Bdfs.ReadRequest;
import BdfsProto.Bdfs.WriteRequest;

import com.google.protobuf.ByteString;
import com.google.protobuf.RpcCallback;
import com.google.protobuf.RpcController;

public class TestBdfs extends RpcCallbackImpl implements RpcController, RpcCallback<BdfsResponse>{
	public static void registerAllExtensions(
		      com.google.protobuf.ExtensionRegistry registry) {
		  }
		
	/*Test Code*/
	
	public static class ServerThread implements Runnable {
	    private ServerSocket listener;

	    ServerThread(ServerSocket listener) {
	      this.listener = listener;
	    }

	    @Override
	    public void run() {
	      try {
	        Socket socket = listener.accept();
	        listener.close();
	        Connection connection = new Connection(socket);
	       // connection.setDefaultService(new TestBdfs.toChannel());
	        connection.runEventLoop();
	        socket.close();
	        
	      } catch (Throwable e) {
	        //failed = true;
	        e.printStackTrace();
	      }
	    }
	  }
      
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
	  //Commenting as put main in Wordcount example
	 /*
	public static void main(String[] args) throws Exception {
		System.out.println("Setting up ...");

		InetAddress loopback = InetAddress.getByName(null);
		/*
	   	int port = 51309;
	    ServerSocket listener =
	    new ServerSocket(port, -1, loopback);
	    Thread serverThread = new Thread(new ServerThread(listener));
	    System.out.println("Starting the server");
	    serverThread.setName("serverThread");
	    serverThread.start();
		 * /
		//Socket socket = new Socket(loopback, port);
		Socket socket = new Socket(loopback, 8000);
		Connection connection = new Connection(socket);
		Thread clientThread = new Thread(new ClientThread(connection));
		System.out.println("Starting the client");
		clientThread.setName("clientThread");
		//connection.setDefaultService(new TestService.toChannel());
		clientThread.start();
		socket.getChannel();

		String fielname = "/x/p2";
		//String newFile = "/rivya/p2";
		TestBdfs t = new TestBdfs();
		t.readOp(fielname, connection);
		//createFileOp(connection, newFile);
	    
	} 
	 	*/
	/*
	* Make Directory call
	* */
	public boolean mkDirOp(String dirName, FsPermission permission,Connection connection) throws IOException {
		System.out.println("TestBdfs, permission: "+ permission.getPerm());
		System.out.println("TestBdfs, Dire name: "+dirName);
		RpcChannelImpl channel = new RpcChannelImpl(connection);
		// System.out.println("Channel object=> "+(connection.getDefaultService()).toString());

		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService.newStub(channel); 
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};
		stubObj.mkdir(rpcConObj, MkdirRequest.newBuilder()
				.setName(dirName)
				//.setPermission(FsPermission.getDefaultInstance().toBuilder().setPerm(755).build()).build()
				.setPermission(permission).build()
				,rpcCbBdfsRes);
		System.out.println("TEstBdfs, parsed response: "+
				BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()));                                                                                                                  
		return true;
	}
		
	/*
	 * List Status call
	 * */
	private List<String> list;
	public List<String> listStatusOp(String dirName, Connection connection) throws IOException {
	
		RpcChannelImpl channel = new RpcChannelImpl(connection);
		// System.out.println("Channel object=> "+(connection.getDefaultService()).toString());

		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService.newStub(channel); 
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};
		stubObj.listStatus(rpcConObj, ListStatusRequest.newBuilder().setName("/").build(), rpcCbBdfsRes);

		/*System.out.println("TEstBdfs, parsed response: "+
				BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()).getStatusesList());
		*/
		ListIterator itr = BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData())
				.getStatusesOrBuilderList().listIterator();
		
		System.out.println("******1***********");	
			while(itr.hasNext()){
			System.out.println(itr.next().toString());	
			list.add(itr.next().toString());
		}
		
			
		BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()).getStatusesList();
			
		//System.out.println("TEstBdfs, parsed response: "+
		//		BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()).getStatusesOrBuilderList().listIterator());
		//System.out.println("******2***********");
		//System.out.println(BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()));
		return list;
	}
		
	/*
	 * Open request
	 * */
	public  void openOp(String fileName, Connection connection) throws IOException {

		RpcChannelImpl channel = new RpcChannelImpl(connection);
		// System.out.println("Channel object=> "+(connection.getDefaultService()).toString());

		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService.newStub(channel); 
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};

		stubObj.open(rpcConObj, OpenRequest.newBuilder().setName(fileName).build(), rpcCbBdfsRes);

		System.out.println("BdfsResponse, open file handle: "+
				BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()).getFilehandle());
		
	}		
	/*
	 * Read request
	 * */
	public InputStream readOp(String fileName, Connection connection) throws IOException {
		openOp(fileName, connection);
		RpcChannelImpl channel = new RpcChannelImpl(connection);
		// System.out.println("Channel object=> "+(connection.getDefaultService()).toString());

		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService.newStub(channel); 
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};
		stubObj.read(rpcConObj, ReadRequest.newBuilder()
				.setFilehandle(BdfsResponse.
						parseFrom(RpcChannelImpl.dcb.response.getPayload()
								.getData()).getFilehandle())
								.setOffset(0)
								.setSize(1024)
								.build(), rpcCbBdfsRes);
		System.out.println("TEstBdfs, Read op parsed response: "+
				BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()));
		ByteBuffer target = ByteBuffer.allocate(4000);
		BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()).getBuffer().copyTo(target);
		System.out.println("****Traget data***");
		System.out.println(BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()).getBuffer().toStringUtf8());
		
		String readResponse = BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()).getBuffer().toStringUtf8();
		
		InputStream is = new ByteArrayInputStream(readResponse.getBytes());
		//closeOp(connection);
		return is;
		

	}
	
	/*
	 * Close request
	 * */
	public void closeOp(Connection connection) throws IOException {

		RpcChannelImpl channel = new RpcChannelImpl(connection);
		// System.out.println("Channel object=> "+(connection.getDefaultService()).toString());

		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService.newStub(channel); 
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};

		stubObj.close(rpcConObj, CloseRequest.newBuilder().setFilehandle(BdfsResponse.
				parseFrom(RpcChannelImpl.dcb.response.getPayload()
						.getData()).getFilehandle()).build()
						, rpcCbBdfsRes);

		System.out.println("BdfsResponse, close "+
				BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()));
	}		
	/*
	 * Write request
	 * */
	public void writeOp(String fileName, Connection connection) throws IOException {
		openOp(fileName, connection);
		RpcChannelImpl channel = new RpcChannelImpl(connection);
		// System.out.println("Channel object=> "+(connection.getDefaultService()).toString());

		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService.newStub(channel); 
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};
		int fileSize = 1024*1024, offset =0;
		String st = "Hello world!!!";
		ByteString buffer = ByteString.copyFromUtf8(st);
		//while(offset< fileSize) {
		stubObj.write(rpcConObj, WriteRequest.newBuilder()
				.setFilehandle(BdfsResponse.
						parseFrom(RpcChannelImpl.dcb.response.getPayload()
								.getData()).getFilehandle())
								.setBuffer(buffer)
								.setSize(1024)
								.setOffset(offset)
								.build(),
								rpcCbBdfsRes);
		//}
		System.out.println("$---------------$");
		System.out.println("TEstBdfs, Write op parsed response: "+
				BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()));
		closeOp(connection);
	}
	/*
	 * CreateFile request
	 * */
	public void createFileOp(Connection connection, String newFile) throws IOException {

		RpcChannelImpl channel = new RpcChannelImpl(connection);
		// System.out.println("Channel object=> "+(connection.getDefaultService()).toString());
		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService.newStub(channel); 
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};
		stubObj.createFile(rpcConObj, CreateFileRequest.newBuilder()
				.setName(newFile)
				.setPermission(FsPermission.getDefaultInstance().toBuilder().setPerm(755).build())
				.setOverwrite(true)
				.setReplication(0)
				.setBlocksize(65536)
				.build()
				, rpcCbBdfsRes);
		System.out.println("BdfsResponse, create file response*****: "+
				BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()));
	}
	
	/*
	 * DeleteFile request
	 * */
	public boolean deleteOp(Connection connection, String name) throws IOException {

		RpcChannelImpl channel = new RpcChannelImpl(connection);
		// System.out.println("Channel object=> "+(connection.getDefaultService()).toString());
		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService.newStub(channel); 
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};
		stubObj.deleteFile(rpcConObj, DeleteFileRequest.newBuilder()
									.setName(name).build(), rpcCbBdfsRes);
		System.out.println("BdfsResponse, create file response*****: "+
				BdfsResponse.parseFrom(RpcChannelImpl.dcb.response.getPayload().getData()));
		
		return true;
	}
	
	@Override
	public String errorText() {
		// TODO Auto-generated method stub
		return null;
	}
	
	@Override
	public boolean failed() {
		// TODO Auto-generated method stub
		return false;
	}
	
	@Override
	public boolean isCanceled() {
		// TODO Auto-generated method stub
		return false;
	}
	
	@Override
	public void notifyOnCancel(RpcCallback<Object> arg0) {
		// TODO Auto-generated method stub
		
	}
	
	@Override
	public void reset() {
		// TODO Auto-generated method stub
		
	}
	
	@Override
	public void setFailed(String arg0) {
		// TODO Auto-generated method stub
		
	}
	
	@Override
	public void startCancel() {
		// TODO Auto-generated method stub
		
	}
}