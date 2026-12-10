#include "../misc/fns.h"
#include "../data/modelentry.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "slot_claim.h"

/* Entries are 0x7e bytes, so fields are not always 4-byte aligned. */
#define COUNT (&g_entryCount)
#define ENTRY(i) MENTRY_AT(i)

/* Entries whose first dword is -2 take the dword at src+4; their +0x48 goes from -1 to -2. */
// FUNCTION: HGSIM 0x1003acf3
void __cdecl Slot_ClaimFree(UnitPtr src)
{
    int i;

    for (i = 0; i < *COUNT; i++) {
        ModelEntry *e = ENTRY(i);

        if (e->key.u32 == 0xFFFFFFFEu) {
            e->key.u32 = src->number.u32;
            if (e->word48.u32 == 0xFFFFFFFFu)
                e->word48.u32 = 0xFFFFFFFEu;
        }
    }
}

// FUNCTION: HGSIM 0x1003b417
NodePtr __cdecl Slot_Key(int index)
{
    NodePtr result = 0;

    if (index < *COUNT && index >= 0)
        result = ENTRY(index)->modelKey;
    return result;
}

// FUNCTION: HGSIM 0x1003b485
int __cdecl Slot_FindKey(const void *key)
{
    int i;

    for (i = 0; i < *COUNT; i++) {
        if ((const void *)ENTRY(i)->modelKey == key)
            return i;
    }
    return -1;
}

// FUNCTION: HGSIM 0x1003b50f
void __cdecl Slot_SetWord(int index, uint32_t value)
{
    ENTRY(index)->word.u32 = value & 0xFFFFu;
}
