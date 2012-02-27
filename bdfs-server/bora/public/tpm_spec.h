/* **********************************************************
 * Copyright 2006 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * tpm_spec.h --
 *
 * TPM v1.2 definitions.
 *
 * Definitions of constants and types directly outlined in or derived
 * from the TPM v1.2 specs. This header file should not contain
 * anything else.
 *
 */

#ifndef _TPM_SPEC_H_
#define _TPM_SPEC_H_


#ifndef byte
#define byte uint8
#endif

#pragma pack(push, 1)

/*
 * Some TPM Property related constants.
 */

#define TPM_INPUT_BUF_SIZE  768 
#define TPM_OUTPUT_BUF_SIZE  (1 << 10) // 2k

/* Maximum # of authorization sessions that TPM can have.
 * TPM Main Part 1 Design Principles: page 5 - TPM must support
 * minimum of 2 authorization sessions, but in sec 23 (Session Pool)
 * there is a requirement of 3 sessions. So using that. 
 * Sessions can be virtualized so while TPM can have only 3 loaded 
 * sessions, there may be unlimited # of context saved sessions.
*/

#define TPM_MAX_SESSIONS 3
#define TPM_MAX_SESSION_SLOTS 10 //context saved sessions.
// TPM Main P2 v1,2 section 7.6
#define TPM_MIN_SESSION_LIST 16
#define TPM_MIN_SESSIONS 3

// TPM Main P2 v1.2 Section 7.6; line 757.
#define TPM_MAX_CONTEXT_DISTANCE 0x10000 


// Maximum # of monotonic counters. TPM MUST have 4 counters.
#define TPM_MAX_COUNTERS 4

/*
 * Maximum # of 2048 bit keys that can be loaded in TPM, example
 * EK, AIK, etc. There can be unlimited # of AIKs for example, The
 * popular TPM chips, like infeneon, STM, NatSem, Atmel, all use 
 * about 9-10 key slots. Therefore using the # 10.
 */

#define TPM_MAX_KEYS 10
#define TPM_RSA_KEY_SIZE 2048
#define TPM_AES_KEY_SIZE 128
#define TPM_AES_BLOCK_SIZE 16

/*
 * # of rows in the family table. TPM Main part 1 design principles --
 * "The family table must have 8 rows, and may have many more. The
 * maximum # is TPM vendor-defined."
 */

#define TPM_FAMILY_TABLE_ROWS 8

/*
 * TPM Main Part 1 Design Principles Specification Version 1.2 -- 
 * The TPM MUST support one concurrent TPM_DAA_Join or TPM_DAA_Sign session. 
 * The TPM MAY support additional sessions.
 */ 

#define TPM_MAX_DAA_SESSIONS  1

/*
 * TPM_MAX_CONTEXTS: TPM_SaveContext command uses this as 2^32 - 1. Although, 
 * the specifications dont mention any value for it. So using the above.
 */

#define TPM_MAX_CONTEXTS 0xFFFFFFFF // 2 ^ 32 -1.

/*
 * TPM PC Client PCR defs
 */

#define TPM_PCR_SIZE 20
#define TPM_NUM_PCRS 24

/*
 * TPM Timeouts (default values taken from TIS 1.2 table 14).
 */ 

#define TPM_TIMEOUT_A 750 //milliseconds.
#define TPM_TIMEOUT_B 2000 // 2 seconds.
#define TPM_TIMEOUT_C 750 //milliseconds.
#define TPM_TIMEOUT_D 750 //milliseconds.

/*
 * TPM Command durations. There is no clear indication
 * about the actual value of these duration in the specs, 
 * however, there is a mention of 750ms for commands like
 * TPM_SHA1Update, TPM_SHA1Start, etc. therefore SHOULD use that
 * for short duration (section 11.3.4 TIS1.2). For Long duration
 * commands there is a mention of 2sec in 11.3.3 in TIS 1.2, 
 * therefore SHOULD use that. Medium is in between.
 * However, trying to keep them lesser than the timeout values
 * therefore subtracting 250 ms from each.
 * 
 */ 

//in microseconds
#define SHORT_DURATION 500000 //750 - 250
#define MEDIUM_DURATION 750000 //1000 - 250
#define LONG_DURATION 1750000 //2000 - 250

/*
 *  TPM related types and data structures
 */

#define TPM_HEADER_SIZE 10

/*
 * TPM command ordinals   (see Main Part2) 
 */

#define TPM_ORD_ActivateIdentity 		0x0000007A
#define TPM_ORD_AuthorizeMigrationKey 		0x0000002B
#define TPM_ORD_CertifyKey 		0x00000032
#define TPM_ORD_CertifyKey2 		0x00000033
#define TPM_ORD_CertifySelfTest 		0x00000052
#define TPM_ORD_ChangeAuth 		0x0000000C
#define TPM_ORD_ChangeAuthAsymFinish 		0x0000000F
#define TPM_ORD_ChangeAuthAsymStart 		0x0000000E
#define TPM_ORD_ChangeAuthOwner 		0x00000010
#define TPM_ORD_CMK_ApproveMA 		0x0000001D
#define TPM_ORD_CMK_ConvertMigration 		0x00000024
#define TPM_ORD_CMK_CreateBlob 		0x0000001B
#define TPM_ORD_CMK_CreateKey 		0x00000013
#define TPM_ORD_CMK_CreateTicket 		0x00000012
#define TPM_ORD_CMK_SetRestrictions 		0x0000001C
#define TPM_ORD_ContinueSelfTest 		0x00000053
#define TPM_ORD_ConvertMigrationBlob 		0x0000002A
#define TPM_ORD_CreateCounter 		0x000000DC
#define TPM_ORD_CreateEndorsementKeyPair 	0x00000078
#define TPM_ORD_CreateMaintenanceArchive 	0x0000002C
#define TPM_ORD_CreateMigrationBlob 		0x00000028
#define TPM_ORD_CreateRevocableEK 		0x0000007F
#define TPM_ORD_CreateWrapKey 		0x0000001F
#define TPM_ORD_DAA_Join 		             0x00000029
#define TPM_ORD_DAA_Sign 		             0x00000031
#define TPM_ORD_Delegate_CreateKeyDelegation 	0x000000D4
#define TPM_ORD_Delegate_CreateOwnerDelegation 	0x000000D5
#define TPM_ORD_Delegate_LoadOwnerDelegation 	0x000000D8
#define TPM_ORD_Delegate_Manage 		0x000000D2
#define TPM_ORD_Delegate_ReadTable 		0x000000DB
#define TPM_ORD_Delegate_UpdateVerification 	0x000000D1
#define TPM_ORD_Delegate_VerifyDelegation 	0x000000D6
#define TPM_ORD_DirRead 		             0x0000001A
#define TPM_ORD_DirWriteAuth 		0x00000019
#define TPM_ORD_DisableForceClear 		0x0000005E
#define TPM_ORD_DisableOwnerClear 		0x0000005C
#define TPM_ORD_DisablePubekRead 		0x0000007E
#define TPM_ORD_DSAP 		             0x00000011
#define TPM_ORD_EstablishTransport 		0x000000E6
#define TPM_ORD_EvictKey 		             0x00000022
#define TPM_ORD_ExecuteTransport 		0x000000E7
#define TPM_ORD_Extend 		             0x00000014
#define TPM_ORD_FieldUpgrade 		0x000000AA
#define TPM_ORD_FlushSpecific 		0x000000BA
#define TPM_ORD_ForceClear 		0x0000005D
#define TPM_ORD_GetAuditDigest 		0x00000085
#define TPM_ORD_GetAuditDigestSigned 		0x00000086
#define TPM_ORD_GetAuditEvent 		0x00000082
#define TPM_ORD_GetAuditEventSigned 		0x00000083
#define TPM_ORD_GetCapability 		0x00000065
#define TPM_ORD_GetCapabilityOwner 		0x00000066
#define TPM_ORD_GetCapabilitySigned 		0x00000064
#define TPM_ORD_GetOrdinalAuditStatus 		0x0000008C
#define TPM_ORD_GetPubKey 		0x00000021
#define TPM_ORD_GetRandom 		0x00000046
#define TPM_ORD_GetTestResult 		0x00000054
#define TPM_ORD_GetTicks 		             0x000000F1
#define TPM_ORD_IncrementCounter 		0x000000DD
#define TPM_ORD_Init 		             0x00000097
#define TPM_ORD_KeyControlOwner 		0x00000023
#define TPM_ORD_KillMaintenanceFeature 	0x0000002E
#define TPM_ORD_LoadAuthContext 		0x000000B7
#define TPM_ORD_LoadContext 		0x000000B9
#define TPM_ORD_LoadKey 		             0x00000020
#define TPM_ORD_LoadKey2 		             0x00000041
#define TPM_ORD_LoadKeyContext 		0x000000B5
#define TPM_ORD_LoadMaintenanceArchive 	0x0000002D
#define TPM_ORD_LoadManuMaintPub 		0x0000002F
#define TPM_ORD_MakeIdentity 		0x00000079
#define TPM_ORD_MigrateKey 		0x00000025
#define TPM_ORD_NV_DefineSpace 		0x000000CC
#define TPM_ORD_NV_ReadValue 		0x000000CF
#define TPM_ORD_NV_ReadValueAuth 		0x000000D0
#define TPM_ORD_NV_WriteValue 		0x000000CD
#define TPM_ORD_NV_WriteValueAuth 		0x000000CE
#define TPM_ORD_OIAP 		             0x0000000A
#define TPM_ORD_OSAP 		             0x0000000B
#define TPM_ORD_OwnerClear 		0x0000005B
#define TPM_ORD_OwnerReadInternalPub 		0x00000081
#define TPM_ORD_OwnerReadPubek 		0x0000007D
#define TPM_ORD_OwnerSetDisable 		0x0000006E
#define TPM_ORD_PCR_Reset 		0x000000C8
#define TPM_ORD_PCRRead 		             0x00000015
#define TPM_ORD_PhysicalDisable 		0x00000070
#define TPM_ORD_PhysicalEnable 		0x0000006F
#define TPM_ORD_PhysicalSetDeactivated 	0x00000072
#define TPM_ORD_Quote 		             0x00000016
#define TPM_ORD_Quote2 		             0x0000003E
#define TPM_ORD_ReadCounter 		0x000000DE
#define TPM_ORD_ReadManuMaintPub 		0x00000030
#define TPM_ORD_ReadPubek 		0x0000007C
#define TPM_ORD_ReleaseCounter 		0x000000DF
#define TPM_ORD_ReleaseCounterOwner 		0x000000E0
#define TPM_ORD_ReleaseTransportSigned 	0x000000E8
#define TPM_ORD_Reset 		             0x0000005A
#define TPM_ORD_ResetLockValue 		0x00000040
#define TPM_ORD_RevokeTrust 		0x00000080
#define TPM_ORD_SaveAuthContext 		0x000000B6
#define TPM_ORD_SaveContext 		0x000000B8
#define TPM_ORD_SaveKeyContext 		0x000000B4
#define TPM_ORD_SaveState 		0x00000098
#define TPM_ORD_Seal 		             0x00000017
#define TPM_ORD_Sealx 		             0x0000003D
#define TPM_ORD_SelfTestFull 		0x00000050
#define TPM_ORD_SetCapability 		0x0000003F
#define TPM_ORD_SetOperatorAuth 		0x00000074
#define TPM_ORD_SetOrdinalAuditStatus 		0x0000008D
#define TPM_ORD_SetOwnerInstall 		0x00000071
#define TPM_ORD_SetOwnerPointer 		0x00000075
#define TPM_ORD_SetRedirection 		0x0000009A
#define TPM_ORD_SetTempDeactivated 		0x00000073
#define TPM_ORD_SHA1Complete 		0x000000A2
#define TPM_ORD_SHA1CompleteExtend 		0x000000A3
#define TPM_ORD_SHA1Start 		0x000000A0
#define TPM_ORD_SHA1Update 		0x000000A1
#define TPM_ORD_Sign 		             0x0000003C
#define TPM_ORD_Startup 		             0x00000099
#define TPM_ORD_StirRandom 		0x00000047
#define TPM_ORD_TakeOwnership 		0x0000000D
#define TPM_ORD_Terminate_Handle 		0x00000096
#define TPM_ORD_TickStampBlob 		0x000000F2
#define TPM_ORD_UnBind 		             0x0000001E
#define TPM_ORD_Unseal 		             0x00000018
#define TSC_ORD_PhysicalPresence 		0x4000000A
#define TSC_ORD_ResetEstablishmentBit 		0x4000000B

