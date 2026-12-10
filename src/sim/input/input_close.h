#ifndef HG_SIM_INPUT_INPUT_CLOSE_H
#define HG_SIM_INPUT_INPUT_CLOSE_H
#include <stdint.h>
#include "../ai/input_close.h"

/*
 * For i from [0x10164bc0] - 1 down to 0: when the dword at 0x1015f868 + 4 * i is non-zero, calls the function
 * stored at +0xc of the structure pointed to by the dword at 0x1015fd20 + 4 * i, with the record at
 * 0x1015f880 + 0x74 * i as argument.
 */
void __cdecl Input_CloseAll(void);

#endif
