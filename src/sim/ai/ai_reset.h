#ifndef HG_SIM_AI_AI_RESET_H
#define HG_SIM_AI_AI_RESET_H

#include "../util/access.h"
#include <stdint.h>
#include "../files/cache_compare.h"

/*
 * Reinitialises an object: shorts +0x1f8 and +0x1fa = 0xFFFF, dwords +0x1fc and +0x23a = -1,
 * +0x24a, +0x25a and short +0x25e = 0, +0x260 = 1.0f, 8 bytes at +0x270 cleared, +0x278 = 0x3a98
 * when 0 and +0x27c = 0x10151ae0 + dword[+0] * 8 (0x10151b38 if the dword +0x538 of the
 * block at +0x28 is 1) when 0. The signed byte +0x1b7 is clamped to 1..6 and its value sets the
 * bits 0..6 of the dword +0x26c (bit 0, 1: <= 3; 2: <= 2; 3: dword[+0] == 1 and <= 5;
 * 4: <= 4; 5: dword[+0] == 1 and <= 1; 6: <= 5); when dword[+0] == 1 and bit 3 ended up 0
 * the dword +0x534 of the block at +0x28 is cleared.
 */
void __cdecl Ai_Reset(UnitPtr obj);

#endif
