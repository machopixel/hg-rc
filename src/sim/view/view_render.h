#ifndef HG_SIM_VIEW_VIEW_RENDER_H
#define HG_SIM_VIEW_VIEW_RENDER_H
#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../world/matrix_to.h"

/* view/view_render.c */
void __cdecl View_RenderInset(int preset, uint32_t value, uint8_t *view, void *target, GearPtr extra);

#endif
