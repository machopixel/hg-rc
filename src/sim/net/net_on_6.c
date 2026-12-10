#include "../gfx/lzw_add.h"
#include "../data/units.h"
#include "../util/access.h"
#include "net_send.h"
#include "../data/menu.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "net_on_6.h"

// FUNCTION: HGSIM 0x100405e6
void __cdecl Net_OnOwner(const void *obj)
{
    UnitPtr entry;

    if (g_w34NetOver != 0)          /* 1.2 (0x1003406a): ignored once the game is over */
        return;

    if (g_playerSelf == U8(obj, 4))
        return;
    entry = PTRTAB(U8(obj, 2));
    if (entry == 0)
        return;
    if (entry->driver.u32 != 3)
        return;
    entry->owner.u32 = U8(obj, 4);
}
