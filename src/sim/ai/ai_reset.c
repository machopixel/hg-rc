#include "../files/cache_compare.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/records10.h"
#include "ai_reset.h"
#include "../crt/str_compare.h"

/* Sets or clears bit `bit` of the dword at obj+0x26c. */
static void SetFlag(UnitPtr obj, int bit, int on)
{
    obj->at26c = (obj->at26c & ~(1u << bit)) | ((uint32_t)(on != 0) << bit);
}

// FUNCTION: HGSIM 0x100bea42
void __cdecl Ai_Reset(UnitPtr obj)
{
    obj->aiOrder.u16 = 0xffff;
    obj->at1fa.u16 = 0xffff;
    obj->aiNext.u32 = 0xFFFFFFFFu;
    obj->at24a = 0;
    obj->at25e.u16 = 0;
    obj->at260.u32 = 0x3f800000;
    obj->at25a.u32 = 0;
    Mem_Fill(obj->at270, 0, 8);

    if (obj->byte1b7 < 1)
        obj->byte1b7 = 1;
    if (obj->byte1b7 > 6)
        obj->byte1b7 = 6;

    SetFlag(obj, 0, obj->byte1b7 <= 3);
    SetFlag(obj, 1, obj->byte1b7 <= 3);
    SetFlag(obj, 2, obj->byte1b7 <= 2);
    SetFlag(obj, 3, obj->kind.u32 == 1 && obj->byte1b7 <= 5);
    SetFlag(obj, 4, obj->byte1b7 <= 4);
    SetFlag(obj, 5, obj->kind.u32 == 1 && obj->byte1b7 <= 1);
    SetFlag(obj, 6, obj->byte1b7 <= 5);

    if (obj->kind.u32 == 1 && ((obj->at26c >> 3) & 1) == 0)
        obj->gearRec->at534.u32 = 0;
    if (obj->at27c == 0) {
        obj->at27c = &g_kindPairs[obj->kind.u32];
        if (obj->gearRec->at538 == 1)
            obj->at27c = &g_objectKindDefault;
    }
    if (obj->at278.u32 == 0)
        obj->at278.u32 = 0x3a98;
    obj->coverEntry.u32 = 0xFFFFFFFFu;
}
