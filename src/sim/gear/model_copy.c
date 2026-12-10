#include "../misc/group_for.h"
#include "../data/menus.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../data/sim9.h"
#include "model_copy.h"

// FUNCTION: HGSIM 0x10010124
void __cdecl Model_CopyTag(const Menu *src, MenuOption *dst)
{
    if (src == 0 || dst == 0)
        return;
    dst->arg = src->word08;
}
