package trpc;

import com.google.protobuf.ByteString;
import com.google.protobuf.InvalidProtocolBufferException;
import com.google.protobuf.MessageLite;
import com.google.protobuf.UninitializedMessageException;

public abstract class SocketRpcChannel implements com.google.protobuf.RpcChannel {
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

    com.google.protobuf.CallRequest CallRequest;
    com.google.protobuf.CallResponse CallResponse;
    com.google.protobuf.CallPayLoad CallPayload;

    int callId = outgoingCallIdCounter.incrementAndGet();

    try {
      requestMessage =
        prototypes.request.newBuilderForType().mergeFrom(request).build();
    } catch (UninitializedMessageException e) {
      throw new ServiceException(
          "Request message invalid: " + e.getMessage(),
          Proto.CallError.Type.BAD_REQUEST, e);
    } catch (InvalidProtocolBufferException e) {
      throw new ServiceException(
          "Request message invalid: " + e.getMessage(),
          Proto.CallError.Type.BAD_REQUEST, e);
    }

    responseMessage =
        callMethod(methodId, context, requestMessage, prototypes.response);
    return responseMessage.toByteString();
  }

}