/*
 * TPM return codes
 */

#define TPM_BASE 0x0
#define TPM_SUCCESS TPM_BASE
#define TPM_VENDOR_ERROR TPM_Vendor_Specific32
#define TPM_NON_FATAL 0x00000800

#define TPM_AUTHFAIL            (TPM_BASE + 1)
#define TPM_BADINDEX            (TPM_BASE + 2) 
#define TPM_BAD_PARAMETER       (TPM_BASE + 3) 
#define TPM_AUDITFAILURE        (TPM_BASE + 4) 
#define TPM_CLEAR_DISABLED      (TPM_BASE + 5) 
#define TPM_DEACTIVATED         (TPM_BASE + 6) 
#define TPM_DISABLED            (TPM_BASE + 7) 
#define TPM_DISABLED_CMD        (TPM_BASE + 8) 
#define TPM_FAIL                (TPM_BASE + 9) 
#define TPM_BAD_ORDINAL         (TPM_BASE + 10) 
#define TPM_INSTALL_DISABLED    (TPM_BASE + 11) 
#define TPM_INVALID_KEYHANDLE   (TPM_BASE + 12) 
#define TPM_KEYNOTFOUND         (TPM_BASE + 13) 
#define TPM_INAPPROPRIATE_ENC   (TPM_BASE + 14) 
#define TPM_MIGRATEFAIL         (TPM_BASE + 15) 
#define TPM_INVALID_PCR_INFO    (TPM_BASE + 16) 
#define TPM_NOSPACE             (TPM_BASE + 17)
#define TPM_NOSRK               (TPM_BASE + 18) 
#define TPM_NOTSEALED_BLOB      (TPM_BASE + 19) 
#define TPM_OWNER_SET           (TPM_BASE + 20) 
#define TPM_RESOURCES           (TPM_BASE + 21) 
#define TPM_SHORTRANDOM         (TPM_BASE + 22) 
#define TPM_SIZE                (TPM_BASE + 23) 
#define TPM_WRONGPCRVAL         (TPM_BASE + 24) 
#define TPM_BAD_PARAM_SIZE      (TPM_BASE + 25) 
#define TPM_SHA_THREAD          (TPM_BASE + 26) 
#define TPM_SHA_ERROR           (TPM_BASE + 27) 
#define TPM_FAILEDSELFTEST      (TPM_BASE + 28) 
#define TPM_AUTH2FAIL           (TPM_BASE + 29) 
#define TPM_BADTAG              (TPM_BASE + 30) 
#define TPM_IOERROR             (TPM_BASE + 31) 
#define TPM_ENCRYPT_ERROR       (TPM_BASE + 32) 
#define TPM_DECRYPT_ERROR       (TPM_BASE + 33) 
#define TPM_INVALID_AUTHHANDLE  (TPM_BASE + 34) 
#define TPM_NO_ENDORSEMENT      (TPM_BASE + 35) 
#define TPM_INVALID_KEYUSAGE    (TPM_BASE + 36) 
#define TPM_WRONG_ENTITYTYPE    (TPM_BASE + 37) 
#define TPM_INVALID_POSTINIT    (TPM_BASE + 38) 
#define TPM_INAPPROPRIATE_SIG   (TPM_BASE + 39)
#define TPM_BAD_KEY_PROPERTY    (TPM_BASE + 40)
#define TPM_BAD_MIGRATION       (TPM_BASE + 41)
#define TPM_BAD_SCHEME          (TPM_BASE + 42)
#define TPM_BAD_DATASIZE        (TPM_BASE + 43)
#define TPM_BAD_MODE            (TPM_BASE + 44) 
#define TPM_BAD_PRESENCE        (TPM_BASE + 45)
#define TPM_BAD_VERSION         (TPM_BASE + 46) 
#define TPM_NO_WRAP_TRANSPORT   (TPM_BASE + 47) 
#define TPM_AUDITFAIL_UNSUCCESSFUL (TPM_BASE + 48)
#define TPM_AUDITFAIL_SUCCESSFUL   (TPM_BASE + 49)
#define TPM_NOTRESETABLE        (TPM_BASE + 50)
#define TPM_NOTLOCAL            (TPM_BASE + 51) 
#define TPM_BAD_TYPE            (TPM_BASE + 52) 
#define TPM_INVALID_RESOURCE    (TPM_BASE + 53) 
#define TPM_NOTFIPS             (TPM_BASE + 54) 
#define TPM_INVALID_FAMILY      (TPM_BASE + 55) 
#define TPM_NO_NV_PERMISSION    (TPM_BASE + 56) 
#define TPM_REQUIRES_SIGN       (TPM_BASE + 57) 
#define TPM_KEY_NOTSUPPORTED    (TPM_BASE + 58) 
#define TPM_AUTH_CONFLICT       (TPM_BASE + 59) 
#define TPM_AREA_LOCKED         (TPM_BASE + 60) 
#define TPM_BAD_LOCALITY        (TPM_BASE + 61) 
#define TPM_READ_ONLY           (TPM_BASE + 62) 
#define TPM_PER_NOWRITE         (TPM_BASE + 63) 
#define TPM_FAMILYCOUNT         (TPM_BASE + 64) 
#define TPM_WRITE_LOCKED        (TPM_BASE + 65) 
#define TPM_BAD_ATTRIBUTES      (TPM_BASE + 66) 
#define TPM_INVALID_STRUCTURE   (TPM_BASE + 67) 
#define TPM_KEY_OWNER_CONTROL   (TPM_BASE + 68) 
#define TPM_BAD_COUNTER         (TPM_BASE + 69) 
#define TPM_NOT_FULLWRITE       (TPM_BASE + 70)
#define TPM_CONTEXT_GAP         (TPM_BASE + 71)
#define TPM_MAXNVWRITES         (TPM_BASE + 72)
#define TPM_NOOPERATOR          (TPM_BASE + 73)
#define TPM_RESOURCEMISSING     (TPM_BASE + 74)
#define TPM_DELEGATE_LOCK       (TPM_BASE + 75) 
#define TPM_DELEGATE_FAMILY     (TPM_BASE + 76)
#define TPM_DELEGATE_ADMIN      (TPM_BASE + 77) 
#define TPM_TRANSPORT_NOTEXCLUSIVE (TPM_BASE + 78)
#define TPM_OWNER_CONTROL       (TPM_BASE + 79) 
#define TPM_DAA_RESOURCES       (TPM_BASE + 80) 
#define TPM_DAA_INPUT_DATA0     (TPM_BASE + 81) 
#define TPM_DAA_INPUT_DATA1     (TPM_BASE + 82) 
#define TPM_DAA_ISSUER_SETTINGS (TPM_BASE + 83)
#define TPM_DAA_TPM_SETTINGS    (TPM_BASE + 84)
#define TPM_DAA_STAGE           (TPM_BASE + 85) 
#define TPM_DAA_ISSUER_VALIDITY (TPM_BASE + 86)
#define TPM_DAA_WRONG_W         (TPM_BASE + 87) 
#define TPM_BAD_HANDLE          (TPM_BASE + 88) 
#define TPM_BAD_DELEGATE        (TPM_BASE + 89) 
#define TPM_BADCONTEXT          (TPM_BASE + 90) 
#define TPM_TOOMANYCONTEXTS     (TPM_BASE + 91) 
#define TPM_MA_TICKET_SIGNATURE (TPM_BASE + 92) 
#define TPM_MA_DESTINATION      (TPM_BASE + 93)
#define TPM_MA_SOURCE           (TPM_BASE + 94) 
#define TPM_MA_AUTHORITY        (TPM_BASE + 95) 
#define TPM_PERMANENTEK         (TPM_BASE + 97) 
#define TPM_BAD_SIGNATURE       (TPM_BASE + 98)
#define TPM_NOCONTEXTSPACE      (TPM_BASE + 99)

