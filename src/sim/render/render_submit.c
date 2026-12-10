#include "../hud/render_submit.h"
#include "../data/mesh.h"
#include "../data/modelobject.h"
#include "render_modes.h"
#include <stdint.h>
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "plugin.h"
#include "../data/screen9.h"
#include "../data/consts10.h"
#include "render_clip_2.h"
#include "render_submit.h"
#include "../data/vertex.h"
static const float g_renderZeroG = 0.0f;  /* (was 0x1012baa8) */
static const float g_render5B = 5.0f;  /* (was 0x1012baac) */
static const float g_render24 = 24.0f;  /* (was 0x1012baa4) */

#define RENDER_PLUGIN ((void *)&g_screen.lineSurface)
#define RENDER_CALL Plugin_Render
#define MAX_POLY 255 /* the projected list holds at most 0xff vertices */
#define ONE_BITS 0x3f800000u
/* the renderer's state call [0x109e3d40], 1.0's numbering */
#define RENDER_STATE SetState

/* Fields of a 36-byte plugin vertex taken from a projected vertex: screen x, y as floats, camera z. */
static void ScreenPosition(DrawVertex *v, const ProjVertex *p)
{
    v->x.f32 = (float)p->screenX;
    v->y.f32 = (float)p->screenY;
    v->z.u32 = p->cam[2].u32;
}

// FUNCTION: HGSIM 0x100a0339
int __cdecl Render_SubmitVertexPtrs_100a0339(void *texture, ProjVertex *const *projected, int count)
{
    DrawVertex buf[MAX_POLY];
    DrawVertex *v = buf;
    ProjVertex *const *next = projected;
    int left = count;

    if (texture == NULL)
        return 0;
    while (left-- != 0) {
        const ProjVertex *p = *next++;

        ScreenPosition(v, p);
        v->rhw.f32 = g_camera->projScaleX.f32 / p->cam[2].f32;
        v->u.u32 = p->uv[0].u32;
        v->v.u32 = p->uv[1].u32;
        v->light = 0xff;
        v->colour.b[0] = (unsigned char)g_lighting.colourR;
        v->colour.b[1] = (unsigned char)g_lighting.colourG;
        v->colour.b[2] = (unsigned char)g_lighting.colourB;
        v->colour.b[3] = (unsigned char)g_sky.colourA;
        if (left < count - 2)
            v->specular = 0;
        else
            v->specular = 0xff000000u;
        v++;
    }
    /* 1.2 (0x1008d51a): the call of its 3DFX / PowerVR mode (the other mode used RENDER_KEY_SMOOTH_WRAP_BLEND) */
    RENDER_CALL(RENDER_TEX_SMOOTH_WRAP, RENDER_PLUGIN, buf, count, texture);
    return 1;
}

// FUNCTION: HGSIM 0x100ac738
void __cdecl Render_SubmitClipped_100ac738(SceneVertex *verts, unsigned count)
{
    unsigned n = Render_ClipPolygon(verts, count, g_camera->nearRange.u32, g_camera->farPlane.u32);
    DrawVertex buf[MAX_POLY];
    int32_t desc[2];
    DrawVertex *out;
    ProjVertex *const *next;
    unsigned i;

    if (n < 3)
        return;
    next = g_projList;
    out = buf + (n - 1);
    for (i = 0; i < n; i++, out--) {
        const ProjVertex *p = *next++;
        float u;

        ScreenPosition(out, p);
        /* 1.2 (0x100974e8): rhw 1 / z (1.0: 1) */
        out->rhw.f32 = (float)((double)g_polygonKOne / (double)p->cam[2].f32);
        out->u.u32 = ONE_BITS;
        out->v.u32 = ONE_BITS;
        out->light = 0xfe;
        out->colour.b[0] = 0xf2;
        out->colour.b[2] = 0x46;
        out->colour.b[1] = 0xae;
        out->specular =
            (uint32_t)Render_FogLevel(p->cam[2].f32, verts->world[1].f32) << 24;
        u = p->uv[0].f32;
        if (!(u < g_render24) && !(u > g_render24)) {
            out->colour.b[3] = 0x40;
            out->specular = 0xbf000000u;            /* 1.2's 3DFX / PowerVR mode: the fog byte 0xbf */
        } else {
            out->colour.b[3] = 0;
            out->specular = 0xff000000u;
        }
    }
    /* 1.2: its 3DFX / PowerVR mode with fog on turns the renderer's fog off here (1.2's state 1 = our 2) */
    if (g_fogSwitch != 0)
        RENDER_STATE(RENDER_STATE_FOG, 0);
    desc[1] = 0xfe;
    RENDER_CALL(RENDER_COLOUR_SMOOTH_BLEND, RENDER_PLUGIN, buf, (int)n, desc);
}

// FUNCTION: HGSIM 0x100ad1f3
void __cdecl Render_DrawPartFog(unsigned char *obj, const ModelPoly *part)
{
    SceneVertex recs[MAX_POLY];
    float fogParam = *(float *)(obj + 0x18);
    const SceneVertex *table;
    SceneVertex *rec;
    unsigned n, i;
    DrawVertex buf[MAX_POLY];
    int32_t desc[2];
    DrawVertex *out;
    ProjVertex *const *next = g_projList;

    if (part == NULL || (part->worldNormal[1].u32 & 0x80000000u) != 0)
        return;
    g_projCount = 0;
    n = part->count;
    table = MESH_VERTS(part->owner->block);
    for (i = 0, rec = recs; i < n; i++, rec++) {
        const SceneVertex *src = &table[POLY_CORNERS(part)[i]];

        rec->world[0].u32 = src->world[0].u32;
        rec->world[2].u32 = src->world[2].u32;
        if (!(fogParam < g_renderZeroG) && !(fogParam > g_renderZeroG))
            rec->world[1].f32 = 0.0f;
        else
            rec->world[1].f32 = fogParam + g_render5B;
        rec->uv[0].u32 = 0;
        rec->uv[1].u32 = 0;
        rec->proj = 0;
    }
    n = Render_ClipPolygon(recs, n, g_camera->nearRange.u32, g_camera->farPlane.u32);
    if (n < 3)
        return;
    out = buf + (n - 1);
    for (i = 0; i < n; i++, out--) {
        const ProjVertex *p = *next++;

        ScreenPosition(out, p);
        /* 1.2 (0x10097ff0): rhw 1 / z (1.0: 1), light 0xff (1.0: 0xfe) */
        out->rhw.f32 = (float)((double)g_polygonKOne / (double)p->cam[2].f32);
        out->u.u32 = ONE_BITS;
        out->v.u32 = ONE_BITS;
        out->light = 0xff;
        out->colour.b[0] = 0;
        out->colour.b[2] = 0;
        out->colour.b[1] = 0;
        out->colour.b[3] = 0x80;
        out->specular = 0x80000000u;                /* 1.2's 3DFX / PowerVR mode: the fog byte 0x80 */
    }
    desc[1] = 0xff;                                 /* 1.2: 0xff (1.0: 0xfe) */
    if (g_fogSwitch != 0)
        RENDER_STATE(RENDER_STATE_FOG, 0);
    RENDER_CALL(RENDER_COLOUR_SMOOTH_BLEND, RENDER_PLUGIN, buf, (int)n, desc);
}
