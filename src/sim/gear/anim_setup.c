#include "../data/units.h"
#include "../data/gearblock.h"
#include "../world/str_compare.h"
#include "../crt/crt_str.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../crt/crt_f_2.h"
#include "../gfx/resource_load.h"
#include "../hud/gfx_draw_2.h"
#include "../data/files.h"
#include "../data/menu.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/str_compare.h"
#include "anim_set.h"
#include "anim_setup.h"
static const char g_strNONFOOT[8] = "NONFOOT";  /* NONFOOT (was 0x1013bab0) */

// FUNCTION: HGSIM 0x1004f0d6
void __cdecl Anim_SetupNonFoot(UnitPtr obj)
{
    uint32_t flags;

    if (obj->number.u32 != g_playerSelf)
        Str_Copy((char *)UADDR(obj, at098), (g_strNONFOOT));
    obj->at094.u32 = 0;
    obj->animFlags.u32 = obj->gearRec->animKind;
    flags = Anim_SetKindFlags(obj);
    obj->at08c = obj->at08c | flags;
}
