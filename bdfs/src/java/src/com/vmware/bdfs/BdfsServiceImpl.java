package com.vmware.bdfs;

import com.google.protobuf.RpcCallback;
import com.google.protobuf.RpcController;

public class BdfsServiceImpl extends BdfsService {

	public BdfsServiceImpl(BdfsServer Server)
	{
		this.BdfsServer = Server;
	}

	public void create(RpcController controller,
		PathProto request, 
		RpcCallback<ResponseProto> done)
	{
		int return;

		return = service.create(request.getPath());
		done.run(ResponseProto.newBuilder().setReturncode(return));
	}
}


