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

	public static BdfsResponse msg = BdfsResponse.getDefaultInstance();
    public static Connection.DoneCallback dcb = new DoneCallback(); //C++ equi Connection::DoneCallback rpc_done(&cresp)
    @Override
	public void callMethod(MethodDescriptor method, RpcController controller,
			Message request, Message response, RpcCallback<Message> done) {
		// TODO Auto-generated method stub
		//int callId = outgoingCallIdCounter.incrementAndGet();
		int callId =1;
		
		 System.out.println("RpcChannel, inside call method "+response.getDefaultInstanceForType().toString());
		// register the call basically store in hash map 
		synchronized (connection.pendingCalls) {
			connection.pendingCalls.put(callId, dcb);
	    }
	    
		System.out.println("RpcChannel pending call keyset: "+connection.pendingCalls.keySet());
		try {		    
	        	if(!(connection.writeMessage(Proto.Stream.CALL_REQUEST_FIELD_NUMBER,
	        			Proto.CallRequest.newBuilder()
	        			.setCallId(callId)
	        			.setMethodId(method.getIndex())
	        			.setPayload(
	        						Proto.CallPayload.newBuilder()
	        						.setData(request.toByteString())).build())));
	        			{
		    				System.out.println("RpcChannelImpl unhandled error while writeMessage! \n"+ 
		    						" callId: "+callId+"\n method name: "+ 
		        					method.getName()+ "\n index: "+method.getIndex());
		    				System.out.println("request: "+request.getAllFields().entrySet().toString());
	        			}
	        	response = dcb.waitUntilCalled();
	            
	            if(response.equals(null)){
	    			controller.setFailed("response is null: "+response.toString());
	    		} else {
		    			System.out.println("response passed with message: \n"+response.toString());
		    			Proto.CallResponse.parseFrom(dcb.response.getPayload().getData());
		    			//RpcCallbackImpl res= BdfsResponse.newBuilder().setBuffer(dcb.response.getPayload().getData());
		    			response.newBuilderForType().mergeFrom(dcb.response.getPayload().getData());
		    			
		    			System.out.println("response.getSerializedSize(): "+response.getSerializedSize());
		    			System.out.println("RpcChannelImpl, merged Res: "+response.toString());
		    			
		    			BdfsProto.Bdfs.BdfsResponse.getDefaultInstance();
	    		}
	            if(done != null) {
	    			System.out.println("Done not null");
	    			//done.wait(100);
	    			//done.run(response);l
	    		}
		} catch (IOException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		} catch (InterruptedException e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}		
	}
}
			//System.out.println("RpcChannelImpl: \n"+ );
			
			
			//response = (BdfsResponse) response.toBuilder().;
		//	System.out.println("response new builder: "+ response);
			/*byte [] arr = response.toByteArray();
			System.out.println("message content in byte array: \n");
			for(int i =0;i<arr.length;i++){
				
				System.out.println(arr[i]);
			} */
		
		/*
		if(dcb != null){
			dcb.run(Proto.CallResponse.newBuilder().build());
		} */
		/*
		if(done != null) {
			System.out.println("Inside done is not null");
			
			done.run(response);
		} 
		*/  
