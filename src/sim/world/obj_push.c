#include "../hud/hud_draw_9.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../gear/gear_close.h"
#include "../hud/hud_radar.h"
#include "../gear/sound_pan.h"
#include "../ai/image_free.h"
#include "collide_nearest.h"
#include "obj_bounds.h"
#include "../ai/entry_collect.h"
#include "../gear/gear_defs.h"
#include "../fx/vec_length.h"
#include "node_next.h"
#include "../files/draw_alloc.h"
#include "node_set_2.h"
#include "node_turn.h"
#include "../ai/target_step.h"
#include "../ai/ai_entry.h"
#include "str_compare.h"
#include "../util/util.h"
#include "bits_of.h"
#include "../gear/flashtext_start.h"
#include "../weapon/damage_part.h"
#include "../ai/hud_draw.h"
#include "../data/keys.h"
#include "../data/range.h"
#include "../data/view.h"
#include "../data/collide.h"
#include "../data/readout.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../fx/debris_alloc.h"
#include "../fx/debris_launch.h"
#include "../gear/gear_break.h"
#include "../misc/flashtext_start.h"
#include "../misc/misc_stubs.h"
#include "../sound/sound_pan.h"
#include "../util/vec_length.h"
#include "node_first.h"
#include "obj_tree_3.h"
#include "world_cells.h"
#include "obj_push.h"
static const float g_rangeMinusTwo = -2.0f;
static const float g_rangeEight = 8.0f;

// FUNCTION: HGSIM 0x1006754e
int __cdecl Obj_PushOutOfCells(GearPtr obj, float *x, float *y, float *z, MdlPtr *hit)
{
    int32_t list = 0;
    MdlPtr cells;
    MdlPtr node;
    MdlPtr found;
    float dist, limit, dx, dy, dz, length;
    float bx, by, bz;
    int32_t index;
    double scale;

    World_CellsNear(*x, *z);
    while ((cells = CELL_MODEL(g_visibleCells[(uint32_t)list])) != 0) {
        list++;
        *hit = 0;
        for (node = cells->listPrev; node != 0; node = node->listPrev) {
            if (node->at034.u32 != 6 || (node->flags2 & 0x100) != 0)
                continue;
            found = Obj_TreeSphereTest(MDLPTR(node), obj->radius.f32, &dist, &limit, *x, *y, *z, &dx, &dy, &dz);
            if (found == 0 || (double)dist >= (double)limit)
                continue;
            if ((found->flags2 & 0xf0) == 0x50) {
                NodePtr block = found->owner;

                if (Vec_Length(obj->at548.f32, obj->at54c.f32, obj->at550.f32) > (double)g_rangeZero) {
                    index = Debris_Alloc(block, 1);
                    if (index >= 0) {
                        Debris_Launch(index, (float)((double)obj->at548.f32 * (double)g_rangeTwo),
                                     (float)((double)obj->at54c.f32 * (double)g_rangeTwo),
                                     (float)((double)obj->at550.f32 * (double)g_rangeTwo));
                        /* the original subtracts the camera position from this point and never reads it */
                        Node_GetPosition(NPTR(block), (uint32_t *)&bx, (uint32_t *)&by, (uint32_t *)&bz);
                    }
                }
                return 0;
            }
            if ((double)dist > (double)g_rangeTiny) {
                g_collide.push[0].f = (float)((double)dx / (double)dist);
                g_collide.push[1].f = (float)((double)dy / (double)dist);
                g_collide.push[2].f = (float)((double)dz / (double)dist);
            } else {
                g_collide.push[1].u = 0;
                g_collide.push[0].u = g_collide.push[1].u;
                g_collide.push[2].u = 0x3f800000u;
            }
            *x = (float)((double)g_collide.push[0].f * (double)limit + (double)found->bounds[0].world[0].f32);
            *y = (float)((double)g_collide.push[1].f * (double)limit + (double)found->bounds[0].world[1].f32);
            *z = (float)((double)g_collide.push[2].f * (double)limit + (double)found->bounds[0].world[2].f32);
            scale = Vec_Length(obj->at554[0], obj->at554[1], obj->at554[2]) / (double)g_rangeFour;
            length = (float)scale;
            if (scale > (double)g_rangeEight)
                length = (float)((double)length / (double)g_rangeMinusTwo);
            else
                length = (float)((double)length / (double)g_rangeTwo);
            obj->at548.f32 = (float)((double)g_collide.push[0].f * (double)length);
            obj->at54c.f32 = (float)((double)g_collide.push[1].f * (double)length);
            obj->at550.f32 = (float)((double)g_collide.push[2].f * (double)length);
            *hit = MDLPTR(found);
            return 1;
        }
    }
    return 0;
}

