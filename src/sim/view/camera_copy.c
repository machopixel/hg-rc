#include "../crt/str_compare.h"
#include "../gfx/lzw_add.h"
#include "../data/renderstate.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "../data/menu.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "camera_copy.h"

// FUNCTION: HGSIM 0x100449fc
int __cdecl Camera_CopyKey(void *dst, const void *src)
{
    const Camera *s = (const Camera *)src;
    Camera *d = (Camera *)dst;

    if (src == 0 || dst == 0)
        return 0;
    if (s->fov.u32 == 0)
        return 0;
    /* position and angles, copied as dwords (the original's moves) */
    Mem_Move(&d->x, &s->x, 6 * sizeof(float));
    return 1;
}
