#ifndef HG_SIM_SOUND_RADIO_RESET_H
#define HG_SIM_SOUND_RADIO_RESET_H
#include <stdint.h>
#include "../ai/unit_pick.h"
#include "../libm/hg_math.h"

/* Resets the texts, tables and the 25 records at 0x10a1d140 (see the code). */
void __cdecl Radio_Reset(void);

#endif
