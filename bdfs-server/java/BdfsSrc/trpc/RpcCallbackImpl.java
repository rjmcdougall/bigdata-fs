package trpc;

import BdfsProto.Bdfs.BdfsResponse;

public abstract class RpcCallbackImpl implements com.google.protobuf.RpcCallback<BdfsResponse>{

	@Override
	public void run(BdfsResponse bdfsResCbimpl) {
		// TODO Auto-generated method stub
		//System.out.println("RpcCallbackImpl, \n");
		String st = bdfsResCbimpl.getBuffer().toString();
		//System.out.println("RpcCallbackImpl, response: \n"+st);
	}
	public void run(){
		//System.out.println("RpcCallbackImpl, Inside empty run");
	}

}
