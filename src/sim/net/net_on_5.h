#ifndef HG_SIM_NET_NET_ON_5_H
#define HG_SIM_NET_NET_ON_5_H
#include <stdint.h>
#include "../ai/game_shutdown.h"

/* Message with a slot index in byte +2: unless that slot's record is missing or refers to the current dword [0x1017b8c8] (at +4, or at +0xc when +0x14 is 3) calls 0x10038913 and 0x100aa799. */
void __cdecl Net_OnSlotMessage(const uint8_t *msg);

#endif
