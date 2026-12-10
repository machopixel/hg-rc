#ifndef HG_SIM_SOUND_RADIO_PLAY_H
#define HG_SIM_SOUND_RADIO_PLAY_H
#include <stdint.h>
#include "../ai/unit_pick.h"
#include "../libm/hg_math.h"

/*
 * Queues the sound request of the records a and b (texts at +0, +0x10, number at +0x14) with priority prio (-1:
 * from table 0x109f1520) in a free slot of 0x1015d1d0: sorted into the list [0x1015d528] by priority, or (empty
 * list) started at once with Radio_PlaySlot. Returns 1 when queued.
 */
int __cdecl Radio_Queue(uint8_t *a, uint8_t *b, int32_t prio);

/* Plays a queued sound slot (Sound_StartSlot with the numbers of its names) or shows its text with Hud_ShowMessage;
 * returns the sound slot (or 1/0 when only the text is shown). */
int32_t __cdecl Radio_PlaySlot(uint8_t *slot);

#endif
