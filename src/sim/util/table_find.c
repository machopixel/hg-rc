#include "../files/table_find.h"
#include "../data/animkey.h"
#include "../misc/fns_1004.h"
#include "access.h"
#include "../data/state9.h"
#include "table_find.h"

// FUNCTION: HGSIM 0x10012ad9
uint16_t __cdecl Word_Combine(const void *obj, uint16_t key, uint16_t sel)
{
    (void)obj;
    (void)sel;
    return key;
}

// FUNCTION: HGSIM 0x1001c075
AnimKey *__cdecl Table_FindKeyMod(int a, int b, void *tab)
{
    AnimKey *entry = 0;
    int i;

    if (tab == 0)
        return 0;
    a = a % b;
    for (i = 0; i < ANIM_KEY_COUNT(tab); i++) {
        entry = ANIM_KEY_AT(tab, i);
        if (a == entry->time)
            break;
        if (a < entry->time) {
            entry = ANIM_KEY_AT(tab, (i + ANIM_KEY_COUNT(tab) - 1) % ANIM_KEY_COUNT(tab));
            break;
        }
    }
    return entry;
}
