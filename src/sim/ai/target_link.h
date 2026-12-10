#ifndef HG_SIM_AI_TARGET_LINK_H
#define HG_SIM_AI_TARGET_LINK_H
#include <stdint.h>
#include "../mission/objective_update.h"

/*
 * a[0] is an index and a[1] << 8 a kind. Kind 0x200: the object 0x109e8b40[a[0]], kind 0x400:
 * the record 0x109e9ba0 + 0x50 * a[0]. In both, when its link dword (+0x150 or +0x4c
 * respectively) has neither bit 31 nor bit 30 and its low word (signed) is an index
 * in 0..0x18 below the signed dword [0x1015dc64] of a non-NULL object whose dword +8
 * equals b, sets bit 30 of the link dword and returns 1. Returns 0 otherwise.
 */
int __cdecl Target_LinkOf(const uint8_t *a, int32_t b);

#endif
