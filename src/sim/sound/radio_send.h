#ifndef HG_SIM_SOUND_RADIO_SEND_H
#define HG_SIM_SOUND_RADIO_SEND_H
#include <stdint.h>
#include "../weapon/obj_box.h"

/*
 * With sub = the object at +0x28 of the record of the current player (pointer table 0x109e8b40, index
 * [0x1017b8c8]) calls 0x1001f790(0x10133a10 + 0x420 * sub[0x613] + 0x18 * a,
 * b == -1 ? 0 : 0x10133950 + 0x60 * sub[0x613] + 0x18 * b, -1).
 */
void __cdecl Radio_SendOrder(int a, int b);

#endif
