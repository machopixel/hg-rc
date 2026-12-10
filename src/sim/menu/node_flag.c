#include "fns.h"
#include "../view/view.h"
#include "../data/sim9.h"
#include "screen_find_3.h"
#include "../data/screenkey.h"

// FUNCTION: HGSIM 0x10074bfa
int __cdecl Screen_Request(int32_t key)
{
    ScreenKey *node;

    if (g_screenKeys.nodesFrozen != 0)
        return 0;
    node = Screen_FindKey(key);
    if (node == 0)
        return 0;
    node->wanted = 1;
    return 1;
}

// FUNCTION: HGSIM 0x100751e4
void __cdecl Screen_Release(int32_t key)
{
    ScreenKey *node = Screen_FindKey(key);

    if (node != 0)
        node->wanted = 0;
}
