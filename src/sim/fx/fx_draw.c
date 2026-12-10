#include "fx_switch.h"
#include "../world/model_get.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../crt/crt_f.h"
#include "../data/renderstate.h"
#include "../render/routes.h"

typedef float HG_MAY_ALIAS w32f;
typedef int(__cdecl *W32DriverFn)(int32_t count, void *verts, uint32_t flags);

/* the C library qsort, still original */

/* 1.2 0x1011e998: the corners' texture coordinates (u, v), read from a random start (1.2's image) */
const uint32_t g_w32_1011e998[16] = {
    0x00000000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x3f800000, 0x3f800000,
};

// FUNCTION: HGSIM12 0x10078be0
int __cdecl Fx_ComparePointDepth(const void *a, const void *b)
{
    const FxScreenPoint *pa = (const FxScreenPoint *)a, *pb = (const FxScreenPoint *)b;

    if (pa->shown == 0 || pb->shown == 0)
        return 0;
    /* fcomp / test ah, 0x41: -1 when b <= a or unordered */
    return pb->z.f32 > pa->z.f32 ? 1 : -1;
}

// FUNCTION: HGSIM12 0x10078c29
void __cdecl Fx_DrawParticleSquare(FxPtr rec, uint8_t *points, uint32_t flags, int32_t count)
{
    const FxScreenPoint *p;
    float x, y, half;
    uint32_t frame;
    int32_t i, k;

    if ((flags & 0x1ff) != 0)
        Crt_QSort((uint8_t *)(points), (uint32_t)count, sizeof(FxScreenPoint), (W7qCompareFn)(Fx_ComparePointDepth));
    for (i = 0; i < count; i++) {
        p = &((const FxScreenPoint *)(const void *)points)[i];
        if (p->shown == 0)
            continue;
        frame = rec->points[i].frame.u32;
        half = (float)((double)rec->points[i].size.s32 / 2.0);
        y = p->y.f32;
        x = p->x.f32;
        k = Rand_Mod(4);
        rec->quad[0].u.u32 = g_w32_1011e998[k * 2];
        rec->quad[0].v.u32 = g_w32_1011e998[k * 2 + 1];
        k++;
        rec->quad[1].u.u32 = g_w32_1011e998[k * 2];
        rec->quad[1].v.u32 = g_w32_1011e998[k * 2 + 1];
        k++;
        rec->quad[2].u.u32 = g_w32_1011e998[k * 2];
        rec->quad[2].v.u32 = g_w32_1011e998[k * 2 + 1];
        k++;
        rec->quad[3].u.u32 = g_w32_1011e998[k * 2];
        rec->quad[3].v.u32 = g_w32_1011e998[k * 2 + 1];
        rec->quad[0].x.f32 = (float)((double)x - (double)half);
        rec->quad[0].y.f32 = (float)((double)y + (double)half);
        rec->quad[1].x.f32 = (float)((double)x + (double)half);
        rec->quad[1].y.f32 = (float)((double)y + (double)half);
        rec->quad[2].x.f32 = (float)((double)x + (double)half);
        rec->quad[2].y.f32 = (float)((double)y - (double)half);
        rec->quad[3].x.f32 = (float)((double)x - (double)half);
        rec->quad[3].y.f32 = (float)((double)y - (double)half);
        if ((int32_t)flags > 0x1ff)
            Texture_SetFrame((int)(flags & 0x1ff), frame & 0xffffu);
        W32_PAINTER(1);
        Render_PolyDriver(4, rec->quad, flags);
        W32_PAINTER(0);
    }
}