/* Raw float compare as in the original: the dword moves keep the bits, the FCOM decides. */
static uint32_t Lower(uint32_t mine, uint32_t other)
{
    return !(Float_OfBits(mine) >= Float_OfBits(other)) ? mine : other;
}

static uint32_t Higher(uint32_t mine, uint32_t other)
{
    return Float_OfBits(mine) > Float_OfBits(other) ? mine : other;
}

// FUNCTION: HGSIM 0x1006d5d0
int __cdecl Node_TreeBounds(NodePtr node, float *minX, float *maxX, float *minY, float *maxY, float *minZ, float *maxZ)
{
    float box[6], child[6], next[6];
    int haveChild = 0, haveNext = 0;
    uint32_t b0, b1, b2, b3, b4, b5;

    if (node == 0 || minX == 0 || maxX == 0 || minY == 0 || maxY == 0 || minZ == 0 || maxZ == 0)
        return 0;
    if (Node_FirstChild(node) != 0)
        haveChild = Node_TreeBounds(node->firstChild, &child[0], &child[1], &child[2], &child[3], &child[4],
                                 &child[5]);
    if (Node_Next(node) != 0)
        haveNext = Node_TreeBounds(node->next, &next[0], &next[1], &next[2], &next[3], &next[4], &next[5]);
    Obj_Bounds(node->object, &box[0], &box[1], &box[2], &box[3], &box[4], &box[5]);
    box[0] = (float)((double)box[0] + (double)node->local.m[9].f32);
    box[1] = (float)((double)box[1] + (double)node->local.m[9].f32);
    box[2] = (float)((double)box[2] + (double)node->local.m[10].f32);
    box[3] = (float)((double)box[3] + (double)node->local.m[10].f32);
    box[4] = (float)((double)box[4] + (double)node->local.m[11].f32);
    box[5] = (float)((double)box[5] + (double)node->local.m[11].f32);
    b0 = Bits_OfFloat(box[0]);
    b1 = Bits_OfFloat(box[1]);
    b2 = Bits_OfFloat(box[2]);
    b3 = Bits_OfFloat(box[3]);
    b4 = Bits_OfFloat(box[4]);
    b5 = Bits_OfFloat(box[5]);
    if (haveChild) {
        b0 = Lower(b0, Bits_OfFloat(child[0]));
        b1 = Higher(b1, Bits_OfFloat(child[1]));
        b2 = Lower(b2, Bits_OfFloat(child[2]));
        b3 = Higher(b3, Bits_OfFloat(child[3]));
        b4 = Lower(b4, Bits_OfFloat(child[4]));
        b5 = Higher(b5, Bits_OfFloat(child[5]));
    }
    if (haveNext) {
        b0 = Lower(b0, Bits_OfFloat(next[0]));
        b1 = Higher(b1, Bits_OfFloat(next[1]));
        b2 = Lower(b2, Bits_OfFloat(next[2]));
        b3 = Higher(b3, Bits_OfFloat(next[3]));
        b4 = Lower(b4, Bits_OfFloat(next[4]));
        b5 = Higher(b5, Bits_OfFloat(next[5]));
    }
    *(u32a *)minX = b0;
    *(u32a *)maxX = b1;
    *(u32a *)minY = b2;
    *(u32a *)maxY = b3;
    *(u32a *)minZ = b4;
    *(u32a *)maxZ = b5;
    return 1;
}
