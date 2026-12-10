#include "render_defs.h"
#include "../data/teximage.h"
#include "plugindisp_refresh.h"
#include <stdint.h>
#include "../util/access.h"
#include "../data/renderstate.h"
#include "../data/tables9.h"
#include "../data/records9.h"

TexFrame g_w31TexNames[W31_GROUPS][W31_FRAMES];
int g_w32Fx10;
uint32_t g_w31TexStart;
uint32_t g_w31TexLoaded, g_w31TexFallback, g_w31TexMissing;
W31Texture g_w31FileTex[2];

/* writable: the cache loader upper-cases the type in place */
static char g_w31TypeTex[4] = "TEX";

char *W31_TypeTex(void)
{
    return g_w31TypeTex;
}

void W31_DescribeFileTex(W31Texture *tex, const uint8_t *image, W31Texture **handle)
{
    tex->width = TEXH(image)->width;
    tex->height = TEXH(image)->height;
    tex->pixels = (void *)TEX_PIXELS(image);
    tex->palette = (void *)TEX_PALETTE(image);
    tex->key = 0;
    tex->unset14 = 0;
    tex->flag = 0;
    *handle = tex;
}

void W31_MirrorRows(uint8_t *pixels, int32_t width, int32_t height)
{
    int32_t half = width >> 1;
    int32_t row, i;

    for (row = 0; row < height; row++) {
        uint8_t *p = pixels + row * width;
        uint8_t *q = p + width - 1;

        for (i = 0; i < half; i++, p++, q--) {
            uint8_t t = *p;

            *p = *q;
            *q = t;
        }
    }
}

uint8_t *W31_LoadImage(uint8_t *frame, int *loaded)
{
    uint8_t *image = TFRAME(frame)->image;

    *loaded = 0;
    if (image != 0)
        return image;
    image = (uint8_t *)RENDER_LOAD(frame, g_w31TypeTex);
    if (image != 0) {
        g_w31TexLoaded++;
        TFRAME(frame)->kind = W31_KIND_TEX;
        W31_MirrorRows(TEX_PIXELS(image), TEXH(image)->width, TEXH(image)->height);
    } else {
        /* differs from 1.2: no .TEX, the 1.0 image */
        image = (uint8_t *)RENDER_LOAD(frame, (void *)FILE_EXT(FX_XEL));
        if (image == 0) {
            g_w31TexMissing++;
            return 0;
        }
        g_w31TexFallback++;
        TFRAME(frame)->kind = 0;
    }
    TFRAME(frame)->image = image;
    *loaded = 1;
    return image;
}

// FUNCTION: HGSIM12 0x10002391
void *__cdecl W31_GetTexImage(int32_t index, int16_t *width, int16_t *height, void **palette)
{
    const TextureSlot *rec;
    uint8_t *frame, *image;
    int loaded;

    if (index >= 0x200)
        return 0;
    rec = &g_textureSlots[index];
    if (rec->mode == 0 || rec->flags < 0)
        return 0;
    frame = W31_NAME(rec->group, rec->frame);
    if ((int8_t)frame[0] < 1)
        return 0;
    image = W31_LoadImage(frame, &loaded);
    if (image == 0)
        return 0;
    if (TFRAME(frame)->kind != W31_KIND_TEX) {
        *width = PIMG(image)->width;
        *height = PIMG(image)->height;
        *palette = g_palette;
        return PIMG_PIXELS(image);
    }
    *width = TEXH(image)->width;
    *height = TEXH(image)->height;
    *palette = TEX_PALETTE(image);
    return TEX_PIXELS(image);
}
