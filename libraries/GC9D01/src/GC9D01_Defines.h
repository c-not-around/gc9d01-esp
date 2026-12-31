#ifndef _GC9D01_INIT_H
#define _GC9D01_INIT_H


#include <Common.h>


/* Standard commands (MIPI DCS / User Command Set) */
#define CMD_NOP				0x00 // No Operation
#define CMD_SWRESET			0x01 // Software Reset
#define CMD_RDDID			0x04 // Read Display Identification Information
#define CMD_RDDST			0x09 // Read Display Status
#define CMD_SLPIN			0x10 // Enter Sleep Mode
#define CMD_SLPOUT			0x11 // Sleep Out
#define CMD_PTLON			0x12 // Partial Mode ON
#define CMD_NORON			0x13 // Normal Display Mode ON
#define CMD_INVOFF			0x20 // Display Inversion OFF
#define CMD_INVON			0x21 // Display Inversion ON
#define CMD_GAMSET			0x26 // Gamma Set
#define CMD_DISPOFF			0x28 // Display OFF
#define CMD_DISPON			0x29 // Display ON
#define CMD_CASET			0x2A // Column Address Set
#define CMD_RASET			0x2B // Row Address Set
#define CMD_RAMWR			0x2C // Memory Write
#define CMD_PTLAR			0x30 // Partial Area
#define CMD_VSCRDEF			0x33 // Vertical Scrolling Definition
#define CMD_TEOFF			0x34 // Tearing Effect Line OFF
#define CMD_TEON			0x35 // Tearing Effect Line ON
#define CMD_MADCTL			0x36 // Memory Access Control
#define CMD_VSCRSADD		0x37 // Vertical Scrolling Start Address
#define CMD_IDMOFF			0x38 // Idle Mode OFF
#define CMD_IDMON			0x39 // Idle Mode ON
#define CMD_COLMOD			0x3A // Pixel Format Set
#define CMD_RAMWRC			0x3C // Write Memory Continue
#define CMD_TESCAN			0x44 // Set Tear Scanline
#define CMD_GSCAN			0x45 // Get Scanline
#define CMD_WRDISBV			0x51 // Write Display Brightness
#define CMD_WRCTRLD			0x53 // Write CTRL Display
#define CMD_WRCABC			0x55 // Write Content Adaptive Brightness Control
#define CMD_WRCABCMB		0x5E // Write CABC Minimum Brightness

/* Controller and power management commands (from the GC9D01N datasheet) */
#define CMD_RGBCTRL			0xB1 // RGB Interface Signal Control
#define CMD_PORCTRL			0xB5 // Blanking Porch Control
#define CMD_DISFNCTRL		0xB6 // Display Function Control
#define CMD_TECTRL			0xBA // Tearing Effect Control
#define CMD_VREG1A			0xC3 // Vreg1a Voltage Control
#define CMD_VREG1B			0xC4 // Vreg1b Voltage Control
#define CMD_VREG2A			0xC9 // Vreg2a Voltage Control
#define CMD_RDID1			0xDA // Read ID1
#define CMD_RDID2			0xDB // Read ID2
#define CMD_RDID3			0xDC // Read ID3
#define CMD_IFCTL			0xDF // Interface Control
#define CMD_SET_GAMMA1		0xF0 // Set Gamma 1 (Positive)
#define CMD_SET_GAMMA2		0xF1 // Set Gamma 2 (Positive)
#define CMD_SET_GAMMA3		0xF2 // Set Gamma 3 (Negative)
#define CMD_SET_GAMMA4		0xF3 // Set Gamma 4 (Negative)
#define CMD_IF_CTRL			0xF6 // Interface Control
#define CMD_INTER_REG_EN1	0xFE // Inter Register Enable 1
#define CMD_INTER_REG_EN2	0xEF // Inter Register Enable 2

/* Internal service registers of the display panel manufacturer (not described in the public datasheet) */
#define CMD_UNDOC_60		0x60 // GIP Timing Control 1
#define CMD_UNDOC_61		0x61 // GIP Timing Control 2
#define CMD_UNDOC_64		0x64 // GIP Timing Control 3
#define CMD_UNDOC_65		0x65 // GIP Timing Control 4
#define CMD_UNDOC_6A		0x6A // GIP Control
#define CMD_UNDOC_6C		0x6C // GIP Control
#define CMD_UNDOC_6E		0x6E // GIP Pin Mapping
#define CMD_UNDOC_70		0x70 // Source/Gate Timing 1
#define CMD_UNDOC_71		0x71 // Source/Gate Timing 2
#define CMD_UNDOC_74		0x74 // Frame Rate / Clock Control
#define CMD_UNDOC_7E		0x7E // Internal Voltage/Bias
#define CMD_UNDOC_91		0x91 // Internal Power Control
#define CMD_UNDOC_93		0x93 // Internal Power Control
#define CMD_UNDOC_98		0x98 // Internal Bias Control 1
#define CMD_UNDOC_99		0x99 // Internal Bias Control 2
#define CMD_UNDOC_9B		0x9B // Internal Power Control
#define CMD_UNDOC_BF		0xBF // Internal Analog Control
#define CMD_UNDOC_EC		0xEC // Inversion / Column Control
#define CMD_UNDOC_F9		0xF9 // Internal OTP / Trim Control

