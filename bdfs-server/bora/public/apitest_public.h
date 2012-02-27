/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved.
 * **********************************************************/

/*
 * apitest_public.h - Defines the interface between the
 *                    apitest module and ddic test modules
 *
 * apitest module (bora/modules/vmkernel/testworlds/apitest)
 * compiles on ESX and linux now.
 * The ddic test modules too compile on both ESX and Linux.
 *
 * If you change this file, make sure all apitest modules
 * still interface correctly with the ddic modules
 *
 */

#ifndef _APITEST_PUBLIC_H
#define _APITEST_PUBLIC_H

#ifndef __LINUX_MODULE__
#include "vmkapi.h"

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMK_MODULE
#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_DISTRIBUTE
#include "includeCheck.h"
#endif

#if defined(VMKAPITEST_VMKAPI_v2_0_0_0)
#error "include bora/modules/vmkernel/testworlds/vmkapitest/apitest_defs.h instead of this file"
#endif

#ifndef ARRAYSIZE
#define ARRAYSIZE(a) (sizeof (a) / sizeof *(a))
#endif

/*
 * Please be aware that below values and data structures
 * to be Binary Compatible as they duplicated in
 * bora/modules/vmkernel/testworlds/vmkapitest/apitest_defs.h and
 * vmkdrivers/src_9/drivers/ddic/apitest_defs.h.
 *
 * Updates to any of the values, structures must be
 * Binary Compatible manner or at least need to reflect
 * in above mentioned duplicate locations.
 */

#ifndef VMK_REVISION_FROM_NUMBERS
#define VMK_REVISION_FROM_NUMBERS(major, minor, update, patch_level) \
                                 ((((major) & 0xFF) << 24) |         \
                                  (((minor) & 0xFF) << 16) |         \
                                  (((update) & 0xFF) << 8) |         \
                                   ((patch_level) & 0xFF))
#endif

#define apitest_LogMessage(fmt, args...) \
   vmk_LogMessage("%s:%d: "fmt, __FUNCTION__, __LINE__, ##args)

#define apitest_WarningMessage(fmt, args...) \
   vmk_WarningMessage("%s:%d: "fmt, __FUNCTION__, __LINE__, ##args)

#define apitest_ErrorMessage(fmt, args...) \
   vmk_WarningMessage("%s:%d: ERROR: "fmt, __FUNCTION__, __LINE__, ##args)

#define	APITEST_VER	"Apitest Ver1.0"
#define	API_MAXNAMESZ	40
#define	API_MAXVERSZ	20
#define	API_MAXDESCSZ	80
#define API_TESTIDSZ	128

typedef void * testmod_handle_t;

/*
 * Basic representation of the test that is going to be registered
 * with apitest framework.
 *
 * testid   ---  TESTID that accounts this test. Please always use
 *               the format "Module::Type::Name1[.Name2[.Name3]]"
 *               For example, "Kthread::Postive::kthread_create
 *                            "TaskSync::Functional::mutex
 *                            "TaskSync::Negative::mutex_try_lock
 * apis     ---  List of APIs that covered by this test.
 * run      ---  Function pointer to execute the test
 * init     ---  Function pointer for any test initialization. This
 *               will be invoked before "run" function.        
 * cleanup  ---  Function pointer for any test cleanup. This
 *               will be invoked after "run" function.        
 */

typedef struct testcase {
   char			*testid;		/* TESTID */
   char			*apis[API_TESTIDSZ];	/* APIs covered by this test */
   int			(*run)(int);
   int			(*init)(int);
   int			(*cleanup)(int);
} testcase_t;

/*
 * Extern declarations of the public interfaces provided by apitest
 */
extern testmod_handle_t apitest_testmod_reg(char *, char *, char *,
                                            testcase_t *, int, vmk_ModuleID);
extern int apitest_testmod_unreg(testmod_handle_t);

#endif
