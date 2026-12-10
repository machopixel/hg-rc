#ifndef HG_SIM_INPUT_FORCE_REQUEST12_H
#define HG_SIM_INPUT_FORCE_REQUEST12_H
#include <stdint.h>
#include "../misc/fns_1004.h"

/*
 * 1.2's force-feedback request (1.2 0x100382fb), for 1.2's FFORCE.DLL: c and b capped at 100, a (an angle) to
 * 0..0x167; kind 0..17 marks one record of 1.2's table (g_forceTable, sent each frame by Force_Play)
 * with bit 0 and stores a / b / c or a fixed effect code, setting a "changed" bit when the code or value is new.
 * Any other kind does nothing. Callers test the library flag 0x1015ef3c first, as 1.2 does.
 */
void __cdecl Force_Request12(unsigned kind, int32_t a, uint32_t b, uint32_t c);

#endif
