package BdfsProto;

import java.io.BufferedOutputStream;
import java.io.ByteArrayInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.InetAddress;
import java.net.ServerSocket;
import java.net.Socket;
import java.nio.ByteBuffer;
import java.nio.charset.Charset;
import java.util.Enumeration;
import java.util.Iterator;
import java.util.List;
import java.util.ListIterator;

import org.apache.hadoop.examples.WordCount;
import org.apache.hadoop.fs.FSInputStream;
//import org.apache.tools.ant.types.FileList.FileName;

import trpc.Connection;
import trpc.Connection.DoneCallback;
import trpc.RpcCallbackImpl;
import trpc.RpcChannelImpl;
import BdfsProto.Bdfs.AppendRequest;
import BdfsProto.Bdfs.BdfsResponse;
import BdfsProto.Bdfs.CloseRequest;
import BdfsProto.Bdfs.CreateFileRequest;
import BdfsProto.Bdfs.DeleteFileRequest;
import BdfsProto.Bdfs.FileStatus;
import BdfsProto.Bdfs.FlushRequest;
import BdfsProto.Bdfs.FsPermission;
import BdfsProto.Bdfs.GetFileStatusRequest;
import BdfsProto.Bdfs.ListStatusRequest;
import BdfsProto.Bdfs.MkdirRequest;
import BdfsProto.Bdfs.OpenRequest;
import BdfsProto.Bdfs.ReadRequest;
import BdfsProto.Bdfs.WriteRequest;

import com.google.protobuf.ByteString;
import com.google.protobuf.RpcCallback;
import com.google.protobuf.RpcController;

