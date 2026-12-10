/*
 * Functions in 0x10074cea..0x1007e7b6 (setting up and drawing text panels from resources, the files mercs.hud and
 * hgmsn.cfg, the list of saved games).
 */
#ifndef HG_SIM_UNSORTED_1007_W8W_H
#define HG_SIM_UNSORTED_1007_W8W_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Writes "hgmsn.cfg": a 0x15014-byte block "MW2M", count, two dwords and a byte of the current side's record
 * (g_missions.sides[[g_ownSide]]) and an 0x54-byte entry per visible objective. Returns 1, or 0 when the file
 * could not be opened.
 */
int32_t __cdecl Mission_SaveConfig(void);

#endif
