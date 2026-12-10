#include "gearstat_weighted.h"
#include "../misc/fns_1004.h"
#include "../hud/render_submit.h"
#include "../util/util_defs.h"
#include "../data/menu.h"
#include "../data/gear.h"
#include "../data/records10.h"
#include "gearword_field0.h"

typedef int(__cdecl *PixelFn)(uint32_t, uint32_t);


// FUNCTION: HGSIM 0x1004c5c1
int __cdecl GearStat_Weighted(int a, unsigned word)
{
    int n0 = GearWord_Field0PlusE(word);
    int n1 = GearWord_Field1PlusE((int)word);
    int n2 = GearWord_Field2PlusE((int)word);
    int n3 = GearWord_Field3Plus16((int)word);
    int n4 = GearWord_Field4Plus13((int)word);
    uint32_t sum = g_gearTypes[a].at02e;
    float f;

    sum += g_gearOptionTable.rows[n0].at018;
    sum += g_gearOptionTable.rows[n1].at018;
    sum += g_gearOptionTable.rows[n2].at018;
    sum += g_gearOptionTable.rows[n3].at018;
    sum += g_gearOptionTable.rows[n4].at018;
    f = (float)(int32_t)sum;
    f = (float)((double)f * (double)g_gearOptionTable.rows[n0].at01c);
    f = (float)((double)f * (double)g_gearOptionTable.rows[n1].at01c);
    f = (float)((double)f * (double)g_gearOptionTable.rows[n2].at01c);
    f = (float)((double)f * (double)g_gearOptionTable.rows[n3].at01c);
    return Render_Ftol((double)f * (double)g_gearOptionTable.rows[n4].at01c);
}
