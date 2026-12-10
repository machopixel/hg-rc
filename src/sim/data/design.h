/* A gear design (.MEK) in memory: Model_Rebuild reads it from the
   .GDF file (whose writer, Gear_SaveDesign, was dead and is deleted): the 0x88-byte head (its item count at +0x84), `itemCount` 0x438-byte items, the
   0x3c-byte tail, the tail's `partCount` DesignParts (data/designpart.h) and an optional extra block. Layouts checked
   below; atNNN: not read. */
#ifndef HG_SIM_DATA_DESIGN_H
#define HG_SIM_DATA_DESIGN_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"
#include "designpart.h"

/* One item in memory: a model piece of the gear (the first is the body). Model_Rebuild parses it from the file's
   DesignItemFile and turns the file's item numbers into pointers:
   0x438 bytes on 32-bit like the file item, larger on 64-bit. */
typedef struct DesignItem {
    uint32_t at000, at004;      /* +0x0 */
    uint32_t code;              /* +0x8: the file's code (Screenshot_CodeMap gives `mapped`) */
    uint32_t at00c;             /* +0xc */
    HgWord mapped;              /* +0x10 (its low half read as a word) */
    char name[0x20];            /* +0x14 */
    char name2[0x20];           /* +0x34 */
    struct DesignItem *parent;  /* +0x54: an item (the file's number n: items + n, as 1.2 computes it; NULL none) */
    char name3[0x20];           /* +0x58 */
    struct DesignItem *child;   /* +0x78: an item, as `parent` */
    char models[6][0x20];       /* +0x7c: model names; a first starting with 'g' / 'G' is skipped (Gear_ApplyParts) */
    uint8_t at13c[0x20];        /* +0x13c */
    float pos[3];               /* +0x15c: its offset (negated into Gear_ApplyPart's transform) */
    uint8_t parts[10][0x48];    /* +0x168: its part slots (Gear_WalkParts) */
} DesignItem;

/* The file's item (0x438 bytes, the exact 1.2 layout; only Model_Rebuild's parser reads it). The bytes before
   `parent`, `name3`, and the bytes from `models` on are DesignItem's fields of the same names. */
typedef struct DesignItemFile {
    uint8_t head[0x54];         /* +0x0: at000 .. name2 */
    uint32_t parent;            /* +0x54: an item number (0 none) */
    char name3[0x20];           /* +0x58 */
    uint32_t child;             /* +0x78: an item number (0 none) */
    uint8_t tail[0x3bc];        /* +0x7c: models, at13c, pos, parts */
} DesignItemFile;

/* The tail (0x3c bytes; Gear_BuildDesign copies it whole). */
typedef struct DesignTail {
    uint32_t format;            /* +0x0: 1 or 2 (2: the new part format, Gear_BuildFromDesign) */
    char name[0x20];            /* +0x4: the design's name */
    int32_t partCount;          /* +0x24 */
    uint32_t at028;             /* +0x28 */
    uint32_t layout;            /* +0x2c: the cockpit layout (GearBlock cockpitLayout; Gear_ReadDesignName) */
    uint32_t words[3];          /* +0x30: the gear block's atbcb / atbcf / atbd3 */
} DesignTail;

typedef struct DesignRecord {
    uint8_t head[0x84];         /* +0x0: the file's head (dword +0 must be 0) */
    int32_t itemCount;          /* +0x84 */
    DesignItem *items;          /* +0x88: its items */
    DesignTail tail;            /* +0x8c */
    DesignPart *parts;          /* +0xc8: its parts */
    uint32_t extraSize;         /* +0xcc */
    uint8_t *extra;             /* +0xd0 */
} DesignRecord;

#define DS_AT(t, m, off) typedef char t##_##m##_At[offsetof(t, m) == (off) ? 1 : -1]
/* the parser's three copies: the head fields, name3, and models .. parts in one piece (no padding inside; these
   two spans hold on any pointer size) */
typedef char DesignItem_Head[offsetof(DesignItem, name2) + sizeof(((DesignItem *)0)->name2) - offsetof(DesignItem, at000) == 0x54 ? 1 : -1];
typedef char DesignItem_Tail[offsetof(DesignItem, parts) + sizeof(((DesignItem *)0)->parts) - offsetof(DesignItem, models) == 0x3bc ? 1 : -1];
DS_AT(DesignItemFile, parent, 0x54);
DS_AT(DesignItemFile, name3, 0x58);
DS_AT(DesignItemFile, child, 0x78);
DS_AT(DesignItemFile, tail, 0x7c);
typedef char DesignItemFile_Size[sizeof(DesignItemFile) == 0x438 ? 1 : -1];
DS_AT(DesignTail, partCount, 0x24);
DS_AT(DesignTail, layout, 0x2c);
typedef char DesignTail_Size[sizeof(DesignTail) == 0x3c ? 1 : -1];
#undef DS_AT


#endif
