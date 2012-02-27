/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved.
 * VMware Confidential
 * **********************************************************/

/*
 * ghIntegrationCommon.h --
 *
 *	Common data structures and definitions used by Guest/Host Integration.
 */

#ifndef _GHINTEGRATIONCOMMON_H_
#define _GHINTEGRATIONCOMMON_H_

/*
 * Common data structures and definitions used by Guest/Host Integration.
 */
#define GHI_HGFS_SHARE_URL_UTF8 "x-vmware-share://"
#define GHI_HGFS_SHARE_URL      _T(GHI_HGFS_SHARE_URL_UTF8)

/* Verbs used for the ghi.guest.trashFolder.action RPC. */
#define GHI_TRASH_FOLDER_VERB_OPEN  "open"
#define GHI_TRASH_FOLDER_VERB_EMPTY "empty"

#endif // ifndef _GHINTEGRATIONCOMMON_H_
