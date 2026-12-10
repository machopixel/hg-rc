#include "util.h"
#include "../data/modelobject.h"
#include "access.h"
#include "../data/mesh.h"
#include "../data/readout.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x10009136
void __cdecl Model_AddPoint(MdlPtr obj, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
                          uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9,
                          uint32_t a10, uint32_t a11)
{
    MeshBlock *list = obj->block;
    SceneVertex *e;

    if (list == 0)
        return;
    /* the next free entry of the block's vertex list */
    e = MESH_VERTS(list) + list->vertexCount.s16;
    e->local[0].u32 = a1;
    e->world[0].u32 = a1;
    e->local[1].u32 = a2;
    e->world[1].u32 = a2;
    e->local[2].u32 = a3;
    e->world[2].u32 = a3;
    e->uv[0].u32 = a4;
    e->uv[1].u32 = a5;
    e->colour[0].u32 = a6;
    e->colour[1].u32 = a7;
    e->colour[2].u32 = a8;
    e->normal[0].u32 = a9;
    e->normal[1].u32 = a10;
    e->normal[2].u32 = a11;
    list->vertexCount.u16 = (uint16_t)(list->vertexCount.u16 + 1);
}

// FUNCTION: HGSIM 0x10009278
void __cdecl Model_AddByte(MdlPtr obj, ModelPoly *buf, unsigned char byte)
{
    if (obj->block == 0)
        return;
    /* the polygon's next corner; one past the polygon's room is dropped (no shipped model has more than 7) */
    if (buf->count >= POLY_MAX_CORNERS)
        return;
    buf->corners[buf->count] = byte;
    buf->count = (uint16_t)(buf->count + 1);
}
