#include "../gear/light_shade.h"
#include "../data/pointlight.h"
#include "../data/mesh.h"
#include "../util/access.h"
#include "../hud/render_submit.h"
#include "mat3_mul.h"
#include "../world/node_find.h"
#include "../debug/screenshot_code.h"
#include "../world/str_compare.h"
#include "../files/crt_f.h"
#include "sky_load.h"
#include "../libm/hg_math.h"
#include "../crt/hg_winheap.h"
#include "../world/bits_of.h"
#include "render_clip_2.h"
#include "archive_item.h"
#include "../data/pof.h"
#include "../data/pool.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "light_shade.h"
#include "../data/vertex.h"
#include "../world/poly_touches.h"
static const float g_pofTiny = 1.00000001e-07f;  /* (was 0x1012b4b4) */
static const float g_pof128 = 128.0f;  /* (was 0x1012b4b0) */

#define W10_HEAPFREE(block) \
    Hg_HeapFree(g_heapCurrent, 1, (void *)(uintptr_t)(block))

#define LIGHT_X g_lighting.rotVector[1]
#define LIGHT_Y g_lighting.rotVector[2]
#define LIGHT_Z g_lighting.rotVector[0]

// FUNCTION: HGSIM 0x100591ff
int32_t __cdecl Light_ShadeLevel(const ModelPoly *poly, const SceneVertex *verts, int32_t b, float d)
{
    int32_t level = ((int32_t)g_lighting.level);
    int done = 0;
    int view3 = g_renderOptions.drawMode == 3;
    float sx = g_lighting.rotVector[1], sy = g_lighting.rotVector[2], sz = g_lighting.rotVector[0];
    uint32_t sflag = g_lighting.rotNoTranslate;
    int32_t t;
    PointLight *e;

    if (view3 || g_lightAlways != 0) {
        const float *cam = (const float *)g_camera;

        g_lighting.rotVector[1] = (float)(cam[0] - g_lighting.originX);
        g_lighting.rotVector[2] = (float)(cam[1] - g_lighting.originY);
        g_lighting.rotVector[0] = (float)(cam[2] - g_lighting.originZ);
        g_lighting.rotNoTranslate = 0;
    } else if (g_lighting.rotNoTranslate == 0) {
        g_lighting.rotVector[1] = (float)(LIGHT_X - g_lighting.originX);
        g_lighting.rotVector[2] = (float)(LIGHT_Y - g_lighting.originY);
        g_lighting.rotVector[0] = (float)(LIGHT_Z - g_lighting.originZ);
    } else {
        g_lighting.rotVector[1] = g_lighting.viewX;
        g_lighting.rotVector[2] = g_lighting.viewY;
        g_lighting.rotVector[0] = g_lighting.viewZ;
    }
    if (g_lightsOn != 0 || view3 || g_lightAlways != 0) {
        t = Render_Ftol((double)(int32_t)(g_lighting.scale * (uint32_t)Poly_FacesCamera(poly, verts)) /
                        (double)g_pof128);
        if (t > 0)
            level = (int32_t)((uint32_t)level + (uint32_t)t);
    }
    g_lighting.rotNoTranslate = 0;
    if ((double)(int32_t)g_renderOptions.lightFalloff > (double)g_pofTiny && !view3) {
        level = (int32_t)((uint32_t)level - (uint32_t)(Render_Ftol((double)d / (double)(int32_t)g_renderOptions.lightFalloff) >> 4));
        if (level < 0)
            level = 0;
    }
    if (g_lighting.shade != 0 && level < 0x80 && !view3) {
        for (e = g_lighting.list; e != 0 && !done; e = e->next) {
            if (Poly_TouchesCube(poly, verts, (const void *)(uintptr_t)e) == 0)
                continue;
            g_lighting.rotVector[1] = e->p.pos[0].f32;
            g_lighting.rotVector[2] = e->p.pos[1].f32;
            g_lighting.rotVector[0] = e->p.pos[2].f32;
            t = Poly_FacesCamera(poly, verts);
            if ((double)t > (double)g_pofTiny) {
                level = (int32_t)((uint32_t)level + (uint32_t)t);
                if (level >= 0x80)
                    done = 1;
            }
        }
    }
    g_lighting.rotVector[1] = sx;
    g_lighting.rotVector[2] = sy;
    g_lighting.rotVector[0] = sz;
    g_lighting.rotNoTranslate = sflag;
    level = (int32_t)((uint32_t)level * (uint32_t)(b >> 1)) / 0x440;
    if (level < 1)
        level = 0;
    else if (level > 0xf)
        level = 0xf;
    return level;
}

