#include "pane_in.h"
#include "../ai/ai_defs.h"
#include "render_submit.h"
#include "../data/renderstate.h"

// FUNCTION: HGSIM 0x1008e915
int __cdecl Pane_InCircle(const ScreenRect *rect, int x, int y)
{
    int32_t width = (int32_t)((uint32_t)rect->right - (uint32_t)rect->left + 1u);
    int32_t height = (int32_t)((uint32_t)rect->bottom - (uint32_t)rect->top + 1u);
    int32_t halfW = width >> 1;
    int32_t halfH = height >> 1;
    uint32_t limit = (uint32_t)(width / 2 - 1);
    int32_t dx = (int32_t)((uint32_t)x - (uint32_t)halfW);
    int32_t dy = Render_Ftol((double)(int32_t)((uint32_t)y - (uint32_t)halfH) / (double)g_camera->aspect.f32);

    limit = limit * limit;
    return (int32_t)((uint32_t)dx * (uint32_t)dx + (uint32_t)dy * (uint32_t)dy) <= (int32_t)limit;
}
