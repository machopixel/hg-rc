#include "../util/util.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/readout.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/records10.h"
#include "nav_add.h"

// FUNCTION: HGSIM 0x100ca350
int __cdecl Nav_Add(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    int result = -1;

    if (((int32_t)g_nav.count) < 0x80 && ((int32_t)g_nav.count) != -1) {
        NavPoint *e = &g_nav.points[(uint32_t)((int32_t)g_nav.count)];

        e->pos[0] = b;
        e->pos[1] = c;
        e->pos[2] = d;
        e->state = 1;
        e->flags = 0x401;
        e->owner = a | 0x200;
        e->group = (PTRTAB(a))->group.s32;
        *(u32a *)&e->radius = 0x453b8000;     /* 3000.0 */
        e->node = 0;
        e->name[0] = 0x21;
        e->name[1] = 0;
        result = ((int32_t)g_nav.count);
        g_nav.count = (uint32_t)(int32_t)(((int32_t)g_nav.count) + 1);
    }
    return result;
}
