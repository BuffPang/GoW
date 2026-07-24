#ifndef __DEFINE_PVP_MATCH____H
#define __DEFINE_PVP_MATCH____H

#define PVP_MATCH_NONE	0xffffffff		// none
#define PVP_MATCH_TD	0				// tower defense
#define PVP_MATCH_HTL	1				// hold the line
#define PVP_MATCH_DM	2				// death match
#define PVP_MATCH_LMS	3				// last men standing
#define PVP_MATCH_CTF	4				// capture the flag
#define PVP_MATCH_MAX	5

#define PVP_MATCH_RESPAWN	10			// respawn time sec
#define PVP_MATCH_START		30			// wait time sec

#define PVP_MATCH_COLORTEXT		(DWORD)0xFF00EE00	// text color
#define PVP_MATCH_COLORBLUE		(DWORD)0xff00008b	// blue team color
#define PVP_MATCH_COLORRED		(DWORD)0xffff0000	// red team color
#define PVP_MATCH_COLORGOLD		(DWORD)0xFFFFD700	// ranking color gold (first rank)
#define PVP_MATCH_COLORSILVER	(DWORD)0xFFC0C0C0	// ranking color silver (second rank)
#define PVP_MATCH_COLORBRONZE	(DWORD)0xFFCD7F32	// ranking color bronze (third rank)
#define PVP_MATCH_COLORPLAYER	(DWORD)0xFFFFB90F	// ranking color for active mover name
#define PVP_MATCH_COLORDEAD		(DWORD)0xFF8B2323	// ranking color for dead mover name
#define PVP_MATCH_COLORRANK		(DWORD)0xFFFFFAFA	// title color rank

#define MESSAGE_NONE			0x00
#define MESSAGE_TRIGGER			0x01
#define MESSAGE_CTRL_TEAM		0x02
#define MESSAGE_CTRL_DROP		0x04


#endif //__DEFINE_PVP_MATCH____H