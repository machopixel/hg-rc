#include "mono_show.h"
#include "../data/matchstats.h"
#include "../data/units.h"
#include "../gear/model_set.h"
#include "../debug/mono_clear.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../world/bits_of.h"
#include "ai_fire.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/view9.h"
#include "../data/strings10.h"
#include "target_is_2.h"

// FUNCTION: HGSIM 0x1000ae00
int __cdecl Ai_FireTick(UnitPtr obj, uint32_t arg)
{
    int result;

    if (obj->at1f4 != 0)
        result = Ai_FireControl(obj, Float_OfBits(arg));
    else
        result = Ai_FireDecisionChecked(obj, Float_OfBits(arg));
    if (Target_IsPlayer((int)obj->partnerKey.u16) != 0 && result != 0) {
        u16a *counter = &STATS->at112;

        *counter = (uint16_t)(*counter + 1);
    }
    return result;
}

// FUNCTION: HGSIM 0x1000c7b4
int __cdecl Ai_KindClass(uint32_t value)
{
    switch (value) {
    case 0:
    case 1:
    case 9:
    case 0xc:
        return 1;
    default:
        return 0;
    }
}
