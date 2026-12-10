#ifndef HG_SIM_RENDER_LIGHT_SET_3_H
#define HG_SIM_RENDER_LIGHT_SET_3_H
#include <stdint.h>
#include "../ai/group_profile.h"

/*
 * When src is not NULL and index is in 0..[0x109b0eac) (signed): copies fields of
 * the 0x4c-byte record 0x109b16e0 + 0x4c * index (fields at +0x10) from src,
 * as selected by the bits of mask: 1 dwords +4/+8/+0xc, 2 dword +0, 4 dword +0x2c,
 * 8 dword +0x34 (else it is set to -1), 0x10 dword +0x30, 0x20 dwords
 * +0x1c/+0x20/+0x24, 0x40 dword +0x28; the record's dword +8 becomes 1 with bit 0x80, else 0.
 */
void __cdecl Light_Set(int32_t index, uint32_t mask, const uint32_t *src);

#endif
