/************************************************************************
*
* Device     : RX/RX600/RX63N,RX631
*
* File Name  : hwsetup.c
*
* Abstract   : Hardware Setup file.
*
* History    : 0.10  (2011-02-21)  [Hardware Manual Revision : 0.01]
*
* NOTE       : THIS IS A TYPICAL EXAMPLE.
*
* Copyright (C) 2011 Renesas Electronics Corporation.
* and Renesas Solutions Corp.
*
************************************************************************/

#include <machine.h>
#include "iodefine.h"
#ifdef __cplusplus
extern "C" {
#endif
extern void HardwareSetup(void);
#ifdef __cplusplus
}
#endif

void HardwareSetup(void)
{
int i;
// If Used 12MHz Main Clock
	SYSTEM.PRCR.WORD = 0xA503;					// Protect Disable

	SYSTEM.MOSCWTCR.BYTE = 0x0D;				// 12MHz*131072cyc=10.9225ms
	SYSTEM.MOSCCR.BYTE = 0x00;					// Enable Main Clock
	while( SYSTEM.MOSCCR.BYTE )  ;				// Wait Finish

	SYSTEM.PLLCR.WORD = 0x0F00;					// PLL 12MHz*16/1=192MHz
	SYSTEM.PLLCR2.BYTE = 0x00;					// Enable PLL
	SYSTEM.PLLWTCR.BYTE = 0x0E;					// 192MHz*2097152cyc=10.9226ms
	for( i=0 ; i<636  ; i++ )					// 20.1053ms/143.75kHz/5cyc=635.527
		nop( );

	SYSTEM.SCKCR.LONG = 0x21021211;				// FCLK=48MHz,ICLK=96MHz,BCLK=48MHz,PCLKA=96MHz,PCLKB=48MHz
	while( SYSTEM.SCKCR.LONG != 0x21021211 )  ;	// Wait Finish
	SYSTEM.SCKCR2.WORD = 0x0032;				// UCLK=48MHz,IECLK=48MHz
	while( SYSTEM.SCKCR2.WORD != 0x0032 )  ;	// Wait Finish
	SYSTEM.SCKCR3.WORD = 0x0400;				// Select PLL
	while( SYSTEM.SCKCR3.WORD != 0x0400 )  ;	// Wait Finish

	SYSTEM.LOCOCR.BYTE = 0x01;					// Disable LOCO
	SYSTEM.PRCR.WORD = 0xA500;					// Protect Enable
}
