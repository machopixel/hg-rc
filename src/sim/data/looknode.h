/* A look node (0x38 bytes, W8z_LoadList): one record of a .MLT / .TLT look list, filed in a table of 27 trees by the
   first letter of its name (A..Z, then everything else), each tree ordered by key and, for equal keys, by name
   (Look_Insert / Look_Find). Links are dwords. Layout checked below. */
#ifndef HG_SIM_DATA_LOOKNODE_H
#define HG_SIM_DATA_LOOKNODE_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

typedef struct LookNode {
    struct LookNode *lower;     /* +0x0: the next node with a smaller key */
    struct LookNode *higher;    /* +0x4: the next node with a larger key */
    struct LookNode *nameLower; /* +0x8: among equal keys, the next with a smaller name */
    struct LookNode *nameHigher; /* +0xc */
    int32_t key;                /* +0x10: the record's first 4 bytes at the list's offset */
    char name[0x20];            /* +0x14: the record's name (from the same offset) */
    void *data;              /* +0x34: its copy of the list record */
} LookNode;

/* a node held as a dword (the links, the table's slots) */

/* The records a node's `data` copies. An .MLT material (0x60 bytes,
   Look_LoadMlt, filed by `name`): */
typedef struct MltRecord {
    char name[0x20];            /* +0x0: the material's name (the .TLT record's `material`) */
    char texture[0x20];         /* +0x20: the texture group's name (NameGroup_Ensure) */
    HgWord kind;                /* +0x40: 0..11, the polygon type (Wtb_ReadObject); 3 an animated group */
    uint32_t word44;            /* +0x44: polygon flags bits 8..11 */
    uint32_t word48;            /* +0x48: polygon flags bits 4..7 (kinds 0, 1, 4) */
    int32_t firstFrame;         /* +0x4c: kind 3: the group's frames */
    int32_t lastFrame;          /* +0x50 */
    int32_t period;             /* +0x54: 0xb5 / period fields a frame */
    uint8_t at058[5];
    uint8_t rgb[3];             /* +0x5d: kind 4: the vertex colour (each / 255) */
} MltRecord;
/* A .TLT texture look in memory (Look_LoadTlt, filed by `name`; parsed from the
   file's TltFileRecord, 0x48 bytes on 32-bit like the file record, 0x50 on 64-bit): */
typedef struct TltRecord {
    char material[0x20];        /* +0x0: its material's name (looked up in g_lookItems) */
    char name[0x20];            /* +0x20: the look's name (a WTB polygon's material) */
    uint32_t slot;              /* +0x40: its texture slot (0x100 up; 0xffffffff not yet set) */
    MltRecord *mlt;             /* +0x44 (64-bit +0x48): its material record, once looked up (NULL not yet) */
} TltRecord;
/* The .TLT file's record, the exact 1.2 layout (0x48 bytes; only the parser in look_load.c reads it): */
typedef struct TltFileRecord {
    char material[0x20];        /* +0x0 */
    char name[0x20];            /* +0x20 */
    uint32_t slot;              /* +0x40: 0xffffffff in every record of the game's files */
    uint32_t mlt;               /* +0x44: 0 in every record of the game's files (1.2 fills it in memory) */
} TltFileRecord;
typedef char MltRecord_kind_At[offsetof(MltRecord, kind) == 0x40 ? 1 : -1];
typedef char MltRecord_rgb_At[offsetof(MltRecord, rgb) == 0x5d ? 1 : -1];
typedef char MltRecord_Size[sizeof(MltRecord) == 0x60 ? 1 : -1];
typedef char TltRecord_slot_At[offsetof(TltRecord, slot) == 0x40 ? 1 : -1];
#if UINTPTR_MAX == 0xffffffffu
typedef char TltRecord_Size[sizeof(TltRecord) == 0x48 ? 1 : -1];
#endif
typedef char TltFileRecord_slot_At[offsetof(TltFileRecord, slot) == 0x40 ? 1 : -1];
typedef char TltFileRecord_mlt_At[offsetof(TltFileRecord, mlt) == 0x44 ? 1 : -1];
typedef char TltFileRecord_Size[sizeof(TltFileRecord) == 0x48 ? 1 : -1];

#endif
