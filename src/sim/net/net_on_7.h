#ifndef HG_SIM_NET_NET_ON_7_H
#define HG_SIM_NET_NET_ON_7_H
#include <stdint.h>
#include "../gfx/resource_load.h"
#include "../libm/hg_math.h"
#include "../util/access.h"

void __cdecl Net_OnPacket(const uint8_t *packet);

void __cdecl Net_OnKilled(const uint8_t *packet);

#endif
