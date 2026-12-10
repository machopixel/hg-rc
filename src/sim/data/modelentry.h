/* A model entry (0x7e bytes, g_entryBlock.table; Slot_*). Every field sits at the offset the code read it at
   (checked below) with the type it was read with; an offset read two ways is an HgWord / HgHalf union
   (util/access.h); atNNN: read there, meaning not clear yet. */
#ifndef HG_SIM_DATA_MODELENTRY_H
#define HG_SIM_DATA_MODELENTRY_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"

#pragma pack(push, 1)
typedef struct HG_MAY_ALIAS ModelEntry {
    HgWord   key; /* +0x0: its key (0xfffffffe: free; Slot_ClaimFree) */
    HgWord   level; /* +0x4: its current level (Slot_SetLevel) */
    char     names[4][0x10]; /* +0x8: per level its model name (8 characters, zero at +8 of each) (Slot_Add) */
    HgWord   word48; /* +0x48: the word set by Slot_SetWord48 */
    HgWord   word; /* +0x4c: the 16-bit word of Slot_SetWord (cleared as a dword) */
    MdlPtr   objects[4]; /* +0x50: the model objects made for it, per level (Obj_Delete, Cell_Unlink) */
    NodePtr  modelKey; /* +0x60: its scene node, the key Slot_FindKey looks for */
    uint32_t at064; /* +0x64 */
    uint32_t at068; /* +0x68 */
    uint32_t at06c; /* +0x6c */
    uint32_t at070; /* +0x70 */
    uint16_t levelWords[4]; /* +0x74: per level the word Slot_Add stores */
    HgHalf   state; /* +0x7c: its state word */
} ModelEntry;
#pragma pack(pop)

typedef char ModelEntry_key_At[offsetof(ModelEntry, key) == 0x0 ? 1 : -1];
typedef char ModelEntry_level_At[offsetof(ModelEntry, level) == 0x4 ? 1 : -1];
typedef char ModelEntry_names_At[offsetof(ModelEntry, names) == 0x8 ? 1 : -1];
typedef char ModelEntry_word48_At[offsetof(ModelEntry, word48) == 0x48 ? 1 : -1];
typedef char ModelEntry_word_At[offsetof(ModelEntry, word) == 0x4c ? 1 : -1];
typedef char ModelEntry_objects_At[offsetof(ModelEntry, objects) == 0x50 ? 1 : -1];
/* past the object pointers: the 32-bit offsets */
#if UINTPTR_MAX == 0xffffffffu
typedef char ModelEntry_modelKey_At[offsetof(ModelEntry, modelKey) == 0x60 ? 1 : -1];
typedef char ModelEntry_at064_At[offsetof(ModelEntry, at064) == 0x64 ? 1 : -1];
typedef char ModelEntry_at068_At[offsetof(ModelEntry, at068) == 0x68 ? 1 : -1];
typedef char ModelEntry_at06c_At[offsetof(ModelEntry, at06c) == 0x6c ? 1 : -1];
typedef char ModelEntry_at070_At[offsetof(ModelEntry, at070) == 0x70 ? 1 : -1];
typedef char ModelEntry_levelWords_At[offsetof(ModelEntry, levelWords) == 0x74 ? 1 : -1];
typedef char ModelEntry_state_At[offsetof(ModelEntry, state) == 0x7c ? 1 : -1];
typedef char ModelEntry_Size[sizeof(ModelEntry) == 0x7e ? 1 : -1];
#endif

/* entry i of g_entryBlock.table (data/records9.h) */
typedef char ModelEntry_TableSize[sizeof(g_entryBlock.table) >= 0x465 * sizeof(ModelEntry) ? 1 : -1];
#define MENTRY_AT(i) (&((ModelEntry *)(void *)g_entryBlock.table)[i])

#endif
