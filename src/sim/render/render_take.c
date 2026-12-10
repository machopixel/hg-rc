#include "render_take.h"
#include "node_set.h"
#include "../util/access.h"
#include "../data/vertex.h"
#include "../world/node_set_2.h"

// FUNCTION: HGSIM 0x100a5c10
ProjVertex *__cdecl Render_TakeVertex(SceneVertex *obj, const uint32_t *screen)
{
    SceneVertex *s = obj;
    ProjVertex *v;

    if (screen == 0 && s->proj != 0)
        return s->proj;
    v = Poly_PopBlock();
    s->proj = v;
    v->cam[0].u32 = s->cam[0].u32;
    v->cam[1].u32 = s->cam[1].u32;
    v->cam[2].u32 = s->cam[2].u32;
    v->local[0].u32 = s->local[0].u32;
    v->local[1].u32 = s->local[1].u32;
    v->local[2].u32 = s->local[2].u32;
    if (screen != 0) {
        v->uv[0].u32 = screen[0];
        v->uv[1].u32 = screen[1];
    } else {
        v->uv[0].u32 = s->uv[0].u32;
        v->uv[1].u32 = s->uv[1].u32;
    }
    v->normal[0].u32 = s->normal[0].u32;
    v->normal[1].u32 = s->normal[1].u32;
    v->normal[2].u32 = s->normal[2].u32;
    v->height.u32 = s->world[1].u32;
    return v;
}

// FUNCTION: HGSIM 0x100a5d25
ProjVertex *__cdecl Render_TakeVertexFor(SceneVertex *obj)
{
    return Render_TakeVertex(obj, 0);
}