/* Non-fatal errors */
#define TPM_RETRY (TPM_BASE + TPM_NON_FATAL)
#define TPM_NEEDS_SELFTEST (TPM_BASE + TPM_NON_FATAL + 1)
#define TPM_DOING_SELFTEST (TPM_BASE + TPM_NON_FATAL + 2)
#define TPM_DEFEND_LOCK_RUNNING (TPM_BASE + TPM_NON_FATAL + 3)

typedef uint32 TpmErrorCode;

/*
 * Other TPM constants
 */

/* 
 *  Part 2, section 2.3: Helper Redefinitions
 *  Many of the helper redefinitions appear later in this file
 *  so that they are declared next to the list of valid values
 *  they may hold.
 */

typedef uint8 TpmLocalityModifier;
typedef uint32 TpmCommandCode;                            
typedef uint32 TpmCountId;
typedef uint32 TpmReditCommand;
typedef uint32 TpmAuthHandle;
typedef uint32 TpmTransHandle;
typedef uint32 TpmHandle;
typedef uint32 TpmDirIndex;
typedef uint32 TpmPcrIndex;
typedef uint32 TpmModifierIndicator;



/* 
 * Part 2, section 2.2.4
 */

#define TPM_Vendor_Specific32  0x00000400
#define TPM_Vendor_Specific8   0x80


/* 
 * Part 2, section 3
 */

typedef uint16  TpmStructureTag;

#define TPM_TAG_CONTEXTBLOB            ((uint16)0x0001)
#define TPM_TAG_CONTEXT_SENSITIVE      ((uint16)0x0002)
#define TPM_TAG_CONTEXTPOINTER         ((uint16)0x0003)
#define TPM_TAG_CONTEXTLIST            ((uint16)0x0004)
#define TPM_TAG_SIGNINFO               ((uint16)0x0005)
#define TPM_TAG_PCR_INFO_LONG          ((uint16)0x0006)
#define TPM_TAG_PERSISTENT_FLAGS       ((uint16)0x0007)
#define TPM_TAG_VOLATILE_FLAGS         ((uint16)0x0008)
#define TPM_TAG_PERSISTENT_DATA        ((uint16)0x0009)
#define TPM_TAG_VOLATILE_DATA          ((uint16)0x000a)
#define TPM_TAG_SV_DATA                ((uint16)0x000b)
#define TPM_TAG_EK_BLOB                ((uint16)0x000c)
#define TPM_TAG_EK_BLOB_AUTH           ((uint16)0x000d)
#define TPM_TAG_COUNTER_VALUE          ((uint16)0x000e)
#define TPM_TAG_TRANSPORT_INTERNAL     ((uint16)0x000f)
#define TPM_TAG_TRANSPORT_LOG_IN       ((uint16)0x0010)
#define TPM_TAG_TRANSPORT_LOG_OUT      ((uint16)0x0011)
#define TPM_TAG_AUDIT_EVENT_IN         ((uint16)0x0012)
#define TPM_TAG_AUDIT_EVENT_OUT        ((uint16)0x0013)
#define TPM_TAG_CURRENT_TICKS          ((uint16)0x0014)
#define TPM_TAG_KEY                    ((uint16)0x0015)
#define TPM_TAG_STORED_DATA12          ((uint16)0x0016)
#define TPM_TAG_NV_ATTRIBUTES          ((uint16)0x0017)
#define TPM_TAG_NV_DATA_PUBLIC         ((uint16)0x0018)
#define TPM_TAG_NV_DATA_SENSITIVE      ((uint16)0x0019)
#define TPM_TAG_DELEGATIONS            ((uint16)0x001a)
#define TPM_TAG_DELEGATE_PUBLIC        ((uint16)0x001b)
#define TPM_TAG_DELEGATE_TABLE_ROW     ((uint16)0x001c)
#define TPM_TAG_TRANSPORT_AUTH         ((uint16)0x001d)
#define TPM_TAG_TRANSPORT_PUBLIC       ((uint16)0x001e)
#define TPM_TAG_PERMANENT_FLAGS        ((uint16)0x001f)
#define TPM_TAG_STCLEAR_FLAGS          ((uint16)0x0020)
#define TPM_TAG_STANY_FLAGS            ((uint16)0x0021)
#define TPM_TAG_PERMANENT_DATA         ((uint16)0x0022)
#define TPM_TAG_STCLEAR_DATA           ((uint16)0x0023)
#define TPM_TAG_STANY_DATA             ((uint16)0x0024)
#define TPM_TAG_FAMILY_TABLE_ENTRY     ((uint16)0x0025)
#define TPM_TAG_DELEGATE_SENSITIVE     ((uint16)0x0026)
#define TPM_TAG_DELG_KEY_BLOB          ((uint16)0x0027)
#define TPM_TAG_KEY12                  ((uint16)0x0028)
#define TPM_TAG_CERTIFY_INFO2          ((uint16)0x0029)
#define TPM_TAG_DELEGATE_OWNER_BLOB    ((uint16)0x002a)
#define TPM_TAG_EK_BLOB_ACTIVATE       ((uint16)0x002b)
#define TPM_TAG_DAA_BLOB               ((uint16)0x002c)
#define TPM_TAG_DAA_CONTEXT            ((uint16)0x002d)
#define TPM_TAG_DAA_ENFORCE            ((uint16)0x002e)
#define TPM_TAG_DAA_ISSUER             ((uint16)0x002f)
#define TPM_TAG_CAP_VERSION_INFO       ((uint16)0x0030)
#define TPM_TAG_DAA_SENSITIVE          ((uint16)0x0031)
#define TPM_TAG_DAA_TPM                ((uint16)0x0032)
#define TPM_TAG_CMK_MIGAUTH            ((uint16)0x0033)
#define TPM_TAG_CMK_SIGTICKET          ((uint16)0x0034)
#define TPM_TAG_CMK_MA_APPROVAL        ((uint16)0x0035)
#define TPM_TAG_QUOTE_INFO2            ((uint16)0x0036)
#define TPM_TAG_DA_INFO                ((uint16)0x0037)
#define TPM_TAG_DA_INFO_LIMITED        ((uint16)0x0038)
#define TPM_TAG_DA_ACTION_TYPE         ((uint16)0x0039)


/* 
 * Part 2, section 4
 */
typedef uint32 TpmResourceType;

#define TPM_RT_KEY                     ((uint32)0x00000001)
#define TPM_RT_AUTH                    ((uint32)0x00000002)
#define TPM_RT_HASH                    ((uint32)0x00000003)
#define TPM_RT_TRANS                   ((uint32)0x00000004)
#define TPM_RT_CONTEXT                 ((uint32)0x00000005)
#define TPM_RT_COUNTER                 ((uint32)0x00000006)
#define TPM_RT_DELEGATE                ((uint32)0x00000007)
#define TPM_RT_DAA_TPM                 ((uint32)0x00000008)
#define TPM_RT_DAA_V0                  ((uint32)0x00000009)
#define TPM_RT_DAA_V1                  ((uint32)0x0000000a)


typedef byte TpmPayloadType;                                

#define TPM_PT_ASYM                    ((byte)0x01)         
#define TPM_PT_BIND                    ((byte)0x02)         
#define TPM_PT_MIGRATE                 ((byte)0x03)         
#define TPM_PT_MAINT                   ((byte)0x04)         
#define TPM_PT_SEAL                    ((byte)0x05)         
#define TPM_PT_MIGRATE_RESTRICTED      ((byte)0x06)
#define TPM_PT_MIGRATE_EXTERNAL        ((byte)0x07)
#define TPM_PT_CMK_MIGRATE             ((byte)0x08)


typedef uint16 TpmEntityType;                               

#define TPM_ET_KEYHANDLE               ((uint16)0x0001)     
#define TPM_ET_OWNER                   ((uint16)0x0002)     
#define TPM_ET_DATA                    ((uint16)0x0003)     
#define TPM_ET_SRK                     ((uint16)0x0004)     
#define TPM_ET_KEY                     ((uint16)0x0005)     
#define TPM_ET_REVOKE                  ((uint16)0x0006)
#define TPM_ET_DEL_OWNER_BLOB          ((uint16)0x0007)
#define TPM_ET_DEL_ROW                 ((uint16)0x0008)
#define TPM_ET_DEL_KEY_BLOB            ((uint16)0x0009)
#define TPM_ET_COUNTER                 ((uint16)0x000a)
#define TPM_ET_NV                      ((uint16)0x000b)
#define TPM_ET_OPERATOR                ((uint16)0x000c)
#define TPM_ET_RESERVED_HANDLE         ((uint16)0x0040)

/* The following values may be ORed into the MSB of the TPM_ENTITY_TYPE
 * to indicate particular encryption scheme
 */
#define TPM_ET_XOR                     ((byte)0x00)
#define TPM_ET_AES                     ((byte)0x06)

typedef uint32 TpmKeyHandle;                              

#define TPM_KH_SRK                     ((uint32)0x40000000)
#define TPM_KH_OWNER                   ((uint32)0x40000001)
#define TPM_KH_REVOKE                  ((uint32)0x40000002)
#define TPM_KH_TRANSPORT               ((uint32)0x40000003)
#define TPM_KH_OPERATOR                ((uint32)0x40000004)
#define TPM_KH_ADMIN                   ((uint32)0x40000005)
#define TPM_KH_EK                      ((uint32)0x40000006)
/* 1.1b used different names, but the same values */
#define TPM_KEYHND_SRK                 (TPM_KH_SRK)        
#define TPM_KEYHND_OWNER               (TPM_KH_OWNER)      


typedef uint16 TpmStartupType;                              

#define TPM_ST_CLEAR                   ((uint16)0x0001)     
#define TPM_ST_STATE                   ((uint16)0x0002)     
#define TPM_ST_DEACTIVATED             ((uint16)0x0003)     

typedef uint16 TpmProtocolId;                               

#define TPM_PID_OIAP                   ((uint16)0x0001)     
#define TPM_PID_OSAP                   ((uint16)0x0002)     
#define TPM_PID_ADIP                   ((uint16)0x0003)     
#define TPM_PID_ADCP                   ((uint16)0x0004)     
#define TPM_PID_OWNER                  ((uint16)0x0005)     
#define TPM_PID_DSAP                   ((uint16)0x0006)
#define TPM_PID_TRANSPORT              ((uint16)0x0007)


