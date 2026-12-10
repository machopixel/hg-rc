#ifndef HG_SIM_SOUND_RADIO_PICK_H
#define HG_SIM_SOUND_RADIO_PICK_H
#include <stdint.h>
#include "../routines.h"
#include "../world/collide_segment.h"

/*
 * a in 0..2 or 4, b in 0..9: picks the 0x18-byte entries b of the tables PTR[0x101336b0 + 4 * n] for the
 * numbers n at 0x10133700 and 0x10133708 (a == 0) or at 0x101336f8 + 8 * a (second one 0); for b == 0 the entry
 * is the toggle at the dword after n, which flips. Calls 0x1001f790(first, second, -1) when one is set.
 */
void __cdecl Radio_PickVoice(int a, int b);

#endif
