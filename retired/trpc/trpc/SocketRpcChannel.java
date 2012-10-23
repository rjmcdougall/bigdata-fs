package trpc;

import com.google.protobuf.ByteString;
import com.google.protobuf.InvalidProtocolBufferException;
import com.google.protobuf.MessageLite;
import com.google.protobuf.UninitializedMessageException;

public abstract class SocketRpcChannel implements com.google.protobuf.RpcChannel {

   Connection connection;

   public SocketRpcChannel(Connection c) {
        this.connection = c;
   }

   @Override
      public abstract <ResponseType extends MessageLite> ResponseType callMethod(
            com.google.protobuf.MethodDescripor method, 
            RpcController controller, 
            com.google.protobuf.Message Request,
            com.google.protobuf.Message Response
            com.google.protobuf.Closure done) throws ServiceException;

   @Override
      public ByteString callMethod(
            com.google.protobuf.MethodDescripor method, 
            RpcController controller, 
            com.google.protobuf.Message Request,
            com.google.protobuf.Message Response
            com.google.protobuf.Closure done) {

         int callId = outgoingCallIdCounter.incrementAndGet();

         Proto.CallRequest cReq;
         Proto.CallResponse cResp;
         Connection.DoneCallback rpcDone = new Connection.DoneCallback(cResp);

         try {
            try {
               connection.writeMessage(Proto.Stream.CALL_REQUEST_FIELD_NUMBER,
                     Proto.CallRequest.newBuilder()
                     .setCallId(callId)
                     .setMethodId(method.getIndex())
                     .setPayload(request.toString())
                     .build());
            } catch (IOException e) {
               ServiceException e2 =
                  new ServiceException("I/O error when sending RPC request.");
               e2.initCause(e);
               throw e2;
            }

            try {
               cResp = done.waitUntilCalled();
            } catch (InterruptedException e) {
               ServiceException e2 = new ServiceException(
                     "Caught InterruptedException while waiting for RPC.");
               e2.initCause(e);
               throw e2;
            }
         } finally {
            synchronized (pendingCalls) {
               pendingCalls.remove(callId);
            }


         }

         if (cresp.hasError()) {
                 throw new ServiceException(cResp.getError().getDescription());
         }

         Proto.CallPayload payload = cResp.getPayload(); 

         Response.setPayload(payload.getData());

      }
}
