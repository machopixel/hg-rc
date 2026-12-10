#ifndef HG_SIM_GEAR_ANIM_STEP_H
#define HG_SIM_GEAR_ANIM_STEP_H

#include "../util/access.h"
#include <stdint.h>
#include "../ai/anim_step.h"

/* Animation step of obj (node +0x48, record +0x28) at time t: for every bone of anim (count (anim+0x14)->+0xc,
 * entries of 0xc bytes from +0x1c) the node found by name (Node_FindByKeyName) gets the key-framed rotation (Anim_KeyLookup,
 * the identity 0x10131740 when there is none), blended with the second animation of state (+0x10, time +4) by
 * blend / 10 (the original slerp 0x100608ef) when +0x18 is set, by the bone's kind (Node_RotateLocalPost / Node_RotateLocalPre /
 * Node_SetQuatLocal); then the event of the time (Table_FindKeyMod) sets state+0x2c, flag 8 of obj+0x88, record+0x564 and
 * bit 0x1000 of record+0x562, and for kinds 1 and 9 the node is lowered onto the nearer of the two ground heights
 * (state+0x34, Node_MoveLocal). */
struct AnimSlot;
struct AnimStep;
void __cdecl Anim_StepBones(UnitPtr obj, int32_t t, struct AnimSlot *anim, int32_t blend, struct AnimStep *state);

/* Animation driver for every unit of kind 1, 9 or 5 (not the models named V10..): other units' animations only run while
 * they are on screen; a new animation id (+0x90, record by Anim_RecordOfId) is taken over (+0x8c) or blended in over
 * 10 steps (state 0x10a1d140 + i * 0x38), then Anim_StepBones steps the frame by the frame time and the animation's speed
 * (+0x94 1 / 3 scale it), with the end rules of the animation kind (+0x8c: hold at half, the fall flags of record
 * +0x562 / +0x560, back to the previous animation +0x1c, or loop). */
void __cdecl Anim_StepUnits(void);

#endif
