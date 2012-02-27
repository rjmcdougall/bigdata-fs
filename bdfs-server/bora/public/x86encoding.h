/* **********************************************************
 * Copyright 2006 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * x86encoding.h --
 *
 *	Definitions for x86 instruction encodings.
 */

#ifndef _X86ENCODING_H_
#define _X86ENCODING_H_

#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_VMCORE
#define INCLUDE_ALLOW_USERLEVEL
#include "includeCheck.h"

/* modrm byte. */
#define MODRM_MOD(_m)  (((_m) >> 6) & 0x3)
#define MODRM_REG(_m)  (((_m) >> 3) & 0x7)
#define MODRM_RM(_m)   (((_m) >> 0) & 0x7)

/*
 *----------------------------------------------------------------------
 *
 * MNEM -- opcode mnemonics
 *
 *----------------------------------------------------------------------
 */
#define NO_SEGMENT_OVERRIDE  (-1)
#define MNEM_PREFIX_CS     0x2e
#define MNEM_PREFIX_SS     0x36
#define MNEM_PREFIX_DS     0x3e
#define MNEM_PREFIX_ES     0x26
#define MNEM_PREFIX_FS     0x64
#define MNEM_PREFIX_GS     0x65

#define MNEM_PREFIX_REX_W  0x48

#define MNEM_PREFIX_OPSIZE 0x66
#define MNEM_PREFIX_ASIZE  0x67
#define MNEM_PREFIX_LOCK   0xF0
#define MNEM_PREFIX_REPN   0xf2
#define MNEM_PREFIX_REP    0xf3

#define MNEM_TEST_IMM8     0xf6
#define MNEM_TEST_IMMV     0xf7

#define MNEM_OPCODE_ESC    0x0f  /* Two byte instruction escape ("prefix"). */
#define MNEM_ADC           0x13
#define MNEM_ADD           0x03
#define MNEM_AND           0x23
#define MNEM_CMP           0x3b
#define MNEM_CMP_RM_REG    0x39
#define MNEM_CMP_RM_REG8   0x38
#define MNEM_CMP_RM8_IMM8  0x80
#define MNEM_CMP_RM_IMM    0x81
#define MNEM_CMP_RM_IMM8   0x83
#define MNEM_CMP_EAX       0x3d
#define MNEM_SBB           0x1b
#define MNEM_SUB           0x2b
#define MNEM_NOT8          0xf6
#define MNEM_NOT           0xf7
#define MNEM_MUL           0xf7
#define MNEM_DIV           0xf7
#define MNEM_OR            0x0B
#define MNEM_OR_RM8_IMM8   0x80

#define MNEM_PUSH_EAX      0x50
#define MNEM_PUSH_ECX      0x51
#define MNEM_PUSH_EDX      0x52
#define MNEM_PUSH_EBX      0x53
#define MNEM_PUSH_ESP      0x54
#define MNEM_PUSH_EBP      0x55
#define MNEM_PUSH_ESI      0x56
#define MNEM_PUSH_EDI      0x57

#define MNEM_POP_EAX       0x58
#define MNEM_POP_ECX       0x59
#define MNEM_POP_EDX       0x5A
#define MNEM_POP_EBX       0x5B
#define MNEM_POP_ESP       0x5C
#define MNEM_POP_EBP       0x5D
#define MNEM_POP_ESI       0x5E
#define MNEM_POP_EDI       0x5F
#define MNEM_POP_MEM       0x8F

#define MNEM_POP_SS        0x17
#define MNEM_MOVE_RM_SEG   0x8E

#define MNEM_NOP           0x90
#define MNEM_MOVE_REG_RM   0x89
#define MNEM_MOVE_RM_REG   0x8b

#define MNEM_PUSH          0x68
#define MNEM_PUSHF         0x9c
#define MNEM_POPF          0x9d
#define MNEM_PUSHA         0x60
#define MNEM_POPA          0x61

