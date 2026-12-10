#include "../ai/ai_pick.h"
#include "../data/modelobject.h"
#include "../sound/mono_clear.h"
#include "../ai/fns.h"
#include "../util/access.h"
#include "../data/mesh.h"
#include "../sound/mono_show.h"
#include "collide_segment.h"
#include "../sound/sdl_sound.h"
#include "../hud/gfx_draw.h"
#include "../data/debug.h"
#include "../data/hud.h"
#include "../data/settings.h"
#include "../data/screen9.h"
#include "obj_byte.h"

// FUNCTION: HGSIM 0x100097d3
uint32_t __cdecl Obj_ByteSize(MdlPtr obj)
{
    uint32_t size = 0xb4;
    const MeshBlock *block;

    if (obj->owner != 0)
        size += 0xa4;
    for (block = obj->firstBlock; block != 0; block = block->next) {
        uint32_t n;
        const ModelPoly *rec;

        size += 0x18;
        for (n = (uint32_t)(int32_t)block->vertexCount.s16; n != 0; n--)
            size += 0x58;
        rec = MESH_POLYS(block);
        for (n = (uint32_t)(int32_t)block->polyCount.s16; n != 0; n--) {
            size += (uint32_t)rec->count + 0x28;
            rec++;
        }
    }
    return size + Obj_GridSize(obj);
}