public class TestBdfs extends RpcCallbackImpl implements RpcController,
		RpcCallback<BdfsResponse> {
	public static void registerAllExtensions(
			com.google.protobuf.ExtensionRegistry registry) {
	}

	/* Test Code */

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
				connection.runEventLoop();
				socket.close();

			} catch (Throwable e) {
				// failed = true;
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

	/*
	 * Make Directory call
	 */
	public boolean mkDirOp(String dirName, FsPermission permission,
			Connection connection) throws IOException {

		System.out.println("TestBdfs, mkdirOp Dir name: " + dirName);
		RpcChannelImpl channel = new RpcChannelImpl(connection);
		boolean result = false;
		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService
				.newStub(channel);
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};

		stubObj.mkdir(rpcConObj, MkdirRequest.newBuilder().setName(dirName)
				.setPermission(permission).build(), rpcCbBdfsRes);
		if (BdfsResponse
				.parseFrom(
						connection.pendingCalls.get(1).response.getPayload()
								.getData()).getStatus().getCode().toString()
				.equalsIgnoreCase("SUCCESS")
				|| BdfsResponse
						.parseFrom(
								connection.pendingCalls.get(1).response
										.getPayload().getData()).getStatus()
						.getCode().toString().equalsIgnoreCase("EXISTS")) {
			result = true;
			System.out.println("TestBdfs, mkdir response: " + result);
		}
		return result;
	}

	/*
	 * List Status call
	 */
	String[] arr;

	public void listStatusOp(String dirName, Connection connection)
			throws IOException {
		RpcChannelImpl channel = new RpcChannelImpl(connection);
		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService
				.newStub(channel);
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};
		stubObj.listStatus(rpcConObj,
				ListStatusRequest.newBuilder().setName(dirName).build(),
				rpcCbBdfsRes);
	}

	/*
	 * Open request
	 */
	public void openOp(String fileName, Connection connection)
			throws IOException {

		RpcChannelImpl channel = new RpcChannelImpl(connection);
		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService
				.newStub(channel);
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};
		stubObj.open(rpcConObj, OpenRequest.newBuilder().setName(fileName)
				.build(), rpcCbBdfsRes);
		// DoneCallback dcb3 = connection.pendingCalls.get(1);
		System.out.println("TestBdfs, Response, open file"
				+ fileName
				+ "\nhandle: "
				+ BdfsResponse.parseFrom(
						connection.pendingCalls.get(1).response.getPayload()
								.getData()).getFilehandle());

	}

	/*
	 * Read request
	 */
	public InputStream readOp(String fileName, Connection connection)
			throws IOException {
		openOp(fileName, connection);

		long filehandle = BdfsResponse.parseFrom(
				connection.pendingCalls.get(1).response.getPayload().getData())
				.getFilehandle();
		System.out.println("TestBdfs, BdfsResponse, file handle from open: "
				+ filehandle);
		WordCount.connection.pendingCalls.remove(1);
		RpcChannelImpl channel = new RpcChannelImpl(connection);
		// System.out.println("TEstBdfs, Read op filename: " + fileName);
		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService
				.newStub(channel);
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};

		stubObj.read(rpcConObj,
				ReadRequest.newBuilder().setFilehandle(filehandle).setOffset(0)
						.setSize(1024).build(), rpcCbBdfsRes);

		String readResponse = BdfsResponse
				.parseFrom(
						connection.pendingCalls.get(1).response.getPayload()
								.getData()).getBuffer().toStringUtf8();

		System.out
				.println("TEstBdfs, Trimmed response: " + readResponse.trim());
		InputStream is = new ByteArrayInputStream(readResponse.trim()
				.getBytes());

		closeOp(connection, filehandle);
		return is;
	}

	/*
	 * Close request
	 */
	public void closeOp(Connection connection, long fileHandle)
			throws IOException {

		RpcChannelImpl channel = new RpcChannelImpl(connection);
		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService
				.newStub(channel);
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};
		// DoneCallback dcb3 = connection.pendingCalls.get(1);
		stubObj.close(rpcConObj,
				CloseRequest.newBuilder().setFilehandle(fileHandle).build(),
				rpcCbBdfsRes);

		System.out
				.println("TestBdfs, CloseOp response: "
						+ BdfsResponse.parseFrom(connection.pendingCalls.get(1).response
								.getPayload().getData()));
	}

	/*
	 * Write request
	 */
	// public int offset = 0;

	public void writeOp(long fileHandle, String buff, int bufferSize,
			Connection connection, int offset) throws IOException {

		RpcChannelImpl channel = new RpcChannelImpl(connection);
		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService
				.newStub(channel);
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};

		ByteString buffer = ByteString.copyFromUtf8(buff);
		stubObj.write(
				rpcConObj,
				WriteRequest.newBuilder().setFilehandle(fileHandle)
						.setBuffer(buffer).setSize(bufferSize)
						.setOffset(offset).build(), rpcCbBdfsRes);

		System.out
				.println("TEstBdfs, WriteOp response: "
						+ BdfsResponse.parseFrom(connection.pendingCalls.get(1).response
								.getPayload().getData()));

		// flush
		stubObj.flush(rpcConObj,
				FlushRequest.newBuilder().setFilehandle(fileHandle).build(),
				rpcCbBdfsRes);
		System.out
				.println("TEstBdfs, FlushOp response aftr write: "
						+ BdfsResponse.parseFrom(connection.pendingCalls.get(1).response
								.getPayload().getData()));
		// close
		closeOp(WordCount.connection, fileHandle);
	}

	/*
	 * CreateFile request
	 */

	public OutputStream createFileOp(Connection connection, String newFile)
			throws IOException {

		RpcChannelImpl channel = new RpcChannelImpl(connection);
		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService
				.newStub(channel);
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};
		System.out.println("BdfsResponse, createFileOp filename: " + newFile);

		stubObj.createFile(
				rpcConObj,
				CreateFileRequest
						.newBuilder()
						.setName(newFile)
						.setPermission(
								FsPermission.getDefaultInstance().toBuilder()
										.setPerm(755).build())
						.setOverwrite(true).setReplication(1)
						.setBlocksize(65536).build(), rpcCbBdfsRes);

		System.out
				.println("BdfsResponse, createFileOp response: "
						+ BdfsResponse.parseFrom(connection.pendingCalls.get(1).response
								.getPayload().getData()));

		ByteString bs = BdfsResponse.parseFrom(
				connection.pendingCalls.get(1).response.getPayload().getData())
				.getBuffer();
		String s = bs.toStringUtf8();
		OutputStream os = new OutputStream() {
			@Override
			public void write(int b) throws IOException {
				// TODO Auto-generated method stub

			}
		};
		os.write(s.getBytes(Charset.forName("UTF-8")));
		long fileHandle = BdfsResponse.parseFrom(
				connection.pendingCalls.get(1).response.getPayload().getData())
				.getFilehandle();

		// flush
		stubObj.flush(rpcConObj,
				FlushRequest.newBuilder().setFilehandle(fileHandle).build(),
				rpcCbBdfsRes);

		// close
		stubObj.close(rpcConObj,
				CloseRequest.newBuilder().setFilehandle(fileHandle).build(),
				rpcCbBdfsRes);

		return os;
	}

	/*
	 * Get File Status operation
	 */
	public void getFileStatusOp(Connection connection, String fileName)
			throws IOException {

		RpcChannelImpl channel = new RpcChannelImpl(connection);
		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService
				.newStub(channel);
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};
		stubObj.getFileStatus(rpcConObj, GetFileStatusRequest.newBuilder()
				.setName(fileName).build(), rpcCbBdfsRes);
	}

	public boolean deleteFileOp(Connection connection, String newFile)
			throws IOException {

		RpcChannelImpl channel = new RpcChannelImpl(connection);
		boolean result = false;

		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService
				.newStub(channel);
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};

		stubObj.deleteFile(rpcConObj,
				DeleteFileRequest.newBuilder().setName(newFile).build(),
				rpcCbBdfsRes);
		if (BdfsResponse
				.parseFrom(
						connection.pendingCalls.get(1).response.getPayload()
								.getData()).getStatus().toBuilder().getCode()
				.toString().equalsIgnoreCase("SUCCESS")) {

			result = true;
		}
		return result;
	}

	/*
	 * Append request
	 */
	public OutputStream appendOp(String fileName, Connection connection)
			throws IOException {
		System.out.println("BdfsResponse, Append fileName:" + fileName);
		RpcChannelImpl channel = new RpcChannelImpl(connection);
		BdfsProto.Bdfs.BdfsService.Stub stubObj = BdfsProto.Bdfs.BdfsService
				.newStub(channel);
		com.google.protobuf.RpcController rpcConObj = new TestBdfs();

		RpcCallbackImpl rpcCbBdfsRes = new RpcCallbackImpl() {
			@Override
			public void run(BdfsResponse bdfsResCbimpl) {
				// TODO Auto-generated method stub
				super.run(bdfsResCbimpl);
			}
		};

		stubObj.append(rpcConObj, AppendRequest.newBuilder().setName(fileName)
				.build(), rpcCbBdfsRes);
		System.out
				.println("BdfsResponse, Append Response: "
						+ BdfsResponse.parseFrom(connection.pendingCalls.get(1).response
								.getPayload().getData()));
		ByteString bs = BdfsResponse.parseFrom(
				connection.pendingCalls.get(1).response.getPayload().getData())
				.getBuffer();
		String s = bs.toStringUtf8();
		OutputStream os = new OutputStream() {
			@Override
			public void write(int b) throws IOException {
				// TODO Auto-generated method stub
			}
		};
		return os;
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