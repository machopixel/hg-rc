#include "../debug/mono_clear.h"
#include "../data/modelentry.h"
#include "str_compare.h"
#include "../util/access.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "slot_add.h"

#define ENTRY_COUNT g_entryCount
#define ENTRY(i) MENTRY_AT(i)

// FUNCTION: HGSIM 0x1003aa7d
int __cdecl Slot_AddRecord(const char *name, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
                         int a5, int a6, unsigned short a7, uint32_t a8)
{
    int result;
    ModelEntry *e;
    int j;

    if (g_entriesReady == 0)
        Slot_ResetAll();
    if (ENTRY_COUNT >= 0x465)
        return -1;
    if (a4 == 0xFFFFFFFFu)
        a4 = 0xFFFFFFFEu;

    if (a5 == 0) {
        e = ENTRY(ENTRY_COUNT);
        e->key.u32 = 0xFFFFFFFEu;
        e->level.u32 = 0xFFFFFFFFu;
        e->word48.u32 = a4;
        e->at068 = a1;
        e->at06c = a2;
        e->at070 = a3;
        Str_CopyN(e->names[a5], name, 8);
        e->names[a5][8] = 0;
        e->at064 = a8;
        result = ENTRY_COUNT;
        ENTRY_COUNT = ENTRY_COUNT + 1;
    } else {
        result = a6;
        if (result < 0)
            return -1;
        e = ENTRY(result);
        Str_CopyN(e->names[a5], name, 8);
    }
    e->levelWords[a5] = a7;

    if (a5 < 4) {
        for (j = a5 + 1; j < 4; j++) {
            Str_CopyN(e->names[j], name, 8);
            e->names[j][8] = 0;
            e->levelWords[j] = a7;
        }
    }
    return result;
}

// FUNCTION: HGSIM 0x1003ac07
void __cdecl Slot_ResetAll(void)
{
    int i, j;

    for (i = 0; i < 0x465; i++) {
        ModelEntry *e = ENTRY(i);

        e->key.u32 = 0xFFFFFFFFu;
        e->level.u32 = 0xFFFFFFFFu;
        e->word48.u32 = 0xFFFFFFFFu;
        e->word.u32 = 0;
        e->state.u16 = 0;
        e->at070 = 0;
        e->at06c = 0;
        e->at068 = 0;
        e->modelKey = 0;
        for (j = 0; j < 4; j++) {
            e->objects[j] = 0;
            e->names[j][0] = 0;
            e->levelWords[j] = 0;
        }
    }
    ENTRY_COUNT = 0;
    g_entriesReady = 1;
}
