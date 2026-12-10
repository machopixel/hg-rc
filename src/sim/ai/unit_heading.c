#include "image_load.h"
#include "../data/aiprofile.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "ai_defs.h"
#include "../hud/render_submit.h"
#include "weapon_select.h"
#include "../data/readout.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "../weapon/weapon_select.h"

// FUNCTION: HGSIM 0x1001139e
void __cdecl Ai_SetupStance(UnitPtr obj)
{
    const AiProfile *rec;

    switch (obj->at1b8) {
    case 0:
        obj->at1dc = 0;
        obj->at1ec = 0;
        obj->at1e0 = 0x21;
        break;
    case 1:
        obj->at1dc = 0;
        obj->at1ec = 2;
        obj->at1e0 = 0x21;
        break;
    case 2:
        obj->at1dc = 0;
        obj->at1ec = 2;
        obj->at1e0 = 0x64;
        break;
    default:
        break;
    }
    rec = &g_actionRecordsAt[(int32_t)(int8_t)obj->at1b9];
    obj->at27c = obj->kind.s32 != 1 ? 0 : AIPROF(rec)->orders;
    obj->at278.u32 = AIPROF(rec)->at04;
    obj->at1c2.u32 = (uint32_t)AIPROF(rec)->at08;
    obj->at1e4 = Render_Ftol((double)AIPROF(rec)->percent / 100.0 * 65.0);
    obj->at1e8.u32 = AIPROF(rec)->at10;
    obj->at1f0.u32 = AIPROF(rec)->at14;
    obj->at1f4 = AIPROF(rec)->at18;
    if (obj->at1c2.s32 != 0)
        Weapon_SelectGroup(obj->gearRec, 0);
}

// FUNCTION: HGSIM 0x10014061
float __cdecl Unit_KeyRange(int16_t key)
{
    int group = key & 0xf00;
    float v;

    if (group == 0x100)
        v = BitsToFloat(*(uint32_t *)&g_nav.points[key & 0xff].radius);
    else if (group == 0x200)
        v = 100.0f;
    else if (group == 0x400)
        v = 10000.0f;
    else
        v = 100.0f;
    if (!(v >= 100.0f))
        v = 100.0f;
    return v;
}

// FUNCTION: HGSIM 0x10015266
float __cdecl Unit_HeadingError(UnitPtr obj)
{
    float x;

    if (obj->number.s32 == ((s32a)g_playerSelf) && obj->gearRec->turretMode.s32 != 0)
        x = (float)((double)obj->at110.f32 - (double)obj->heading.f32);
    else
        x = (float)((double)obj->at0e8.f32 - (double)obj->heading.f32);
    if (x > 180.0f)
        x = (float)((double)x - 360.0);
    else if (!(x >= -180.0f))
        x = (float)((double)x + 360.0);
    return x;
}
