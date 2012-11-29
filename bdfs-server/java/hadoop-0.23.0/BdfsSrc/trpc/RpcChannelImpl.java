package trpc;

import java.io.IOException;
import java.net.Socket;
import java.util.HashMap;
import java.util.Map;
import java.util.concurrent.atomic.AtomicInteger;

import trpc.Connection;
import trpc.Connection.DoneCallback;
import trpc.Proto.CallPayload;
import trpc.Proto.CallRequest;
import trpc.Proto.CallResponse;

import BdfsProto.Bdfs;
import BdfsProto.Bdfs.BdfsResponse;
import BdfsProto.TestBdfs;

import com.google.protobuf.Descriptors;

import com.google.protobuf.Descriptors.MethodDescriptor;
import com.google.protobuf.InvalidProtocolBufferException;
import com.google.protobuf.Message;
import com.google.protobuf.RpcCallback;
import com.google.protobuf.RpcController;

public final class RpcChannelImpl implements com.google.protobuf.RpcChannel{
	Connection connection;
	int next_call=0;
	Socket socket;
	 private final AtomicInteger outgoingCallIdCounter = new AtomicInteger(0);
	/* private final Map<Integer, DoneCallback> pendingCalls =
		      new HashMap<Integer, DoneCallback>();
		      */
	public RpcChannelImpl (final Connection connection) throws IOException {
		
		this.connection = connection;
		
	}
	
	RpcChannelImpl() {}

	//public static BdfsResponse msg = BdfsResponse.getDefaultInstance();
    //public static Connection.DoneCallback dcb = new DoneCallback(); //C++ equi Connection::DoneCallback rpc_done(&cresp)
   
    //int callId =1;
    @Override
	public void callMethod(MethodDescriptor method, RpcController controller,
			Message request, Message response, RpcCallback<Message> done) {
		// TODO Auto-generated method stub
		//int callId = outgoingCallIdCounter.incrementAndGet();
    	//int callId = method.getIndex();
    	int callId = 1;
    	Connection.DoneCallback dcb2 =  new DoneCallback();
		//Connection.DoneCallback dcb1= new DoneCallback();
		boolean writeResult = false;
		
		synchronized (connection.pendingCalls) {
			connection.pendingCalls.put(callId, dcb2);
	    }
		try {
			if(dcb2.response != null) {
			System.out.println("RpcChannelImpl, callMethod response before server write: "
							+BdfsResponse.parseFrom(dcb2.response.getPayload().getData()));
		}
		} catch (InvalidProtocolBufferException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
		try {		    
			try {
				//System.out.println("RpcChannelImpl, callMethod callId: "+callId);
				writeResult = connection.writeMessage(Proto.Stream.CALL_REQUEST_FIELD_NUMBER,
	        			Proto.CallRequest.newBuilder()
	        			.setCallId(callId)
	        			.setMethodId(method.getIndex())
	        			.setPayload(
	        						Proto.CallPayload.newBuilder()
	        						.setData(request.toByteString())).build());
				System.out.println("RpcChannelImpl, callMethod writeResult: "+ writeResult+" for method "+method.getName());
			 } catch (IOException e) {
		          ServiceException e2 =
		            new ServiceException("I/O error when sending RPC request.");
		          e2.initCause(e);
		          try {
					throw e2;
				} catch (ServiceException e1) {
					// TODO Auto-generated catch block
					e1.printStackTrace();
				}
		        }
	        	/*if(!(connection.writeMessage(Proto.Stream.CALL_REQUEST_FIELD_NUMBER,
	        			Proto.CallRequest.newBuilder()
	        			.setCallId(callId)
	        			.setMethodId(method.getIndex())
	        			.setPayload(
	        						Proto.CallPayload.newBuilder()
	        						.setData(request.toByteString())).build())));
	        			{
		    				/ *
	        				System.out.println("RpcChannelImpl unhandled error while writeMessage! \n"+ 
		    						" callId: "+callId+"\n method name: "+ 
		        					method.getName()+ "\n index: "+method.getIndex());
		        					* /
		    				//System.out.println("request: "+request.getAllFields().entrySet().toString());
	        			
		    				
	        			} */ //Commenting for now
	        	//response = dcb.waitUntilCalled();
	        	try {
	                response = dcb2.waitUntilCalled();
	              } catch (InterruptedException e) {
	                ServiceException e2 = new ServiceException(
	                    "Caught InterruptedException while waiting for RPC.");
	                e2.initCause(e);
	                try {
						throw e2;
					} catch (ServiceException e1) {
						// TODO Auto-generated catch block
						e1.printStackTrace();
					}
	              }
	            } finally {
	            	
	              //synchronized (connection.pendingCalls) {
	            	//  connection.pendingCalls.remove(callId);
	              	//} 	
	            } 
	            if(response.equals(null)){
	    			controller.setFailed("response is null: "+response.toString());
	    		} else {
						try {
							System.out.println("RpcChannelImpl, response: "
											+BdfsResponse.parseFrom(dcb2.response.getPayload().getData()));
														
						} catch (InvalidProtocolBufferException e) {
							// TODO Auto-generated catch block
							e.printStackTrace();
						}
	    		}
	            //callId++;
	            if(done != null) {
	    			//System.out.println("Done not null");
	    			//done.run(response);
	    		}
	}
}
