#ifndef HG_SIM_WORLD_SCENEOBJ_LINK_2_H
#define HG_SIM_WORLD_SCENEOBJ_LINK_2_H
#include <stdint.h>
#include "../crt/crt_c.h"
#include "../crt/crt_f.h"
#include "../hud/cache_load.h"

struct TargetRecord;
/*
 * Entries of the table 0x101a2100 (0x88 bytes: +0x10 value, +0x14 parent index, +0x18 flags, +0x24 record index
 * into 0x109e9ba0 (0x50 bytes, flags word +0), +0x28 object, +0x2c node).
 * Marks the entry obj+8 (bit 0x200), sets it up again with 0x100b43ce when obj+8 is not -1; when that gives an
 * entry with flag 0x400 whose record has 0x400 and 0x8000, its node gets Obj_ReleaseTree(node, 0x100035ee, 0) and
 * the entry is released (SceneObj_Activate). Then SceneObj_PropagateHidden.
 */
void __cdecl SceneObj_LinkRecords(struct TargetRecord *obj);

/*
 * For each of the [0x1017d218] entries with a parent (+0x14 > -1): when the parent has 0x200 and the entry not,
 * 0x1019a07c = 1 and 0x100b43ce(i). When the parent has 0x800: an entry without it gets it (0x1019a07c = 1) and
 * its object freed (SceneObj_DeleteObject). Otherwise an entry with 0x800 and without 0x200 loses 0x800 (0x1019a07c = 1)
 * and is made again (0x100b48de(i, +0x10)): when that works and its record (when it has one) has 0x8000, its node
 * gets Obj_ReleaseTree(node, 0x100035ee, 0) and the entry is released (SceneObj_Activate); when it fails its flags are
 * cleared. With 0x1017d228 set, an entry whose node's first dword is 0 gets 0x100897c7(object).
 */
void __cdecl SceneObj_PropagateHidden(void);

#endif
