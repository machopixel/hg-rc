#ifndef HG_SIM_RENDER_RENDER_PROJECT_H
#define HG_SIM_RENDER_RENDER_PROJECT_H
#include <stdint.h>
#include "plugindisp_refresh.h"
#include <stddef.h>

/* ---- the sub-pixel vertex positions ---- */
/* ProjectVertex with the sub-pixel positions remembered for the plugin's Render (Render_ProjectVertex only when
   g_renderSubpixelOff, the hgrc.cfg word "nosubpixel"). */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
struct ProjVertex *__cdecl Render_ProjectVertexSubpixel(struct ProjVertex *vertex);

/* Wraps the renderer's Render once (the original's slot [0x109e3d30]), to put the sub-pixel positions back. */
void Render_WrapPluginRender(void);

#endif
