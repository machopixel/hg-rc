#ifndef HG_SIM_RENDER_RENDER_MODES_H
#define HG_SIM_RENDER_RENDER_MODES_H

/*
 * The renderer's polygon modes (Render's first argument) and render states (SetState's first argument), shared by
 * the sim and the Vulkan renderer (src/plugins/hgvk). Meanings from 1.0's dx5draw (docs/renderer/plugin-api.md):
 * "tex" a texture without colour key, "key" a colour-keyed texture, "colour" no texture; smooth = gouraud, flat =
 * one colour; clamp / wrap the texture addressing; blend = alpha blending. The values are 1.2's numbering (1.0's
 * modes 5..18 are 1.2's 7..20, its states one higher); each entry gives its 1.0 and 1.2 number.
 */
typedef enum RenderMode {
    RENDER_TEX_SMOOTH_CLAMP_0 = 0,        /* 1.0 0, 1.2 0: as RENDER_TEX_SMOOTH_CLAMP */
    RENDER_TEX_SMOOTH_CLAMP = 1,          /* 1.0 1, 1.2 1 */
    RENDER_TEX_SMOOTH_WRAP = 2,           /* 1.0 2, 1.2 2 */
    RENDER_KEY_SMOOTH_CLAMP = 3,          /* 1.0 3, 1.2 3 */
    RENDER_KEY_SMOOTH_WRAP = 4,           /* 1.0 4, 1.2 4 */
    RENDER_NONE_5 = 5,                    /* 1.2 5: draws nothing (no 1.0 mode) */
    RENDER_NONE_6 = 6,                    /* 1.2 6: draws nothing (no 1.0 mode) */
    RENDER_KEY_SMOOTH_CLAMP_BLEND = 7,    /* 1.0 5, 1.2 7 */
    RENDER_KEY_SMOOTH_WRAP_BLEND = 8,     /* 1.0 6, 1.2 8 */
    RENDER_TEX_FLAT_CLAMP = 9,            /* 1.0 7, 1.2 9 */
    RENDER_KEY_FLAT_CLAMP = 10,           /* 1.0 8, 1.2 10 */
    RENDER_KEY_FLAT_WRAP = 11,            /* 1.0 9, 1.2 11 */
    RENDER_KEY_FLAT_CLAMP_BLEND = 12,     /* 1.0 10, 1.2 12 (1.0's dx5draw keeps the previous colour-key state) */
    RENDER_KEY_FLAT_WRAP_BLEND = 13,      /* 1.0 11, 1.2 13 */
    RENDER_COLOUR_FLAT = 14,              /* 1.0 12, 1.2 14 */
    RENDER_COLOUR_SMOOTH = 15,            /* 1.0 13, 1.2 15 */
    RENDER_COLOUR_FLAT_BLEND = 16,        /* 1.0 14, 1.2 16 */
    RENDER_COLOUR_SMOOTH_BLEND = 17,      /* 1.0 15, 1.2 17 */
    RENDER_LINES_FLAT = 18,               /* 1.0 16, 1.2 18: closed outline */
    RENDER_LINES_SMOOTH = 19,             /* 1.0 17, 1.2 19: closed outline */
    RENDER_POINTS = 20,                   /* 1.0 18, 1.2 20: one point per vertex */
    RENDER_MODE_COUNT = 21
} RenderMode;

typedef enum RenderState {
    RENDER_STATE_SHADE = 0,               /* 1.0 1, 1.2 0: value & 0x10000 gouraud, else flat */
    RENDER_STATE_FOG = 1,                 /* 1.0 2, 1.2 1: value & 0x200000 fog on */
    RENDER_STATE_ADDRESS = 2,             /* 1.0 3, 1.2 2: value & 0x80000 clamp, else wrap */
    RENDER_STATE_FILTER = 3,              /* 1.0 4, 1.2 3: value & 0x20000 bilinear, else nearest */
    RENDER_STATE_BLEND = 4,               /* 1.0 5, 1.2 4: value & 0x40000 alpha blending */
    RENDER_STATE_STORE = 5,               /* 1.0 6, 1.2 5: a stored value no renderer reads */
    RENDER_STATE_COLOUR_KEY = 6,          /* 1.0 7, 1.2 6: value & 0x400000 colour key on */
    RENDER_STATE_CLEAR_DEPTH = 0xc,       /* 1.0 0xd, 1.2 0xc: value 1 clears the depth buffer (3dfxgear) */
    RENDER_STATE_LAST_GROUP = 0xe,        /* 1.0 0xf, 1.2 0xe: 1.2's 3DFX / PowerVR mode turns it off around the last
                                             sorted group and on again; meaning not known, no renderer of ours reads it */
    RENDER_STATE_PAINTER = 0x48470001     /* ours ("HG" 1): value 1 draws in painter's order, no depth */
} RenderState;

#endif
