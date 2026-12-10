#include "gearstat_ratio.h"
#include "../misc/fns_1004.h"
#include "../ai/ai_defs.h"
#include "../hud/render_submit.h"
#include "../world/str_compare.h"
#include "../files/cache_compare.h"
#include "../files/array_binary.h"
#include "../fx/palette_load.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../data/texts.h"
#include "../data/gear.h"
#include "../data/tables9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "gearword_field0.h"

/* Live brightness (a deliberate addition): set by Sim_Begin (src/launcher/simrun.c). */
int g_simLiveBrightness;

// FUNCTION: HGSIM 0x1004bc65
float __cdecl GearStat_RatioFactor(int a, int b)
{
    double q = (double)a / (double)b;
    float r = (float)q;

    if (q > (double)1.26f)
        return 0.25f;
    if ((double)r > 1.2)
        return 0.5f;
    if ((double)r > 1.15)
        return 0.6f;
    if ((double)r > 1.1)
        return 0.75f;
    return 1.0f;
}

// FUNCTION: HGSIM 0x1004bec6
int __cdecl GearStat_RatioLevel(int a, int b)
{
    float r = (float)((double)a / (double)b);

    if (a == b)
        return -3;
    if ((double)r >= 0.75)
        return -2;
    if ((double)r >= 0.5)
        return -1;
    return 0;
}


// FUNCTION: HGSIM 0x1004bfbd
int __cdecl GearStat_SumOptions18(int index, int word)
{
    const GearOption *e1 = &g_gearOptionTable.rows[GearWord_Field0Plus6((unsigned)word)];
    const GearOption *e2 = &g_gearOptionTable.rows[GearWord_Field1Plus9(word)];
    const GearOption *e3 = &g_gearOptionTable.rows[GearWord_Field2PlusB(word)];
    uint32_t sum = g_gearTypes[index].at02e + e1->at018 + e2->at018
                   + e3->at018;
    float f = (float)(int32_t)sum;
    float f1, f2;

    f1 = (float)((double)f * (double)e1->at01c);
    f2 = (float)((double)f1 * (double)e2->at01c);
    return Render_Ftol((double)f2 * (double)e3->at01c);
}

// FUNCTION: HGSIM 0x1004c0e5
int __cdecl GearStat_SumOptions24(int index, int word, int ratio)
{
    uint32_t sum = g_gearTypes[index].at036
                   + g_gearOptionTable.rows[GearWord_Field0Plus6((unsigned)word)].at024
                   + g_gearOptionTable.rows[GearWord_Field1Plus9(word)].at024
                   + g_gearOptionTable.rows[GearWord_Field2PlusB(word)].at024;

    return (int)((uint32_t)GearStat_RatioLevel(ratio, (int32_t)g_gearTypes[index].at02a) + sum);
}
