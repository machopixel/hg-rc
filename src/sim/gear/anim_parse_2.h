#ifndef HG_SIM_GEAR_ANIM_PARSE_2_H
#define HG_SIM_GEAR_ANIM_PARSE_2_H
#include <stdint.h>
#include "../ai/unit_anim.h"
#include "../libm/hg_math.h"

/*
 * Two-mode handler of a text "key;n,n,...". Mode 0: allocates a 0x50-byte record (HeapAlloc, flags 1) into the
 * slot Timer_SlotOf(Timer_Current()), with up to 16 numbers (strtol << 4) from +0x10 (count +0xc), +4 = 0,
 * +8 = -1, and +0 = SceneObj_ObjectSlot of Node_IndexOfValue(World_AddOffset(atoi(text))); 0 when that fails. Mode 1:
 * with the record of the slot, +4 = the first dword of +0, +8 from Model_GetBlockOffsets when -1, then
 * Model_SetFaceWord(+4, i, number[(n / div % count + i) % count]) for i < +8. Returns 1 (0 on the failures).
 */
int __cdecl Anim_ParseNumberRecord(int mode, char *text, int n, int div);

/*
 * Key-frame lookup: keys = (count, then 0x14-byte keys of dword time + 16 bytes). t is taken modulo period;
 * a key at exactly t is copied to out (returns 0); otherwise 0x100608ef(previous key, next key, fraction, out)
 * with the keys wrapping around the period. Returns 1 when out is null or count <= 0, else 0.
 */
int __cdecl Anim_KeyLookup(int t, int period, const void *keys, float *out);

/*
 * With the object in the slot that 0x1001b902(a) returns: finds the three entries (0xc bytes from +0x1c,
 * count dword +0xc of +0x14) whose key (dword +4 of their first pointer) is [0x1015d190], [0x1015d194] and
 * [0x1015d19c]; when all have the same number of 0x14-byte keys, every key of the third becomes the
 * Quat_Multiply of the keys of the first two with x, y and z negated.
 */
void __cdecl Anim_BindKeyNodes(uint32_t a);

#endif
