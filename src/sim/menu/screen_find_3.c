#include "../view/view.h"
#include "../data/screenkey.h"
#include "../data/menus.h"
#include "../data/textpanels.h"
#include "../libm/hg_math.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../hud/render_submit.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "screen_find_3.h"

/* Field of a structure at a byte offset. */

/* Pointers are stored as 32-bit values in the DLL's data. */

// FUNCTION: HGSIM 0x1007652f
ScreenKey *__cdecl Screen_FindKey(int32_t key)
{
    ScreenKey *node = g_screenKeys.listHead;

    while (node != 0 && node->key != key)
        node = node->next;
    return node;
}

// FUNCTION: HGSIM 0x10076624
int32_t __cdecl Menu_Push(void *stack, void *value)
{
    TextPanel *tp = (TextPanel *)stack;
    int32_t count = tp->depth;

    if (count >= 8)
        return 0;
    ((void **)tp->values)[count] = value;
    tp->depth = count + 1;
    return 1;
}
