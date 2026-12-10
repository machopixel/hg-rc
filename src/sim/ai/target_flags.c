#include "../view/view.h"
#include "../data/targetrecord.h"
#include "../data/units.h"
#include "../libm/hg_math.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../hud/render_submit.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "target_flags.h"

/* Field of a structure at a byte offset. */

/* Pointers are stored as 32-bit values in the DLL's data. */

// FUNCTION: HGSIM 0x10079e3b
int32_t __cdecl Target_FlagsOf(const uint8_t *id)
{
    uint32_t index = id[0];
    uint32_t kind = (uint32_t)id[1] << 8;

    if (kind == 0x200)
        return (int32_t)(int16_t)(PTRTAB(index))->flags.u16 & 0xe;
    if (kind == 0x400)
        return (int32_t)(int16_t)TGT_AT(index)->flags.u16 & 0xe;
    return 0;
}

// FUNCTION: HGSIM 0x10079feb
int32_t __cdecl Unit_IsVehicleKind(int32_t kind)
{
    return kind == 8 || kind == 5;
}
