/* The collision entries, named (was HGSIM.DLL data 0x109e4cc0..0x109e81e3). */
#ifndef HG_SIM_DATA_ENTRIES_H
#define HG_SIM_DATA_ENTRIES_H


#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

/* An entry Entry_Rebuild builds from a model object of the visible cells (Entry_Fill), 0x44 bytes. */
typedef struct EntryRecord {
    uint32_t kind;              /* +0x0: 1 for object type 0xd0, 2 for 0xe0, else 0 */
    HgWord centre[3];           /* +0x4: the object's sphere centre (ModelObject at044..at04c) */
    uint32_t used;              /* +0x10: Entry_Claim / Entry_Release */
    uint32_t key;               /* +0x14: -1 none */
    MdlPtr object;              /* +0x18: the ModelObject */
    HgWord radius;              /* +0x1c: its sphere radius (at050) */
    float pos[3];               /* +0x20: the average of its current block's vertices, plus centre (Obj_AverageVertex) */
    HgWord box[6];              /* +0x2c: Model_BoundingBox's x low, x high, y low, y high, z low, z high */
} EntryRecord;

#define ENTRIES 200
typedef struct EntryTable {
    int32_t count;
    EntryRecord rec[ENTRIES];
} EntryTable;

#if UINTPTR_MAX == 0xffffffffu
#endif

extern EntryTable g_entries;

#endif
