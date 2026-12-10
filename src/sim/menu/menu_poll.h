#ifndef HG_SIM_MENU_MENU_POLL_H
#define HG_SIM_MENU_MENU_POLL_H
#include <stdint.h>
#include "../hud/hud_reset.h"

/*
 * Turns the pending key (signed word 0x1015fd4c) or the held inputs (bytes 0x1015fde6 / 0x1015fde7,
 * floats 0x1015fdd8 / 0x1015fddc against -8192.0 and 8192.0, timer [0x10149948]) into a command code in
 * [0x1015dc18] (0 when none); the flags are bit 0 of the dword at +4 of the node Screen_FindActive returns
 * (nothing happens without a node). A key that became the code is consumed. With a code and the flag
 * the timer is reset and the bytes 0x1015fde2 and 0x1015fde5 are set.
 */
void __cdecl Menu_PollKey(void);

#endif
