#include "../gear/gearstat_sum3.h"
#include "../data/units.h"
#include "../data/netgame.h"
#include "../data/records9.h"
#include "../ai/target_flags.h"
#include "net_object.h"
#include "net_unit.h"


// FUNCTION: HGSIM 0x10042908
int __cdecl Net_UnitIsLocal(const unsigned char *id)
{
    uint32_t index = id[0];
    uint32_t kind = (uint32_t)(uint16_t)((uint32_t)id[1] << 8);
    UnitPtr obj;

    if (kind == 0x200 && ((int32_t)g_netActive) != 0) {
        int slot = Net_PlayerOfObject(index);
        uint16_t *keys = g_netGame->keys;

        if (keys[slot] != 0xFA01) {
            obj = PTRTAB(index);
            if (obj->at160 != 0)
                return 1;
            if (Target_FlagsOf(id) == 0)
                return 0;
            if (*obj->at168 > 0)
                return 0;
            return obj->at164 == 0;
        }
    }
    return 1;
}
