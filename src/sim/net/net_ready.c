#include "../debug/mono_clear.h"   /* g_monoScreen */
#include "../../platform/plat.h"
#include <stdarg.h>
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../files/camera_mode.h"
#include "../crt/crt_c.h"
#include "../view/camera_mode.h"
#include "../crt/crt_f_2.h"
#include "../data/netgame.h"
#include "../data/strings9.h"
#include "../data/records9.h"
#include "net_on_8.h"
#include "net_ready.h"

// FUNCTION: HGSIM 0x1003e26a
int __cdecl Net_Ready(void)
{
    if (g_netGameGiven == 0)
        return 1;
    return Net_JoinSession() != 0;
}
