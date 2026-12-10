#include "../ai/ai_set.h"
#include "../hud/hudobj_set_3.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../data/collide.h"
#include "../data/states.h"
#include "../data/readout.h"
#include "../data/renderstate.h"
#include "../data/consts9.h"
#include "time_format_2.h"
#include "../crt/crt_f_4.h"
static const char g_textVersionFormat[20] = "%2.2d:%2.2d:%05.2f";  /* "%2.2d:%2.2d:%05.2f" (was 0x10151dc8) */
static const double g_aimK181 = 181.0;  /* (was 0x1012bc60) */

typedef double HG_MAY_ALIAS w5c_f64;

// FUNCTION: HGSIM 0x100cca20
char *__cdecl Time_FormatFrames(int n)
{
    int major = n / 0x9f150;
    int minor = (n - major * 0x9f150) / 0x2a6c;
    int rest = n - major * 0x9f150 - minor * 0x2a6c;
    double fraction = (double)rest / *((w5c_f64 *)&g_aimK181);

    Crt_SPrintf(g_textVersion, g_textVersionFormat, major, minor, fraction);
    return g_textVersion;
}
