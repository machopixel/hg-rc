/* 1.2's texture description for the renderer, shared by the sim (render_defs.h) and the Vulkan renderer (hgvk.c,
   which reads it through the pointer the sim hands over): 1.0's {width, height, pixels, palette, key} and two dwords
   more, +0x14 (never written by 1.2; 0 here) and +0x18, set for a .TEX texture in 3D mode. */
#ifndef HG_SIM_RENDER_W31_TEXTURE_H
#define HG_SIM_RENDER_W31_TEXTURE_H

#include <stdint.h>

typedef struct W31Texture {
    int32_t width;
    int32_t height;
    void *pixels;
    void *palette;
    int32_t key;
    int32_t unset14;
    int32_t flag;
} W31Texture;
#if UINTPTR_MAX == 0xffffffffu
typedef char W31TextureSize[sizeof(W31Texture) == 0x1c ? 1 : -1];
#endif

#endif