// Note in 1.2 rev 104, DES and 3DES are eliminated
typedef uint32 TpmAlgorithmId;                              

#define TPM_ALG_RSA                    ((uint32)0x00000001) 
#define TPM_ALG_DES                    ((uint32)0x00000002) 
#define TPM_ALG_3DES                   ((uint32)0x00000003) 
#define TPM_ALG_SHA                    ((uint32)0x00000004) 
#define TPM_ALG_HMAC                   ((uint32)0x00000005) 
#define TPM_ALG_AES                    ((uint32)0x00000006) 
#define TPM_ALG_AES128                 (TPM_ALG_AES)
#define TPM_ALG_MGF1                   ((uint32)0x00000007)
#define TPM_ALG_AES192                 ((uint32)0x00000008)
#define TPM_ALG_AES256                 ((uint32)0x00000009)
#define TPM_ALG_XOR                    ((uint32)0x0000000a)


typedef uint16 TpmPhysicalPresence;                          

#define TPM_PHYSICAL_PRESENCE_LOCK          ((uint16)0x0004) 
#define TPM_PHYSICAL_PRESENCE_PRESENT       ((uint16)0x0008) 
#define TPM_PHYSICAL_PRESENCE_NOTPRESENT    ((uint16)0x0010) 
#define TPM_PHYSICAL_PRESENCE_CMD_ENABLE    ((uint16)0x0020) 
#define TPM_PHYSICAL_PRESENCE_HW_ENABLE     ((uint16)0x0040) 
#define TPM_PHYSICAL_PRESENCE_LIFETIME_LOCK ((uint16)0x0080) 
#define TPM_PHYSICAL_PRESENCE_CMD_DISABLE   ((uint16)0x0100)
#define TPM_PHYSICAL_PRESENCE_HW_DISABLE    ((uint16)0x0200)


typedef uint16 TpmMigrateScheme;                            

#define TPM_MS_MIGRATE                   ((uint16)0x0001)   
#define TPM_MS_REWRAP                    ((uint16)0x0002)   
#define TPM_MS_MAINT                     ((uint16)0x0003)   
#define TPM_MS_RESTRICT_MIGRATE          ((uint16)0x0004)
#define TPM_MS_RESTRICT_APPROVE_DOUBLE   ((uint16)0x0005)


typedef uint16 TpmEKType;

#define TPM_EK_TYPE_ACTIVATE           ((uint16)0x0001)
#define TPM_EK_TYPE_AUTH               ((uint16)0x0002)


typedef uint16 TpmPlatformSpecfic;

#define TPM_PS_PC_11                   ((uint16)0x0001)
#define TPM_PS_PC_12                   ((uint16)0x0002)
#define TPM_PS_PDA_12                  ((uint16)0x0003)
#define TPM_PS_Server_12               ((uint16)0x0004)
#define TPM_PS_Mobile_12               ((uint16)0x0005)

/* 
 * Part 2, section 5
 */

typedef struct {
   byte   major;
   byte   minor;
   byte   revMajor;
   byte   revMinor;
} TpmStructVersion;

typedef struct {
   int leastSigVer : 4; // least significant 4 bits
   int mostSigVer  : 4; // most significant 4 bits
} TpmVersionByte;

typedef struct {
   byte   major;
   byte   minor;
   byte   revMajor;
   byte   revMinor;
} TpmVersion;

#define TPM_SHA1_160_HASH_LEN    0x14
#define TPM_SHA1BASED_NONCE_LEN  TPM_SHA1_160_HASH_LEN

typedef struct {
   byte  digest[TPM_SHA1_160_HASH_LEN];
} TpmDigest;

typedef TpmDigest TpmChosenIdHash;
typedef TpmDigest TpmCompositeHash;
typedef TpmDigest TpmDirValue;
typedef TpmDigest TpmHMAC;
typedef TpmDigest TpmPcrValue;
typedef TpmDigest TPMAuditDigest;

typedef struct {
   byte  nonce[TPM_SHA1BASED_NONCE_LEN];
} TpmNonce;

typedef TpmNonce TpmDaaTpmSeed;
typedef TpmNonce TpmDaaContextSeed;

typedef struct {                         
   byte  authdata[TPM_SHA1_160_HASH_LEN];
} TpmAuthData;

typedef TpmAuthData TpmSecret;
typedef TpmAuthData TpmEncAuth;


typedef struct {                       
   uint16              loaded;
   TpmKeyHandle        *handle;
} TpmKeyHandleList;


/* 
 * Part 2, section 5.8
 */

typedef uint16 TpmKeyUsage;                                 

#define TPM_KEY_SIGNING                ((uint16)0x0010)     
#define TPM_KEY_STORAGE                ((uint16)0x0011)     
#define TPM_KEY_IDENTITY               ((uint16)0x0012)     
#define TPM_KEY_AUTHCHANGE             ((uint16)0x0013)     
#define TPM_KEY_BIND                   ((uint16)0x0014)     
#define TPM_KEY_LEGACY                 ((uint16)0x0015)     
#define TPM_KEY_MIGRATE                ((uint16)0x0016)

typedef uint16 TpmSigScheme;                                

#define TPM_SS_NONE                    ((uint16)0x0001)     
#define TPM_SS_RSASSAPKCS1v15_SHA1     ((uint16)0x0002)     
#define TPM_SS_RSASSAPKCS1v15_DER      ((uint16)0x0003)     
#define TPM_SS_RSASSAPKCS1v15_INFO     ((uint16)0x0004)

typedef uint16 TpmEncScheme;                                

#define TPM_ES_NONE                    ((uint16)0x0001)     
#define TPM_ES_RSAESPKCSv15            ((uint16)0x0002)     
#define TPM_ES_RSAESOAEP_SHA1_MGF1     ((uint16)0x0003)     
#define TPM_ES_SYM_CNT                 ((uint16)0x0004)
#define TPM_ES_SYM_CTR                 TPM_ES_SYM_CNT
#define TPM_ES_SYM_OFB                 ((uint16)0x0005)
#define TPM_ES_SYM_CBC_PKCS5PAD        ((uint16)0x00ff)

/* 
 * Part 2, section 5.9
 */

typedef byte TpmAuthDataUsage;                              
#define TPM_AUTH_NEVER                 ((byte)0x00)         
#define TPM_AUTH_ALWAYS                ((byte)0x01)         
#define TPM_AUTH_PRIV_USE_ONLY         ((byte)0x11)


/* 
 * Part 2, section 5.10
 */

typedef uint32 TpmKeyFlags;                                 
#define TPM_REDIRECTION                ((uint32)0x00000001) 
#define TPM_MIGRATABLE                 ((uint32)0x00000002) 
#define TPM_VOLATILE                   ((uint32)0x00000004) 
#define TPM_PCRIGNOREDONREAD           ((uint32)0x00000008)
#define TPM_MIGRATEAUTHORITY           ((uint32)0x00000010)


/* 
 * Part 2, section 5.11
 */

typedef struct {
   TpmSecret newAuthSecret;
   TpmNonce  n1;
} TpmChangeAuthValidate;

/* 
 * Part 2, section 5.13
 */

typedef uint32 TpmActualCount;
typedef struct {
   TpmStructureTag tag;
   byte            label[4];
   TpmActualCount  counter;
} TpmCounterValue;

/* 
 * Part 2, section 5.14
 */

typedef struct {
   TpmStructureTag   tag;
   byte              fixed[4];
   TpmNonce          replay;
   uint32            dataLen;
   byte         *data;
} TpmSignInfo;

/* 
 * Part 2, section 5.15
 */

typedef struct {
   uint32    MSAlist;
   TpmDigest *migAuthDigest;
} TpmMsaComposite;

/* 
 * Part 2, section 5.16
 */

typedef struct {
   TpmDigest migrationAuthorityDigest;
   TpmDigest destinationKeyDigest;
   TpmDigest sourceKeyDigest;
} TpmCmkAuth;

/* 
 * Part 2, section 5.17
 */

typedef uint32 TpmCmkDelegate;

#define TPM_CMK_DELEGATE_SIGNING       (((uint32)1)<<31)
#define TPM_CMK_DELEGATE_STORAGE       (((uint32)1)<<30)
#define TPM_CMK_DELEGATE_BIND          (((uint32)1)<<29)
#define TPM_CMK_DELEGATE_LEGACY        (((uint32)1)<<28)
#define TPM_CMK_DELEGATE_MIGRATE       (((uint32)1)<<27)

/* 
 * Part 2, section 5.18
 */

typedef struct {
   byte   major;
   byte   minor;
   uint16 reqSize;
} TpmSelectSize;

/* 
 * Part 2, section 5.19
 */

typedef struct {
   TpmStructureTag tag;
   TpmDigest       msaDigest;
   TpmDigest       pubKeyDigest;
} TpmCmkMigAuth;

/* 
 * Part 2, section 5.20
 */

typedef struct {
   TpmStructureTag tag;
   TpmDigest       verKeyDigest;
   TpmDigest       signedData;
} TpmCmkSigTicket;

/* 
 * Part 2, section 5.21
 */

typedef struct {
   TpmStructureTag tag;
   TpmDigest       migrationAuthorityDigest;
} TpmCmkMaApproval;


/* 
 * Part 2, section 6
 */

typedef uint16 TpmTag;                                     

#define TPM_TAG_RQU_COMMAND            ((uint16)0x00c1)
#define TPM_TAG_RQU_AUTH1_COMMAND      ((uint16)0x00c2)
#define TPM_TAG_RQU_AUTH2_COMMAND      ((uint16)0x00c3)
#define TPM_TAG_RSP_COMMAND            ((uint16)0x00c4)
#define TPM_TAG_RSP_AUTH1_COMMAND      ((uint16)0x00c5)
#define TPM_TAG_RSP_AUTH2_COMMAND      ((uint16)0x00c6)


/* 
 * Part 2, section 7.1
 */

