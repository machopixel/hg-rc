#ifndef HG_SIM_NET_NET_GAME_H
#define HG_SIM_NET_NET_GAME_H
#include <stdint.h>
#include "../world/grid_quad.h"

/* Network game start (game, when given, becomes [0x1015d004] and [0x1015ec84] = 1); without a network game only bit 1 of
 * [0x1017b94c] is set. Clears the per-player tables, allocates and clears the 17 score blocks of 0x100 bytes (the first
 * cleared for [0x1015ec8c] = 0x42 bytes; the original clears 0x1015ecb8 again instead of 0x1015ecc0) and 0x1015d008,
 * stopping at the first that fails, then the own player [0x1017b8c8] = Net_ObjectOfKey(game+0x10), the lowest player id
 * 0x1015ecd8 of game+0x16 (count +0x12, 0xfa01 = none) and the host flags 0x1015ecd0 / 0x1015dc84. */
void __cdecl Net_GameStart(void *game);

#endif
