#include "../input/input_setup.h"
#include "../data/screenkey.h"
#include "../util/access.h"
#include "../world/hg_heap.h"
#include "../files/crt_f.h"
#include "../mission/panel_close.h"
#include "../data/texts.h"
#include "../data/strings9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "panel_close.h"
#include "screen_free.h"

// FUNCTION: HGSIM 0x10074c8f
void __cdecl Screen_FreeKeys(void)
{
    ScreenKey *node = g_screenKeys.listHead;
    void *freed;

    while (node != 0) {
        Panel_Close(node);
        freed = node;
        node = node->next;
        W4u_HeapFree(freed);
    }
    g_screenKeys.listHead = 0;
    g_screenKeys.listTail = 0;
}
