#include <string.h>
#include "../world/bits_of.h"
#include "../data/settings.h"
#include "../data/teximage.h"
#include "../data/drawsort.h"
#include "../view/screen_types.h"
#include "render_modes.h"

#include "render_draw_2.h"
#include "../hud/render_submit.h"
#include "render_defs.h"
#include <stdint.h>
#include "../util/access.h"
#include "../data/vertex.h"
#include "../gear/obj_tree.h"
#include "../util/util.h"
#include "../view/view.h"
#include "../view/mat3x4_invert.h"
#include "plugindisp_refresh.h"
#include "render_screen.h"
#include "mat3_mul.h"
#include "../ai/segment_compute.h"
#include "../debug/debug_text.h"
#include "../world/node_set_3.h"
#include "render_take.h"
#include "../world/node_clear.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../data/world.h"
#include "../data/hud.h"
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "routes.h"
#include "plugin.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../fx/fx_draw_2.h"
#include "../fx/fx_draw_7.h"
#include "../gfx/gfx_draw.h"
#include "../gfx/gfx_line.h"
#include "gfx_draw.h"
#include "render_clip_2.h"
#include "render_draw_4.h"
#include "render_submit.h"
#include "render_submit_2.h"
#include "../util/math_atan.h"
static const float g_renderHundredD = 100.0f;  /* (was 0x1012ba3c) */
static const float g_render90D = 90.0f;  /* (was 0x1012ba34) */
static const float g_render500 = 500.0f;  /* (was 0x1012ba38) */
static const float g_render46336 = 46336.0f;  /* (was 0x1012ba40) */
static const float g_render45C = 45.0f;  /* (was 0x1012ba2c) */
static const float g_render360D = 360.0f;  /* (was 0x1012ba30) */
static const float g_render256B = 256.0f;  /* (was 0x1012ba44) */

typedef float HG_MAY_ALIAS w22pf;
typedef int(__cdecl *W22pDriverFn)(int32_t count, void *verts, uint32_t flags);

#define W22P_VERTS (g_vertexPool)
#define W22P_DRIVER(n, flags) \
    Render_PolyDriver((n), W22P_VERTS, (uint32_t)(flags))
/* the graphics library, still original (plain cdecl) */

// FUNCTION: HGSIM 0x100a539e
void __cdecl Render_SubmitPolygon(DrawRecord *rec)
{
    int32_t count, n;
    ProjVertex *const *src = rec->verts;
    DrawVertex *out = W22P_VERTS, *v = W22P_VERTS;
    const ProjVertex *p;
    uint32_t flags, kind;

    /* 1.2 (0x1009185b): no polygon, nothing drawn */
    if (rec == 0)
        return;
    count = rec->count.s16;
    flags = rec->flags;
    for (n = count; n != 0; n--) {
        p = *src++;
        out->x.f32 = (float)p->screenX;
        out->y.f32 = (float)p->screenY;
        out->z.u32 = p->cam[2].u32;
        out->u.u32 = p->uv[0].u32;
        out->v.u32 = p->uv[1].u32;
        {
            /* 1.2: the light is the low byte of +0x3c; its other three bytes go to the specular colour (red =
               byte 1, green = byte 2, blue = byte 3) under the fog byte */
            uint32_t c = p->light.u32;

            out->light = c & 0xff;
            out->specular = (uint32_t)p->fog << 24 | (c >> 8 & 0xff) << 16 | (c >> 16 & 0xff) << 8 |
                             (c >> 24 & 0xff);
            out++;
        }
    }
    if (count == 1 && g_renderOptions.pointsDrawn != 0) {
        if (flags != 0x1000)
            Gfx_SetPixel((&g_screen.pane), Render_Ftol(v->x.f32), Render_Ftol(v->y.f32), flags);
        return;
    }
    if (count == 2 && g_renderOptions.linesDrawn != 0) {
        W30_Line(((&g_screen.pane)), Render_Ftol(v[0].x.f32), Render_Ftol(v[0].y.f32),
                           Render_Ftol(v[1].x.f32), Render_Ftol(v[1].y.f32), 0,
                           g_hudColours[flags]);
        return;
    }
    switch (g_renderOptions.drawMode) {
    case 0:
        W22P_DRIVER(count, flags);
        if ((rec->object & 1) != 0)
            Fx_DrawSparkRing(count, W22P_VERTS);
        return;
    case 3:
        W22P_DRIVER(count, flags);
        return;
    case 1:
        kind = flags & 0xf000;
        switch (kind) {
        case 0x2000: case 0x3000: case 0x5000: case 0x6000: case 0x7000: case 0x8000:
        case 0xb000: case 0xc000: case 0xd000: case 0xe000:
            W22P_DRIVER(count, flags);
            return;
        case 0x9000:
            return;
        default:
            W22P_DRIVER(count, 0xf0);
            W22P_DRIVER(count, flags | 0xa000);
            return;
        }
    case 4:
        if ((flags & 0xff) != 0x10)
            W22P_DRIVER(count, (flags & 0xff) | 0xa000);
        return;
    default:
        W22P_DRIVER(count, flags | 0xa000);
        return;
    }
}