#define MNEM_JCC_JA        0x77
#define MNEM_JCC_JAE       0x73
#define MNEM_JCC_JB        0x72
#define MNEM_JCC_JBE       0x76
#define MNEM_JCC_JC        0x72
#define MNEM_JCC_JCXZ      0xe3
#define MNEM_JCC_JECXZ     0xe3
#define MNEM_JCC_JE        0x74
#define MNEM_JCC_JG        0x7f
#define MNEM_JCC_JGE       0x7d
#define MNEM_JCC_JL        0x7c
#define MNEM_JCC_JLE       0x7e
#define MNEM_JCC_JNA       0x76
#define MNEM_JCC_JNAE      0x72
#define MNEM_JCC_JNB       0x73
#define MNEM_JCC_JNBE      0x77
#define MNEM_JCC_JNC       0x73
#define MNEM_JCC_JNE       0x75
#define MNEM_JCC_JNG       0x7e
#define MNEM_JCC_JNGE      0x7c
#define MNEM_JCC_JNL       0x7d
#define MNEM_JCC_JNLE      0x7f
#define MNEM_JCC_JNO       0x71
#define MNEM_JCC_JNP       0x7b
#define MNEM_JCC_JNS       0x79
#define MNEM_JCC_JNZ       0x75
#define MNEM_JCC_JO        0x70
#define MNEM_JCC_JP        0x7a
#define MNEM_JCC_JPE       0x7a
#define MNEM_JCC_JPO       0x7b
#define MNEM_JCC_JS        0x78
#define MNEM_JCC_JZ        0x74

/* FPU opcodes */
#define MNEM_FNSAVE        0xdd    /* MNEM_FNSAVE:  0xdd /6 */
#define MNEM_FRSTOR        0xdd    /* MNEM_FRSTOR:  0xdd /4 */
#define MNEM_FNSTENV       0xd9    /* MNEM_FNSTENV: 0xd9 /6 */
#define MNEM_FLDENV        0xd9    /* MNEM_FLDENV:  0xd9 /4 */
#define MNEM_FXRSTOR       0xae    /* MNEM_FXRSTOR: MNEM_OPCODE_ESC 0xae /1 */
#define MNEM_FXSAVE        0xae    /* MNEM_FXSAVE:  MNEM_OPCODE_ESC 0xae /0 */
#define MNEM_FWAIT         0x9b

#define MNEM_LONG_JCC_JB   0x820f
#define MNEM_LONG_JCC_JC   0x820f
#define MNEM_LONG_JCC_JNC  0x830f
#define MNEM_LONG_JCC_JAE  0x830f
#define MNEM_LONG_JCC_JZ   0x840f
#define MNEM_LONG_JCC_JNE  0x850f
#define MNEM_LONG_JCC_JE   0x840f
#define MNEM_LONG_JCC_JNZ  0x850f
#define MNEM_LONG_JCC_JBE  0x860f
#define MNEM_LONG_JCC_JA   0x870f
#define MNEM_LONG_JCC_JS   0x880f
#define MNEM_RDTSC_EDXEAX  0x310f
#define MNEM_RDPMC_EDXEAX  0x330f
#define MNEM_CMPXCHG8      0xB00f
#define MNEM_CMPXCHG       0xB10f
#define MNEM_CMPXCHG8B     0xc70f
#define MNEM_CPUID         0xa20f

#define MNEM_MOV_STORE_RM_8        0x88
#define MNEM_MOV_STORE_RM_32       0x89
#define MNEM_MOV_LOAD_RM_8         0x8a
#define MNEM_MOV_LOAD_RM_32        0x8b
#define MNEM_MOV_STORE_IMM_RM_8    0xc6
#define MNEM_MOV_STORE_IMM_RM_32   0xc7
#define MNEM_OR_REG8_RM8           0x08
#define MNEM_MOV_STORE_IMM_R11     0xbb

#define MNEM_SAHF                  0x9e
#define MNEM_LAHF                  0x9f

#define MNEM_MOV_LOAD_AL_MOFF_8    0xa0
#define MNEM_MOV_LOAD_EAX_MOFF_32  0xa1
#define MNEM_MOV_STORE_MOFF_AL_8   0xa2
#define MNEM_MOV_STORE_MOFF_EAX_32 0xa3

#define MNEM_REX0   0x40
#define MNEM_REXB   0x41
#define MNEM_REXX   0x42
#define MNEM_REXR   0x44
#define MNEM_REXW   0x48

/*
 * opcode with rep prefix
 */
#define MNEM_MOVSB         0xa4
#define MNEM_MOVS          0xa5
#define MNEM_CMPSB         0xa6
#define MNEM_CMPS          0xa7
#define MNEM_STOSB         0xaa
#define MNEM_STOS          0xab
#define MNEM_LODSB         0xac
#define MNEM_LODS          0xad
#define MNEM_SCASB         0xae
#define MNEM_SCAS          0xaf

