/* The renderer's start record (FirstDevice), shared by the sim (SimMain fills it, misc_simmain.c) and the Vulkan
   renderer (hgvk.c). 1.2 builds a 0x50-byte record on the stack (docs/renderer/plugin-api.md, "Parameter struct P");
   only the fields the renderer reads are kept here, in 1.2's order. Left out: +0x00 (a surface descriptor no renderer
   of ours reads), the unused words +0x0c / +0x24 / +0x30..0x38 / +0x48, the render target +0x2c (a DirectDraw
   surface, never read), and the window +0x4c: the platform layer owns it (Plat_GameWindow). */
#ifndef HG_SIM_RENDER_FIRST_DEVICE_H
#define HG_SIM_RENDER_FIRST_DEVICE_H

#include <stdint.h>

typedef struct FirstDeviceParams {
    int32_t textureBpp; /* 1.2 +0x04: the preferred texture depth (8) */
    uint32_t flags;     /* 1.2 +0x08: 2 fog, 0x200 bilinear filtering, the 3DFX / PowerVR bit 1 (1.0: 0x80) */
    int32_t fogMode;    /* 1.2 +0x10: 3, linear */
    uint32_t fogColor;  /* 1.2 +0x14: 0xAARRGGBB */
    float fogStart;     /* 1.2 +0x18 */
    float fogEnd;       /* 1.2 +0x1c */
    void *ddraw;        /* 1.2 +0x20: the game's DirectDraw object, 0 here (logged only) */
    int32_t cacheSize;  /* 1.2 +0x28: the texture cache's capacity (0x200) */
    int32_t width;      /* 1.2 +0x3c */
    int32_t height;     /* 1.2 +0x40 */
    uint32_t zMask;     /* 1.2 +0x44 */
} FirstDeviceParams;

#endif
