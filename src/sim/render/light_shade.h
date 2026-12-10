#ifndef HG_SIM_RENDER_LIGHT_SHADE_H
#define HG_SIM_RENDER_LIGHT_SHADE_H
#include <stdint.h>
#include "../data/vertex.h"
#include "../gear/light_shade.h"

/* Shade level 0..15 of poly (with verts) for brightness b and distance d: the light position 0x109b16c4/c8/c0 is
 * set from the camera, moved or taken from 0x10143fc0.. by the mode words, the level [0x101668b4] gains
 * trunc([0x10143fbc] * Poly_FacesCamera(poly, verts) / 128) when positive, loses trunc(d / [0x1014cb2c]) >> 4 (not
 * below 0) and the light of every lamp of the list [0x101668d0] that Poly_TouchesCube finds (until 0x80), the light
 * position and 0x109afdcc are put back, and the level becomes level * (b >> 1) / 0x440 clamped to 0..15. */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
int32_t __cdecl Light_ShadeLevel(const struct ModelPoly *poly, const struct SceneVertex *verts, int32_t b, float d);

/* Lights the [0x101c9ea8] vertices of list (not yet lit: byte +0x29 bit 2) of the polygon poly over verts: base level
 * [0x101668b4], plus the light of Render_PlaneTest (scaled by [0x10143fbc]) when lighting is on, less the distance fade
 * ([0x1014cb2c]) or the fog (Sim 0x10058ac2, byte +0x2b); then the light sources of the list [0x101668d0] that touch the
 * polygon (Poly_TouchesCube) add theirs (all of it when the source sits on the polygon's first corner). The light vector
 * 0x109b16c0.. and [0x109afdcc] are put back at the end; the level +0x3c is scaled (* scale / 1024) and clamped to
 * (4 or 0)..0x1f and the vertex marked lit. */
void __cdecl Light_ShadePolygon(const struct ModelPoly *poly, const struct SceneVertex *verts, ProjVertex *const *list, int32_t scale);

#endif
