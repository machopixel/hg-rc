#include "../hud/fx_draw.h"
#include "../data/modelobject.h"
#include "../data/mesh.h"
#include "../data/vertex.h"
#include "../data/scenenode.h"
#include "fx_switch.h"
#include "fx_new.h"
#include "view_request.h"
#include "../debug/model_add.h"
#include "../gear/model_new.h"
#include "../ai/cache_clear.h"
#include "../hud/pane_draw.h"
#include "vec_length.h"
#include "../world/node_clear.h"
#include "node_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../world/node_set_3.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "fx_step_2.h"
#include "../gear/obj_tree.h"
#include "palette_load.h"
#include "../data/effects.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "fx_draw_3.h"
#include "../gear/model_add.h"
#include "../gear/model_set_3.h"
#include "../gear/model_update.h"
#include "../util/math_atan.h"
#include "../util/vec_length.h"
#include "../world/cell_file.h"
#include "../view/view_transform.h"

typedef void(__cdecl *W8xDriverPolyFn)(uint32_t count, void *vertices, uint32_t flags);
#define DRIVER_POLY(n, v, f) Render_PolyDriver((int32_t)(n), (v), (f))
#define ONE 0x3f800000u

/* (float)(a + b) of two floats, rounded once like the x87 add and float store. */
static float W8x_Add(float a, float b)
{
    return (float)((double)a + (double)b);
}

/* The fields of a 36-byte driver vertex that these effects set (+0x14 and +0x18 stay unset). */
static void W8x_Vertex(DrawVertex *v, float x, float y)
{
    v->x.u32 = Bits_OfFloat(x);
    v->y.u32 = Bits_OfFloat(y);
    v->light = 0xf;
    v->u.u32 = 0;
    v->v.u32 = ONE;
    v->rhw.u32 = ONE;
}

/* A screen quad (x, y) .. (x + dx, y + dy) in the original's vertex order; with `z` the depth is set too. */
static void W8x_Quad(DrawVertex quad[4], float x, float y, float x1, float y1, const float *z)
{
    W8x_Vertex(&quad[3], x, y);
    W8x_Vertex(&quad[2], x1, y);
    W8x_Vertex(&quad[1], x1, y1);
    W8x_Vertex(quad, x, y1);
    if (z != 0) {
        quad[3].z.u32 = Bits_OfFloat(*z);
        quad[2].z.u32 = Bits_OfFloat(*z);
        quad[1].z.u32 = Bits_OfFloat(*z);
        quad[0].z.u32 = Bits_OfFloat(*z);
    }
}

// FUNCTION: HGSIM 0x100908b3
void __cdecl Fx_FillPool(void)
{
    uint16_t i;
    int failed = 0;

    g_fxPool.last = 0;
    g_fxPool.first = g_fxPool.last;
    g_fxCount = 0;
    for (i = 0; i < 1000 && !failed; i++) {
        FxPtr e;
        void *obj = Model_NewBlockRecord(3, 1);
        ModelPoly *rec;
        void *node;
        int j;

        if (obj == 0) {
            failed = 1;
            continue;
        }
        g_fxPool.capacity += 1;
        Model_AddPoint(obj, 0, 0, 0, 0, 0, 0, 0, 0, 0, ONE, 0);
        Model_AddPoint(obj, 0, 0x42c80000, 0, 0x42c80000, 0, 0, 0, 0, 0, ONE, 0);
        Model_AddPoint(obj, 0x42c80000, 0, 0, 0, 0x42c80000, 0, 0, 0, 0, ONE, 0);
        rec = Model_AddFace(obj, (unsigned short)(i | 0x8000));
        rec->worldNormal[2].u32 = ONE;
        rec->normal[2].u32 = ONE;
        Model_AddByte(obj, rec, 0);
        Model_AddByte(obj, rec, 1);
        Model_AddByte(obj, rec, 2);
        node = Node_New(0, 0xc);
        Node_SetObject(node, obj);
        Model_SetOwner(obj, node);
        Model_SetFlags2(obj, 0x60);
        Model_UpdateCentre(obj);
        Node_SetLocalPosition(node, 0, 0, 0);
        Node_UpdateTree(node);
        Cell_FileObject(obj);
        Node_UnlinkTree(node);
        Node_UnlinkCellsTree(node);
        ((u32a *)g_fxPool.freeList)[i] = i;
        e = FX_AT(i);
        e->index = i;
        e->at00c = 0;
        e->node = node;
        e->update = 0;
        e->draw = 0;
        e->prev = 0;
        e->next = 0;
        e->arg = 0;
        /* 1.2 (0x1007986e): particle records, 16 particles of 0x32 bytes and the dword +0x3fa -1 */
        if (W32_PARTICLES())
            e->frame.u32 = 0xffffffffu;
        for (j = 0; j < (W32_PARTICLES() ? 0x10 : 0x20); j++) {
            FxParticle *p = FX_PART(e, j);

            p->pos[2].u32 = 0;
            p->pos[1].u32 = 0;
            p->pos[0].u32 = 0;
            p->flags = 0;
        }
    }
    (*(u32a *)&g_fxFades.top) = g_fxPool.capacity - 1;
    Fx_BuildTables();
    if (W32_PARTICLES())
        FxType_RegisterTextures();   /* 1.2: the particle types' textures */
}

