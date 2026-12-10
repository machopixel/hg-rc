#ifndef HG_SIM_SOUND_RADIO_SET_H
#define HG_SIM_SOUND_RADIO_SET_H
#include <stdint.h>
#include "../menu/radio_set.h"

/*
 * Copies 316 text pointers of the 0x101c455c..0x101c5170 block (the squad-mate replies, e.g.
 * [0x101c4fe8] "Reeves here!", [0x101c46c8] "Henry reporting", up to the mission-status words
 * [0x101c4e14] "jump jets") into the first dword of the 24-byte records at 0x10132400..0x10134248.
 * Called by Text_InitStrings.
 */
void __cdecl Radio_SetReplyTexts(void);

#endif
