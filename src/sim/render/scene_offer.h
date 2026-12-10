/*
 * The scene pass at 0x100a4845..0x100a4d8e. Objects (flags word +0, node +0x28 with children from +4, next +8, object
 * +0x8c) are offered to the display routine [0x1014cb40] (counted in [0x101cc2b4]) and, when it declines them, drawn
 * with Model_PickLod (counted in [0x101c7a9c], range [0x101c7aa0]).
 */
#ifndef HG_SIM_UNSORTED_100A_W8X_H
#define HG_SIM_UNSORTED_100A_W8X_H

#include <stdint.h>
#include "../data/drawsort.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

struct ModelObject;
/*
 * Offers obj (unless its flag 0x1000 is set) and then the objects of its node's children, depth first; returns 1
 * as soon as drawing stopped ([0x101c9ea4] cleared, or [0x1017d13c] reached [0x1017d140]), else 0.
 */
int __cdecl Scene_OfferTree(struct ModelObject *obj);
/*
 * As Scene_OfferTree for a top-level object without its flag test; the player's own object (word +2 bit 0x100, word
 * +0x24 = [0x1017b8c8], [0x1015ef0c] set, mode [0x1015d1ac] not 4) instead offers the object of the player's
 * record +0x28 +0x490 with the near plane (camera +0x3c and [0x10185c50]) set to 8.0 for that time.
 */
int __cdecl Scene_OfferObject(struct ModelObject *obj);
/*
 * The scene pass: draw list at [0x1017d168] + [0x1017d134] * 8 (Scene_ResetSort first when [0x1017d134] is 0),
 * counters cleared, visible cells marked (0x10087d83), every list of the table g_visibleCells (until a null entry)
 * offered object by object (+0x20 chain from +0x20) until one stops, the entries sorted (0x100a4700) when more
 * than one, [0x101c9ea0] = their count. A list whose +8 is 0 or equal to its +4 is retried for ever, as in the
 * original.
 */
void __cdecl Scene_Pass(void);
void __cdecl Scene_SortRange(SortEntry *first, SortEntry *last);

/* The draw list's depth sort (0x100a4700): quicksort of the inclusive range of 8-byte entries {record, float depth},
   farthest first; it may read the depth one entry past last (the list has spare room). The game runs
   View_SortByDepth (view/detail.c); this is the original (not called: the detail is always the maximum). */
void __cdecl Scene_SortByDepth(SortEntry *first, SortEntry *last);

#endif
