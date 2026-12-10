/* The camera light saved while an effect holds the view (g_effectView.viewSaved).
 * Fx_SpawnEffect (1.2 0x1001c1d3..0x1001c269) saves it and the effect slot tick (0x1001c66f..0x1001c6ba) puts it back:
 * the light words are copied, the light switch is kept as a float (fstp / fld) and the ambient level is saved as a
 * sign-extended word but put back from its low half (mov ax, word ptr [0x107f9770]). */
#ifndef HG_SIM_DATA_VIEWSAVED_H
#define HG_SIM_DATA_VIEWSAVED_H

#include <stddef.h>
#include <stdint.h>

typedef struct ViewSaved {
    float light[3];             /* +0x0: g_camera->light */
    float lightOn;              /* +0xc: g_camera->lightOn as a float */
    int32_t ambient;            /* +0x10: g_camera->ambient, sign-extended */
    uint32_t effectsHold;       /* +0x14: g_renderOptions.effectsHold */
} ViewSaved;

typedef char ViewSaved_Size[sizeof(ViewSaved) == 0x18 ? 1 : -1];
typedef char ViewSaved_ambient_At[offsetof(ViewSaved, ambient) == 0x10 ? 1 : -1];

#endif
