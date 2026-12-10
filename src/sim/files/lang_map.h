#ifndef HG_SIM_FILES_LANG_MAP_H
#define HG_SIM_FILES_LANG_MAP_H
#include <stdint.h>
#include "../data/hud.h"
#include "../gear/net_on.h"

/*
 * Translates the byte *p: when it equals one of the byte pairs (x, y) at
 * 0x10144220 (6 pairs) it becomes y; otherwise 0x2b..0x3c map through the byte
 * table at 0x101441dd and 0x5b..0x5d get 0x20 added.
 */
void __cdecl Lang_MapChar(uint8_t *p);

#endif
