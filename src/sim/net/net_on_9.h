#ifndef HG_SIM_NET_NET_ON_9_H
#define HG_SIM_NET_NET_ON_9_H
#include <stdint.h>
#include "../files/camera_mode.h"
#include "../libm/hg_math.h"

/*
 * Position packet of unit `index` (not the own one, [0x1017b8c8]): six ints at +2.. scaled by [0x10111528] into
 * the floats g_collide.push.. and the unit's +0x28 record +0x554..; a sound (Sound_PlayNamedSlot "AFXHGCOO") whose volume
 * follows the distance, and 0x1006788c(own unit +0x28, unit +0x28).
 */
void __cdecl Net_OnPosition(const uint8_t *pkt, int index);

#endif