typedef struct {
   TpmStructureTag tag;
   Bool disable;
   Bool ownership;
   Bool deactivated;
   Bool readPubek;
   Bool disableOwnerClear;
   Bool allowMaintenance;
   Bool physicalPresenceLifetimeLock;
   Bool physicalPresenceHWEnable;
   Bool physicalPresenceCMDEnable;
   Bool CEKPUsed;
   Bool TPMpost;
   Bool TPMpostLock;
   Bool FIPS;
   Bool Operator;
   Bool enableRevokeEK;
   Bool nvLocked;
   Bool readSRKPub;
   Bool tpmEstablished;
   Bool maintenanceDone;
} TpmPermanentFlags;

#define TPM_PF_DISABLE                      ((uint32)0x00000001)
#define TPM_PF_OWNERSHIP                    ((uint32)0x00000002)
#define TPM_PF_DEACTIVATED                  ((uint32)0x00000003)
#define TPM_PF_READPUBEK                    ((uint32)0x00000004)
#define TPM_PF_DISABLEOWNERCLEAR            ((uint32)0x00000005)
#define TPM_PF_ALLOWMAINTENANCE             ((uint32)0x00000006)
#define TPM_PF_PHYSICALPRESENCELIFETIMELOCK ((uint32)0x00000007)
#define TPM_PF_PHYSICALPRESENCEHWENABLE     ((uint32)0x00000008)
#define TPM_PF_PHYSICALPRESENCECMDENABLE    ((uint32)0x00000009)
#define TPM_PF_CEKPUSED                     ((uint32)0x0000000A)
#define TPM_PF_TPMPOST                      ((uint32)0x0000000B)
#define TPM_PF_TPMPOSTLOCK                  ((uint32)0x0000000C)
#define TPM_PF_FIPS                         ((uint32)0x0000000D)
#define TPM_PF_OPERATOR                     ((uint32)0x0000000E)
#define TPM_PF_ENABLEREVOKEEK               ((uint32)0x0000000F)
#define TPM_PF_NV_LOCKED                    ((uint32)0x00000010)
#define TPM_PF_READSRKPUB                   ((uint32)0x00000011)
#define TPM_PF_RESETESTABLISHMENTBIT        ((uint32)0x00000012)
#define TPM_PF_MAINTENANCEDONE              ((uint32)0x00000013)


/* 
 * Part 2, section 7.2
 */

typedef struct {
   TpmStructureTag tag;
   Bool          deactivated;
   Bool          disableForceClear;
   Bool          physicalPresence;
   Bool          physicalPresenceLock;
   Bool          globalLock;
} TpmStClearFlags;

#define TPM_SF_DEACTIVATED             ((uint32)0x00000001)
#define TPM_SF_DISABLEFORCECLEAR       ((uint32)0x00000002)
#define TPM_SF_PHYSICALPRESENCE        ((uint32)0x00000003)
#define TPM_SF_PHYSICALPRESENCELOCK    ((uint32)0x00000004)
#define TPM_SF_GLOBALLOCK              ((uint32)0x00000005)


/* 
 * Part 2, section 7.3
 */

typedef struct {
   TpmStructureTag      tag;
   Bool                 postInitialise;
   TpmModifierIndicator localityModifier;
   Bool                 transportExclusive;
   Bool                 tosPresent;
} TpmStanyFlags;

#define TPM_AF_POSTINITIALIZE          ((uint32)0x00000001)
#define TPM_AF_LOCALITYMODIFIER        ((uint32)0x00000002)
#define TPM_AF_TRANSPORTEXCLUSIVE      ((uint32)0x00000003)
#define TPM_AF_TOSPRESENT              ((uint32)0x00000004)

#define TPM_NUM_PCRS              24

/* 
 * /\* 
 *  * Part 2, section 7.4
 *  *\/
 * 
 * #define TPM_MIN_COUNTERS          4
 * #define TPM_MAX_NV_WRITE_NOOWNER 64
 * 
 * typedef struct {
 *    TpmStructureTag  tag;
 *    byte             revMajor;
 *    byte             revMinor;
 *    TpmNonce         tpmProof;
 *    TpmNonce         ekReset;
 *    TpmSecret        ownerAuth;
 *    TpmSecret        operatorAuth;
 *    TpmDirValue      authDIR[1];
 *    TpmPubKey        manuMaintPub;
 *    TpmKey           endorsementKey;
 *    TpmKey           srk;
 *    TpmKey           contextKey;
 *    TpmKey           delegateKey;
 *    TpmCounterValue  auditMonotonicCounter;
 *    TpmCounterValue  monitonicCounter[TPM_MIN_COUNTERS];
 *    TpmPcrAttributes pcrAttrib[TPM_NUM_PCR];
 *    byte             ordinalAuditStatus[];
 *    byte             *rngState;
 *    TpmFamilyTable   familyTable;
 *    TpmDelegateTable delegateTable;
 *    uint32           maxNVBufSize;
 *    uint32           lastFamilyID;
 *    uint32           noOwnerNVWrite;
 *    TpmCmkDelegate   restrictDelegate;
 *    TpmDaaTpmSeed    tpmDAASeed;
 *    TpmNonce         daaProof;
 *    TpmNonce         daaBlobKey;
 * } TpmPermanentData;
 * 
 * 
 * /\* 
 *  * Part 2, section 7.5
 *  *\/
 * 
 * typedef struct {
 *    TpmStructureTag tag;
 *    TpmNonce        contextNonceKey;
 *    TpmCountId      countID;
 *    uint32          ownerReference;
 *    Bool            disableResetLock;
 *    TpmPcrValue     PCR[TPM_NUM_PCR];
 *    uint32          deferredPhysicalPresence;
 * } TpmStclearData;
 *     
 * 
 * 
 * /\* 
 *  * Part 2, section 7.5
 *  *\/
 * 
 * typedef struct {
 *    TpmStructureTag tag;
 *    TpmNonce        contextNonceSession;
 *    TpmDigest       auditDigest;
 *    TpmCurrentTicks currentTicks;
 *    uint32          contextCount;
 *    uint32          contextList[TPM_MIN_SESSION_LIST];
 *    TpmSessionData  sessions[TPM_MIN_SESSIONS];
 *    // The following appear in section 22.6 but not in 7.5
 *    TpmDaaIssuer    DAA_issuerSettings;
 *    TpmDaaTpm       DAA_tpmSpecific;
 *    TpmDaaContext   DAA_session;
 *    TpmDaaJoinData  DAA_joinSession;
 * } TpmStanyData;
 */
    
/* 
 * Part 2, section 8
 */

typedef byte TpmLocalitySelection;

#define TPM_LOC_FOUR                   (((uint32)1)<<4)
#define TPM_LOC_THREE                  (((uint32)1)<<3)
#define TPM_LOC_TWO                    (((uint32)1)<<2)
#define TPM_LOC_ONE                    (((uint32)1)<<1)
#define TPM_LOC_ZERO                   (((uint32)1)<<0)

typedef struct {                           
   uint16    sizeOfSelect;
   byte pcrSelect[TPM_NUM_PCRS / 8];  
} TpmPcrSelection;

typedef struct {                           
   TpmPcrSelection select;
   uint32          valueSize;
   TpmPcrValue     *pcrValue; 
} TpmPcrComposite;

typedef struct {                           
   TpmPcrSelection  pcrSelection;
   TpmCompositeHash digestAtRelease;
   TpmCompositeHash digestAtCreation;
} TpmPcrInfo;

typedef struct {
   TpmStructureTag      tag;
   TpmLocalitySelection localityAtCreation;
   TpmLocalitySelection localityAtRelease;
   TpmPcrSelection      creationPCRSelection;
   TpmPcrSelection      releasePCRSelection;
   TpmCompositeHash     digestAtCreation;
   TpmCompositeHash     digestAtRelease;
} TpmPcrInfoLong;

typedef struct {
   TpmPcrSelection      pcrSelection;
   TpmLocalitySelection localityAtRelease;
   TpmCompositeHash     digestAtRelease;
} TpmPcrInfoShort;

typedef struct {
   byte                   pcrReset;
   TpmLocalitySelection   pcrExtendLocal;
   TpmLocalitySelection   pcrResetLocal;
} TpmPcrAttributes;

/* 
 * Part 2, section 9:
 */

typedef struct {
   TpmStructVersion ver;
   uint32         sealInfoSize;
   byte      *sealInfo;
   uint32         encDataSize;
   byte      *encData;
} TpmStoredData;

typedef struct {
   TpmStructureTag  tag;
   TpmEntityType    et;
   uint32            sealInfoSize;
   byte         *sealInfo;
   uint32            encDataSize;
   byte         *encData;
} TpmStoredData12;

typedef struct {                            
   TpmPayloadType  payload;
   TpmSecret       authData;
   TpmNonce        tpmProof;
   TpmDigest        storedDigest;
   uint32            dataSize;
   byte         *data;
} TpmSealedData;

typedef struct {                           
   TpmAlgorithmId  algId;
   TpmEncScheme    encScheme;
   uint16            size;
   byte         *data;
} TpmSymmetricKey;

typedef struct {
   TpmStructVersion   ver;
   TpmPayloadType payload;
   byte            *payloadData; // length is implied
} TpmBoundData;


/* 
 * Part 2, section 10
 */

typedef struct {                              
   TpmAlgorithmId  algorithmID;
   TpmEncScheme    encScheme;
   TpmSigScheme    sigScheme;
   uint32            parmSize;
   byte         *parms;
} TpmKeyParams;

typedef struct {                             
   uint32    keyLength; 
   uint32    numPrimes; 
   uint32    exponentSize;
   byte *exponent;
} TpmRsaKeyParams;

typedef struct {
   uint32 keyLength;
   uint32 blockSize;
   uint32 ivSize;
   byte *IV;
} TpmSymmetricKeyParams;

typedef struct {                             
   uint32    keyLength;
   byte *key;
} TpmStorePubKey;

typedef struct {                             
   TpmKeyParams     algorithmParms;
   TpmStorePubKey  pubKey;
} TpmPubKey;

typedef struct {                             
   uint32    keyLength;
   byte *key;   
} TpmStorePrivKey;

typedef struct {                             
   TpmPayloadType  payload;   
   TpmSecret        usageAuth;    
   TpmSecret        migrationAuth;  
   TpmDigest        pubDataDigest;   
   TpmStorePrivKey privKey;   
} TpmStoreAsymKey;

