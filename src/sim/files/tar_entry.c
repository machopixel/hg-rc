#include "../ai/tar_entry.h"
#include "../data/tararchive.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../util/access.h"
#include "tar_entry.h"

// FUNCTION: HGSIM 0x100c6f0e
int __cdecl Tar_EntryOffset(TarArchive *obj, int index)
{
    if (index < 0 || index >= obj->count)
        return -1;
    return (int)obj->entries[index].size;   /* +0xc + index * 12: the entry's size */
}
