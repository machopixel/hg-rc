#ifndef HG_SIM_RENDER_RENDER_SCENE_H
#define HG_SIM_RENDER_RENDER_SCENE_H
#include <stdint.h>
#include "../hud/hud_draw_5.h"

/*
 * The scene pass's polygon routine (put in the driver slot [0x1014cb4c] by the scene setup): nothing without a
 * texture set ([0x1014c4c8 + [0x1015d1ac] * 4]); by the kind flags & 0xf000: 0x3000 to 0x10098f8c((flags & 0xff0)
 * >> 4, count, vertices, -1, 1), 0 drawn twice by Render_DriverPolygon (flat 0xf0, then the flags with 0xa000), 0x8000 and
 * 0x9000 not at all, any other kind by Render_DriverPolygon as given.
 */
void __cdecl Render_ScenePolygon(int32_t count, void *verts, uint32_t flags);

#endif
