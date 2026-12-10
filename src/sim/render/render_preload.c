#include "plugindisp_refresh.h"
#include "../data/teximage.h"
#include "render_defs.h"
#include "../../platform/plat.h"
#include "../util/access.h"
#include "../data/debug.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "plugin.h"
#include "../data/tables9.h"
#include "../data/records9.h"
#include "../data/records10.h"

/*
 * 1.2's preload (0x10001b4c) in .TEX mode: the 1.0 loops, each image loaded as .TEX (W31_LoadImage) and offered with
 * its own palette and the descriptor's flag +0x18 set; the whole preload stops once 30 s have passed since the
 * mission load began (g_w31TexStart; checked after every 14-byte record).
 */
static void Render_PreloadTexTextures(void)
{
    int width = 0x100;
    int stop = 0;
    int pass, group, i, k;

    for (pass = 0; pass < 2 && !stop; pass++) {
        for (group = 0; group < 8 && !stop; group++) {
            for (i = 0; i < 0x200 && !stop; i++) {
                const TextureSlot *rec = &g_textureSlots[i];

                if ((rec->flags & 1) != 0) {
                    int names = rec->group;
                    int done = 0;

                    for (k = 0; k < 0x20 && !done; k++) {
                        uint8_t *name = W31_NAME(names, k);
                        uint8_t *image;
                        W31Texture tex;
                        W31Texture *handle;
                        int loaded;

                        if (name[0] == 0) {
                            done = 1;
                            continue;
                        }
                        if ((name[0] == 'W' && name[1] == 'X') != (pass == 1)) {
                            done = 1;
                            continue;
                        }
                        image = W31_LoadImage(name, &loaded);
                        if (image == NULL)
                            continue;
                        tex.flag = 0;
                        if (TFRAME(name)->kind == W31_KIND_TEX) {
                            tex.width = TEXH(image)->width;
                            tex.height = TEXH(image)->height;
                            tex.palette = TEX_PALETTE(image);
                            tex.pixels = TEX_PIXELS(image);
                            tex.key = 0xff;
                            tex.flag = 1;
                        } else {
                            tex.width = PIMG(image)->width;
                            tex.height = PIMG(image)->height;
                            tex.palette = g_palette;
                            tex.key = 0xff;
                            tex.pixels = PIMG_PIXELS(image);
                        }
                        tex.unset14 = 0;
                        handle = &tex;
                        if (width == tex.width)
                            PreloadTexture(&handle, TFRAME(name)->value);
                    }
                }
                if (Plat_TicksMs() - g_w31TexStart >= 30000u)
                    stop = 1;
            }
            width >>= 1;
        }
    }
}

// FUNCTION: HGSIM 0x10006e52
void __cdecl Render_PreloadTextures(void)
{
    Render_PreloadTexTextures();
}

/*
 * T2: 1.2's preload of a file texture (0x1008fd87) in .TEX mode: the image loaded as .TEX (rows not mirrored), its
 * description filled from it. Bug fix: 1.2 fills the description only when it loads the image here and then gives it
 * the palette from a local it set only on that path (stack garbage when the image was loaded before); here the
 * description is filled from the image every time.
 */
static void PreloadTexFile(const char *name, void **file, W31Texture *tex, W31Texture **handle)
{
    if (*file == NULL && name[0] != 0) {
        *file = RENDER_LOAD((void *)name, W31_TypeTex());
        if (*file != NULL)
            g_w31TexLoaded++;
        else
            g_w31TexMissing++;
    }
    if (*file != NULL) {
        W31_DescribeFileTex(tex, (const uint8_t *)*file, handle);
        PreloadTexture(handle, 0);
    }
}

// FUNCTION: HGSIM 0x100a2a66
void __cdecl Render_PreloadFileTextures(void)
{
    PreloadTexFile(g_horizonTextureName, (void **)&g_sky.horizonImage, &g_w31FileTex[0], &g_horizonTexHandle);
    PreloadTexFile(g_skyTextureName, (void **)&g_sky.image, &g_w31FileTex[1], &g_skyTexHandle);
}
