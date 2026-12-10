#include "../gear/camera_set.h"
#include "../data/screenmode.h"
#include "../world/bits_of.h"
#include "../data/scenenode.h"
#include "../ai/ai_defs.h"
#include "../data/renderstate.h"
#include "../data/records9.h"
#include "camera_set_2.h"

// FUNCTION: HGSIM 0x100ab870
void __cdecl Camera_SetAspect(const struct ScreenMode *mode)
{
    g_camMotion.zoomDefault = (float)((double)(int32_t)mode->height * (double)1.33333337f / (double)(int32_t)mode->width);
    g_camera->aspect.u32 = ((u32a)Bits_OfFloat(g_camMotion.zoomDefault));
}
