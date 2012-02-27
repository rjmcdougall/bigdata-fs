/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _FILE_IMAGE_H_
#define _FILE_IMAGE_H_

#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

#define IMAGE_FILE_NAME_LENGTH	32
#define IMAGE_FILE_PATH_LENGTH  512

struct VM;

typedef struct {
   char 	name[IMAGE_FILE_NAME_LENGTH];
   char 	path[IMAGE_FILE_PATH_LENGTH];
} ImageFile_Info;

typedef Bool (*ImageFile_Callback) (void *clientData, const char *newPath);

extern Bool ImageFile_Add(const char *pretty,
		    ImageFile_Callback callback,
		    void *clientData,
                    int pathSize,
                    char *path);

extern Bool ImageFile_PowerOn(struct VM *);
extern void ImageFile_Suspend(void);
extern void ImageFile_Resume(void);
extern Bool ImageFile_SetPath(const char *name, const char *path);
void ImageFile_RestoreOldPath(const char *name, int maxPathLength, char *path);

#endif
