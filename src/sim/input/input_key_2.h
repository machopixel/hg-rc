#ifndef HG_SIM_INPUT_INPUT_KEY_2_H
#define HG_SIM_INPUT_INPUT_KEY_2_H
#include <stdint.h>
#include "../ai/group_profile.h"

/*
 * With head = dword 0x10166868 and tail = dword 0x1016686c of a 64-entry ring of
 * words at 0x10165ee0: stores 0 in *out when they are equal, otherwise the
 * word at head, and steps head (back to 0 at 0x40). Returns 0.
 */
int __cdecl Input_KeyRingPop(uint16_t *out);

#endif