/* Color format parameters (CMD_COLMOD) */
#define COLOR_MODE_12BIT	0x03
#define COLOR_MODE_16BIT	0x05
#define COLOR_MODE_18BIT	0x06

/* Orientation and color order bits (CMD_MADCTL) */
#define MADCTL_MY			0x80
#define MADCTL_MX			0x40
#define MADCTL_MV			0x20
#define MADCTL_ML			0x10
#define MADCTL_BGR			0x08
#define MADCTL_MH			0x04
#define MADCTL_RGB			0x00

/* Timings (ms) */
#define T_POWER_UP_MS		40
#define T_RESET_LOW_MS		10
#define T_RESET_HIGH_MS		150
#define T_CMD_LT_MS			500
#define T_CMD_MS			10
#define T_CMD_DISPON_MS		100

/* Initialization parser flags */
#define INIT_DELAY_FLAG		0x80
#define INIT_END_MARKER		0x00


PROGMEM inline constexpr uint8_t GC9D01InitCommands[] =
{
	CMD_INTER_REG_EN1, 0,
	CMD_INTER_REG_EN2, 0,
	/* Unlocking internal test registers 0x80..0x8F */
	0x80, 1, 0xFF,
	0x81, 1, 0xFF,
	0x82, 1, 0xFF,
	0x83, 1, 0xFF,
	0x84, 1, 0xFF,
	0x85, 1, 0xFF,
	0x86, 1, 0xFF,
	0x87, 1, 0xFF,
	0x88, 1, 0xFF,
	0x89, 1, 0xFF,
	0x8A, 1, 0xFF,
	0x8B, 1, 0xFF,
	0x8C, 1, 0xFF,
	0x8D, 1, 0xFF,
	0x8E, 1, 0xFF,
	0x8F, 1, 0xFF,
	
	CMD_COLMOD,     1, COLOR_MODE_16BIT,
	CMD_UNDOC_EC,   1, 0x01,
	
	CMD_UNDOC_74,   7, 0x02, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00,
	
	CMD_UNDOC_98,   1, 0x3E,
	CMD_UNDOC_99,   1, 0x3E,
	
	CMD_PORCTRL,    2, 0x0D, 0x0D,
	
	CMD_UNDOC_60,   4, 0x38, 0x0F, 0x79, 0x67,
	CMD_UNDOC_61,   4, 0x38, 0x11, 0x79, 0x67,
	
	CMD_UNDOC_64,   6, 0x38, 0x17, 0x71, 0x5F, 0x79, 0x67,
	CMD_UNDOC_65,   6, 0x38, 0x13, 0x71, 0x5B, 0x79, 0x67,
	
	CMD_UNDOC_6A,   2, 0x00, 0x00,
	
	CMD_UNDOC_6C,   7, 0x22, 0x02, 0x22, 0x02, 0x22, 0x22, 0x50,
	
	CMD_UNDOC_6E,   32, 0x03, 0x03, 0x01, 0x01, 0x00, 0x00, 0x0f, 0x0f,
						0x0d, 0x0d, 0x0b, 0x0b, 0x09, 0x09, 0x00, 0x00,
						0x00, 0x00, 0x0a, 0x0a, 0x0c, 0x0c, 0x0e, 0x0e,
						0x10, 0x10, 0x00, 0x00, 0x02, 0x02, 0x04, 0x04,
	
	CMD_UNDOC_BF,   1, 0x01,
	CMD_UNDOC_F9,   1, 0x40,
	
	CMD_UNDOC_9B,   1, 0x3B,
	CMD_UNDOC_93,   3, 0x33, 0x7F, 0x00,
	
	CMD_UNDOC_7E,   1, 0x30,
	
	CMD_UNDOC_70,   6, 0x0D, 0x02, 0x08, 0x0D, 0x02, 0x08,
	CMD_UNDOC_71,   3, 0x0D, 0x02, 0x08,
	
	CMD_UNDOC_91,   2, 0x0E, 0x09,
	
	CMD_VREG1A,     1, 0x19,
	CMD_VREG1B,     1, 0x19,
	CMD_VREG2A,     1, 0x3C,
	
	CMD_SET_GAMMA1, 6, 0x53, 0x15, 0x0A, 0x04, 0x00, 0x3E,
	CMD_SET_GAMMA3, 6, 0x53, 0x15, 0x0A, 0x04, 0x00, 0x3A,
	
	CMD_SET_GAMMA2, 6, 0x56, 0xA8, 0x7F, 0x33, 0x34, 0x5F,
	CMD_SET_GAMMA4, 6, 0x52, 0xA4, 0x7F, 0x33, 0x34, 0xDF,
	
	CMD_MADCTL,     1, MADCTL_RGB,
	CMD_SLPOUT,     0 | INIT_DELAY_FLAG, 200,
	CMD_INVOFF,     0,
	CMD_DISPON,     0,
	CMD_RAMWR,      0,
	
	INIT_END_MARKER
};


#endif