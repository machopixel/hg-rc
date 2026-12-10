#include "screen_add.h"
#include "../data/screenkey.h"
#include "../util/access.h"
#include "../sound/mono_clear.h"
#include "rect_scale.h"
#include "../world/str_compare.h"
#include "../crt/hg_winheap.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../crt/str_compare.h"

// FUNCTION: HGSIM 0x10074b80
int __cdecl Screen_AddKey(uint32_t value)
{
    ScreenKey *entry = Hg_HeapAlloc(g_heapCurrent, 1, sizeof(ScreenKey));

    if (entry == 0)
        return 0;
    Mem_Fill(entry, 0, sizeof(ScreenKey));
    entry->key = (int32_t)value;
    if (g_screenKeys.listHead == 0)
        g_screenKeys.listHead = entry;
    else
        g_screenKeys.listTail->next = entry;
    g_screenKeys.listTail = entry;
    return 1;
}