#define MNEM_CALL_NEAR     0xe8
#define MNEM_JUMP_LONG     0xe9
#define MNEM_JUMP_FAR      0xea
#define MNEM_JUMP_SHORT    0xeb
#define MNEM_JUMP_INDIRECT 0xff
#define MNEM_CALL_INDIRECT 0xff

#define MNEM_LEA           0x8d
#define MNEM_LOOP          0xe2
#define MNEM_LOOPZ         0xe1
#define MNEM_LOOPNZ        0xe0

#define MNEM_RET           0xc3
#define MNEM_RET_IMM       0xc2
#define MNEM_CLI           0xfa
#define MNEM_STI           0xfb
#define MNEM_INT3          0xcc
#define MNEM_INTO          0xce
#define MNEM_INTN          0xcd
#define MNEM_IRET          0xcf
#define MNEM_RETFAR        0xcb
#define MNEM_RETFAR_IMM16  0xca
#define MNEM_FARCALL_AP    0x9a
#define MNEM_HLT           0xf4
#define MNEM_AAA           0x37


/* In/Out mnemonics. */
#define MNEM_IN_AL_IMM     0xe4
#define MNEM_IN_EAX_IMM    0xe5
#define MNEM_IN_AL_DX      0xec
#define MNEM_IN_EAX_DX     0xed
#define MNEM_OUT_AL_IMM    0xe6
#define MNEM_OUT_EAX_IMM   0xe7
#define MNEM_OUT_AL_DX     0xee
#define MNEM_OUT_EAX_DX    0xef
#define MNEM_INSB          0x6c
#define MNEM_INSD          0x6d
#define MNEM_OUTSB         0x6e
#define MNEM_OUTSD         0x6f

/*
 * 2-byte mnemonics
 */
#define MNEM_REP_STOS          (MNEM_PREFIX_REP | (MNEM_STOS << 8))
#define MNEM_REP_MOVS          (MNEM_PREFIX_REP | (MNEM_MOVS << 8))
#define MNEM_MOVUPS_TO_MODRM   0x110f
#define MNEM_MOVUPS_FROM_MODRM 0x100f
#define MNEM_MOVNTPS           0x2b0f
#define MNEM_MOVSX8            0xbe0f
#define MNEM_MOVSX16           0xbf0f
#define MNEM_MOVZX8            0xb60f
#define MNEM_MOVZX16           0xb70f
#define MNEM_MOV_TO_CR         0x220f
#define MNEM_MOV_FROM_CR       0x200f
#define MNEM_MOV_TO_DR         0x230f
#define MNEM_MOV_FROM_DR       0x210f
#define MNEM_PAUSE             0x90f3
#define MNEM_SETO              0x900f
#define MNEM_SETB              0x920f
#define MNEM_SETC              0x920f
#define MNEM_SETZ              0x940f
#define MNEM_SETNZ             0x950f
#define MNEM_SETA              0x970f


#define MNEM_SYSENTER          0x340f
#define MNEM_SYSEXIT           0x350f
#define MNEM_SYSCALL           0x050f
#define MNEM_SYSRET            0x070f
#define MNEM_UD2               0x0b0f
#define MNEM_LSL               0x030f
#define MNEM_RDMSR             0x320f
#define MNEM_WRMSR             0x300f

/*
 * 3-byte mnemonics
 */
#define MNEM_VMCALL            0xc1010f
#define MNEM_VMRUN             0xd8010f
#define MNEM_VMMCALL           0xd9010f
#define MNEM_VMLOAD            0xda010f
#define MNEM_VMSAVE            0xdb010f
#define MNEM_STGI              0xdc010f
#define MNEM_CLGI              0xdd010f
#define MNEM_SKINIT            0xde010f
#define MNEM_INVLPGA           0xdf010f
#define MNEM_RDTSCP            0xf9010f

#define MODRM_A_D              0xC2
#define MODRM_RM_RIPREL        5

/*
 * VEX and XOP mnemonics
 */
#define MNEM_VEX2     0xc5
#define MNEM_VEX3     0xc4
#define MNEM_XOP      0x8f

#define VEX_M5_0F     1
#define VEX_M5_0F_38  2
#define VEX_M5_0F_3A  3
#define XOP_M5_IMM    8
#define XOP_M5        9

#define VEX_PP_NONE   0
#define VEX_PP_66     1
#define VEX_PP_F3     2
#define VEX_PP_F2     3

#define MNEM_VANDPD   0x54
#define MNEM_VANDNPD  0x55

#endif // ifndef _X86ENCODING_H_
