#ifndef HG_SIM_FX_EFFECTSLOT_START_H
#define HG_SIM_FX_EFFECTSLOT_START_H
#include <stdint.h>
#include "../routines.h"
#include "../world/collide_segment.h"

/*
 * Starts up to `limit` (0 means 0x100) of the idle entries (+0x18 == 0, kind +0x24 == 11, object +0) of the
 * 0x100 entries of 0x2c bytes at g_effectSlots that get a slot from Debris_Alloc(object, 1): +0x18 = 1,
 * +0x14 = [g_effectDefs +0x294], Node_SetLocalPosition(object, a, b, c), Debris_RandomVelocity(slot), Node_RelinkMovedTree and Node_Update.
 */
void __cdecl EffectSlot_StartIdle(uint32_t a, uint32_t b, uint32_t c, int limit);

/*
 * Starts the fading out of an object that has a pointer +0x8c (not for the kind [0x101352e4] at its +0x90):
 * in a free entry of the 0x80 entries of 0x14 bytes at 0x109f09e0 with a slot from Debris_Alloc(obj, 2) it
 * stores (1, obj, [0x1015dc78], 16.0, done) and calls Node_ClearFlagsTree(obj, 0x300), Node_SetFlagsTree(obj, 0x50),
 * Node_SetKeyTree(obj, entry) and Debris_RandomVelocity(slot). Without a free entry or slot, or when (word +2 of +0x8c &
 * 0xf0) is 0x70 or (flag and its word +0x26 == 0) (then Model_SetFlags2(+0x8c, 0x50) first), it releases the object at once
 * (Node_Detach and Obj_Release, or only Obj_Release when there is no slot).
 */
void __cdecl Fade_Start(NodePtr obj, ObjectDoneRt done, int flag);

#endif
