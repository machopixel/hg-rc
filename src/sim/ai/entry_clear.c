#include "../debug/mono_clear.h"
#include "../world/str_compare.h"
#include "../util/hudobj_init.h"
#include "../util/access.h"
#include "../data/weapons.h"
#include "../data/entries.h"
#include "../data/debug.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "entry_clear.h"
#include "../crt/str_compare.h"

// FUNCTION: HGSIM 0x10033c24
int __cdecl Entry_ClearTable(void)
{
    Mem_Fill(&g_entries, 0, sizeof(g_entries));
    return 1;
}
