#ifndef HG_SIM_WEAPON_SHOT_UNWATCH_H
#define HG_SIM_WEAPON_SHOT_UNWATCH_H
#include <stdint.h>
#include "../fx/shot_unwatch.h"

/*
 * Entries of 0x156 bytes from g_shots +0x40 (index in dwords g_shotWatch.bigMissile, current
 * selection in g_shotWatch.watched, -1 = none).
 * Shot_UnwatchMissile: when the selection is not -1 and its entry's dword at +0x20
 * is non-zero returns the address 0x1015dbd8; otherwise sets the selection to
 * -1 and returns NULL.
 */
void *__cdecl Shot_UnwatchMissile(void);

/*
 * Shot_WatchMissile: with c = [g_shotWatch.bigMissile]: when c > 0, the entry's dword at +8 is
 * non-zero and its dword at +0x10 equals [0x1017b8c8], selects c, sets the
 * entry's dword at +0x20 to 1 and returns 1; otherwise sets the selection to
 * -1 and returns 0.
 */
int __cdecl Shot_WatchMissile(void);

#endif
