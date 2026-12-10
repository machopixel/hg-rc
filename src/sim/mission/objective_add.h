#ifndef HG_SIM_MISSION_OBJECTIVE_ADD_H
#define HG_SIM_MISSION_OBJECTIVE_ADD_H
#include <stdint.h>
#include "../data/missions.h"
#include "../menu/objective_add.h"

/*
 * For each side i < g_missions.sideCount with a name table (0x1017ee40, names at +0x70, 0x97 bytes apart): marks
 * every objective j of g_missions.sides[i] in state 0, 1 or 7 whose name is `name` (case-blind) with state 7. Returns the bits 1 << j and (1 << i) << 16 of the marked records (shift counts
 * taken modulo 32 as the processor does); 0 for an empty name.
 */
uint32_t __cdecl Objective_MarkAll(const char *name);

/*
 * For each of the 0x400 objectives of each side (see Objective_MarkAll) in state 7 named `name` whose type shares a bit
 * with `bits` and that holds fewer than 0x28 ids: appends the low word of value to its ids and calls Objective_IdAdded.
 */
void __cdecl Objective_AddIds(const char *name, uint32_t bits, uint32_t value);

/*
 * Stores [0x1015dc78] / 0xb5 in g_objectiveTime and in the side's and its first objective's start times after
 * calling 0x100527fa(a, ...) with the four dwords +4, +8, +0xc, +0 of the 0x54-byte entry 0x109a8654 at the index of
 * the first objective's first id (when it has ids, the id's kind byte is 1 and the index is below [0x1017e5a8]; else
 * four zeros). Returns 1 when the entry was used.
 */
int __cdecl Objective_Start(MissionSide *obj, uint32_t a);

/*
 * The project file entry (20 bytes at 0x10179d78: name, next at +0x10) named `name` (case-blind) in the hash table
 * at 0x1017ad18 (0x65 chains; hash: each byte | 0x20 added, then the low word rotated left by one); when there is
 * none and `create` is set a new one is added ([0x1017afb0] in use, "Too many project file entries" reported from
 * 200 on); else 0.
 */
uint8_t *__cdecl ProjFile_FindEntry(const char *name, int create);

#endif
