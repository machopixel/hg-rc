#include "palette_load.h"
#include "../data/emitter.h"
#include "../view/screen_types.h"
#include "../data/scenenode.h"
#include "fx_switch.h"
#include "../util/util.h"
#include "../libm/hg_math.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/consts9.h"
#include "../data/screen9.h"
#include "../data/consts10.h"
#include "../gfx/gfx_draw.h"
#include "../render/gfx_draw.h"
#include "../view/view_transform.h"
static const float g_projectKFour = 4.0f;  /* (was 0x1012bd78) */
static const float g_projectK32 = 32.0f;  /* (was 0x1012bd7c) */

/* The colour word of index i (g_hudColours). */
static uint32_t W8z_ColourWord(int32_t i)
{
    return g_hudColours[i];
}

// FUNCTION: HGSIM 0x100d8e43
int __cdecl Fx_DrawLine(FxPtr obj)
{
    uint32_t ox, oy, oz;
    float vx, vy, vz;
    float x0, y0, z0;
    float x1, y1, z1;
    int32_t colour;
    int i;

    if (obj == 0)
        return 0;
    Node_GetPosition(NPTR(obj->node), &ox, &oy, &oz);
    vx = (float)((double)obj->vel[0].f32 / (double)g_miscK16);
    vy = (float)((double)obj->vel[1].f32 / (double)g_miscK16);
    vz = (float)((double)obj->vel[2].f32 / (double)g_miscK16);
    for (i = 0; i < 2; i++) {
        /* 1.2 0x100be2e3: 0x32 apart */
        x0 = (float)((double)FX_PART(obj, i)->pos[0].f32 + (double)W8z_Float(ox));
        y0 = (float)((double)FX_PART(obj, i)->pos[1].f32 + (double)W8z_Float(oy));
        z0 = (float)((double)FX_PART(obj, i)->pos[2].f32 + (double)W8z_Float(oz));
        if (View_TransformPoint(&x0, &y0, &z0) == 0)
            continue;
        x1 = (float)(((double)FX_PART(obj, i)->pos[0].f32 + (double)W8z_Float(ox)) + (double)vx);
        y1 = (float)(((double)FX_PART(obj, i)->pos[1].f32 + (double)W8z_Float(oy)) + (double)vy);
        z1 = (float)(((double)FX_PART(obj, i)->pos[2].f32 + (double)W8z_Float(oz)) + (double)vz);
        View_TransformPoint(&x1, &y1, &z1);
        colour = Gfx_GetPixel((&g_screen.pane), W8z_Ftol(x0), W8z_Ftol(y0));
        if (colour % 16 == 15)
            colour = (int32_t)((uint32_t)colour - 1u);
        else
            colour = (int32_t)((uint32_t)colour + 1u);
        W30_Line(((&g_screen.pane)), W8z_Ftol(x0), W8z_Ftol(y0), W8z_Ftol(x1), W8z_Ftol(y1), 0,
                          W8z_ColourWord(colour));
    }
    return 1;
}

// FUNCTION: HGSIM 0x100d943f
int __cdecl Fx_DrawPoint(FxPtr obj)
{
    uint32_t ox, oy, oz;
    EmitterParticle *rec;
    const Emitter *table;
    float vx, vy, vz;
    float x0, y0, z0;
    float x1, y1, z1;
    int32_t colour;

    if (obj == 0)
        return 0;
    Node_GetPosition(NPTR(obj->node), &ox, &oy, &oz);
    rec = obj->arg;
    table = rec->owner;
    vx = (float)((double)rec->drift[0].f32 / (double)g_projectKFour);
    vy = (float)((double)rec->drift[1].f32 / (double)g_projectKFour);
    vz = (float)((double)rec->drift[2].f32 / (double)g_projectKFour);
    x0 = (float)((double)FX_PART(obj, 0)->pos[0].f32 + (double)W8z_Float(ox));
    y0 = (float)((double)FX_PART(obj, 0)->pos[1].f32 + (double)W8z_Float(oy));
    z0 = (float)((double)FX_PART(obj, 0)->pos[2].f32 + (double)W8z_Float(oz));
    if (View_TransformPoint(&x0, &y0, &z0) != 0) {
        colour = W8z_Ftol(hg_fabs((double)z0) * (double)g_projectK32 / (double)g_camera->farPlane.f32);
        if (colour < 0)
            colour = 0;
        else if (colour >= 0x20)
            colour = 0x1f;
        colour = ((const s32a *)(const void *)table->colours)[colour];   /* the emitter's 32 colour words */
        x1 = (float)(((double)FX_PART(obj, 0)->pos[0].f32 + (double)W8z_Float(ox)) + (double)vx);
        y1 = (float)(((double)FX_PART(obj, 0)->pos[1].f32 + (double)W8z_Float(oy)) + (double)vy);
        z1 = (float)(((double)FX_PART(obj, 0)->pos[2].f32 + (double)W8z_Float(oz)) + (double)vz);
        View_TransformPoint(&x1, &y1, &z1);
        W30_Line(((&g_screen.pane)), W8z_Ftol(x0), W8z_Ftol(y0), W8z_Ftol(x1), W8z_Ftol(y1), 0,
                          W8z_ColourWord(colour));
    }
    return 1;
}
