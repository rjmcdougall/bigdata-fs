/* **********************************************************
 * Copyright 1998 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * vga_reg.h --
 *
 * VGA register definitions
 */

#ifndef _VGA_REG_H_
#define _VGA_REG_H_

#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_USERLEVEL

#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"

/*
 * Fundamental VGA sizes
 *
 * VGA_NUM_BANKS must be 4.  It is hard coded in several places
 * (in unrolled loops, for example).
 *
 * VGA_BANK_SIZE must be 2^16.  It is assumed in the use of uint16
 * for offsets (to cause the correct wraparound).
 */

#define VGA_WINDOW_START	0xa0000
#define VGA_WINDOW_END		0xc0000
#define VGA_MAX_WIDTH		740
#define VGA_MAX_HEIGHT		480

#define VGA_MAX_CHAR_WIDTH      9
#define VGA_MAX_CHAR_HEIGHT     0x40            // Max repeat, doubled.

#define VGA_NUM_BANKS		4		// must be 4, see above
#define VGA_BANK_SIZE		0x10000
#define VGA_FB_SIZE		(VGA_BANK_SIZE * VGA_NUM_BANKS)
#define VGA_NUM_FB_PAGES	(VGA_FB_SIZE / PAGE_SIZE)
#define VGA_FONT_BANK		2
#define VGA_NUM_FONTS		8
#define VGA_FONT_SIZE		(VGA_BANK_SIZE / VGA_NUM_FONTS)
#define VGA_FONT_CHAR_SIZE	(VGA_FONT_SIZE / 256)

#define VGA_RGB_SIZE		6		// 6 bits per RGB value
#define	VGA_MAX_PSEUDOCOLORS	256


/*
 * IO ports
 */

#define VGAREG_AT_WRITE_PORT		0x03c0
#define VGAREG_AT_WRITE_NAME			"attribute write"
#define VGAREG_AT_READ_PORT		0x03c1
#define VGAREG_AT_READ_NAME			"attribute read"
#define VGAREG_STATUS0_PORT		0x03c2
#define VGAREG_STATUS0_NAME			"input status 0"
#define VGAREG_ENABLE_MA_PORT		0x03c3
#define VGAREG_ENABLE_MA_NAME			"enable motherboard adaptor"
#define VGAREG_SEQ_ADDR_PORT		0x03c4
#define VGAREG_SEQ_ADDR_NAME			"sequencer address"
#define VGAREG_SEQ_DATA_PORT		0x03c5
#define VGAREG_SEQ_DATA_NAME			"sequencer data"
#define VGAREG_PM_PORT			0x03c6
#define VGAREG_PM_NAME				"PEL mask"
#define VGAREG_PEL_ADDR_RMODE_PORT	0x03c7
#define VGAREG_PEL_ADDR_RMODE_NAME		"PEL address read mode"
#define VGAREG_PEL_ADDR_WMODE_PORT	0x03c8
#define VGAREG_PEL_ADDR_WMODE_NAME		"PEL address write mode"
#define VGAREG_PEL_DATA_PORT		0x03c9
#define VGAREG_PEL_DATA_NAME			"PEL data"
#define VGAREG_FC_PORT			0x03ca
#define VGAREG_FC_NAME				"feature control"
#define VGAREG_MO_PORT			0x03cc
#define VGAREG_MO_NAME				"misc output"
#define VGAREG_GR_ADDR_PORT		0x03ce
#define VGAREG_GR_ADDR_NAME			"graphics address"
#define VGAREG_GR_DATA_PORT		0x03cf
#define VGAREG_GR_DATA_NAME			"graphics data"
#define VGAREG_CRTC_ADDR_COLOR_PORT	0x03d4
#define VGAREG_CRTC_ADDR_COLOR_NAME		"CRTC address color"
#define VGAREG_CRTC_ADDR_MONO_PORT	0x03b4
#define VGAREG_CRTC_ADDR_MONO_NAME		"CRTC address mono"
#define VGAREG_CRTC_DATA_COLOR_PORT	0x03d5
#define VGAREG_CRTC_DATA_COLOR_NAME		"CRTC data color"
#define VGAREG_CRTC_DATA_MONO_PORT	0x03b5
#define VGAREG_CRTC_DATA_MONO_NAME		"CRTC data mono"
#define VGAREG_STATUS1_COLOR_PORT	0x03da
#define VGAREG_STATUS1_COLOR_NAME		"input status 1 color"
#define VGAREG_STATUS1_MONO_PORT	0x03ba
#define VGAREG_STATUS1_MONO_NAME		"input status 1 mono"
#define VGAREG_ENABLE_AC_PORT		0x46e8
#define VGAREG_ENABLE_AC_NAME			"enable adaptor card"

