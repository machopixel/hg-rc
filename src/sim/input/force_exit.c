#include "../gear/heap_alloc.h"
#include "../util/access.h"
#include "../../platform/force.h"
#include "../../platform/plat.h"
#include "../data/pack.h"
#include "../data/state9.h"
#include "../data/strings10.h"
#include "force_exit.h"
static const char g_strUnableToExitFromSWForceSystem[36] = "Unable to Exit from SWForce system!";  /* Unable to Exit from SWForce system! (was 0x1013b02c) */

// FUNCTION: HGSIM 0x10045e19
int __cdecl Force_ExitSystem(void)
{
    int result;

    if (g_forceFeedback == 0)
        return 0;
    if (!Force_Present())          /* FFORCE.DLL's three functions are force.h's now */
        return (int)0x8004050f;
    result = Force_Exit();
    if (result < 0)
        Plat_DebugText((const char *)g_strUnableToExitFromSWForceSystem);     /* "Unable to Exit from SWForce system!" */
    return result;
}