typedef struct {                                    
   TpmStructVersion      ver;
   TpmKeyUsage       keyUsage;
   TpmKeyFlags       keyFlags;
   TpmAuthDataUsage authDataUsage;
   TpmKeyParams       algorithmParms; 
   uint32              PCRInfoSize;
   byte           *PCRInfo;
   TpmStorePubKey    pubKey;
   uint32              encSize;
   byte           *encData; 
} TpmKey;

typedef struct {
   TpmStructureTag   tag;
   uint16              fill;
   TpmKeyUsage       keyUsage;
   TpmKeyFlags       keyFlags;
   TpmAuthDataUsage authDataUsage;
   TpmKeyParams       algorithmParms;
   uint32              PCRInfoSize;
   byte            *PCRInfo;
   TpmStorePubKey    pubKey;
   uint32              encSize;
   byte            *encData;
} TpmKey12;

typedef struct {
   TpmPayloadType payload;
   TpmSecret       usageAuth;
   TpmDigest       pubDataDigest;
   uint32           partPrivKeyLen;
   byte        *partPrivKey;
} TpmMigrateAsymKey;


typedef uint32 TpmKeyControl;

#define TpmKey_CONTROL_OWNER_EVICT    ((uint32)0x00000001)


/* 
 * Part 2, section 5.12
 */

typedef struct {
   TpmPubKey         migrationKey;
   TpmMigrateScheme  migrationScheme;
   TpmDigest         digest;
} TpmMigrationKeyAuth;


/* 
 * Part 2, section 11
 */

typedef struct {
   TpmStructVersion      version;
   TpmKeyUsage       keyUsage;
   TpmKeyFlags       keyFlags;
   TpmAuthDataUsage authDataUsage;
   TpmKeyParams       algorithmParms;
   TpmDigest          pubkeyDigest;
   TpmNonce           data;
   Bool            parentPCRStatus;
   uint32              pcrInfoSize;
   byte           *pcrInfo;
} TpmCertifyInfo;

typedef struct {
   TpmStructureTag   tag;
   byte                fill;
   TpmPayloadType    payloadType;
   TpmKeyUsage       keyUsage;
   TpmKeyFlags       keyFlags;
   TpmAuthDataUsage authDataUsage;
   TpmKeyParams       algorithmParms;
   TpmDigest          pubkeyDigest;
   TpmNonce           data;
   Bool            parentPCRStatus;
   uint32              PCRInfoSize;
   byte           *PCRInfo;
   uint32              migrationAuthoritySize;
   byte           *migrationAuthority;
} TpmCertifyInfo2;

typedef struct {                             
   TpmStructVersion     version;
   byte               fixed[4];
   TpmCompositeHash  compositeHash; 
   TpmNonce          externalData;
} TpmQuoteInfo;

typedef struct 
{
   TpmStructureTag  tag;
   byte               fixed[4];
   TpmNonce          externalData;
   TpmPcrInfoShort infoShort;
} TpmQuoteInfo2;



/* 
 * Part 2, section 12
 */

typedef struct {
   TpmStructureTag tag;
   TpmEKType       ekType;
   uint32            blobSize;
   byte         *blob;
} TpmEKBlob;

typedef struct {
   TpmStructureTag  tag;
   TpmSymmetricKey  sessionKey;
   TpmDigest         idDigest;
   TpmPcrInfoShort pcrInfo;
} TpmEKBlobActivate;

typedef struct { 
   TpmStructureTag tag;
   TpmSecret        authValue;
} TpmEKBlobAuth;


typedef struct {
   TpmStructVersion    ver;
   uint32            ordinal;
   TpmChosenIdHash labelPrivCADigest;
   TpmPubKey        identityPubKey;
} TpmIdentityContents;

typedef struct {                           
   uint32         asymSize;
   uint32         symSize;
   TpmKeyParams  asymAlgorithm;
   TpmKeyParams  symAlgorithm;
   byte          *asymBlob;
   byte          *symBlob;
} TpmIdentityReq;

typedef struct {                          
   TpmStructVersion  ver;
   uint32          labelSize;
   uint32          identityBindingSize;
   uint32          endorsementSize;
   uint32          platformSize;
   uint32          conformanceSize;
   TpmPubKey      identityKey;
   byte         *labelArea;
   byte         *identityBinding;
   byte         *endorsementCredential;
   byte         *platformCredential;
   byte         *conformanceCredential;
} TpmIdentityProof;

typedef struct {                        
   TpmSymmetricKey sessionKey;
   TpmDigest        idDigest;
} TpmAsymCaContents;

typedef struct {
   uint32         credSize;
   TpmKeyParams  algorithm;
   byte      *credential;
} TpmSymCaAttestation;


/* 
 * Part 2, section 15
 */

typedef struct {
   TpmStructureTag tag;
   uint64            currentTicks;
   uint16            tickRate;
   TpmNonce         tickNonce;
} TpmCurrentTicks;

/* 
 * Part 2, section 13
 */

typedef uint32 TpmTransportAttributes;

#define TPM_TRANSPORT_ENCRYPT          ((uint32)0x00000001)
#define TPM_TRANSPORT_LOG              ((uint32)0x00000002)
#define TPM_TRANSPORT_EXCLUSIVE        ((uint32)0x00000004)

typedef struct {
   TpmStructureTag        tag;
   TpmTransportAttributes transAttributes;
   TpmAlgorithmId         algId;
   TpmEncScheme           encScheme;
} TpmTransportPublic;

typedef struct { 
   TpmStructureTag    tag;
   TpmAuthData         authData;
   TpmTransportPublic transPublic;
   TpmTransHandle      transHandle;
   TpmNonce            transNonceEven;
   TpmDigest           transDigest;
} TpmTransportInternal;

typedef struct {
   TpmStructureTag tag;
   TpmDigest        parameters;
   TpmDigest        pubKeyHash;
} TpmTransportLogin;

typedef struct {
   TpmStructureTag      tag;
   TpmCurrentTicks      currentTicks;
   TpmDigest             parameters;
   TpmModifierIndicator  locality;
} TpmTransportLogout;

typedef struct {
   TpmStructureTag tag;
   TpmAuthData      authData;
} TpmTransportAuth;

/* 
 * Part 2, section 14
 */

typedef struct {
   TpmStructureTag tag;
   TpmDigest        inputParms;
   TpmCounterValue auditCount;
} TpmAuditEventIn;

typedef struct {
   TpmStructureTag tag;
   TpmCommandCode  ordinal;
   TpmDigest        outputParms;
   TpmCounterValue auditCount;
   TpmErrorCode    returnCode;
} TpmAuditEventOut;


typedef struct TpmContextBlob {
   TpmStructureTag  tag;
   TpmResourceType  resourceType;
   TpmHandle         handle;
   byte               label[16];
   uint32             contextCount;
   TpmDigest         integrityDigest;
   uint32             additionalSize;
   byte          *additionalData;
   uint32             sensitiveSize;
   byte          *sensitiveData;
} TpmContextBlob;

typedef struct TpmContextSensitive {
   TpmStructureTag tag;
   TpmNonce         contextNonce;
   uint32            internalSize;
   byte         *internalData;
} TpmContextSensitive;

/* 
 * Part 2, section 19
 */

typedef uint32 TpmNvIndex;

/* NV index flags
 *
 * From the TPM spec, Part 2, Section 19.1.
 *
 *        3                   2                   1
 *      1 0 9 8 7 6 5 4 3 2 1 0 9 8 7 6 5 4 3 2 1 0 9 8 7 6 5 4 3 2 1 0
 *     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *     |T|P|U|D| resvd |   Purview     |          Index                |
 *     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 */

#define TPM_NV_INDEX_TPM           (0x80000000) // TPM manuf reserved bit
#define TPM_NV_INDEX_PLATFORM      (0x40000000) // Platform manuf reserved bit
#define TPM_NV_INDEX_USER          (0x20000000) // User reserved bit
#define TPM_NV_INDEX_DEFINED       (0x10000000) // "Defined permanently" flag
#define TPM_NV_INDEX_MASK_TPM      (0x80000000) // mask for 'T'
#define TPM_NV_INDEX_MASK_PLATFORM (0x40000000) // mask for 'P'
#define TPM_NV_INDEX_MASK_USER     (0x20000000) // mask for 'U'
#define TPM_NV_INDEX_MASK_DEFINED  (0x10000000) // mask for 'D'
#define TPM_NV_INDEX_MASK_RESERVED (0x0f000000) // mask for reserved bits
#define TPM_NV_INDEX_MASK_PURVIEW  (0x00ff0000) // mask for purview byte
#define TPM_NV_INDEX_MASK_INDEX    (0x0000ffff) // mask for index byte

#define TPM_NV_INDEX_LOCK              ((uint32)0xffffffff)
#define TPM_NV_INDEX0                  ((uint32)0x00000000)
#define TPM_NV_INDEX_DIR               ((uint32)0x10000001)
#define TPM_NV_INDEX_EKCert            ((uint32)0x0000f000)
#define TPM_NV_INDEX_TPM_CC            ((uint32)0x0000f001)
#define TPM_NV_INDEX_PlatformCert      ((uint32)0x0000f002)
#define TPM_NV_INDEX_Platform_CC       ((uint32)0x0000f003)
// The following define ranges of reserved indices.
#define TPM_NV_INDEX_TPMLIB_BASE          ((uint32)0x00011100)
#define TPM_NV_INDEX_PC_BASE           ((uint32)0x00011200)
#define TPM_NV_INDEX_SERVER_BASE       ((uint32)0x00011300)
#define TPM_NV_INDEX_MOBILE_BASE       ((uint32)0x00011400)
#define TPM_NV_INDEX_PERIPHERAL_BASE   ((uint32)0x00011500)
#define TPM_NV_INDEX_GROUP_RESV_BASE   ((uint32)0x00010000)


typedef uint32 TpmNvPerAttributes;