/*
 * Attribute register address bits
 *
 * XXX
 * VGADOC4b says the 0x20 bit only disables PEL writes, but
 * the Millennium II seems to disable both reads and writes
 * to the attribute controller PEL registers.
 * On the PEL registers, it does seem only to disable writes.
 */

#define AT_ADDR_PEL_ACCESS_DISABLE	0x20
#define AT_ADDR_ADDR			0x1f

/*
 * Attribute registers
 */

#define AT_PALETTE0			0x00
#define AT_PALETTE1			0x01
#define AT_PALETTE2			0x02
#define AT_PALETTE3			0x03
#define AT_PALETTE4			0x04
#define AT_PALETTE5			0x05
#define AT_PALETTE6			0x06
#define AT_PALETTE7			0x07
#define AT_PALETTE8			0x08
#define AT_PALETTE9			0x09
#define AT_PALETTE10			0x0a
#define AT_PALETTE11			0x0b
#define AT_PALETTE12			0x0c
#define AT_PALETTE13			0x0d
#define AT_PALETTE14			0x0e
#define AT_PALETTE15			0x0f
#define AT_NUM_PALETTES			0x10
#define AT_MODE_CONTROL			0x10
#define AT_OVERSCAN_COLOR		0x11
#define AT_COLOR_PLANE_ENABLE		0x12
#define AT_HORIZ_PEL_PANNING		0x13
#define AT_COLOR_SELECT			0x14
#define AT_NUM_REGISTERS		0x15
// There are additional undocumented registers

	// AT_MODE_CONTROL bits
#define ATMC_GRAPHICS			0x01
#define ATMC_MONO			0x02
#define ATMC_FONT_WIDTH_9		0x04
#define ATMC_BLINK			0x08
#define ATMC_256			0x40
#define ATMC_COLOR_SELECT		0x80

	// AT_COLOR_SELECT fields
#define ATCS_LSHIFT			4	// to get into position for use
#define ATCS_MASK0			0xc0	// mask after shift
#define ATCS_MASK1			0xf0	// mask after shift

/*
 * Sequencer registers
 */

#define SEQ_RESET			0x00
#define SEQ_CLOCKING_MODE		0x01
#define SEQ_MAP_MASK			0x02
#define SEQ_CHAR_MAP_SELECT		0x03
#define SEQ_MEMORY_MODE			0x04
#define SEQ_NUM_REGISTERS		0x05

	// SEQ_RESET bits
#define SEQRS_NOT_RESET			0x03

	// SEQ_CLOCKING_MODE bits
#define SEQCM_CHAR_WIDTH_8		0x01
#define SEQCM_X2			0x04
#define SEQCM_STRETCH			0x08
#define SEQCM_X4			0x10
#define SEQCM_DISPLAY_DISABLE		0x20

	// SEQ_CHAR_MAP_SELECT bits
#define SEQCMS_FONT0(x)			(((x) >> 0 & 0x03) | ((x) >> 2 & 0x04))
#define SEQCMS_FONT1(x)			(((x) >> 2 & 0x03) | ((x) >> 3 & 0x04))

	// SEQ_MEMORY_MODE bits
#define SEQMM_TEXT			0x01	// XXX not used by VGA?
#define SEQMM_EXTMEM			0x02	// has > 64k of memory
#define SEQMM_NOT_ODDEVEN		0x04
#define SEQMM_256			0x08

/*
 * Graphics registers
 */

