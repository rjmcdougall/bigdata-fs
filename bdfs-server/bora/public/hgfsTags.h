/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * hgfsTags.h --
 *
 *     Metadata tags that can be attached to particular hgfs shares.
 */

#ifndef _HGFS_TAGS_H_
#define _HGFS_TAGS_H_

/*
 * These tags should not have any spaces in them because they are sent across to the
 * guest and parsed on space.
 */

/* Tags that are sent to the guest and used to map special shell folders. */
#define HGFS_SHARE_STRING_TAG_DESKTOP   "desktop"
#define HGFS_SHARE_STRING_TAG_PICTURES  "pictures"
#define HGFS_SHARE_STRING_TAG_DOCUMENTS "documents"
#define HGFS_SHARE_STRING_TAG_MUSIC     "music"

/* Tags that are for UI / vmx use and are never sent to the guest. */
#define HGFS_SHARE_STRING_TAG_AUTO_ADDED "auto"

#endif // _HGFS_TAGS_H_
