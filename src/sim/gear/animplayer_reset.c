#include "animplayer_reset.h"
#include "../data/animfolder.h"
#include "../data/animplayer.h"
#include "../util/access.h"
#include "../data/views.h"
#include "../data/records10.h"


// FUNCTION: HGSIM 0x100480f2
void __cdecl AnimPlayer_ResetEntry(AnimFolderEntry *entry)
{
    entry->key = 0xffffffffu;
    entry->at004 = 0;
    entry->at006 = 0;
}

// FUNCTION: HGSIM 0x100480ab
void __cdecl AnimPlayer_ResetAll(void)
{
    int i;

    for (i = 0; i < 0x60; i++)
        AnimPlayer_ResetEntry(AFOLDER_AT(i));
    AFOLDER_COUNT = 0;
}

// FUNCTION: HGSIM 0x10048030
int __cdecl AnimPlayer_Register(uint32_t a, int16_t b, int16_t c)
{
    AnimFolderEntry *entry;
    int32_t used;

    if (AFOLDER_COUNT == -1)
        AnimPlayer_ResetAll();
    if (AFOLDER_COUNT == -1 || AFOLDER_COUNT >= 0x60)
        return -1;
    entry = AFOLDER_AT(AFOLDER_COUNT);
    entry->key = a & 0xffff;
    entry->at004 = b;
    entry->at006 = c;
    used = AFOLDER_COUNT;
    AFOLDER_COUNT = AFOLDER_COUNT + 1;
    return used;
}
