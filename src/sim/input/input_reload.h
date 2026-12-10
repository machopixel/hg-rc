#ifndef HG_SIM_INPUT_INPUT_RELOAD_H
#define HG_SIM_INPUT_INPUT_RELOAD_H
#include "../util/access.h"
#include <stdint.h>
#include "../gear/input_reload.h"


/* Runs 0x1010d180(b) and then 0x1005ae79(a, b), which looks the string b up in the binary tree a (children at +4
   and +8), and returns what it finds (the result was lost before). */
NodePtr __cdecl Tree_FindByNameUpper(NodePtr a, char *b);

/*
 * Runs 0x100548aa() and 0x10054a79(), then calls the function stored at +0x1c of the structure the pointer table
 * 0x1015fd20 holds at index [0x1015fdf4] (the entries are the operation tables of the input devices, see
 * 0x1013f150). The function takes no arguments; its result is dropped.
 */
void __cdecl Input_Reload(void);

#endif
