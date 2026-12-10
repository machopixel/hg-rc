#include "../gear/menu_clear.h"
#include "../data/menus.h"
#include "../data/textpanels.h"
#include "../util/access.h"
#include "../data/netgame.h"
#include "../data/world.h"
#include "menu_clear.h"

// FUNCTION: HGSIM 0x100765f6
void *__cdecl Menu_Top(const void *obj)
{
    void *result = 0;

    const TextPanel *tp = (const TextPanel *)obj;

    if (tp->depth > 0)
        result = ((void *const *)tp->values)[tp->depth - 1];
    return result;
}

// FUNCTION: HGSIM 0x10076667
void __cdecl Menu_Clear(void *obj)
{
    ((TextPanel *)obj)->depth = 0;
}