// FUNCTION: HGSIM 0x10092bbb
int __cdecl Fx_DrawQuads(FxPtr obj)
{
    uint32_t bx, by, bz, colour;
    DrawVertex quad[4];
    float px, py, pz;
    int i;

    if (obj == 0)
        return 0;
    Node_GetPosition(NPTR(obj->node), &bx, &by, &bz);
    px = 0.0f;
    pz = Float_OfBits(bz);
    colour = obj->colour.u32;
    View_TransformPoint(&px, &px, &pz);
    for (i = 0; i < 0x10; i++) {
        FxParticle *p = &obj->points[i];
        int32_t size;
        float x1, y1;

        px = W8x_Add(Float_OfBits(bx), p->pos[0].f32);
        py = W8x_Add(Float_OfBits(by), p->pos[1].f32);
        pz = W8x_Add(Float_OfBits(bz), p->pos[2].f32);
        if (View_TransformPoint(&px, &py, &pz) == 0)
            continue;
        size = Render_Ftol((double)(int32_t)(obj->size.u32 * 0x7d0u) / (double)pz);
        if (size < 1)
            size = 1;
        x1 = (float)((double)size + (double)px);
        y1 = (float)((double)size + (double)py);
        W8x_Quad(quad, px, py, x1, y1, &pz);
        DRIVER_POLY(4, quad, colour);
    }
    return 1;
}

// FUNCTION: HGSIM 0x10093e5b
int __cdecl Fx_DrawQuadsColour(FxPtr obj)
{
    uint32_t bx, by, bz;
    DrawVertex quad[4];
    float px, py, pz;
    int i;

    if (obj == 0)
        return 0;
    Node_GetPosition(NPTR(obj->node), &bx, &by, &bz);
    for (i = 0; i < 0x10; i++) {
        FxParticle *p = &obj->points[i];
        uint32_t colour;
        int32_t size;
        float x1, y1;

        px = W8x_Add(p->pos[0].f32, Float_OfBits(bx));
        py = W8x_Add(p->pos[1].f32, Float_OfBits(by));
        pz = W8x_Add(p->pos[2].f32, Float_OfBits(bz));
        colour = p->frame.u32;
        if (View_TransformPoint(&px, &py, &pz) == 0)
            continue;
        size = Render_Ftol((double)(int32_t)(obj->size.u32 * 0x7d0u) / (double)pz);
        if (size < 1)
            size = 1;
        x1 = (float)((double)size + (double)px);
        y1 = (float)((double)size + (double)py);
        W8x_Quad(quad, px, py, x1, y1, 0);
        DRIVER_POLY(4, quad, colour);
    }
    return 1;
}

