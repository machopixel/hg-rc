#include "../view/view.h"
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
#include "gear_control.h"
#include "../data/gearalloc.h"

// FUNCTION: HGSIM 0x10072ff2
int32_t __cdecl Gear_ControlSize(void)
{
    return (int32_t)sizeof(GearAlloc);   /* 1.2: 0xc51 + 0x940 + 0x3fc + 0x510 */
}
