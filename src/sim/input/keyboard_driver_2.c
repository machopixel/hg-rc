#include "../hud/hud_layout.h"
#include "../hud/fns.h"
#include "../view/view.h"
#include "../util/access.h"
#include "../data/renderstate.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "keyboard_driver_2.h"

// FUNCTION: HGSIM 0x10057900
int __cdecl Keyboard_DriverCount(void)
{
    return 1;
}