typedef int(__cdecl *W22pRenderFn)(int mode, void *surface, void *verts, int count, void *tex);

/* the colour bytes +0x14..+0x16 of a plugin vertex from palette entry index, scaled by the three channel factors */
static void W22p_Shade(DrawVertex *v, uint32_t index)
{
    int32_t c = (int32_t)g_palette[index];

    v->colour.b[0] = (uint8_t)((((c >> 16) & 0xff) * ((int32_t)g_lighting.colourR)) >> 8);
    v->colour.b[1] = (uint8_t)((((c >> 8) & 0xff) * ((int32_t)g_lighting.colourG)) >> 8);
    v->colour.b[2] = (uint8_t)(((c & 0xff) * ((int32_t)g_lighting.colourB)) >> 8);
}

/* the renderer [0x109e3d30] with a texture record of {0, rec1} (see Render_DriverPolygon) */
static void W22p_Render(int mode, DrawVertex *verts, int32_t count, uint32_t rec1)
{
    uint32_t rec[2];

    rec[0] = 0;
    rec[1] = rec1;
    Plugin_Render(mode, ((uint8_t *)&g_screen.lineSurface), verts, count, rec);
}

// FUNCTION: HGSIM 0x1009ef50
void __cdecl Render_DriverPolygon(int32_t count, DrawVertex verts[], uint32_t flags)
{
    DrawVertex *v = verts;
    uint32_t saved, fog;
    int32_t i;

    switch (flags & 0xf000) {
    case 0x8000:
        Fx_DrawOne(flags & 0xfff);
        return;
    case 0x9000:
        Render_DrawItem((int32_t)(flags & 0xfff));
        return;
    case 0:
        flags &= 0xff;
        for (i = 0; i < count; i++, v++) {
            W22p_Shade(v, flags);
            v->light = 0xff;
            v->specular = 0xff000000u;
        }
        W22p_Render(RENDER_COLOUR_SMOOTH, verts, count, flags);
        return;
    case 0x1000:
        flags &= 0xff;
        for (i = 0; i < count; i++, v++) {
            /* row + light (0..0x1f) runs along the palette's 32-step ramps; on the last rows (0xe0, 0xf0) it can pass
               the 256 entries, where 1.0 / 1.2 read the words after the palette (the view's depth scale and
               projection): capped at the last colour */
            {
                uint32_t index = v->light + (flags & 0xf0);

                W22p_Shade(v, index > 0xff ? 0xff : index);
            }
            v->light = 0xff;
        }
        W22p_Render(RENDER_COLOUR_SMOOTH, verts, count, 0);
        return;
    case 0xa000:
        flags &= 0xff;
        if (g_linesAccelerated != 0) {
            int32_t c = (int32_t)g_palette[flags];

            for (i = 0; i < count; i++, v++) {
                v->colour.b[0] = (uint8_t)(c >> 16);
                v->colour.b[1] = (uint8_t)(c >> 8);
                v->colour.b[2] = (uint8_t)c;
                v->light = 0xff;
                v->specular = 0xff000000u;
                /* 1.2 (0x1008bd80): rhw = 1 / z */
                v->rhw.f32 = (float)(1.0 / (double)v->z.f32);
            }
            W22p_Render(RENDER_LINES_FLAT, verts, count, 0);
            return;
        }
        g_penX = (uint32_t)Render_Ftol(v->x.f32);
        g_penY = (uint32_t)Render_Ftol(v->y.f32);
        for (i = 1; i < count; i++)
            Gfx_LineTo(Render_Ftol(verts[i].x.f32), Render_Ftol(verts[i].y.f32), flags);
        Gfx_LineTo(Render_Ftol(v->x.f32), Render_Ftol(v->y.f32), flags);
        return;
    case 0x4000:
        flags &= 0xff;
        for (i = 0; i < count; i++, v++) {
            fog = (uint32_t)Render_Ftol((double)v->light / (double)g_render7B *
                                            g_render255 +
                                        g_renderHalfC);
            v->light = g_fogSwitch != 0 ? fog : 0xff - fog;
        }
        W22p_Render(RENDER_COLOUR_SMOOTH, verts, count, flags);
        return;
    case 0x3000:
        Debug_TextIfOn(flags, count, verts, (uint32_t)(-1));
        return;
    case 0x5000:
        if (g_renderOptions.submitOn != 0)
            Render_SubmitVerts_10006609((int)(flags & 0xff), count, verts);
        return;
    case 0x6000:
        if (g_renderOptions.submitOn != 0) {
            saved = g_renderOptions.forceSubmit;
            g_renderOptions.forceSubmit = 1;
            Render_SubmitVerts_10006609((int)(flags & 0xff), count, verts);
            g_renderOptions.forceSubmit = saved;
        }
        return;
    case 0x2000:
    case 0x7000:
        if (g_renderOptions.submitOn != 0)
            Render_SubmitVerts_10006744(flags & 0xff, count, verts, 0);
        return;
    case 0xb000:
    case 0xc000:
    case 0xd000:
    case 0xe000:
        if (g_renderOptions.submitOn != 0)
            Render_SubmitVerts_10006744(flags & 0xff, count, verts, 1);
        return;
    default:
        return;
    }
}

