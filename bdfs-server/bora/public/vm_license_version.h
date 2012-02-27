/* **********************************************************
 * Copyright (C) 1998-2005 VMware, Inc.
 * All Rights Reserved
 * **********************************************************/


#ifndef VM_LICENSE_VERSION_H
#define VM_LICENSE_VERSION_H

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"


#if defined(VMX86_TOOLS)
#   define PRODUCT_VMLICENSE_VERSION "0"
#elif defined(VMX86_SERVER)
#   define PRODUCT_VMLICENSE_VERSION "2005.05"
#elif defined(VMX86_WGS)
#   define PRODUCT_VMLICENSE_VERSION "0"
#elif defined(VMX86_ENTERPRISE_DESKTOP)
#   define PRODUCT_VMLICENSE_VERSION "0"
#elif defined(VMX86_DESKTOP)
#   define PRODUCT_VMLICENSE_VERSION "0"
#elif defined(VMX86_VPX)
#   define PRODUCT_VMLICENSE_VERSION "2005.05"
#elif defined(VMX86_WBC)
#   define PRODUCT_VMLICENSE_VERSION "0"
#elif defined(VMX86_SDK)
#   define PRODUCT_VMLICENSE_VERSION "0"
#elif defined(VMX86_P2V)
#   define PRODUCT_VMLICENSE_VERSION "0"
#elif defined(VMX86_V2V)
#   define PRODUCT_VMLICENSE_VERSION "0"
#else
#   define PRODUCT_VMLICENSE_VERSION "0"
#endif


#endif /* VM_LICENSE_VERSION_H */
