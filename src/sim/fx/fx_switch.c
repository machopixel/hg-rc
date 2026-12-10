#include "fx_switch.h"
#include "../data/fxrecord.h"
#include "../data/scenenode.h"
#include "fx_free.h"
#include "../world/node_world.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../data/effects.h"
#include "../data/fxdata.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
static const char g_fxFormat[8] = "pe: %x\n";


// FUNCTION: HGSIM 0x10090d15
int32_t __cdecl Fx_Switch(int32_t value)
{
    FxPtr node;
    int32_t i;

    if (value == -1)
        return (int32_t)g_fxPool.limit;
    if (value == 0 && g_fxPool.first != 0) {
        g_fxPool.listCount = 0;
        for (node = g_fxPool.first; node != 0; node = node->next) {
            g_fxPool.list[g_fxPool.listCount] = node->index;
            g_fxPool.listCount = g_fxPool.listCount + 1;
        }
        for (i = 0; i < (int32_t)g_fxPool.listCount; i++) {
            FxPtr record = FX_AT(g_fxPool.list[i]);

            record->flags = (uint16_t)(record->flags & 0xfffe);
            Node_UnlinkTree(NPTR(record->node));
            Fx_Free((int)record->index);
        }
        g_fxCount = 0;
    }
    g_fxPool.limit = (uint32_t)value;
    Crt_SPrintf(g_fxText, g_fxFormat, (int32_t)g_fxPool.limit);
    return value;
}

