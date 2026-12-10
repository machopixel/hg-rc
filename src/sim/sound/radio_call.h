#ifndef HG_SIM_SOUND_RADIO_CALL_H
#define HG_SIM_SOUND_RADIO_CALL_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../weapon/shot_add.h"

/* Queues the sound of kind (1..12, see the switch: Radio_PickVoice or Radio_Queue of the tables 0x10133728 and
 * 0x10133770); nothing for index < 0, kind -1 or kind >= 13. */
void __cdecl Radio_Call(int32_t kind, int32_t index);

#endif
