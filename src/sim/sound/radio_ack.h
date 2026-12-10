#ifndef HG_SIM_SOUND_RADIO_ACK_H
#define HG_SIM_SOUND_RADIO_ACK_H
#include <stdint.h>
#include "../weapon/cache_use.h"

/* Returns the original 0x10020256(2, 0). The argument is not used. */
uint32_t __cdecl Radio_Ack(uint32_t unused);

#endif
