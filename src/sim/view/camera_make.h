/*
 * renderer-facing: a projection variant and the camera setup.
 */
#ifndef HG_SIM_RENDER_W3S_H
#define HG_SIM_RENDER_W3S_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Makes `camera` the current one: copies its fields into the renderer globals 0x10185b60..0x10185c50
 * (projection scales, screen window, near and far planes, orientation vectors and their products with
 * the scales), sets [0x1014cae0] = camera, calls Light_SetLevelValue(word +0x2a) and Light_SetPosition(+0x1c, +0x20,
 * +0x24, word +0x28), and derives the fog factor [0x10143fcc] from [0x10143fc4] and camera+4.
 */
void __cdecl Camera_MakeCurrent(void *camera);

#endif