/* x87: a float product plus a float, rounded once to float */
static float W22p_MulAdd(float a, float b, float c)
{
    return (float)((double)a * (double)b + (double)c);
}

/* x87: a float product minus a float, rounded once to float */
static float W22p_MulSub(float a, float b, float c)
{
    return (float)((double)a * (double)b - (double)c);
}

// FUNCTION: HGSIM 0x100a0880
void __cdecl Render_DrawSky(void)
{
    /* the four 0x58-byte clip vertices; +0..+8 and +0x20.. are never written by the original (nothing reads them before
       Render_ClipPolygon writes them) */
    SceneVertex v[4], *k;
    uint8_t *tex;
    float yaw, pitch, c1, s1, t, kk, r, rc, rs, top, bottom, dt, xmin = 3.4028235e38f, zmin = 3.4028235e38f, cell;
    int32_t ix, iz, m, i;
    uint32_t saved, n;

    if ((int8_t)g_skyTextureName[0] == 0)
        return;
    yaw = g_camera->rot[0];
    pitch = (float)((double)g_render45C - (double)g_camera->rot[1]);
    while (yaw > g_render360D)
        yaw = (float)((double)yaw - (double)g_render360D);
    while (!(yaw >= g_renderZeroD))     /* fcomp / test ah, 1: less, or unordered */
        yaw = (float)((double)yaw + (double)g_render360D);
    c1 = Math_SinTable((float)((double)yaw + (double)g_render90D));
    s1 = Math_SinTable(yaw);
    t = Math_SinTable(pitch);
    t = (float)((double)t / (double)Math_SinTable((float)((double)pitch + (double)g_render90D)));
    kk = (float)((double)g_render500 / (double)t);
    r = g_sky.radius;
    rc = (float)((double)r * (double)c1);
    rs = (float)((double)r * (double)s1);

    memset(v, 0, sizeof(v));
    k = v;
    k[0].world[0].f32 = W22p_MulAdd(kk, s1, -rc);
    k[1].world[0].f32 = W22p_MulAdd(kk, s1, rc);
    k[2].world[0].f32 = (float)((double)rs + (double)rc);
    k[3].world[0].f32 = (float)((double)rs + (double)-rc);
    k[0].world[2].f32 = W22p_MulSub(kk, c1, -rs);
    k[1].world[2].f32 = W22p_MulSub(kk, c1, rs);
    k[2].world[2].f32 = (float)((double)rc - (double)rs);
    k[3].world[2].f32 = (float)((double)rc - (double)-rs);
    top = (float)((double)g_render500 + (double)g_camera->y);
    k[1].world[1].f32 = top;
    k[0].world[1].f32 = top;
    bottom = (float)((double)g_camera->y - (double)g_renderHundredD);
    k[3].world[1].f32 = bottom;
    k[2].world[1].f32 = bottom;

    for (i = 0; i < 4; i++) {
        if (!(k[i].world[0].f32 >= xmin))
            xmin = k[i].world[0].f32;
        if (!(k[i].world[2].f32 >= zmin))
            zmin = k[i].world[2].f32;
    }
    cell = g_sky.cell;
    m = Render_Ftol(cell);
    ix = Render_Ftol(xmin) - Render_Ftol(xmin) % m;
    iz = Render_Ftol(zmin) - Render_Ftol(zmin) % m;
    dt = (float)((double)((s32a)g_frameTime) * (double)g_sky.speed /
                 (double)g_render46336);
    g_sky.scroll = (float)((double)g_sky.scroll + (double)dt);
    g_sky.drift = (float)((double)g_sky.drift + (double)dt);
    if (g_sky.scroll >= g_render256B) {     /* test ah, 1: not less, ordered */
        *(uint32_t *)&g_sky.scroll = 0;
        *(uint32_t *)&g_sky.drift = *(uint32_t *)&g_sky.scale;
    }
    for (i = 0; i < 4; i++) {
        SceneVertex *p = &k[i];

        p->uv[0].f32 = (float)(((double)p->world[0].f32 - (double)ix) / (double)cell +
                                   (double)g_sky.scroll);
        p->uv[1].f32 = (float)(((double)p->world[2].f32 - (double)iz) / (double)cell +
                                   (double)g_sky.scroll);
    }
    for (i = 0; i < 4; i++)
        k[i].world[0].f32 = (float)((double)k[i].world[0].f32 + (double)g_camera->x);
    for (i = 0; i < 4; i++)
        k[i].world[2].f32 = (float)((double)k[i].world[2].f32 + (double)g_camera->z);
    for (i = 0; i < 4; i++)
        k[i].proj = 0;

    saved = g_renderOptions.forceSubmit;
    g_renderOptions.forceSubmit = 0;
    n = Render_ClipPolygon(v, 4, *(uint32_t *)&g_viewProj.nearZ, 0x4caba950u);
    if (n != 0) {
        /* 1.2 (0x1008da61) loads the cloud texture as .TEX and describes it with its own palette */
        if (g_sky.image == 0 && (int8_t)g_skyTextureName[0] != 0) {
            tex = BYTES(Cache_Load(g_skyTextureName, W31_TypeTex(), (uint32_t *)(0)));
            g_sky.image = tex;
            if (tex != 0) {
                g_w31TexLoaded++;
                W31_DescribeFileTex(&g_w31FileTex[1], tex, &g_skyTexHandle);
            } else {
                g_w31TexMissing++;
            }
        }
        if (g_sky.image != 0)
            Render_SubmitVertexPtrs_100a0339(&g_skyTexHandle, g_projList, (int32_t)n);
    }
    g_renderOptions.forceSubmit = saved;
}

