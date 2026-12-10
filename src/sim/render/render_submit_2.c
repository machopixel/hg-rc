#include "../hud/render_submit.h"
#include "../data/vertex.h"
#include "../data/teximage.h"
#include "render_modes.h"
#include "render_defs.h"
#include <stdint.h>
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "plugin.h"
#include "../data/tables9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/consts10.h"
#include "render_submit_2.h"

#define RENDER_PLUGIN ((void *)&g_screen.lineSurface)
#define RENDER_CALL Plugin_Render

/* The (cached) image behind a 14-byte texture record or one of the two fixed images. */
// FUNCTION: HGSIM 0x100072ff
void *__cdecl Render_GetTextureImage(int index, int16_t *width, int16_t *height)
{
    const unsigned char *image = NULL;
    const TextureSlot *rec;
    unsigned char *name;

    if (index >= 0x200)
        return NULL;
    if (g_debugTestTextures != 0 && ((int32_t)g_testTextureRock == index - 0x100 || index < 0x100)) {
        if (g_testImages.alpha == 0)
            g_testImages.alpha = RENDER_LOAD(g_textTestAlpha, g_fileExtensions[FX_XEL]);
        if (g_testImages.beta == 0)
            g_testImages.beta = RENDER_LOAD(g_textTestBeta, g_fileExtensions[FX_XEL]);
        if (g_testImages.alpha != 0 && g_testImages.beta != 0) {
            image = (const unsigned char *)(index < 0x100 ? g_testImages.alpha : g_testImages.beta);
            *width = *(const int16_t *)image;
            *height = *(const int16_t *)(image + 2);
            g_testImages.word = 0;
            return (void *)(image + 4);
        }
    }
    rec = &g_textureSlots[index];
    if (rec->mode == 0 || rec->flags < 0)
        return NULL;
    name = W31_NAME(rec->group, rec->frame);
    if (*(signed char *)name < 1)
        return NULL;
    image = TFRAME(name)->image;
    if (image == NULL) {
        image = RENDER_LOAD(name, g_fileExtensions[FX_XEL]);
        if (image == NULL)
            return NULL;
        TFRAME(name)->image = (uint8_t *)image;
    }
    *width = PIMG(image)->width;
    *height = PIMG(image)->height;
    return (void *)PIMG_PIXELS(image);
}

/*
 * The part all three builders share: 1/z and the colour bytes of one vertex. 1.2 (0x100010d9 / 0x100012c5 /
 * 0x10001513): in its 3DFX / PowerVR mode (1.2 [0x1014b954]; always on here) the colour is the vertex's specular
 * colour (the coloured light of Light_ShadePolygon, put there by the queued polygon) times the channel factors / 256;
 * the first two builders then also make the vertex opaque.
 */
static void FinishVertex(DrawVertex *v, int opaque)
{
    uint32_t spec;

    v->rhw.f32 = g_polygonKOne / v->z.f32;
    spec = v->specular;
    v->colour.b[0] = (unsigned char)(g_lighting.colourR * (spec >> 16 & 0xff) >> 8);
    v->colour.b[1] = (unsigned char)(g_lighting.colourG * (spec >> 8 & 0xff) >> 8);
    v->colour.b[2] = (unsigned char)(g_lighting.colourB * (spec & 0xff) >> 8);
    if (opaque)
        v->colour.b[3] = 0xff;
}

// FUNCTION: HGSIM 0x10006609
int __cdecl Render_SubmitVerts_10006609(int index, int count, DrawVertex *verts)
{
    W31Texture tex;
    W31Texture *handle;
    int16_t width, height;
    void *pixels, *palette;
    DrawVertex *v;
    int i;

    if (count < 3)
        return 0;
    index += 0x100;
    pixels = W31_GetTexImage(index, &width, &height, &palette);
    if (pixels == NULL)
        return 0;
    v = verts;
    for (i = 0; i < count; i++, v++) {
        FinishVertex(v, 1);
        v->light = (v->light << 3) | 7;
    }
    tex.width = width;
    tex.height = height;
    tex.pixels = pixels;
    tex.palette = palette;
    tex.unset14 = 0;
    tex.flag = 0;
    handle = &tex;
    RENDER_CALL(RENDER_TEX_SMOOTH_WRAP, RENDER_PLUGIN, verts, count, &handle);
    return 1;
}

// FUNCTION: HGSIM 0x10006744
int __cdecl Render_SubmitVerts_10006744(int index, int count, DrawVertex *verts, int flag)
{
    W31Texture tex;
    W31Texture *handle;
    int16_t width, height;
    void *pixels, *palette;
    DrawVertex *v;
    int i;

    if (count < 3)
        return 0;
    index += 0x100;
    pixels = W31_GetTexImage(index, &width, &height, &palette);
    if (pixels == NULL)
        return 0;
    v = verts;
    for (i = 0; i < count; i++, v++) {
        FinishVertex(v, 1);
        /* 1.2 (0x100012c5) keeps the caller's alpha (0x40 / 0x80 / [0x101cfc8c]); it sets 0xff only for its 3DFX /
           PowerVR vertex colours, which our renderers never take (1.2 with Vulkan) */
        v->light = (v->light << 3) | 7;
    }
    tex.width = width;
    tex.height = height;
    tex.pixels = pixels;
    tex.palette = palette;
    tex.unset14 = 0;
    tex.flag = 0;
    handle = &tex;
    if (flag != 0) {
        RENDER_CALL(RENDER_TEX_SMOOTH_CLAMP, RENDER_PLUGIN, verts, count, &handle);
    } else {
        tex.key = 0xff; /* only set on this path; the other leaves it unset */
        tex.flag = 1; /* 1.2 (0x100012c5): a .TEX texture in 3D mode */
        /* 1.2 asks for mode 8: its renderers renumbered the modes, its 8 is 1.0's 6 */
        RENDER_CALL(RENDER_KEY_SMOOTH_WRAP_BLEND, RENDER_PLUGIN, verts, count, &handle);
    }
    return 1;
}

// FUNCTION: HGSIM 0x100068d9
int __cdecl Render_SubmitVerts_100068d9(int index, int count, DrawVertex *verts)
{
    W31Texture tex;
    W31Texture *handle;
    int16_t width, height;
    void *pixels, *palette;
    DrawVertex *v;
    int i;

    if (count < 3)
        return 0;
    pixels = W31_GetTexImage(index, &width, &height, &palette);
    if (pixels == NULL)
        return 0;
    v = verts;
    for (i = 0; i < count; i++, v++) {
        FinishVertex(v, 0);
        v->light = 0xff;
        v->colour.b[3] = 0xc8;
    }
    tex.key = 0xff;
    tex.width = width;
    tex.height = height;
    tex.pixels = pixels;
    tex.palette = palette;
    tex.unset14 = 0;
    tex.flag = 1; /* 1.2: a .TEX texture in 3D mode */
    handle = &tex;
    /* 1.2 asks for mode 8: its renderers renumbered the modes, its 8 is 1.0's 6 */
    RENDER_CALL(RENDER_KEY_SMOOTH_WRAP_BLEND, RENDER_PLUGIN, verts, count, &handle);
    return 1;
}
