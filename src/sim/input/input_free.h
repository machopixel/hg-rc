#ifndef HG_SIM_INPUT_INPUT_FREE_H
#define HG_SIM_INPUT_INPUT_FREE_H
#include <stdint.h>
#include "../files/input_free.h"

/* Frees the singly linked list of blocks headed by [0x1015f3b0] (the link is the first dword) and clears it and [0x109b6880]. */
void __cdecl Input_FreeBindings(void);

#endif
