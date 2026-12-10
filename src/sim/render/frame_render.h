#ifndef HG_SIM_RENDER_FRAME_RENDER_H
#define HG_SIM_RENDER_FRAME_RENDER_H
#include <stdint.h>
#include "../debug/frame_render.h"

/* The address of a routine of the original DLL, as the original stores it in a function-pointer variable. */

/* ---- render/frame_render.c ---- */
/*
 * Renders one frame of the 3-D view through the camera at [0x1014cae0]: re-applies the viewport when 0x1013a014 is
 * set, then draws (the 8-bit display's clears are gone): Camera_BuildMatrix, 0x100d1f90, the light direction
 * (SceneObj_GetPosition), the far scene [0x1015e544] with the far plane 0x7f7fc99e and the far polygon routine
 * 0x10001ab9 in 0x1014cb40, Scene_Pass, the near scene [0x1015e548] with the near plane 8.0 (0x41000000) and routine
 * 0x10002ce3, the cells (0x10087d83, then 0x100357db for every entry of g_visibleCells up to the first 0) when
 * [0x1015e52c], and finally Scene_AfterDeferNone and View_SetPreset(0). 0x1015e54c sums the polygon counts 0x1017d138
 * of the three scene passes.
 */
void __cdecl Frame_Render(void);

#endif
