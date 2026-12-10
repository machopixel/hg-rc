#include "../mission/objective_update.h"
#include "../util/access.h"
#include "../data/objectives.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "mouse_driver_3.h"

// FUNCTION: HGSIM 0x1007d8b0
int __cdecl Mouse_DriverCount(void)
{
    return 1;
}

// FUNCTION: HGSIM 0x1007dba3
int __cdecl Mouse_DriverKey(void)
{
    return 0;
}
