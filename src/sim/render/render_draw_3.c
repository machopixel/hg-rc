#include "render_take.h"
#include "render_defs.h"
#include "../util/access.h"
#include "../data/renderstate.h"
#include "routes.h"

/* Plugin vertex as the display driver callback takes it (36 bytes). */
typedef struct DriverVertex {
    float x, y;
    uint32_t unset08, unset0c;
    uint32_t color;
    uint32_t unset14;
    uint32_t fog;
    uint32_t unset1c, unset20;
} DriverVertex;

typedef int(__cdecl *DriverPolyFn)(int count, void *vertices, uint32_t color);
#define DRIVER_POLY Render_PolyDriver

static void SetVertex(DriverVertex *v, int x, int y, uint32_t color)
{
    v->x = (float)x;
    v->y = (float)y;
    v->unset08 = 0x7f7fc99eu;     /* 1.2 (0x1008fc0f / 0x1008fce8): z at the far end, 3.4e38 */
    v->unset0c = 0;
    v->color = color;
    v->unset14 = 0;
    v->fog = 0xff000000u;
    v->unset1c = 0;
    v->unset20 = 0;
}

// FUNCTION: HGSIM 0x100a291d
// FUNCTION: HGSIM12 0x1008fc0f
int __cdecl Render_DrawFlatQuad(int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3, uint32_t color)
{
    DriverVertex v[4];

    SetVertex(&v[0], x0, y0, color);
    SetVertex(&v[1], x1, y1, color);
    SetVertex(&v[2], x2, y2, color);
    SetVertex(&v[3], x3, y3, color);
    return DRIVER_POLY(4, v, color);
}

// FUNCTION: HGSIM 0x100a29da
// FUNCTION: HGSIM12 0x1008fce8
int __cdecl Render_DrawSkyTriangle(int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color)
{
    DriverVertex v[3];

    SetVertex(&v[0], x0, y0, color);
    SetVertex(&v[1], x1, y1, color);
    SetVertex(&v[2], x2, y2, color);
    return DRIVER_POLY(3, v, color);
}
