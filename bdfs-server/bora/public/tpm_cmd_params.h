/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * tpm_cmd_params.h --
 *
 *      This function contains the data structures which are incoming
 *      or outgoing parameters to various TPM commands. These data
 *      structures are not formally defined in TPM specifications 
 *      therefore separating them from those in tpm_specs.h makes more
 *      sense.
 */

#ifndef TPM_CMD_PARAMS_H
#define TPM_CMD_PARAMS_H

#include "tpm_spec.h"

#pragma pack(push, 1)

typedef TpmErrorCode TpmResult;

/*
 * Following structures are used for various TPM commands incoming 
 * and outgoing parameters.
 */

typedef struct TpmCommandHdr {
   TpmTag tag;
   uint32 paramSize;
   TpmCommandCode ordinal;
} TpmCommandHdr;

typedef struct TpmResultHdr {
   TpmTag tag;
   uint32 paramSize;
   TpmResult returnCode;
} TpmResultHdr;

/*
 * TPM command in/out structure defs
 */

typedef struct TpmStartupIn {
   TpmCommandHdr hdr;
   TpmStartupType startupType;
} TpmStartupIn;

typedef struct TpmStartupOut {
   TpmResultHdr hdr;
} TpmStartupOut;

typedef struct TpmExtendIn {
   TpmCommandHdr hdr;
   TpmPcrIndex pcrNum;
   TpmDigest inDigest;
} TpmExtendIn;

typedef struct TpmExtendOut {
   TpmResultHdr hdr;
   TpmPcrValue outDigest;
} TpmExtendOut;

#pragma pack(pop)

#endif
