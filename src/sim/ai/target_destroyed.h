#ifndef HG_SIM_AI_TARGET_DESTROYED_H
#define HG_SIM_AI_TARGET_DESTROYED_H
#include <stdint.h>
#include "../routines.h"
#include "../world/collide_segment.h"

/*
 * For the 0x50-byte record `index` at 0x109e9ba0: forgets [0x1017e678] when it points to an entry with bit 0x200
 * in word +2 and word +0x24 == index. Unless the record's word has bit 4: counts the result of
 * Target_SideOf(index) (0, 1, 2) in the words 0x101653f1/ed/ef when the record [g_shotHitter] (>= 0) is the
 * current one [0x1017b8c8], and in 0x1016540a/06/08 when both are in the same group (+8); then Gear_EjectNotify
 * when the word has bit 0x40, and 0x100b45b4(record).
 */
void __cdecl Target_Destroyed(int index);

#endif
