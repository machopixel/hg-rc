/*
 * The renderer's routine slots called by name (routes.h).
 */
#include "routes.h"
#include "../data/renderstate.h"
#include "frame_render.h"
#include "render_project.h"
#include "render_project_2.h"
#include "render_scene.h"
#include "../view/camera_cull.h"
#include "../view/view_draw.h"
#include "../world/node_is.h"
#include "../world/obj_scene.h"
#include "../world/obj_view.h"

struct DrawVertex;
void __cdecl Render_DriverPolygon(int32_t count, struct DrawVertex *verts, uint32_t flags);
void __cdecl Render_ScenePolygon(int32_t count, void *verts, uint32_t flags);
uint32_t __cdecl Obj_ViewColour(const struct ModelPoly *obj, const struct SceneVertex *b, uint32_t colour, uint32_t d);
uint32_t __cdecl Obj_SceneColour(const struct ModelPoly *obj, const void *arg, uint32_t fallback);
struct ProjVertex *__cdecl Render_ProjectVertexSubpixel(struct ProjVertex *vertex);
struct ProjVertex *__cdecl Render_ProjectInset(struct ProjVertex *vertex);
int __cdecl Camera_SphereVisible(const uint8_t *obj);
uint32_t __cdecl Camera_CullSphere(struct ModelObject *obj);
int __cdecl Node_IsUnlinked(const struct ModelObject *obj);
int __cdecl Render_SphereVisible(const void *object);
int __cdecl Render_UnitHidden(const void *object);
void __cdecl Frame_Render(void);
void __cdecl View_Draw(void);

/* the polygon routines return nothing: the callers that pass an answer on got the routine's leftover eax */
int __cdecl Render_PolyDriver(int32_t count, void *verts, uint32_t flags)
{
    switch (g_renderOptions.polyDriver) {
    case POLY_DRIVER_SCENE:
        Render_DriverPolygon(count, verts, flags);
        break;
    case POLY_DRIVER_MAP:
        Render_ScenePolygon(count, verts, flags);
        break;
    }
    return 0;
}

uint32_t __cdecl Render_PolyEmit(const struct ModelPoly *poly, struct SceneVertex *verts, uint32_t kind, uint32_t depth)
{
    switch (g_renderOptions.polyEmit) {
    case POLY_EMIT_SCENE:
        return Obj_ViewColour(poly, verts, kind, depth);
    case POLY_EMIT_MAP:
        return Obj_SceneColour(poly, verts, kind);     /* reads three of the four */
    }
    return 0;
}

struct ProjVertex *__cdecl Render_VertexProject(struct ProjVertex *vertex)
{
    switch (g_renderOptions.vertexProject) {
    case VERTEX_PROJECT_SCENE:
        return Render_ProjectVertexSubpixel(vertex);
    case VERTEX_PROJECT_INSET:
        return Render_ProjectInset(vertex);
    }
    return 0;
}

int __cdecl Render_ObjectFilter(const void *object)
{
    switch (g_renderOptions.objectFilter) {
    case OBJECT_FILTER_VIEW:
        return Camera_SphereVisible((const uint8_t *)object);
    case OBJECT_FILTER_FAR:
        return (int)Camera_CullSphere((void *)object);
    case OBJECT_FILTER_NEAR:
        return Node_IsUnlinked(object);
    case OBJECT_FILTER_INSET:
        return Render_SphereVisible(object);
    case OBJECT_FILTER_MAP:
        return Render_UnitHidden(object);
    }
    return 0;
}

void __cdecl Render_FrameDriver(void)
{
    switch (g_renderOptions.frameDriver) {
    case FRAME_DRIVER_SCENE:
        Frame_Render();
        break;
    case FRAME_DRIVER_MODE3:
        View_Draw();
        break;
    }
}
