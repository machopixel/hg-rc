#include "debug_file.h"
#include "../data/formation.h"
#include "../crt/heap_alloc.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../world/keyboard_flush.h"
#include "../crt/crt_f.h"
#include "../crt/crt_c.h"
#include "../data/groups.h"
#include "../data/pool.h"
#include "../data/strings9.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x1005259e
int __cdecl Group_FindName(int index, const char *name)
{
    int i;

    if (index >= 0x10)
        return 0;
    for (i = 0; i < g_groupBook.count; i++) {
        if (Str_CompareNoCase(FORM_PROFILE(i)->name, name) == 0) {
            u32a *from = (u32a *)(void *)FORM_PROFILE(i);
            u32a *to = (u32a *)(void *)FORMATION(index);
            int n;

            g_groups[index].profile = (uint32_t)i;
            for (n = 0; n < 0x1d; n++)
                to[n] = from[n];
            return 1;
        }
    }
    return 0;
}
