/*
 * The renderer's routine slots by name. The original kept five routine addresses in the render options
 * (0x1014cb3c..0x1014cb4c) and called through them; each slot now holds which routine is chosen (the values below)
 * and its dispatcher calls that routine by name. 0: none chosen (the DLL's starting value; nothing is called).
 */
#ifndef HG_SIM_RENDER_ROUTES_H
#define HG_SIM_RENDER_ROUTES_H

#include <stdint.h>

#ifndef _WIN32
#ifndef __cdecl
#define __cdecl
#endif
#endif

/* g_renderOptions.polyDriver: the polygon routine (count, corners, colour / kind) */
enum {
    POLY_DRIVER_NONE = 0,
    POLY_DRIVER_SCENE = 1,      /* Render_DriverPolygon: the 3D scene's polygons */
    POLY_DRIVER_MAP = 2         /* Render_ScenePolygon: the map view's (W8x_SceneSetup) */
};
/* g_renderOptions.polyEmit: a polygon's colour and kind */
enum {
    POLY_EMIT_NONE = 0,
    POLY_EMIT_SCENE = 1,        /* Obj_ViewColour */
    POLY_EMIT_MAP = 2           /* Obj_SceneColour */
};
/* g_renderOptions.vertexProject: a vertex's screen position */
enum {
    VERTEX_PROJECT_NONE = 0,
    VERTEX_PROJECT_SCENE = 1,   /* Render_ProjectVertexSubpixel (the game's ProjectVertex, sub-pixel kept) */
    VERTEX_PROJECT_INSET = 2    /* Render_ProjectInset: the inset views' flat projection */
};
/* g_renderOptions.objectFilter: whether an object (or a volume) is drawn */
enum {
    OBJECT_FILTER_NONE = 0,
    OBJECT_FILTER_VIEW = 1,     /* Camera_SphereVisible: the camera's view */
    OBJECT_FILTER_FAR = 2,      /* Camera_CullSphere: the far pass (Frame_Render's [0x1015e544] list) */
    OBJECT_FILTER_NEAR = 3,     /* Node_IsUnlinked: the near pass ([0x1015e548] list) */
    OBJECT_FILTER_INSET = 4,    /* Render_SphereVisible: the inset views */
    OBJECT_FILTER_MAP = 5       /* Render_UnitHidden: the map view */
};
/* g_renderOptions.frameDriver and its saved copy g_viewModes.frameDriverSaved: the frame routine SimMain runs */
enum {
    FRAME_DRIVER_NONE = 0,
    FRAME_DRIVER_SCENE = 1,     /* Frame_Render: the 3D view */
    FRAME_DRIVER_MODE3 = 2      /* View_Draw: view mode 3 (View_SwitchMode case 3) */
};

int __cdecl Render_PolyDriver(int32_t count, void *verts, uint32_t flags);
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
uint32_t __cdecl Render_PolyEmit(const struct ModelPoly *poly, struct SceneVertex *verts, uint32_t kind, uint32_t depth);
struct ProjVertex *__cdecl Render_VertexProject(struct ProjVertex *vertex);
int __cdecl Render_ObjectFilter(const void *object);
void __cdecl Render_FrameDriver(void);

#endif
