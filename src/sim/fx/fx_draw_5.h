#ifndef HG_SIM_FX_FX_DRAW_5_H
#define HG_SIM_FX_FX_DRAW_5_H
#include "../util/access.h"
#include <stdint.h>
#include "../render/render_draw_2.h"

/*
 * The 16 sparks of an object's particle burst (points +0x12 + i * 0x2a, 0x2a bytes apart, plus the base 0x100a9cfb
 * gives for +0x552): each projected by View_TransformPoint and, when visible, drawn at the size +0x56a * 2000 / depth:
 * without the renderer plugin as points through the graphics library 0x100e84f0 (colour 0xf0), with it as a quad of
 * four plugin vertices through the driver's polygon slot [0x1014cb4c] (colour 0xf0). Returns 0 for a null object,
 * else 1.
 * Deviation: z (+8) of the four vertices, which the original never writes (stack leftovers),
 * is 0.
 */
int __cdecl Fx_DrawBurst(FxPtr obj);

/*
 * The sparks of a fountain (0x1009353e: each of the 16 points +0x12.. first moved by its velocity +0x1e..; the size
 * +0x56a * 2000 / depth, at least 1 with the renderer plugin) and of a cloud (0x1009596a: size 1; when the base point
 * is not beyond the depth [0x1012b980] a second point offset by +0x56e.. / [0x1012b958] is projected too, unused),
 * colour +0x566, drawn as points (0x1009353e without the plugin) or as quads through the driver slot [0x1014cb4c].
 * Both first project the base point with x and y in one local, as the original. Return 0 for a null object, else 1.
 * Deviation: z (+8) of the four vertices, never written by the original, is 0.
 */
int __cdecl Fx_DrawFountain(FxPtr obj);

/*
 * A beam (0x100918e6 and 0x1009221d, which differ only in instruction order): the two points +0x12.. and +0x1e..
 * projected by View_TransformPoint, drawn through the driver slot [0x1014cb4c] as a quad thickened by [0x1012b948] in y
 * (wider than high), x (higher than wide) or both (diagonal), colour +0x566 / 2, then a second quad between the
 * offsets [0x1012b94c] and [0x1012b950], colour +0x566. Returns 0 for a null object, else 1.
 * Deviation: z (+8) of the four vertices, never written by the original, is 0.
 */
int __cdecl Fx_DrawBeam(FxPtr obj);

int __cdecl Fx_DrawBeamB(FxPtr obj);

#endif
