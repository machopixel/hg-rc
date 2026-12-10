#include "radio_expire.h"
#include "../data/units.h"
#include "../weapon/cache_use.h"
#include "debug_file.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../debug/unit_handle.h"
#include "../data/hud.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/crt_f_4.h"
#include "../debug/debug_file.h"
static const char g_strFmt6ldFmt2dMechFmt2dHasAttackedMechFmt2d[44] = "%6ld : %2d Mech %2d has attacked mech %2d\n";  /* %6ld : %2d Mech %2d has attacked mech %2d\n (was 0x10131364) */

// FUNCTION: HGSIM 0x10015afd
void __cdecl Unit_SetFlagsNamed(int index, uint32_t flags)
{
    char text[0x54];
    UnitPtr rec;

    if ((uint32_t)index != g_playerSelf) {
        if (g_netRole == 0)
            return;
        if (UNIT(index)->driver.u32 == 3 && UNIT(index)->owner.u32 == g_playerSelf)
            return;
    }
    rec = PTRTAB(index);
    if ((uint32_t)rec->orderKey.u16 != (flags | 0x200u) || rec->orderState.s16 != 3) {
        Crt_SPrintf(text, (g_strFmt6ldFmt2dMechFmt2dHasAttackedMechFmt2d), g_simTime, rec->group.u32, index, flags);
        Debug_FileText(text);
    }
    rec->partnerKey.u16 = (uint16_t)(flags | 0x200u);
    rec->orderState.s16 = 3;
}
