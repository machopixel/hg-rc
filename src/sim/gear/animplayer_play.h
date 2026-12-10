#ifndef HG_SIM_GEAR_ANIMPLAYER_PLAY_H
#define HG_SIM_GEAR_ANIMPLAYER_PLAY_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../misc/filerec_copy.h"

/* gear/animplayer_play.c */
void __cdecl AnimPlayer_Play(void *a, int32_t index, uint32_t c, uint32_t d);

int __cdecl Chat_HandleKey(uint32_t key);

void __cdecl Gamma_BuildTable(void);

#endif
