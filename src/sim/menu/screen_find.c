#include "screen_find.h"
#include "../data/screenkey.h"
#include "../util/access.h"
#include "../data/readout.h"
#include "../data/sim9.h"
#include "../data/state9.h"

// FUNCTION: HGSIM 0x10076689
void *__cdecl Screen_FindActive(void)
{
    ScreenKey *node = g_screenKeys.listHead;
    void *result = 0;

    while (node != 0) {
        if (node->state == 1) {
            result = node->panel;
            break;
        }
        node = node->next;
    }
    return result;
}
