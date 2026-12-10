/* The force-feedback request table and its texts, named (was HGSIM.DLL data 0x1013af00, 0x1013afe0, 0x1013affc). */
#ifndef HG_SIM_DATA_FORCE_H
#define HG_SIM_DATA_FORCE_H


#include <stdint.h>

/* One effect request of 1.2's table (0x14 bytes). Force_Request12's flags: 1 asked, 2 a new value, 4 a new angle,
   8 the jolt's new code, 0x10 a new level. */
typedef struct ForceRecord {
    uint32_t flags;
    uint32_t angle;             /* 0..0x167 */
    uint32_t value;             /* the code of a "code" record, else a strength */
    uint32_t code;              /* the jolt's code (rec[3]) */
    uint32_t level;             /* rec[0]'s level */
} ForceRecord;

/* 1.2's table (1.2 0x10110430, 0xc0 bytes), sent each frame by Force_Play (Force_Effect). 1.0's data at the
   same place was 1.0's 0xe0-byte table; the port follows 1.2. */
typedef struct ForceTable {
    uint32_t size;              /* 0xc0 */
    uint32_t unused4[2];
    ForceRecord rec[9];         /* at +0x0c, +0x20, ... +0xac */
} ForceTable;

extern ForceTable g_forceTable;

#endif
