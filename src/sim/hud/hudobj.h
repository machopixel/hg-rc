/*
 * The HUD objects' methods by name. The original kept 17 routine addresses in each object (+0x104..+0x144: the base
 * methods HudObj_Init sets, the panels' own +0x138..+0x144) and called through them; each word now holds the
 * routine's number (routines.h) and these call it by name (nothing for 0 or an unknown word).
 */
#ifndef HG_SIM_UNSORTED_1002_HUDOBJ_H
#define HG_SIM_UNSORTED_1002_HUDOBJ_H

#include <stdint.h>

#ifndef _WIN32
#ifndef __cdecl
#define __cdecl
#endif
#endif

#endif
