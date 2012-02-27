/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef KBDFILTERVERSION_H_

/*
 * Version format:
 *    Major.Minor.BigBug.LittleBug
 *   
 * Bump major for changes in the API that are not binary compatible.
 *
 * Bump minor and lower for changes in the API that are binary
 * compatible.
 *
 * Bump BigBug when a bug fix affects security or stability.
 *
 * Bump LittleBug for minor bug fixes.
 *
 * History:
 *    1.0 - initial version, Workstation 6.0, 6.0.x
 *    1.1 - added GET_VERSION and GRAB_LOW
 *    1.2 - added ARE_WE_ALONE
 *    1.2.1 - move all functions to non-paged pool
 *    1.2.2 - blacklist some keyboards that might cause host BSODs
 *    1.3 - added INJECT_INPUT
 *    1.4 - added support for mouse injection through the INJECT_INPUT ioctl
 *    1.4.1 - fix ability to inject input and drop input by swapping places in the filter stack.
 *    1.4.2 - the filter is no longer loaded when booting into SafeMode.
 */
#define KBDFILTER_MAJORVERSION         1
#define KBDFILTER_MINORVERSION         4
#define KBDFILTER_FILE_VERSION         1,4,2,0
#define KBDFILTER_FILE_VERSION_STRING "1.4.2.0"

#else
#endif /* KBDFILTERVERSION_H_ */