#define GR_SETRESET			0x00
#define GR_SETRESET_ENABLE		0x01
#define GR_COLOR_COMPARE		0x02
#define GR_FUNC				0x03	// usually called "Data Rotate"
#define GR_READ_MAP			0x04
#define GR_MODE				0x05
#define GR_MISC				0x06
#define GR_COLOR_DONT_CARE		0x07
#define GR_BIT_MASK			0x08
#define GR_NUM_REGISTERS		0x09
// There are additional undocumented registers

	// GR_FUNC bits
#define GRF_ROTATE			0x07
#define GRF_OP				0x18
#define GRF_NOP				0x00
#define GRF_AND				0x08
#define GRF_OR				0x10
#define GRF_XOR				0x18

	// GR_MODE bits
#define GRMO_WRITE			0x03
#define GRMO_WRITE0			0x00
#define GRMO_WRITE1			0x01
#define GRMO_WRITE2			0x02
#define GRMO_WRITE3			0x03
#define GRMO_READ			0x08
#define GRMO_READ0			0x00
#define GRMO_READ1			0x08
#define GRMO_ODDEVEN			0x10
#define GRMO_CGA			0x20
#define GRMO_256			0x40

	// GR_MISC bits
#define GRMI_GRAPHICS			0x01
#define GRMI_ODDEVEN			0x02
#define GRMI_MM				0x0c	// memory mapping
#define GRMI_MM_VGA			0x00	// 0xa000-0xbfff
#define GRMI_MM_VGA_GRAPHICS		0x04	// 0xa000-0xafff
#define GRMI_MM_MONO			0x08	// 0xb000-0xb7ff
#define GRMI_MM_CGA			0x0c	// 0xb800-0xbfff

/*
 * CRTC registers
 */

#define CRTC_HORIZ_TOTAL		0x00
#define CRTC_HORIZ_DISPLAY_END		0x01
#define CRTC_HORIZ_BLANK_START		0x02
#define CRTC_HORIZ_BLANK_END		0x03
#define CRTC_HORIZ_RETRACE_START	0x04
#define CRTC_HORIZ_RETRACE_END		0x05
#define CRTC_VERT_TOTAL			0x06
#define CRTC_OVERFLOW			0x07
#define CRTC_PRESET_ROW_SCAN		0x08
#define CRTC_MAXIMUM_SCAN_LINE		0x09
#define CRTC_CURSOR_START		0x0a
#define CRTC_CURSOR_END			0x0b
#define CRTC_START_ADDRESS_HIGH		0x0c
#define CRTC_START_ADDRESS_LOW		0x0d
#define CRTC_CURSOR_LOCATION_HIGH	0x0e
#define CRTC_CURSOR_LOCATION_LOW	0x0f
#define CRTC_VERT_RETRACE_START		0x10
#define CRTC_VERT_RETRACE_END		0x11
#define CRTC_VERT_DISPLAY_END		0x12
#define CRTC_OFFSET			0x13
#define CRTC_UNDERLINE_LOCATION		0x14
#define CRTC_VERT_BLANK_START		0x15
#define CRTC_VERT_BLANK_END		0x16
#define CRTC_MODE_CONTROL		0x17
#define CRTC_LINE_COMPARE		0x18
#define CRTC_NUM_REGISTERS		0x19

	// CRTC_OVERFLOW bits