#define TPM_NV_PER_READ_STCLEAR        (((uint32)1)<<31)
#define TPM_NV_PER_AUTHREAD            (((uint32)1)<<18)
#define TPM_NV_PER_OWNERREAD           (((uint32)1)<<17)
#define TPM_NV_PER_PPREAD              (((uint32)1)<<16)
#define TPM_NV_PER_GLOBALLOCK          (((uint32)1)<<15)
#define TPM_NV_PER_WRITE_STCLEAR       (((uint32)1)<<14)
#define TPM_NV_PER_WRITEDEFINE         (((uint32)1)<<13)
#define TPM_NV_PER_WRITEALL            (((uint32)1)<<12)
#define TPM_NV_PER_AUTHWRITE           (((uint32)1)<<2)
#define TPM_NV_PER_OWNERWRITE          (((uint32)1)<<1)
#define TPM_NV_PER_PPWRITE             (((uint32)1)<<0)

typedef struct {
   TpmStructureTag     tag;
   TpmNvPerAttributes attributes;
} TpmNvAttributes;


typedef struct {
   TpmStructureTag  tag;
   TpmNvIndex       nvIndex;
   TpmPcrInfoShort pcrInfoRead;
   TpmPcrInfoShort pcrInfoWrite;
   TpmNvAttributes  permission;
   Bool           bReadSTClear;
   Bool           bWriteSTClear;
   Bool           bWriteDefine;
   uint32             dataSize;
} TpmNvDataPublic;

typedef struct {
   TpmStructureTag  tag;
   TpmNvDataPublic pubInfo;
   TpmAuthData       authValue;
   byte          *data;
} TpmNvDataSensitive;


/* 
 * Part 2, section 20
 */

/* 
 * Part 2, section 20.3
 */
#define TPM_DELEGATE_SetOrdinalAuditStatus          (((uint32)1)<<30)
#define TPM_DELEGATE_DirWriteAuth                   (((uint32)1)<<29)
#define TPM_DELEGATE_CMK_ApproveMA                  (((uint32)1)<<28)
#define TPM_DELEGATE_NV_WriteValue                  (((uint32)1)<<27)
#define TPM_DELEGATE_CMK_CreateTicket               (((uint32)1)<<26)
#define TPM_DELEGATE_NV_ReadValue                   (((uint32)1)<<25)
#define TPM_DELEGATE_Delegate_LoadOwnerDelegation   (((uint32)1)<<24)
#define TPM_DELEGATE_DAA_Join                       (((uint32)1)<<23)
#define TPM_DELEGATE_AuthorizeMigrationKey          (((uint32)1)<<22)
#define TPM_DELEGATE_CreateMaintenanceArchive       (((uint32)1)<<21)
#define TPM_DELEGATE_LoadMaintenanceArchive         (((uint32)1)<<20)
#define TPM_DELEGATE_KillMaintenanceFeature         (((uint32)1)<<19)
#define TPM_DELEGATE_OwnerReadInternalPub           (((uint32)1)<<18)
#define TPM_DELEGATE_ResetLockValue                 (((uint32)1)<<17)
#define TPM_DELEGATE_OwnerClear                     (((uint32)1)<<16)
#define TPM_DELEGATE_DisableOwnerClear              (((uint32)1)<<15)
#define TPM_DELEGATE_NV_DefineSpace                 (((uint32)1)<<14)
#define TPM_DELEGATE_OwnerSetDisable                (((uint32)1)<<13)
#define TPM_DELEGATE_SetCapability                  (((uint32)1)<<12)
#define TPM_DELEGATE_MakeIdentity                   (((uint32)1)<<11)
#define TPM_DELEGATE_ActivateIdentity               (((uint32)1)<<10)
#define TPM_DELEGATE_OwnerReadPubek                 (((uint32)1)<<9)
#define TPM_DELEGATE_DisablePubekRead               (((uint32)1)<<8)
#define TPM_DELEGATE_SetRedirection                 (((uint32)1)<<7)
#define TPM_DELEGATE_FieldUpgrade                   (((uint32)1)<<6)
#define TPM_DELEGATE_Delegate_UpdateVerification    (((uint32)1)<<5)
#define TPM_DELEGATE_CreateCounter                  (((uint32)1)<<4)
#define TPM_DELEGATE_ReleaseCounterOwner            (((uint32)1)<<3)
#define TPM_DELEGATE_DelegateManage                 (((uint32)1)<<2)
#define TPM_DELEGATE_Delegate_CreateOwnerDelegation (((uint32)1)<<1)
#define TPM_DELEGATE_DAA_Sign                       (((uint32)1)<<0)

/* 
 * Part 2, section 20.3
 */
#define TPM_KEY_DELEGATE_CMK_ConvertMigration       (((uint32)1)<<28)
#define TPM_KEY_DELEGATE_TickStampBlob              (((uint32)1)<<27)
#define TPM_KEY_DELEGATE_ChangeAuthAsymStart        (((uint32)1)<<26)
#define TPM_KEY_DELEGATE_ChangeAuthAsymFinish       (((uint32)1)<<25)
#define TPM_KEY_DELEGATE_CMK_CreateKey              (((uint32)1)<<24)
#define TPM_KEY_DELEGATE_MigrateKey                 (((uint32)1)<<23)
#define TPM_KEY_DELEGATE_LoadKey2                   (((uint32)1)<<22)
#define TPM_KEY_DELEGATE_EstablishTransport         (((uint32)1)<<21)
#define TPM_KEY_DELEGATE_ReleaseTransportSigned     (((uint32)1)<<20)
#define TPM_KEY_DELEGATE_Quote2                     (((uint32)1)<<19)
#define TPM_KEY_DELEGATE_Sealx                      (((uint32)1)<<18)
#define TPM_KEY_DELEGATE_MakeIdentity               (((uint32)1)<<17)
#define TPM_KEY_DELEGATE_ActivateIdentity           (((uint32)1)<<16)
#define TPM_KEY_DELEGATE_GetAuditDigestSigned       (((uint32)1)<<15)
#define TPM_KEY_DELEGATE_Sign                       (((uint32)1)<<14)
#define TPM_KEY_DELEGATE_CertifyKey2                (((uint32)1)<<13)
#define TPM_KEY_DELEGATE_CertifyKey                 (((uint32)1)<<12)
#define TPM_KEY_DELEGATE_CreateWrapKey              (((uint32)1)<<11)
#define TPM_KEY_DELEGATE_CMK_CreateBlob             (((uint32)1)<<10)
#define TPM_KEY_DELEGATE_CreateMigrationBlob        (((uint32)1)<<9)
#define TPM_KEY_DELEGATE_ConvertMigrationBlob       (((uint32)1)<<8)
#define TPM_KEY_DELEGATE_CreateKeyDelegation        (((uint32)1)<<7)
#define TPM_KEY_DELEGATE_ChangeAuth                 (((uint32)1)<<6)
#define TPM_KEY_DELEGATE_GetPubKey                  (((uint32)1)<<5)
#define TPM_KEY_DELEGATE_UnBind                     (((uint32)1)<<4)
#define TPM_KEY_DELEGATE_Quote                      (((uint32)1)<<3)
#define TPM_KEY_DELEGATE_Unseal                     (((uint32)1)<<2)
#define TPM_KEY_DELEGATE_Seal                       (((uint32)1)<<1)
#define TPM_KEY_DELEGATE_LoadKey                    (((uint32)1)<<0)

typedef uint32 TpmFamilyVerification;

typedef uint32 TpmFamilyId;

typedef uint32 TpmDelegateIndex;

typedef uint32 TpmFamilyOperation;
#define TPM_FAMILY_CREATE              ((uint32)0x00000001)
#define TPM_FAMILY_ENABLE              ((uint32)0x00000002)
#define TPM_FAMILY_ADMIN               ((uint32)0x00000003)
#define TPM_FAMILY_INVALIDATE          ((uint32)0x00000004)

typedef uint32 TpmFamilyFlags;
#define TPM_FAMFLAG_DELEGATE_ADMIN_LOCK   (((uint32)1)<<1)
#define TPM_FAMFLAG_ENABLE                (((uint32)1)<<0)

typedef struct {
   byte label;
} TpmFamilyLabel;

typedef struct {
   TpmStructureTag       tag;
   TpmFamilyLabel        label;
   TpmFamilyId           familyID;
   TpmFamilyVerification verificationCount;
   TpmFamilyFlags        flags;
} TpmFamilyTableEntry;


#define TPM_NUM_FAMILY_TABLE_ENTRY_MIN 8

typedef struct {
   TpmFamilyTableEntry FamTableRow[TPM_NUM_FAMILY_TABLE_ENTRY_MIN];
} TpmFamilyTable;


typedef struct {
   byte label;
} TpmDelegateLabel;


typedef uint32 TpmDelegateType;
#define TPM_DEL_OWNER_BITS             ((uint32)0x00000001)
#define TPM_DEL_KEY_BITS               ((uint32)0x00000002)

typedef struct {
   TpmStructureTag tag;
   TpmDelegateType delegateType;
   uint32            per1;
   uint32            per2;
} TpmDelegations;

typedef struct {
   TpmStructureTag       tag;
   TpmDelegateLabel      label;
   TpmPcrInfoShort      pcrInfo;
   TpmDelegations         permissions;
   TpmFamilyId           familyID;
   TpmFamilyVerification verificationCount;
} TpmDelegatePublic;

typedef struct {
   TpmStructureTag   tag;
   TpmDelegatePublic pub;
   TpmSecret          authValue;
} TpmDelegateTableRow;


#define TPM_NUM_DELEGATE_TABLE_ENTRY_MIN 2
typedef struct {
   TpmDelegateTableRow delRow[TPM_NUM_DELEGATE_TABLE_ENTRY_MIN];
} TpmDelegateTable;

typedef struct { 
   TpmStructureTag tag;
   TpmSecret        authValue;
} TpmDelegateSensitive;

typedef struct {
   TpmStructureTag   tag;
   TpmDelegatePublic pub;
   TpmDigest          integrityDigest;
   uint32              additionalSize;
   byte           *additionalArea;
   uint32              sensitiveSize;
   byte           *sensitiveArea;
} TpmDelegateOwnerBlob;

typedef struct { 
   TpmStructureTag   tag;
   TpmDelegatePublic pub;
   TpmDigest          integrityDigest;
   TpmDigest          pubKeyDigest;
   uint32              additionalSize;
   byte           *additionalArea;
   uint32              sensitiveSize;
   byte           *sensitiveArea;
} TpmDelegateKeyBlob;


/* 
 * Part 2, section 21.1
 */

