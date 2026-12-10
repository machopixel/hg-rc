#include "mono_clear.h"
#include "../data/soundnames.h"
#include "../ai/hudobj_fill.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/debug.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"

#define NAME_COUNT g_nameEntryCount
#define NAME_ENTRY(i) SOUND_FILE_NAME(i)

// FUNCTION: HGSIM 0x1000df9c
int __cdecl Sound_NameIndex(const char *name)
{
    int free_slot = -1;
    int i;

    /* The gatekeeper of the name table (not in 1.2, which looks an empty name up, finds it in the first free entry,
       counts that entry as used and then stores the next new name in entry -1). */
    if (name[0] == 0)
        return SOUND_NONE;
    for (i = 1; i < NAME_COUNT + 2 && i < SOUND_FILE_NAMES; i++) {
        if (Str_Compare(name, NAME_ENTRY(i)->name) == 0) {
            NAME_ENTRY(i)->uses = NAME_ENTRY(i)->uses + 1;
            return i;
        }
        if (free_slot == -1 && NAME_ENTRY(i)->uses == 0)
            free_slot = i;
    }
    if (free_slot == -1)
        return SOUND_NONE;      /* the table is full */
    NAME_COUNT = NAME_COUNT + 1;
    Str_Copy(NAME_ENTRY(free_slot)->name, name);
    NAME_ENTRY(free_slot)->uses = 1;
    return free_slot;
}

// FUNCTION: HGSIM 0x1000ecb0
void __cdecl Sound_StopByName(const char *name)
{
    int index;
    int i;

    if (g_soundState == 0)
        return;
    index = Sound_NameIndex(name);
    for (i = 0; i < 0x10; i++) {
        SoundState *block = g_soundState;

        if (block->state[i] != 0 && block->id[i] == index) {
            block->state[i] = 3;
            break;
        }
    }
}
