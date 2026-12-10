#ifndef HG_SIM_RENDER_RENDER_PROJECT_2_H
#define HG_SIM_RENDER_RENDER_PROJECT_2_H
#include <stdint.h>
#include "../view/camera_make.h"

/*
 * Like Render_ProjectVertex (render/render_clip_2.h) but dividing by the float at g_insetProjection +0x18 instead of
 * the vertex depth:
 * screen x = trunc(x / d) + [0x10185bd4], y = [0x10185be0] - [0x10185bf0] - (trunc(y / d) + [0x10185bf4]).
 * Quirk kept: a vertex whose byte +0x29 is non-zero (already projected, ANY value) contributes clip bits 0
 * to the accumulated masks 0x101c7680 / 0x101cc2a0 (the latter is therefore cleared); it does not reuse +0x28.
 * Appends the vertex to the list at 0x101c76a0 like Render_ProjectVertex. Returns its argument.
 */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
struct ProjVertex *__cdecl Render_ProjectInset(struct ProjVertex *vertex);

#endif
