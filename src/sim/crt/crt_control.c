#include "crt_control.h"
#include "../util/access.h"
#include <string.h>
#include "../data/crt.h"
#include "../data/crt9.h"

// FUNCTION: HGSIM 0x10100390
void __cdecl Crt_SRand(uint32_t value)
{
    g_crtRandSeed = value;
}

// FUNCTION: HGSIM 0x10107fd0
int __cdecl Crt_SetSbcs(void)
{
    memset(g_crtMbType, 0, 0x101);
    g_crtMbCodePage = 0;
    g_crtMbLocale = 0;
    g_crtMbCaseInfo[0] = 0;
    g_crtMbCaseInfo[1] = 0;
    g_crtMbCaseInfo[2] = 0;
    return 0;
}