// FUNCTION: HGSIM 0x10096869
int __cdecl Fx_DrawPixels(FxPtr obj)
{
    uint32_t bx, by, bz, colour;
    DrawVertex quad[4];
    float px, py, pz;
    int i;

    if (obj == 0)
        return 0;
    Node_GetPosition(NPTR(obj->node), &bx, &by, &bz);
    px = 0.0f;
    pz = Float_OfBits(bz);
    View_TransformPoint(&px, &px, &pz);
    colour = obj->colour.u32;
    for (i = 0; i < 10; i++) {
        FxParticle *p = &obj->points[i];

        px = W8x_Add(p->pos[0].f32, Float_OfBits(bx));
        py = W8x_Add(p->pos[1].f32, Float_OfBits(by));
        pz = W8x_Add(p->pos[2].f32, Float_OfBits(bz));
        if (View_TransformPoint(&px, &py, &pz) == 0)
            continue;
        W8x_Quad(quad, px, py, W8x_Add(px, g_renderOne), W8x_Add(py, g_renderOne), 0);
        DRIVER_POLY(4, quad, colour);
    }
    return 1;
}

// FUNCTION: HGSIM 0x10092f9d
void __cdecl Fx_NewDebris(float x, float y, float z, float vx, float vy, float vz, int32_t k)
{
    MdlPtr blk; FxPtr e;
    float sx = 0.0f, sy = 0.0f, sz = 0.0f, speed;
    const float step = 0.0f;
    double dist;
    int32_t r;
    int i;

    /* 1.2: the shockwave particles instead */
    if (W32_PARTICLES()) {
        Shockwave_Start(x, y, z, vx, vy, vz, k);
        return;
    }
    if (!((int32_t)(g_fxCount + 1) < (int32_t)g_fxPool.capacity) || k == 0)
        return;
    dist = Vec_Length((float)((double)x - (double)g_camera->x),
                        (float)((double)y - (double)g_camera->y),
                        (float)((double)z - (double)g_camera->z));
    if (dist > (double)g_camera->farPlane.f32)
        return;
    e = Fx_New((FxUpdateRt_Of(RT_Fx_StepDrift)), (FxDrawRt_Of(RT_Fx_DrawQuads)), 0, 0);
    if (e == 0)
        return;
    e->flags = 1;
    blk = (e->node)->object;
    blk->bounds[0].radius.f32 = (float)Vec_Length(vx, vy, vz);
    blk->bounds[0].world[0].f32 = x;
    blk->bounds[0].world[1].f32 = y;
    blk->bounds[0].world[2].f32 = z;
    blk->bounds[0].local[0].u32 = 0;
    blk->bounds[0].local[1].u32 = 0;
    blk->bounds[0].local[2].u32 = 0;
    e->vel[0].u32 = 0;
    e->vel[1].u32 = 0;
    e->vel[2].u32 = 0;
    Node_RelinkMovedTree(NPTR(e->node));
    Node_SetLocalPosition(NPTR(e->node), Bits_OfFloat(x), Bits_OfFloat(y), Bits_OfFloat(z));
    Node_Update(NPTR(e->node));
    g_fxCount += 1;
    r = Rand_Mod((int)((uint32_t)k * 0x50));
    speed = (float)(int32_t)((uint32_t)k * 0x50 + (uint32_t)r);
    e->startTime = g_simTime;
    e->endFrame.u32 = (uint32_t)k * 0xb5;
    for (i = 0; i < 0x10; i++) {
        FxParticle *p = &e->points[i];
        float angle;

        p->flags = 1;
        sx = W8x_Add(sx, step);
        sy = W8x_Add(sy, step);
        sz = W8x_Add(sz, step);
        r = Rand_Mod(10);
        p->pos[0].f32 = (float)((double)r + (double)sx - (double)g_render5);
        r = Rand_Mod(0x1e);
        p->pos[1].f32 = (float)((double)r + (double)sy - (double)g_render15);
        r = Rand_Mod(10);
        p->pos[2].f32 = (float)((double)r + (double)sz - (double)g_render5);
        r = Rand_Mod(0x168);
        angle = (float)r;
        p->vel[0].f32 = (float)(((double)Math_SinTable((float)((double)r + (double)g_render90B))) * (double)speed);
        p->vel[1].u32 = 0;
        p->vel[2].f32 = (float)(((double)Math_SinTable(angle)) * (double)speed);
    }
    e->at00c = 1;
}