#define CRTCOV_VERT_TOTAL8		0x01
#define CRTCOV_VERT_TOTAL8_LSHIFT	8	// to get into position for use
#define CRTCOV_VERT_DISPLAY_END8	0x02
#define CRTCOV_VERT_DISPLAY_END8_LSHIFT	7	// to get into position for use
#define CRTCOV_VERT_RETRACE_START8	0x04
#define CRTCOV_VERT_RETRACE_START8_LSHIFT 6	// to get into position for use
#define CRTCOV_VERT_BLANK_START8	0x08
#define CRTCOV_VERT_BLANK_START8_LSHIFT 5	// to get into position for use
#define CRTCOV_LINE_COMPARE8		0x10
#define CRTCOV_LINE_COMPARE8_LSHIFT	4	// to get into position for use
#define CRTCOV_VERT_TOTAL9		0x20
#define CRTCOV_VERT_TOTAL9_LSHIFT	4	// to get into position for use
#define CRTCOV_VERT_DISPLAY_END9	0x40
#define CRTCOV_VERT_DISPLAY_END9_LSHIFT	3	// to get into position for use
#define CRTCOV_VERT_RETRACE_START9	0x80
#define CRTCOV_VERT_RETRACE_START9_LSHIFT 2	// to get into position for use
#define CRTCOV_VERT_DISPLAY_END89(x) ( \
       ((x) & CRTCOV_VERT_DISPLAY_END8) << CRTCOV_VERT_DISPLAY_END8_LSHIFT | \
       ((x) & CRTCOV_VERT_DISPLAY_END9) << CRTCOV_VERT_DISPLAY_END9_LSHIFT)
#define CRTCOV_VERT_TOTAL89(x) ( \
       ((x) & CRTCOV_VERT_TOTAL8) << CRTCOV_VERT_TOTAL8_LSHIFT | \
       ((x) & CRTCOV_VERT_TOTAL9) << CRTCOV_VERT_TOTAL9_LSHIFT)

	// CRTC_MAXIMUM_SCAN_LINE bits
#define CRTCMSL_REPEAT			0x1f
#define CRTCMSL_VERT_BLANK_START9	0x20
#define CRTCMSL_LINE_COMPARE9		0x40
#define CRTCMSL_LINE_COMPARE9_LSHIFT	3	// to get into position for use
#define CRTCMSL_DOUBLE			0x80

	// CRTC_CURSOR_END bits
#define CRTCCE_END(x)			((x) & 0x1f)
#define CRTCCE_LEFT(x)			(((x) >> 5) & 0x03)

	// CRTC vertical retrace end bits
#define CRTCVRE_END			0x0f
#define CRTCVRE_INTR_NOT_CLEAR		0x10
#define CRTCVRE_INTR_DISABLE		0x20
#define CRTCVRE_REFRESH5		0x40
#define CRTCVRE_LOCK			0x80

	// CRTC_UNDERLINE_LOCATION bits
#define CRTCUL_UNDERLINE		0x1f
#define CRTCUL_X4			0x20
#define CRTCUL_DWORD_MODE		0x40

	// CRTC_MODE_CONTROL bits
#define CRTCMC_SELECT_ROW_SCAN_COUNTER	0x01
#define CRTCMC_COMPAT_MODE		0x02
#define CRTCMC_VERT_DOUBLE		0x04
#define CRTCMC_HORIZ_DOUBLE		0x08
#define CRTCMC_WORD_MODE_15		0x20
#define CRTCMC_BYTE_MODE		0x40
#define CRTCMC_ENABLE			0x80

/*
 * Misc output register bits
 */

#define MO_COLOR_MODE			0x01
#define MO_FB_ACCESS_ENABLE		0x02
#define MO_CLOCK_SELECT			0x0c
#define MO_CLOCK_SELECT_25MHZ		0x00
#define MO_CLOCK_SELECT_28MHZ		0x04
#define MO_ODDEVEN_HIGH_BANK		0x20
#define MO_ODDEVEN_BANK(x)		((x) >> 4 & 0x02)
#define MO_HORIZ_SYNC_NEG		0x40
#define MO_VERT_SYNC_NEG		0x80
#define MO_400LINES			0x40
#define MO_350LINES			0x80
#define MO_480LINES			0xc0

/*
 * DAC state register
 */

#define DAC_READ_MODE			0x03

/*
 * PEL
 */

#define PEL_NUM_REGISTERS		256
#define PEL_NUM_SUBREGISTERS		3

/*
 * VGA enable register bits
 *
 * XXX
 * Undoc PC says both enable ports have the same bits (bit 3).
 * VGADOC4b says the motherboard adaptor uses bit 0.
 * The Trident Cyber9397 (on a Gateway laptop) seems to want bit 0,
 * so we use 0x09.
 */

#define VGAENABLE_ENABLE		0x09

#endif
