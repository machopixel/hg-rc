#ifndef HG_SIM_AI_TARGET_UPDATE_H
#define HG_SIM_AI_TARGET_UPDATE_H
#include <stdint.h>
#include "../routines.h"
#include "../world/obj_bounds.h"

/*
 * For every entry of the 0x50-byte table 0x109e9ba0 (count [0x1015dc68], last first) without bit 4 in its word +0
 * whose object SceneObj_Object(+8) exists: when the distance (Vec_Length) from (x, y, z) to the object's centre
 * (Obj_GetSphere) is below its radius + extra, calls 0x10025aee(a, object, [0x1015dc80] * scale, centre).
 */
void __cdecl Target_UpdateAll(uint32_t a, float x, float y, float z, float extra, float scale);

/*
 * Clears PTRTAB(index) and allocates the record (Unit_AllocBlock); then 0x1002a2f6(record), record[4] = index,
 * the control field (1.0 +0x54) = 0x1015fd38 for the current index ([0x1017b8c8]) or record + sizeof(Unit), 0x5c bytes there cleared, and
 * callback(index, record) when callback is not null.
 */
void __cdecl Unit_AllocRecord(int index, GearInitRt init);

#endif
