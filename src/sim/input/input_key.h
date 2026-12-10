#ifndef HG_SIM_INPUT_INPUT_KEY_H
#define HG_SIM_INPUT_INPUT_KEY_H
#include <stdint.h>
#include "../menu/input_key.h"
#include <stddef.h>

/* Dword at 0x1013f140 = 1. */
void __cdecl Input_PollAllOn(void);

/* The byte at 0x10164bc8 + index (index sign-extended from 16 bits). The upper half of the result is 0xffff for a negative index, else 0. */
uint32_t __cdecl Input_KeyByte(int index);

/* Returns 0. */
int __cdecl Keyboard_DriverOpen(void);

/*
 * Unless the dword at 0x1015e65c has bit 0x1000000 set (that dword is the fourth
 * of the four 0x1015e650..0x1015e65f copied), copies the four dwords at
 * 0x1015e650 to out when out is not NULL. Returns 0. a and b are not used.
 */
int __cdecl Input_ModifierKeys(uint32_t a, int32_t *b, uint32_t *out);

#endif
