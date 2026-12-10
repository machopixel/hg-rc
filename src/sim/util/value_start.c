#include "../net/net_send.h"
#include "../hud/render_submit.h"
#include "access.h"
#include "x87_less.h"
#include "../data/netconst.h"
#include "../data/sim9.h"
#include "../data/consts10.h"
#include "value_start.h"

// FUNCTION: HGSIM 0x10047aa0
int __cdecl Value_StartTimed(int32_t *p, int a, int b, double d)
{
    p[1] = a;
    p[2] = b;
    p[3] = Render_Ftol(d * g_net181C);
    p[0] = (int32_t)g_simTime;
    return p[3] > 0;
}
