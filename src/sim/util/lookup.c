#include "util.h"
#include "../data/orders.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "access.h"
#include "../data/groups.h"
#include "../data/weapons.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x10011b9e
const char *__cdecl Pairs_Find(short key, const void *pairs, short count)
{
    short i;

    for (i = 0; i < count; i++) {   /* 8-byte entries on 32-bit: the text, then the code (+4) */
        if ((uint32_t)((const OrderName *)pairs)[i].code == (uint32_t)(int)key)
            return ((const OrderName *)pairs)[i].text;
    }
    return 0;
}