#define W10_HEAPALLOC(size) \
    Hg_HeapAlloc(g_heapCurrent, 1, (uint32_t)(size))

typedef float(__cdecl *W10FogFn)(uint32_t z, uint32_t arg);

#define W10_V3C(v) ((v)->light.s32)
/* Render_PlaneTest with the vertex's position +0xc.. and normal +0x30.., as raw words */
#define W10_LIGHT(v) Render_PlaneTest(Float_OfBits((v)->local[0].u32), Float_OfBits((v)->local[1].u32), Float_OfBits((v)->local[2].u32), Float_OfBits((v)->normal[0].u32), Float_OfBits((v)->normal[1].u32), Float_OfBits((v)->normal[2].u32))

// FUNCTION: HGSIM 0x10058c5e
// FUNCTION: HGSIM12 0x1004bad6
/*
 * The light of a polygon's points (+0x3c: 0..0x1f), as 1.2 computes it: 1.0's light with, besides, a colour per
 * point in +0x3c's upper three bytes (red, green, blue: SKYGND.PAR's ambient, plus the global light's, light 1's and
 * light 2's share in their colours, plus white for every point light reaching it), and the point lights also in 3D
 * mode with fog on (not for the b000..e000 polygons).
 */
void __cdecl Light_ShadePolygon(const ModelPoly *poly, const SceneVertex *verts, ProjVertex *const *list, int32_t scale)
{
    int32_t rgb[0x80];          /* red, green, blue, light per point (1.2's 0x200-byte local) */
    float sx, sy, sz;
    uint32_t sflag, kind;
    int mode3, near = 0, minv = 0, special;
    int32_t i, q, r, g, b;
    ProjVertex *v;
    const struct PointLight *src;
    const SceneVertex *corner;

    if (list == 0 || poly == 0 || verts == 0)
        return;
    kind = poly->kind & 0xf000u;
    special = kind == 0xb000 || kind == 0xc000 || kind == 0xd000 || kind == 0xe000;
    for (i = 0; i < 0x80; i++)
        rgb[i] = 0;
    mode3 = g_renderOptions.drawMode == 3;
    sx = g_lighting.rotVector[1];
    sy = g_lighting.rotVector[2];
    sz = g_lighting.rotVector[0];
    sflag = g_lighting.rotNoTranslate;
    if (mode3 || g_lightAlways != 0) {
        g_lighting.rotVector[1] = (float)((float)((double)g_camera->x - g_lighting.originX));
        g_lighting.rotVector[2] = (float)((float)((double)g_camera->y - g_lighting.originY));
        g_lighting.rotVector[0] = (float)((float)((double)g_camera->z - g_lighting.originZ));
        g_lighting.rotNoTranslate = 0;
    } else if (g_lighting.rotNoTranslate == 0) {
        g_lighting.rotVector[1] = (float)((float)((double)LIGHT_X - g_lighting.originX));
        g_lighting.rotVector[2] = (float)((float)((double)LIGHT_Y - g_lighting.originY));
        g_lighting.rotVector[0] = (float)((float)((double)LIGHT_Z - g_lighting.originZ));
    } else {
        g_lighting.rotVector[1] = g_lighting.viewX;
        g_lighting.rotVector[2] = g_lighting.viewY;
        g_lighting.rotVector[0] = g_lighting.viewZ;
    }
    for (i = 0; i < ((int32_t)g_projCount); i++) {
        v = list[i];
        if ((v->flags & 2) != 0)
            continue;
        v->light.u32 = g_lighting.level;
        rgb[i * 4] = g_w33Ambient[0];
        rgb[i * 4 + 1] = g_w33Ambient[1];
        rgb[i * 4 + 2] = g_w33Ambient[2];
        rgb[i * 4 + 3] = W10_V3C(v);
        if (g_lightsOn != 0 || mode3 || g_lightAlways != 0) {
            q = Render_Ftol((double)(int32_t)(g_lighting.scale * (uint32_t)W10_LIGHT(v)) / g_pof128);
            r = q * g_w33Global[0] >> 7;
            g = q * g_w33Global[1] >> 7;
            b = q * g_w33Global[2] >> 7;
            if (q > 0) {
                v->light.u32 += (uint32_t)q;
                rgb[i * 4] += r;
                rgb[i * 4 + 1] += g;
                rgb[i * 4 + 2] += b;
            }
        }
        if (g_fogSwitch != 0)
            v->fog = (uint8_t)Render_Ftol((double)Render_FogFactor_10058ac2(Float_OfBits(v->cam[2].u32), Float_OfBits(v->height.u32)) *
                                               g_fogFactor);
    }
    /* 1.2: the two coloured lights, colour only, their directions already in the camera's frame */
    g_lighting.rotNoTranslate = 1;
    for (i = 0; i < ((int32_t)g_projCount); i++) {
        v = list[i];
        if ((v->flags & 2) != 0)
            continue;
        g_lighting.rotVector[1] = (float)(g_w33Light1Cam[0]);
        g_lighting.rotVector[2] = (float)(g_w33Light1Cam[1]);
        g_lighting.rotVector[0] = (float)(g_w33Light1Cam[2]);
        q = Render_Ftol((double)(int32_t)((uint32_t)W10_LIGHT(v) * 0xffu) / g_pof128);
        r = q * g_w33Light1[0] >> 7;
        g = q * g_w33Light1[1] >> 7;
        b = q * g_w33Light1[2] >> 7;
        if (q > 0) {
            rgb[i * 4] += r;
            rgb[i * 4 + 1] += g;
            rgb[i * 4 + 2] += b;
        }
        g_lighting.rotVector[1] = (float)(g_w33Light2Cam[0]);
        g_lighting.rotVector[2] = (float)(g_w33Light2Cam[1]);
        g_lighting.rotVector[0] = (float)(g_w33Light2Cam[2]);
        q = Render_Ftol((double)(int32_t)((uint32_t)W10_LIGHT(v) * 0xffu) / g_pof128);
        r = q * g_w33Light2[0] >> 7;
        g = q * g_w33Light2[1] >> 7;
        b = q * g_w33Light2[2] >> 7;
        if (q > 0) {
            rgb[i * 4] += r;
            rgb[i * 4 + 1] += g;
            rgb[i * 4 + 2] += b;
        }
    }
    g_lighting.rotNoTranslate = 0;
    /* 1.2: the point lights also in 3D mode with fog on, but not for the b000..e000 polygons; each adds white */
    if (g_lighting.shade != 0 && !mode3 && !special) {
        for (src = g_lighting.list; src != 0; src = src->next) {
            if (Poly_TouchesCube(poly, verts, src) == 0)
                continue;
            corner = &verts[POLY_CORNERS(poly)[0]];
            g_lighting.rotVector[1] = (float)((float)((double)src->p.local[0] - corner->local[0].f32));
            g_lighting.rotVector[2] = (float)((float)((double)src->p.local[1] - corner->local[1].f32));
            g_lighting.rotVector[0] = (float)((float)((double)src->p.local[2] - corner->local[2].f32));
            /* below [g_pofTiny] on all three axes, an unordered compare counting as below */
            near = !(hg_fabs((double)LIGHT_X) >= g_pofTiny) && !(hg_fabs((double)LIGHT_Y) >= g_pofTiny) &&
                   !(hg_fabs((double)LIGHT_Z) >= g_pofTiny);
            for (i = 0; i < ((int32_t)g_projCount); i++) {
                v = list[i];
                if ((v->flags & 2) != 0 || W10_V3C(v) >= 0x80)
                    continue;
                q = near ? 0x80 : W10_LIGHT(v);
                if (q > 0) {
                    v->light.u32 += (uint32_t)q;
                    rgb[i * 4] += 0xff;
                    rgb[i * 4 + 1] += 0xff;
                    rgb[i * 4 + 2] += 0xff;
                }
            }
        }
    }
    g_lighting.rotVector[1] = sx;
    g_lighting.rotVector[2] = sy;
    g_lighting.rotVector[0] = sz;
    g_lighting.rotNoTranslate = sflag;
    if (g_renderOptions.lightLevel == 0)
        minv = 4;
    for (i = 0; i < ((int32_t)g_projCount); i++) {
        v = list[i];
        if ((v->flags & 2) != 0)
            continue;
        v->light.u32 <<= 1;
        if (W10_V3C(v) > 0x80)
            v->light.u32 = 0x80;
        v->light.u32 *= (uint32_t)scale;
        v->light.u32 = (uint32_t)(W10_V3C(v) / 1024);
        if (W10_V3C(v) < minv)
            v->light.u32 = (uint32_t)minv;
        if (W10_V3C(v) > 0x1f)
            v->light.u32 = 0x1f;
        r = rgb[i * 4];
        g = rgb[i * 4 + 1];
        b = rgb[i * 4 + 2];
        if (r < 0)
            r = 0;
        if (r > 0xff)
            r = 0xff;
        if (g < 0)
            g = 0;
        if (g > 0xff)
            g = 0xff;
        if (b < 0)
            b = 0;
        if (b > 0xff)
            b = 0xff;
        v->light.u32 |= (uint32_t)r << 8 | (uint32_t)g << 16 | (uint32_t)b << 24;
        v->flags |= 2;
    }
}
