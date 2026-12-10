/*
 * renderer-facing functions. A quad for a point (0x10089907), the particles of two kinds of effect objects as screen
 * quads (0x10094d7f, 0x10095453), a model drawn with the level of detail picked by distance (0x100a4510) and the two
 * edge clippers that Render_ClipPolygon calls through its thunks (0x100a5d38 near plane, 0x100a6022 far plane).
 *
 * These only draw. They compute in double and store floats where the original does (see world/bits_of.h).
 * The display driver's polygon routine is called through its slot 0x1014cb4c as (count, vertices, flags) with
 * 36-byte plugin vertices (hud/render_submit.h); vertex fields the original leaves unset stay unset.
 */
#ifndef HG_SIM_RENDER_W7O_H
#define HG_SIM_RENDER_W7O_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* C library function of a double, result in st(0). */
#define W7O_CALL_100fcb70_R hg_fabs

/*
 * The square (x - s .. x + s) by (z - s .. z + s) at height y as four scene vertices, clipped and projected by
 * Render_ClipPolygon(near = camera [0x1014cae0] +0x3c, far = 1e6); with at least 3 vertices out, sends them to
 * the display driver (screen x, y, depth, 1.0, 0, 0xff, -, 1.0, 1.0) with flags | 0xa000.
 */
void __cdecl Render_DrawGroundSquare(float x, uint32_t y, float z, float s, uint32_t flags);

/*
 * Edge clippers: the projected vertex (pool, Poly_PopBlock) where the edge between two vertices meets the plane
 * z = [0x10185c50] (near, the vertices from Render_TakeVertex(obj, screen)) or z = [0x10185bf8] (far, from
 * Render_TakeVertexFor); position and the other interpolated fields of the first vertex moved along the edge unless
 * the z difference is below the float at 0x1012ba74.
 */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
struct ProjVertex *__cdecl Render_ClipEdgeNear(struct SceneVertex *a, const uint32_t *screenA, struct SceneVertex *b, const uint32_t *screenB);
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
struct ProjVertex *__cdecl Render_ClipEdgeFar(struct SceneVertex *a, struct SceneVertex *b);

#endif