typedef uint32 TpmCapabilityArea;                         
#define TPM_CAP_ORD                    ((uint32)0x00000001) 
#define TPM_CAP_ALG                    ((uint32)0x00000002) 
#define TPM_CAP_PID                    ((uint32)0x00000003) 
#define TPM_CAP_FLAG                   ((uint32)0x00000004) 
#define TPM_CAP_PROPERTY               ((uint32)0x00000005) 
#define TPM_CAP_VERSION                ((uint32)0x00000006) 
#define TPM_CAP_KEY_HANDLE             ((uint32)0x00000007) 
#define TPM_CAP_CHECK_LOADED           ((uint32)0x00000008) 
#define TPM_CAP_SYM_MODE               ((uint32)0x00000009)
#define TPM_CAP_KEY_STATUS             ((uint32)0x0000000C)
#define TPM_CAP_NV_LIST                ((uint32)0x0000000D)
#define TPM_CAP_MFR                    ((uint32)0x00000010)
#define TPM_CAP_NV_INDEX               ((uint32)0x00000011)
#define TPM_CAP_TRANS_ALG              ((uint32)0x00000012)
#define TPM_CAP_HANDLE                 ((uint32)0x00000014)
#define TPM_CAP_TRANS_ES               ((uint32)0x00000015)
#define TPM_CAP_AUTH_ENCRYPT           ((uint32)0x00000017)
#define TPM_CAP_SELECT_SIZE            ((uint32)0x00000018)
#define TPM_CAP_DA_LOGIC               ((uint32)0x00000019)
#define TPM_CAP_VERSION_VAL            ((uint32)0x0000001A)

/* 
 * Part 2, section 21.1 
 */
#define TPM_CAP_FLAG_PERMANENT         ((uint32)0x00000108)
#define TPM_CAP_FLAG_VOLATILE          ((uint32)0x00000109)

/* 
 * Part 2, section 21.2
 */

#define TPM_CAP_PROP_PCR               ((uint32)0x00000101) 
#define TPM_CAP_PROP_DIR               ((uint32)0x00000102) 
#define TPM_CAP_PROP_MANUFACTURER      ((uint32)0x00000103) 
#define TPM_CAP_PROP_KEYS              ((uint32)0x00000104)
#define TPM_CAP_PROP_SLOTS             (TPM_CAP_PROP_KEYS)
#define TPM_CAP_PROP_MIN_COUNTER       ((uint32)0x00000107)
#define TPM_CAP_PROP_AUTHSESS          ((uint32)0x0000010A)
#define TPM_CAP_PROP_TRANSSESS         ((uint32)0x0000010B)
#define TPM_CAP_PROP_COUNTERS          ((uint32)0x0000010C)
#define TPM_CAP_PROP_MAX_AUTHSESS      ((uint32)0x0000010D)
#define TPM_CAP_PROP_MAX_TRANSSESS     ((uint32)0x0000010E)
#define TPM_CAP_PROP_MAX_COUNTERS      ((uint32)0x0000010F)
#define TPM_CAP_PROP_MAX_KEYS          ((uint32)0x00000110)
#define TPM_CAP_PROP_OWNER             ((uint32)0x00000111)
#define TPM_CAP_PROP_CONTEXT           ((uint32)0x00000112)
#define TPM_CAP_PROP_MAX_CONTEXT       ((uint32)0x00000113)
#define TPM_CAP_PROP_FAMILYROWS        ((uint32)0x00000114)
#define TPM_CAP_PROP_TIS_TIMEOUT       ((uint32)0x00000115)
#define TPM_CAP_PROP_STARTUP_EFFECT    ((uint32)0x00000116)
#define TPM_CAP_PROP_DELEGATE_ROW      ((uint32)0x00000117)
#define TPM_CAP_PROP_MAX_DAASESS       ((uint32)0x00000119)
#define TPM_CAP_PROP_DAA_MAX           TPM_CAP_PROP_MAX_DAASESS
#define TPM_CAP_PROP_DAASESS           ((uint32)0x0000011A)
#define TPM_CAP_PROP_SESSION_DAA       TPM_CAP_PROP_DAASESS
#define TPM_CAP_PROP_CONTEXT_DIST      ((uint32)0x0000011B)
#define TPM_CAP_PROP_DAA_INTERRUPT     ((uint32)0x0000011C)
#define TPM_CAP_PROP_SESSIONS          ((uint32)0x0000011D)
#define TPM_CAP_PROP_MAX_SESSIONS      ((uint32)0x0000011E)
#define TPM_CAP_PROP_CMK_RESTRICTION   ((uint32)0x0000011F)
#define TPM_CAP_PROP_DURATION          ((uint32)0x00000120)
#define TPM_CAP_PROP_ACTIVE_COUNTER    ((uint32)0x00000122)
#define TPM_CAP_PROP_NV_AVAILABLE      ((uint32)0x00000123)
#define TPM_CAP_PROP_INPUT_BUFFER      ((uint32)0x00000124)


// Part 2, section 21.4: SetCapability Values
#define TPM_SET_PERM_FLAGS             ((uint32)0x00000001)
#define TPM_SET_PERM_DATA              ((uint32)0x00000002)
#define TPM_SET_STCLEAR_FLAGS          ((uint32)0x00000003)
#define TPM_SET_STCLEAR_DATA           ((uint32)0x00000004)
#define TPM_SET_STANY_FLAGS            ((uint32)0x00000005)
#define TPM_SET_STANY_DATA             ((uint32)0x00000006)
#define TPM_SET_VENDOR                 ((uint32)0x00000007)


/* 
 * Part 2, section 21.6
 */
typedef struct {
   TpmStructureTag tag;
   TpmVersion       version;
   uint16            specLevel;
   byte              errataRev;
   byte              tpmVendorID[4];
   uint16            vendorSpecificSize;
   byte         *vendorSpecific;
} TpmCapVersionInfo;


/* 
 * Part 2, section 21.9
 */
typedef byte TpmDaState;
#define TPM_DA_STATE_INACTIVE          (0x00)
#define TPM_DA_STATE_ACTIVE            (0x01)

/* 
 * Part 2, section 21.10
 */
typedef struct {
   TpmStructureTag tag;
   uint32            actions;
} TpmDaActionType;
#define TPM_DA_ACTION_TIMEOUT          ((uint32)0x00000001)
#define TPM_DA_ACTION_DISABLE          ((uint32)0x00000002)
#define TPM_DA_ACTION_DEACTIVATE       ((uint32)0x00000004)
#define TPM_DA_ACTION_FAILURE_MODE     ((uint32)0x00000008)

/* 
 * Part 2, section 21.7
 */
typedef struct {
   TpmStructureTag  tag;
   TpmDaState       state;
   uint16             currentCount;
   uint16             threshholdCount;
   TpmDaActionType actionAtThreshold;
   uint32             actionDependValue;
   uint32             vendorDataSize;
   byte          *vendorData;
} TpmDaInfo;

/* 
 * Part 2, section 21.8
 */
typedef struct {
   TpmStructureTag  tag;
   TpmDaState       state;
   TpmDaActionType actionAtThreshold;
   uint32             vendorDataSize;
   byte          *vendorData;
} TpmDaInfoLimited;

/* 
 * Part 2, section 22
 */

#define TPM_DAA_SIZE_r0                (43)
#define TPM_DAA_SIZE_r1                (43)
#define TPM_DAA_SIZE_r2                (128)
#define TPM_DAA_SIZE_r3                (168)
#define TPM_DAA_SIZE_r4                (219)
#define TPM_DAA_SIZE_NT                (20)
#define TPM_DAA_SIZE_v0                (128)
#define TPM_DAA_SIZE_v1                (192)
#define TPM_DAA_SIZE_NE                (256)
#define TPM_DAA_SIZE_w                 (256)
#define TPM_DAA_SIZE_issuerModulus     (256)
#define TPM_DAA_power0                 (104)
#define TPM_DAA_power1                 (1024)

typedef struct {
   TpmStructureTag tag;
   TpmDigest        DAA_digest_R0;
   TpmDigest        DAA_digest_R1;
   TpmDigest        DAA_digest_S0;
   TpmDigest        DAA_digest_S1;
   TpmDigest        DAA_digest_n;
   TpmDigest        DAA_digest_gamma;
   byte              DAA_generic_q[26];
} TpmDaaIssuer;


typedef struct {
   TpmStructureTag tag;
   TpmDigest        DAA_digestIssuer;
   TpmDigest        DAA_digest_v0;
   TpmDigest        DAA_digest_v1;
   TpmDigest        DAA_rekey;
   uint32            DAA_count;
} TpmDaaTpm;

typedef struct {
   TpmStructureTag    tag;
   TpmDigest           DAA_digestContext;
   TpmDigest           DAA_digest;
   TpmDaaContextSeed   DAA_contextSeed;
   byte                 DAA_scratch[256];
   byte                 DAA_stage;
} TpmDaaContext;

typedef struct {
   byte       DAA_join_u0[128];
   byte       DAA_join_u1[138];
   TpmDigest DAA_digest_n0;
} TpmDaaJoinData;

typedef struct {
   TpmStructureTag tag;
   TpmResourceType resourceType;
   byte              label[16];
   TpmDigest        blobIntegrity;
   uint32            additionalSize;
   byte         *additionalData;
   uint32            sensitiveSize;
   byte         *sensitiveData;
} TpmDaaBlob;

typedef struct {
   TpmStructureTag tag;
   uint32            internalSize;
   byte         *internalData;
} TpmDaaSensitive;



/* 
 * Part 2, section 23
 * 
 * This section of the TPM spec defines exactly one value but does not
 * give it a name. The definition of TPM_SetRedirection in Part3
 * refers to exactly one name but does not give its value. We join
 * them here.
 */
#define TPM_REDIR_GPIO              (0x00000001)


/* 
 * Part 2, section 24.6
 * Deprecated by TPM 1.2 spec
 */

typedef uint32 TpmSymMode;
#define TPM_SYM_MODE_ECB            (0x00000001)
#define TPM_SYM_MODE_CBC            (0x00000002)
#define TPM_SYM_MODE_CFB            (0x00000003)

#pragma pack(pop)
#endif // _TPM_LIB_SPEC_H_