#define W22P_GROUND (g_renderOptions.groundOn != 0 ? g_groundColour : 0)
#define W22P_SKY g_skyColour

/* a quad from the screen rectangle record (a copy of 0x109e3e00) moved by (dx, dy), w + ew wide, h + eh high */
static void W22p_RectQuad(int32_t dx, int32_t dy, int32_t w, int32_t h, uint32_t colour)
{
    int32_t s[5], x2, y2;

    memcpy(s, ((uint8_t *)&g_screen.pane), sizeof(s));
    s[1] += dx;
    s[2] += dy;
    x2 = s[1] + w;
    y2 = s[2] + h;
    Render_DrawFlatQuad(s[1], s[2], s[1], y2, x2, y2, x2, s[2], colour);
}

// FUNCTION: HGSIM 0x100a0def
void __cdecl Render_DrawBackground(void *view)
{
    int32_t left = (int32_t)g_viewProj.clipLeft, right = (int32_t)g_viewProj.clipRight, top = (int32_t)g_viewProj.clipTop, bottom = (int32_t)g_viewProj.clipBottom;
    int32_t corner, h14 = 0, ha8 = 0, hb4 = 0, ha4 = 0;

    /* 1.2 (0x1008dff3) also works out the horizon band here (its width and depth from the camera's roll, four
       corners per case below, the band's vertices) and draws it outside its 3DFX / PowerVR mode. That mode is always
       on, so the band and everything that only fed it are gone */
    corner = Render_ScreenToPlane(left, top, (const uint8_t *)(view));
    corner += Render_ScreenToPlane(right, top, (const uint8_t *)(view)) * 2;
    corner += Render_ScreenToPlane(left, bottom, (const uint8_t *)(view)) * 4;
    corner += Render_ScreenToPlane(right, bottom, (const uint8_t *)(view)) * 8;

    switch (corner) {
    case 0:
        W22p_RectQuad(left, top, right - left, bottom - top, W22P_GROUND);
        break;
    case 1:
        hb4 = Render_ScreenXForRow(top, (const uint8_t *)(view));
        h14 = Render_RowForX(left, (const void *)(view));
        if (g_renderOptions.skyOn != 0)
            Render_DrawSkyTriangle(left, top, left, h14, hb4, top, W22P_SKY);
        Render_DrawGroundQuad(left, bottom, right, bottom, right, top, hb4, top, left, h14, W22P_GROUND);
        break;
    case 2:
        hb4 = Render_ScreenXForRow(top, (const uint8_t *)(view));
        ha8 = Render_RowForX(right, (const void *)(view));
        if (g_renderOptions.skyOn != 0)
            Render_DrawSkyTriangle(right, top, hb4, top, right, ha8, W22P_SKY);
        Render_DrawGroundQuad(left, top, left, bottom, right, bottom, right, ha8, hb4, top, W22P_GROUND);
        break;
    case 3:
        h14 = Render_RowForX(left, (const void *)(view));
        ha8 = Render_RowForX(right, (const void *)(view));
        if (h14 == ha8) {
            if (g_renderOptions.skyOn != 0)
                W22p_RectQuad(left, top, right - left, h14 - top, W22P_SKY);
            W22p_RectQuad(left, h14, right - left, bottom - h14 - 1, W22P_GROUND);
        } else {
            if (g_renderOptions.skyOn != 0)
                Render_DrawFlatQuad(right, top, left, top, left, h14, right, ha8, W22P_SKY);
            if (g_renderOptions.groundOn == 0)
                Render_DrawFlatQuad(left, bottom, right, bottom, right, ha8, left, h14, 0);
            else
                Render_DrawFlatQuad(left, bottom, right, bottom, right, ha8 - 1, left, h14 - 1, g_groundColour);
        }
        break;
    case 4:
        ha4 = Render_ScreenXForRow(bottom, (const uint8_t *)(view));
        h14 = Render_RowForX(left, (const void *)(view));
        if (g_renderOptions.skyOn != 0)
            Render_DrawSkyTriangle(left, h14, left, bottom, ha4, bottom, W22P_SKY);
        Render_DrawGroundQuad(right, bottom, right, top, left, top, left, h14, ha4, bottom, W22P_GROUND);
        break;
    case 5:
        hb4 = Render_ScreenXForRow(top, (const uint8_t *)(view));
        ha4 = Render_ScreenXForRow(bottom, (const uint8_t *)(view));
        if (hb4 == ha4) {
            if (g_renderOptions.skyOn != 0)
                W22p_RectQuad(left, top, hb4 - left - 1, bottom - top - 1, W22P_SKY);
            W22p_RectQuad(hb4 - left + 1, top, right - hb4 - 1, bottom - top - 1, W22P_GROUND);
        } else {
            if (g_renderOptions.skyOn != 0)
                Render_DrawFlatQuad(left, top, left, bottom, ha4, bottom, hb4, top, W22P_SKY);
            Render_DrawFlatQuad(right, bottom, right, top, hb4, top, ha4, bottom, W22P_GROUND);
        }
        break;
    case 7:
        ha4 = Render_ScreenXForRow(bottom, (const uint8_t *)(view));
        ha8 = Render_RowForX(right, (const void *)(view));
        h14 = Render_RowForX(left, (const void *)(view));
        Render_DrawSkyTriangle(ha4, bottom, right, bottom, right, ha8, W22P_GROUND);
        if (g_renderOptions.skyOn != 0) {
            Render_DrawGroundQuad(right, top, left, top, left, bottom, ha4, bottom, right, ha8, W22P_SKY);
        }
        break;
    case 8:
        ha4 = Render_ScreenXForRow(bottom, (const uint8_t *)(view));
        ha8 = Render_RowForX(right, (const void *)(view));
        if (g_renderOptions.skyOn != 0)
            Render_DrawSkyTriangle(ha4, bottom, right, bottom, right, ha8, W22P_SKY);
        Render_DrawGroundQuad(right, top, left, top, left, bottom, ha4, bottom, right, ha8, W22P_GROUND);
        break;
    case 10:
        hb4 = Render_ScreenXForRow(top, (const uint8_t *)(view));
        ha4 = Render_ScreenXForRow(bottom, (const uint8_t *)(view));
        if (hb4 == ha4) {
            W22p_RectQuad(left, top, hb4 - left - 1, bottom - top - 1, W22P_GROUND);
            if (g_renderOptions.skyOn != 0)
                W22p_RectQuad(hb4 - left + 1, top, right - hb4 - 1, bottom - top - 1, W22P_SKY);
        } else {
            Render_DrawFlatQuad(left, top, left, bottom, ha4, bottom, hb4, top, W22P_GROUND);
            if (g_renderOptions.skyOn != 0)
                Render_DrawFlatQuad(right, bottom, right, top, hb4, top, ha4, bottom, W22P_SKY);
        }
        break;
    case 0xb:
        ha4 = Render_ScreenXForRow(bottom, (const uint8_t *)(view));
        h14 = Render_RowForX(left, (const void *)(view));
        ha8 = Render_RowForX(right, (const void *)(view));
        Render_DrawSkyTriangle(left, h14, left, bottom, ha4, bottom, W22P_GROUND);
        if (g_renderOptions.skyOn != 0) {
            Render_DrawGroundQuad(right, bottom, right, top, left, top, left, h14, ha4, bottom, W22P_SKY);
        }
        break;
    case 0xc:
        h14 = Render_RowForX(left, (const void *)(view));
        ha8 = Render_RowForX(right, (const void *)(view));
        if (h14 == ha8) {
            W22p_RectQuad(left, top, right - left, h14 - top, W22P_GROUND);
            if (g_renderOptions.skyOn != 0)
                W22p_RectQuad(left, h14, right - left, bottom - h14, W22P_SKY);
        } else {
            Render_DrawFlatQuad(right, top, left, top, left, h14, right, ha8, W22P_GROUND);
            if (g_renderOptions.skyOn != 0)
                Render_DrawFlatQuad(left, bottom, right, bottom, right, ha8, left, h14, W22P_SKY);
        }
        break;
    case 0xd:
        hb4 = Render_ScreenXForRow(top, (const uint8_t *)(view));
        ha8 = Render_RowForX(right, (const void *)(view));
        Render_DrawSkyTriangle(right, top, hb4, top, right, ha8, W22P_GROUND);
        if (g_renderOptions.skyOn != 0)
            Render_DrawGroundQuad(left, top, left, bottom, right, bottom, right, ha8, hb4, top, W22P_SKY);
        break;
    case 0xe:
        hb4 = Render_ScreenXForRow(top, (const uint8_t *)(view));
        h14 = Render_RowForX(left, (const void *)(view));
        Render_DrawSkyTriangle(left, top, left, h14, hb4, top, W22P_GROUND);
        if (g_renderOptions.skyOn != 0)
            Render_DrawGroundQuad(left, bottom, right, bottom, right, top, hb4, top, left, h14, W22P_SKY);
        break;
    case 0xf:
        if (g_renderOptions.skyOn != 0) {
            W22p_RectQuad(left, top, right - left, bottom - top, W22P_SKY);
        }
        break;
    default:
        break;
    }

    if (SETREC->at038 != 0) {
        /* 1.2 sets render state 0xc (its numbering; 1.0's 0xd) to 1 first, unless the display kind [0x1014cb1c] is
           1; neither 1.2's dx5draw nor our renderers act on that state */
        if (g_renderOptions.drawMode != 1)
            SetState(RENDER_STATE_CLEAR_DEPTH, 1);
        Render_DrawSky();
    }
}
