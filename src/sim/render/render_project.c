/*
 * The sub-pixel vertex positions (an addition to ProjectVertex). The hgrc.cfg word
 * "nosubpixel" sets g_renderSubpixelOff (then the game's own ProjectVertex only).
 */
#include <stdlib.h>
#include <string.h>

#include "../hud/render_submit.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "plugin.h"
#include "render_clip_2.h"
#include "../data/vertex.h"
#include "render_project.h"

int g_renderSubpixelOff;

/*
 * Sub-pixel vertex positions. ProjectVertex stores each corner's screen
 * position as whole pixels (it truncates x * (1/z)), which made sense for the
 * 1997 software rasteriser but makes polygons wobble once the 640x480 picture
 * is scaled up. The exact position is remembered here, keyed by what the game
 * later hands the plugin for that corner (the whole-pixel x and y and the
 * camera depth z), and a wrapper around the plugin's Render puts it back.
 * A corner the table does not know (clipped edges, the 2D overlay) keeps its
 * whole-pixel position, as before.
 */
#define SUBPIXEL_SLOTS (1u << 18)

typedef struct SubpixelSlot {
    int ix, iy;
    uint32_t zBits;
    float fx, fy;
} SubpixelSlot;

static SubpixelSlot *g_subpixel;

static unsigned SubpixelIndex(int ix, int iy, uint32_t zBits)
{
    unsigned h = (unsigned)ix * 73856093u ^ (unsigned)iy * 19349663u ^ zBits * 83492791u;

    return (h ^ (h >> 15)) & (SUBPIXEL_SLOTS - 1);
}


// FUNCTION: HGSIM 0x100a62c4
ProjVertex *__cdecl Render_ProjectVertexSubpixel(ProjVertex *vertex)
{
    if (g_renderSubpixelOff)
        return Render_ProjectVertex(vertex);
    {
    int done = vertex->flags & 1; /* projected already this frame */
    ProjVertex *result = Render_ProjectVertex(vertex);

    if (!done && g_subpixel != NULL) {
        const ProjVertex *p = vertex;
        int ix = p->screenX, iy = p->screenY;
        float s = g_renderOneC / p->cam[2].f32;
        float fx = p->cam[0].f32 * s + (float)(int)g_viewProj.centreX;
        float fy = (float)(int)g_viewProj.centreY - p->cam[1].f32 * s;

        /* Only within a pixel of the game's own result, in case of surprises. */
        if (fx - (float)ix < 1.01f && (float)ix - fx < 1.01f && fy - (float)iy < 1.01f &&
            (float)iy - fy < 1.01f) {
            SubpixelSlot *slot;
            uint32_t zBits;

            zBits = p->cam[2].u32;
            slot = &g_subpixel[SubpixelIndex(ix, iy, zBits)];
            slot->ix = ix;
            slot->iy = iy;
            slot->zBits = zBits;
            slot->fx = fx;
            slot->fy = fy;
        }
    }
    return result;
    }
}

/* The plugin's Render(op, ctx, vertices, count, texture); vertices are 36 bytes. The game calls Plugin_Render by
   name; while the sub-pixel positions are on it goes through SubpixelRender (the original's wrapper swapped the
   plugin's Render entry word). */
static int g_subpixelWrapped;

static int __cdecl SubpixelRender(int op, void *ctx, DrawVertex verts[], int count, void *tex)
{
    int i;

    if (verts != NULL && g_subpixel != NULL) {
        for (i = 0; i < count; i++) {
            DrawVertex *v = &verts[i];
            int ix = (int)v->x.f32, iy = (int)v->y.f32;
            uint32_t zBits;
            const SubpixelSlot *slot;

            if ((float)ix != v->x.f32 || (float)iy != v->y.f32)
                continue; /* not a whole-pixel corner */
            zBits = v->z.u32;
            slot = &g_subpixel[SubpixelIndex(ix, iy, zBits)];
            if (slot->ix == ix && slot->iy == iy && slot->zBits == zBits) {
                v->x.f32 = slot->fx;
                v->y.f32 = slot->fy;
            }
        }
    }
    return Render(op, ctx, verts, count, tex);
}

int __cdecl Plugin_Render(int mode, void *surf, void *verts, int count, void *tex)
{
    if (g_subpixelWrapped)
        return SubpixelRender(mode, surf, verts, count, tex);
    return Render(mode, surf, verts, count, tex);
}

/* Wraps the renderer's Render once (it used to wait for the plugin's Render entry; the renderer is built in). */
void Render_WrapPluginRender(void)
{
    if (g_subpixelWrapped)
        return;
    if (g_subpixel == NULL)
        g_subpixel = (SubpixelSlot *)calloc(SUBPIXEL_SLOTS, sizeof(SubpixelSlot));
    if (g_subpixel == NULL)
        return;
    g_subpixelWrapped = 1;
}
