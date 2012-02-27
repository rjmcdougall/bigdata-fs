/* **********************************************************
 * Copyright 2006 VMware, Inc.  All rights reserved.
 * **********************************************************/

/* this ALWAYS GENERATED file contains the definitions for the interfaces */


 /* File created by MIDL compiler version 6.00.0361 */
/* at Fri Aug 18 16:40:46 2006
 */
/* Compiler settings for .\IVMPlayerExtension.idl:
    Oicf, W1, Zp8, env=Win32 (32b run)
    protocol : dce , ms_ext, c_ext, robust
    error checks: allocation ref bounds_check enum stub_data 
    VC __declspec() decoration level: 
         __declspec(uuid()), __declspec(selectany), __declspec(novtable)
         DECLSPEC_UUID(), MIDL_INTERFACE()
*/
//@@MIDL_FILE_HEADING(  )

#pragma warning( disable: 4049 )  /* more than 64k source lines */


/* verify that the <rpcndr.h> version is high enough to compile this file*/
#ifndef __REQUIRED_RPCNDR_H_VERSION__
#define __REQUIRED_RPCNDR_H_VERSION__ 475
#endif

#include "rpc.h"
#include "rpcndr.h"

#ifndef __RPCNDR_H_VERSION__
#error this stub requires an updated version of <rpcndr.h>
#endif // __RPCNDR_H_VERSION__

#ifndef COM_NO_WINDOWS_H
#include "windows.h"
#include "ole2.h"
#endif /*COM_NO_WINDOWS_H*/

#ifndef __IVMPlayerExtension_h__
#define __IVMPlayerExtension_h__

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

/* Forward Declarations */ 

#ifndef __IVMPlayerExtension_FWD_DEFINED__
#define __IVMPlayerExtension_FWD_DEFINED__
typedef interface IVMPlayerExtension IVMPlayerExtension;
#endif 	/* __IVMPlayerExtension_FWD_DEFINED__ */


#ifndef __VMPlayerExtension_FWD_DEFINED__
#define __VMPlayerExtension_FWD_DEFINED__

#ifdef __cplusplus
typedef class VMPlayerExtension VMPlayerExtension;
#else
typedef struct VMPlayerExtension VMPlayerExtension;
#endif /* __cplusplus */

#endif 	/* __VMPlayerExtension_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"
#include "ocidl.h"

#ifdef __cplusplus
extern "C"{
#endif 

void * __RPC_USER MIDL_user_allocate(size_t);
void __RPC_USER MIDL_user_free( void * ); 

/* interface __MIDL_itf_IVMPlayerExtension_0000 */
/* [local] */ 

typedef int VixHandle;



extern RPC_IF_HANDLE __MIDL_itf_IVMPlayerExtension_0000_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_IVMPlayerExtension_0000_v0_0_s_ifspec;

#ifndef __IVMPlayerExtension_INTERFACE_DEFINED__
#define __IVMPlayerExtension_INTERFACE_DEFINED__

/* interface IVMPlayerExtension */
/* [unique][helpstring][uuid][object] */ 


EXTERN_C const IID IID_IVMPlayerExtension;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("74F77DE3-9DB4-449C-BA3B-88E003253991")
    IVMPlayerExtension : public IUnknown
    {
    public:
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE Init( 
            /* [in] */ HWND parent) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE QueryShutdown( void) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE Shutdown( void) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE VMLoaded( 
            VixHandle vmHandle) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct IVMPlayerExtensionVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IVMPlayerExtension * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IVMPlayerExtension * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IVMPlayerExtension * This);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *Init )( 
            IVMPlayerExtension * This,
            /* [in] */ HWND parent);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *QueryShutdown )( 
            IVMPlayerExtension * This);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *Shutdown )( 
            IVMPlayerExtension * This);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *VMLoaded )( 
            IVMPlayerExtension * This,
            VixHandle vmHandle);
        
        END_INTERFACE
    } IVMPlayerExtensionVtbl;

    interface IVMPlayerExtension
    {
        CONST_VTBL struct IVMPlayerExtensionVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IVMPlayerExtension_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IVMPlayerExtension_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IVMPlayerExtension_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IVMPlayerExtension_Init(This,parent)	\
    (This)->lpVtbl -> Init(This,parent)

#define IVMPlayerExtension_QueryShutdown(This)	\
    (This)->lpVtbl -> QueryShutdown(This)

#define IVMPlayerExtension_Shutdown(This)	\
    (This)->lpVtbl -> Shutdown(This)

#define IVMPlayerExtension_VMLoaded(This,vmHandle)	\
    (This)->lpVtbl -> VMLoaded(This,vmHandle)

#endif /* COBJMACROS */


#endif 	/* C style interface */



/* [helpstring] */ HRESULT STDMETHODCALLTYPE IVMPlayerExtension_Init_Proxy( 
    IVMPlayerExtension * This,
    /* [in] */ HWND parent);


void __RPC_STUB IVMPlayerExtension_Init_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring] */ HRESULT STDMETHODCALLTYPE IVMPlayerExtension_QueryShutdown_Proxy( 
    IVMPlayerExtension * This);


void __RPC_STUB IVMPlayerExtension_QueryShutdown_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring] */ HRESULT STDMETHODCALLTYPE IVMPlayerExtension_Shutdown_Proxy( 
    IVMPlayerExtension * This);


void __RPC_STUB IVMPlayerExtension_Shutdown_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring] */ HRESULT STDMETHODCALLTYPE IVMPlayerExtension_VMLoaded_Proxy( 
    IVMPlayerExtension * This,
    VixHandle vmHandle);


void __RPC_STUB IVMPlayerExtension_VMLoaded_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __IVMPlayerExtension_INTERFACE_DEFINED__ */



#ifndef __IVMPlayerExtensionLib_LIBRARY_DEFINED__
#define __IVMPlayerExtensionLib_LIBRARY_DEFINED__

/* library IVMPlayerExtensionLib */
/* [helpstring][version][uuid] */ 


EXTERN_C const IID LIBID_IVMPlayerExtensionLib;

EXTERN_C const CLSID CLSID_VMPlayerExtension;

#ifdef __cplusplus

class DECLSPEC_UUID("FB7716C4-09E8-49A6-B5A1-D1A82A9D6873")
VMPlayerExtension;
#endif
#endif /* __IVMPlayerExtensionLib_LIBRARY_DEFINED__ */

/* Additional Prototypes for ALL interfaces */

unsigned long             __RPC_USER  HWND_UserSize(     unsigned long *, unsigned long            , HWND * ); 
unsigned char * __RPC_USER  HWND_UserMarshal(  unsigned long *, unsigned char *, HWND * ); 
unsigned char * __RPC_USER  HWND_UserUnmarshal(unsigned long *, unsigned char *, HWND * ); 
void                      __RPC_USER  HWND_UserFree(     unsigned long *, HWND * ); 

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif
