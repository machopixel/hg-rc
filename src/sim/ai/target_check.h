/*
 * Game functions of HGSIM.DLL around 0x100c0000..0x100cffff.
 */
#ifndef HG_SIM_UNSORTED_100C_W10D_H
#define HG_SIM_UNSORTED_100C_W10D_H
#include "../hud/hud_draw_7.h"

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Can entity `who` pick entity `index` (pointer table) as its target with `flags`? Negative codes: -1 / -2 index out
 * of range, -9 flags 0x15 or the side test of Unit_SideOf (flag 0x20000: must be 0, 0x40000: must be 1), -3 target
 * hidden (+0x1c flags 6, or 0x10 for the player while [0x1017e5b0] is 0) or owned by who, -4 flag 0x10000 without
 * target flag 0x40, -5 (player only) target flags without 0x1400 while [0x1017e5b0] is 0, or with 0x800, -8 no node
 * +0x48 or Node_Object of it 0, -7 (player only) too far (the second result of Vec_ToAngles above [0x1012bc48]
 * unless target flag 0x1000, or above [0x1012bc4c] times the range of the clamped level difference). Otherwise
 * stores the target's position (height adjusted for a vehicle target) at who+0xdc..0xe4, the four results of
 * Vec_ToAngles at +0xe8, +0xd8, +0xd4, +0xec and returns 1. */
int __cdecl Target_CheckUnit(int32_t who, int32_t index, uint32_t flags);

/* ---- ai/target_check.c ---- */
/*
 * For the entry of the table 0x109a8640 (0x54 bytes) chosen by the low byte of the current entity's dword
 * +0x118: 0 when its dword +0 is 0. Otherwise refreshes its position (+0x18..+0x20) from the object at +4
 * (Node_GetPosition) when there is one, and stores the position, the four answers of 0x100cbc6b and the entity's
 * +0x118 in the dwords 0x1015e4c0..0x1015e4dc. When the third answer is below the entry's float +0x10 (or not
 * comparable), the entity's block (+0x28) has no 1 at +0x50c and the entry's word +0x24 lacks 0x20: sets that
 * bit, sets bit [entity+8] in the word +0x26, calls Target_Step(entity, 1, 0) and Sound_PlayNamedSlot with the name at
 * 0x10151d34. Returns 1.
 */
int __cdecl Target_Relative(void);

/*
 * Checks entry `index` of the table 0x109a8640 for entity `who` (-1: index below 0, -2: not below the count
 * 0x1017e5a8, -9: flags 0xe, -3: empty entry, -4: flag 0x10000 without bit 0x40 in the word +0x24, -6: owner
 * +8 is not who|0x200 for entries with bit 1, or flag 0x100 for the others, or +0xc differs from the entity's +8).
 * Then works out the relative position as Target_Relative and stores position and answers in the entity's dwords
 * +0xd4..+0xec and +0xfc..+0x114. Returns 1.
 */
int __cdecl Nav_Check(int who, int index, uint32_t flags);

/*
 * The same for entry `index` of the table 0x109e9ba0 (0x50 bytes, count 0x1015dc68, word flags +0), whose
 * position comes from SceneObj_GetPosition of its +8 (which SceneObj_Value2c and SceneObj_Object must accept, else -8).
 * Flags 0x23 give -9, 0x20000/0x40000 require Target_SideOf(index) to be 0/1 (else -9); the current entity
 * gets -5 for entries it may not choose, and -7 when the entry lacks 0x1000 and the second answer is above the
 * float 0x1012bc48. On success stores into the entity's dwords +0xd4..+0xec and returns 1.
 */
int __cdecl Target_CheckObject(int who, int index, uint32_t flags);

#endif
