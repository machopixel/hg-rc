#include "radio_expire.h"
#include "../data/targetrecord.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../debug/debug_fix.h"
#include "../sound/menu_set.h"
#include "image_free.h"
#include "image_load.h"
#include "../sound/mono_clear.h"
#include "../menu/menu_set_2.h"
#include "../fx/fx_free.h"
#include "../world/node_find.h"
#include "../world/node_world.h"
#include "../debug/fns.h"
#include "../util/util.h"
#include "../util/x87_less.h"
#include "../view/mat3x4_invert.h"
#include "../sound/gdi_set.h"
#include "../util/access.h"
#include "../../platform/music.h"
#include "../sound/mono_show.h"
#include "unit_pick.h"
#include "../files/camera_mode.h"
#include "../fx/fx_step.h"
#include "ai_state_2.h"
#include "../files/crt_str.h"
#include "../data/mono.h"
#include "../data/readout.h"
#include "../data/radio.h"
#include "../data/settings.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "nav_add.h"
#include "../misc/sight_can.h"
#include "../world/fields.h"
static const float g_unitK3000 = 3000.0f;  /* (was 0x10111168) */

static uint32_t FloatBits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;

    v.f = f;
    return v.u;
}

static float BitsFloat(uint32_t u)
{
    union {
        uint32_t u;
        float f;
    } v;

    v.u = u;
    return v.f;
}

// FUNCTION: HGSIM 0x1001274b
void __cdecl Unit_AimRay(UnitPtr obj)
{
    float x1 = 0.0f, y1 = 0.0f, z1 = BitsFloat(0xc47a0000u);     /* -1000 */
    float x2 = 0.0f, y2 = 0.0f, z2 = BitsFloat(0xc4a28000u);     /* -1300 */
    const float *m = (const float *)Node_WorldMatrix(obj->node);

    Mat3x4_TransformPoint(m, &x1, &y1, &z1);
    Mat3x4_TransformPoint(m, &x2, &y2, &z2);
    Fx_NewDustFast(x1, y1, z1, (float)((double)x2 - (double)x1), (float)((double)y2 - (double)y1),
                      (float)((double)z2 - (double)z1));
}

// FUNCTION: HGSIM 0x100157ca
void __cdecl Nav_AddAround(UnitPtr obj)
{
    GearPtr other = obj->gearRec;
    float r = Unit_KeyRange((int16_t)obj->orderKey.u16);
    uint32_t target = obj->number.u32;
    uint32_t k = obj->orderKey.u16 & 0xffu;
    uint32_t x, y, z;

    switch (obj->orderKey.u16 & 0xf00) {
    case 0x400:
        SceneObj_GetPosition((int)TGT_AT(k)->object.u32, &x, &y, &z);
        r = (float)obj->at1d2.s32;
        break;
    case 0x200: {
        UnitPtr o = PTRTAB(k);
        GearPtr block = o->gearRec;

        x = o->posX.u32;
        y = o->posY.u32;
        z = o->posZ.u32;
        r = (float)((double)block->radius.f32 + (double)other->radius.f32 + (double)g_unitK3000);
        if ((double)obj->at1d2.s32 > (double)r)
            r = (float)obj->at1d2.s32;
        break;
    }
    case 0x100: {
        x = g_nav.points[k].pos[0];
        y = g_nav.points[k].pos[1];
        z = g_nav.points[k].pos[2];
        break;
    }
    default:
        return;
    }
    Nav_Add(target, FloatBits((float)((double)BitsFloat(x) - (double)r)), y, z);
    Nav_Add(target, x, y, FloatBits((float)((double)BitsFloat(z) - (double)r)));
    Nav_Add(target, FloatBits((float)((double)BitsFloat(x) + (double)r)), y, z);
    Nav_Add(target, x, y, FloatBits((float)((double)BitsFloat(z) + (double)r)));
    Unit_SetTargetStep(obj, 0x100);
}
