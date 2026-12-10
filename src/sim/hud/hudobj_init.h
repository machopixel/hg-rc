#ifndef HG_SIM_HUD_HUDOBJ_INIT_H
#define HG_SIM_HUD_HUDOBJ_INIT_H
#include "../util/access.h"
#include <stdint.h>
#include "../util/hudobj_init.h"

/*
 * Initialises a 0x148-byte object: +0 points to itself, a 0x20-byte block at +0x10
 * is cleared, and +0x104..+0x134 receive the addresses of thirteen functions of the DLL.
 */
void __cdecl HudObj_Init(HudPtr obj);

/* Copies at most 0x20 bytes of the string to obj+0x10 (strncpy rules) and ends it with a 0 at obj+0x2f. */
void __cdecl HudObj_SetName(HudPtr obj, const char *s);

#endif
