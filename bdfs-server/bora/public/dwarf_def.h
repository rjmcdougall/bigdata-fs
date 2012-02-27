/* **********************************************************
 * Copyright (C) 1998-2005 VMware, Inc.
 * All Rights Reserved
 * **********************************************************/

#ifndef _DWARF_DEF_H_
#define _DWARF_DEF_H_

/*
 * dwarf_def.h --
 *
 *	Parts of dwarf headers we need in assembly to generate
 *      proper debugging information for stack unwinding.
 *
 *      DWARF Debugging Information Format, UNIX International
 *      Programming Languages SIG Revision: 2.0.0 (July 27, 1993),
 *      Industry Review Draft
 */

#define DW_TAG_formal_parameter	0x05

#define DW_TAG_pointer_type	0x0F
#define DW_TAG_reference_type	0x10
#define DW_TAG_compile_unit	0x11
#define DW_TAG_string_type	0x12
#define DW_TAG_structure_type	0x13

#define DW_TAG_base_type	0x24

#define DW_TAG_subprogram	0x2E

#define DW_CHILDREN_no		0x00
#define DW_CHILDREN_yes		0x01

#define DW_AT_sibling		0x01
#define DW_AT_location		0x02
#define DW_AT_name		0x03

#define DW_AT_byte_size		0x0B

#define DW_AT_stmt_list		0x10
#define DW_AT_low_pc		0x11
#define DW_AT_high_pc		0x12
#define DW_AT_language		0x13

#define DW_AT_comp_dir		0x1B

#define DW_AT_producer		0x25

#define DW_AT_prototyped	0x27

#define DW_AT_decl_file		0x3A
#define DW_AT_decl_line		0x3B
#define DW_AT_declaration	0x3C
#define DW_AT_discr_list	0x3D
#define DW_AT_encoding		0x3E
#define DW_AT_external		0x3F
#define DW_AT_frame_base	0x40

#define DW_AT_static_link	0x48
#define DW_AT_type		0x49

#define DW_FORM_addr		0x01

#define DW_FORM_data4		0x06

#define DW_FORM_block1		0x0A
#define DW_FORM_data1		0x0B
#define DW_FORM_flag		0x0C
#define DW_FORM_sdata		0x0D
#define DW_FORM_strp		0x0E

#define DW_FORM_ref4		0x13

#define DW_ATE_address		0x01
#define DW_ATE_boolean		0x02
#define DW_ATE_complex_float	0x03
#define DW_ATE_float		0x04
#define DW_ATE_signed		0x05
#define DW_ATE_signed_char	0x06
#define DW_ATE_unsigned		0x07
#define DW_ATE_unsigned_char	0x08

#define DW_LANG_C89		0x01

#define DW_X8664_RAX		0
#define DW_X8664_RDX		1
#define DW_X8664_RCX		2
#define DW_X8664_RBX		3
#define DW_X8664_RSI		4
#define DW_X8664_RDI		5
#define DW_X8664_RBP		6
#define DW_X8664_RSP		7
#define DW_X8664_R8		8
#define DW_X8664_R9		9
#define DW_X8664_R10		10
#define DW_X8664_R11		11
#define DW_X8664_R12		12
#define DW_X8664_R13		13
#define DW_X8664_R14		14
#define DW_X8664_R15		15
#define DW_X8664_RA		16

#define DW_OP_reg0		0x50
#define DW_OP_reg1		0x51
#define DW_OP_reg2		0x52
#define DW_OP_reg3		0x53
#define DW_OP_reg4		0x54
#define DW_OP_reg5		0x55
#define DW_OP_reg6		0x56
#define DW_OP_reg7		0x57
#define DW_OP_reg8		0x58

#define DW_OP_reg(reg)		(DW_OP_reg0 + DW_X8664_##reg)

#endif  /* _DWARF_DEF_H_ */
