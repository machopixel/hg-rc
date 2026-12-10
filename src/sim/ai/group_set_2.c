#include "group_set_2.h"
#include "../util/access.h"
#include "debug_file.h"
#include "../data/groups.h"

// FUNCTION: HGSIM 0x100db205
void __cdecl Group_SetNames(void *base)
{
    int i;

    for (i = 0; i < 0x10; i++) {
        Group_FindName(i, (const char *)(BYTES(base) + 8 + (uint32_t)i * 0x11u));
        g_groups[i].unused10 = 0;
    }
}
