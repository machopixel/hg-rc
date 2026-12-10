/* A gear block's part records and link records.
   Gear_AllocRecord's allocation is the gear block (0xc51 bytes), its 8 weapon slots (0x940), its 17 part records
   (0x3c bytes each, 0x3fc; GearBlock.parts) and its 36 link records (0x24 bytes each, 0x510; GearBlock.links)
   (Gear_ControlSize; 1.0 0x10072ff2 and 1.2 0x1006263f are byte-identical). */
#ifndef HG_SIM_DATA_GEARPARTS_H
#define HG_SIM_DATA_GEARPARTS_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"

#pragma pack(push, 1)
typedef struct HG_MAY_ALIAS GearPart {
    HgWord   at000; /* +0x0 */
    HgWord   at004; /* +0x4 */
    HgWord   at008; /* +0x8 */
    uint16_t at00c[0x14]; /* +0xc: link codes, at034 of them used (Gear_BuildFromDesign; above 10000 a weapon's, Gear_Break) */
    uint16_t at034; /* +0x34: how many of at00c are used */
    HgHalf   at036; /* +0x36: flags (0x2000 tested by Gear_Break / Damage_Part) */
    HgWord   at038; /* +0x38 */
} GearPart;

typedef struct HG_MAY_ALIAS GearLink {
    uint16_t at000; /* +0x0: a weapon kind, 0xffff free (Gear_Link) */
    HgHalf   at002; /* +0x2: rounds (Gear_BuildFromDesign: ammo * ammoScale) */
    uint8_t  pad004[0x2];
    uint16_t at006; /* +0x6: the weapon slot it belongs to */
    uint16_t at008; /* +0x8 */
    uint16_t at00a; /* +0xa */
    uint32_t at00c; /* +0xc */
    uint32_t at010; /* +0x10 */
    uint32_t at014; /* +0x14 */
    uint8_t  pad018[0x8];
    HgWord   at020; /* +0x20 */
} GearLink;
#pragma pack(pop)

typedef char GearPart_Size[sizeof(GearPart) == 0x3c ? 1 : -1];
typedef char GearLink_Size[sizeof(GearLink) == 0x24 ? 1 : -1];

/* the parts a gear really has: numbers 1..16 (head, body, arms, legs, engine backpack, nine weapon mounts; the design
   code map gives no other). The 17th record and the hit path's limit 0x11 admit a part 17 that has no row in the
   system tables. */
#define GEAR_REAL_PARTS 16

/* the one conversion of a dword to a part record */
#define PPTR(x) ((PartPtr)(uintptr_t)(x))
/* part i of the table that starts at first */
#define PART_AT(first, i) ((PartPtr)((first) + (i)))
#define PADDR(p, m) ((uint8_t *)&(p)->m)
#define PADDR32(p, m) ((uint32_t)(uintptr_t)PADDR(p, m))

/* the one conversion of a dword to a link record */
#define LPTR(x) ((LinkPtr)(uintptr_t)(x))
/* link i of the table that starts at first */
#define LINK_AT(first, i) ((LinkPtr)((first) + (i)))
#define LADDR(p, m) ((uint8_t *)&(p)->m)
#define LADDR32(p, m) ((uint32_t)(uintptr_t)LADDR(p, m))

#endif
