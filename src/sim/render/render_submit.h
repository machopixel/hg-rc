#ifndef HG_SIM_RENDER_RENDER_SUBMIT_H
#define HG_SIM_RENDER_RENDER_SUBMIT_H
#include <stdint.h>
#include "../data/vertex.h"
#include "plugindisp_refresh.h"
#include <stddef.h>

/*
 * Builds plugin vertices from `count` pointers to projected vertices and
 * passes them to Render (op 2 when [0x1017d0ac], else 6) with `texture`;
 * returns 0 without doing anything when texture is NULL.
 * The last two vertices get fog dword 0xff000000, the others 0 (kept as is).
 */
int __cdecl Render_SubmitVertexPtrs_100a0339(void *texture, ProjVertex *const *projected, int count);

struct SceneVertex;
/*
 * Clips `count` scene vertices (Render_ClipPolygon, near/far from the camera
 * at [0x1014cae0] +0x3c/+0x40) and hands the result to the plugin (op 0xf,
 * vertices in reverse order, fog from Render_FogLevel).
 */
void __cdecl Render_SubmitClipped_100ac738(struct SceneVertex *verts, unsigned count);

struct ModelPoly;
/* Like the previous one, for the vertices of model part `part` of object `obj` (fog parameter obj+0x18). */
void __cdecl Render_DrawPartFog(unsigned char *obj, const struct ModelPoly *part);

#endif
