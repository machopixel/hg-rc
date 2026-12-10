#ifndef HG_SIM_SOUND_SOUND_STOP_H
#define HG_SIM_SOUND_SOUND_STOP_H
#include <stdint.h>
#include "../data/animtask.h"
#include "../debug/model_add.h"

/*
 * Clears dwords +0x54 and +0x2d4 of the block at 0x1015d0a4 selected by obj[4],
 * sets obj[4] = -1, calls Res_Unuse(signed word obj[0x1c], dword 0x1014ceb4)
 * and clears obj[8]. Does nothing when obj is null or obj[8] is 0.
 */
void __cdecl Sound_StopPositional(SoundTask *obj);

#endif
