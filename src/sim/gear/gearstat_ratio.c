#include "../net/net_send.h"
#include "../hud/render_submit.h"
#include "../util/access.h"
#include "../util/x87_less.h"
#include "../data/netconst.h"
#include "../data/sim9.h"
#include "../data/consts10.h"
#include "gearstat_ratio.h"
static const double g_calcKThreeQuarters = 0.75;  /* (was 0x10126f00) */
static const double g_calcKOneB = 1.0;  /* (was 0x10126ef0) */
static const float g_calcKOne = 1.0f;  /* (was 0x10126ee8) */
static const float g_calcK1Point26 = 1.25999999f;  /* (was 0x10126ec0) */
static const double g_calcK1Point2 = 1.2;  /* (was 0x10126ec8) */
static const double g_calcK1Point15 = 1.15;  /* (was 0x10126ed0) */
static const double g_calcK1Point1 = 1.1;  /* (was 0x10126ed8) */
static const double g_calcK1Point05 = 1.05;  /* (was 0x10126ee0) */
static const double g_calcK0Point9 = 0.9;  /* (was 0x10126ef8) */

/*
 * The original divides the two integers on the x87 stack: the quotient is stored as a float, but the
 * comparisons that follow `fst` use the unrounded double that is still on the stack.
 */
// FUNCTION: HGSIM 0x1004bce5
void __cdecl GearStat_StepRatio(int32_t *p, int a, int b, int c, int d)
{
    int32_t adjust = 0;
    int atTop = 0;
    double q;
    float r = (float)((double)c / (double)d);

    if ((double)r > (double)g_calcK1Point26)
        atTop = 1;
    else if ((double)r > g_calcK1Point2)
        adjust = -5;
    else if ((double)r > g_calcK1Point15)
        adjust = -5;
    else if ((double)r > g_calcK1Point1)
        adjust = -3;
    else if ((double)r > g_calcK1Point05)
        adjust = -2;
    else if ((double)r > (double)g_calcKOne)
        adjust = -1;

    q = (double)a / (double)b;
    r = (float)q;
    if (X87_EqualOrUnordered(q, g_calcKOneB))
        adjust = (int32_t)((uint32_t)adjust - 3u);
    else if (!X87_LessOrUnordered((double)r, g_calcK0Point9))
        adjust = (int32_t)((uint32_t)adjust - 2u);
    else if (!X87_LessOrUnordered((double)r, g_calcKThreeQuarters))
        adjust = (int32_t)((uint32_t)adjust - 1u);

    if (atTop != 0)
        p[0] = 1;
    else
        p[0] = (int32_t)((uint32_t)p[0] + (uint32_t)adjust);
}

// FUNCTION: HGSIM 0x1004be11
int __cdecl GearStat_RatioStep(int a, int b)
{
    double q = (double)a / (double)b;
    float r = (float)q;

    if (q > (double)g_calcK1Point26)
        return -8;
    if ((double)r > g_calcK1Point2)
        return -6;
    if ((double)r > g_calcK1Point15)
        return -5;
    if ((double)r > g_calcK1Point1)
        return -4;
    if ((double)r > g_calcK1Point05)
        return -3;
    if ((double)r > (double)g_calcKOne)
        return -2;
    return 0;
}
