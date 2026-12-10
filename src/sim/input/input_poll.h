#ifndef HG_SIM_INPUT_INPUT_POLL_H
#define HG_SIM_INPUT_INPUT_POLL_H
#include <stdint.h>
#include "../hud/input_poll.h"

/*
 * Input polling. Unless [0x1015ec58] is set without bit 0 of [0x1017b94c]: for each of the [0x1015fde8] axis records
 * (0x80 bytes at 0x1015fe00) reset or re-centre its control (+0x14), clear the 0x6d key flags (0x1013f164), let every
 * open device but the keyboard read (method +0x14), poll the [0x1015fdf0] key bindings (0x6e bytes at 0x101620c8,
 * Flags_CheckList) and the axis bindings (Input_ReadAnalog, Flags_CheckList, the step rules), and turn each axis value into its
 * float. Then the keyboard device [0x1015fdf4], when open, gives the key word (method +0x18): 0x40d toggles full
 * screen, anything else goes to the word 0x1015fd4c. Without an open keyboard the key is 0 (the original reads an
 * uninitialised local).
 */
void __cdecl Input_PollAnalogs(void);

#endif
