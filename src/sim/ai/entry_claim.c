#include "../misc/fns.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/entries.h"
#include "entry_claim.h"

#define COUNT (&g_entries.count)

// FUNCTION: HGSIM 0x1003356a
int __cdecl Entry_InUse(const unsigned char *entry)
{
    return entry ? (int)((EntryRecord *)(void *)entry)->used : -1;
}

// FUNCTION: HGSIM 0x10033580
int __cdecl Entry_UnitId(const unsigned char *entry)
{
    if (entry && ((EntryRecord *)(void *)entry)->key != 0xFFFFFFFFu)
        return (int)((EntryRecord *)(void *)entry)->key;
    return -1;
}

/* Marks the entry as in use (+0x10 = 1) with the value at src+4 in +0x14. */
// FUNCTION: HGSIM 0x1003359f
int __cdecl Entry_Claim(unsigned char *entry, UnitPtr src)
{
    if (entry == 0 || src == 0)
        return 0;
    ((EntryRecord *)(void *)entry)->key = src->number.u32;
    ((EntryRecord *)(void *)entry)->used = 1;
    return 1;
}

/* Clears the entry (+0x10 = 0, +0x14 = -1); src is only checked for non-null. */
// FUNCTION: HGSIM 0x100335cf
int __cdecl Entry_Release(unsigned char *entry, const unsigned char *src)
{
    if (entry == 0 || src == 0)
        return 0;
    ((EntryRecord *)(void *)entry)->key = 0xFFFFFFFFu;
    ((EntryRecord *)(void *)entry)->used = 0;
    return 1;
}

// FUNCTION: HGSIM 0x10033c42
unsigned char *__cdecl Entry_Get(int index)
{
    if (index < 0 || index >= *COUNT)
        return 0;
    return (unsigned char *)&g_entries.rec[index];
}
