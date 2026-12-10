#include <string.h>
#include "../data/pointlight.h"
#include "../ai/group_profile.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../data/groups.h"
#include "../data/input.h"
#include "../data/pool.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "light_set_3.h"

// FUNCTION: HGSIM 0x100585e1
void __cdecl Light_Set(int32_t index, uint32_t mask, const uint32_t *src)
{
    const LightParams *s = (const LightParams *)(const void *)src;
    PointLight *rec;
    LightParams *d;

    if (src == 0 || index < 0 || index >= ((int32_t)g_lightPool.count))
        return;
    rec = PLIGHT_AT(index);
    d = &rec->p;
    if (mask & 1) {
        d->pos[0].u32 = s->pos[0].u32;
        d->pos[1].u32 = s->pos[1].u32;
        d->pos[2].u32 = s->pos[2].u32;
    }
    if (mask & 2)
        d->kind = s->kind;
    if (mask & 4)
        d->radius.u32 = s->radius.u32;
    if (mask & 8)
        d->life = s->life;
    else
        d->life = 0xffffffffu;
    if (mask & 0x10)
        d->at030 = s->at030;
    if (mask & 0x20) {
        d->at01c[0] = s->at01c[0];
        d->at01c[1] = s->at01c[1];
        d->at01c[2] = s->at01c[2];
    }
    if (mask & 0x40)
        d->at028 = s->at028;
    rec->enabled = (mask & 0x80) ? 1 : 0;
}
