#include "../menu/light_enable.h"
#include "../data/pointlight.h"
#include "../util/access.h"
#include "../data/input.h"
#include "../data/pool.h"
#include "../data/texts.h"
#include "../data/menus9.h"
#include "../data/hud9.h"
#include "light_enable.h"

// FUNCTION: HGSIM 0x10058389
void __cdecl Light_ResetAll(void)
{
    int i;

    g_lighting.listLast = 0;
    g_lighting.list = g_lighting.listLast;
    g_lightPool.count = 0x100;
    g_lightPool.top = g_lightPool.count - 1;
    for (i = 0; i < 0x100; i++) {
        PointLight *record = PLIGHT_AT(i);

        g_lightPool.stack[i] = i;
        record->enabled = 0;
        record->next = 0;
        record->prev = 0;
        record->number = (uint32_t)i;
        record->p.kind = 0xffffffffu;
        record->p.pos[0].u32 = 0;
        record->p.pos[1].u32 = 0;
        record->p.pos[2].u32 = 0;
        record->p.at01c[0] = 0;
        record->p.at01c[1] = 0;
        record->p.at01c[2] = 0;
        record->p.at028 = 0;
        record->p.radius.u32 = 0;
        record->p.at030 = 0;
        record->p.life = 0xffffffffu;
    }
}

// FUNCTION: HGSIM 0x1005892e
void __cdecl Light_Enable(int index, int flag)
{
    if (index < 0 || index >= ((int32_t)g_lightPool.count))
        return;
    PLIGHT_AT(index)->enabled = flag != 0 ? 1 : 0;
}
