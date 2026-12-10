#include <string.h>
#include "crt_get_2.h"
#include "crt_double.h"
#include "crt_control.h"
#include "crt_cp.h"
#include "crt_str_2.h"
#include "../files/crt_str.h"
#include "crt_c.h"
#include "../util/access.h"
#include "crt_ch.h"
#include "fmt_double.h"
#include "../data/crt.h"
#include "../data/crt9.h"



/* Sets flag in the lead-byte table (g_crtMbType + 1) for every byte of the 0-ended (first, last) pairs. */
static void flag_ranges(const uint8_t *pairs, const uint8_t *tableFlag, uint8_t fixedFlag)
{
    for (; pairs[0] != 0 && pairs[1] != 0; pairs += 2) {
        uint32_t k;

        for (k = pairs[0]; k <= pairs[1]; k++)
            (g_crtMbType + 1)[k] |= tableFlag != 0 ? *tableFlag : fixedFlag;
    }
}

// FUNCTION: HGSIM 0x10107d30
int32_t __cdecl Crt_SetMbcp(uint32_t cp)
{
    uint32_t c = Crt_GetSystemCp(cp);
    uint32_t i;
    uint32_t info[5];           /* CPINFO: MaxCharSize, DefaultChar[2], LeadByte[12] at +6 */
    uint32_t j;

    if (c == g_crtMbCodePage)
        return 0;
    if (c == 0) {
        Crt_SetSbcs();
        return 0;
    }
    for (i = 0; i < CRT_CODE_PAGES; i++)
        if (g_crtCodePages[i].codePage == c)
            goto known;
    /* A page that is not one of the table's (the multibyte East Asian ones) is taken as a single-byte page; the
       original asked GetCPInfo (and answered -1, or the empty table for a system page, when that failed). The
       game's page is always 1252 (Crt_GetSystemCp), a single-byte one. */
    info[0] = 1;
    memset(g_crtMbType, 0, 0x101);
    if (info[0] > 1) {
        uint32_t k;

        if (U8(info, 6) != 0)
            flag_ranges(BYTES(info) + 6, 0, 4);
        for (k = 1; k < 0xff; k++)
            (g_crtMbType + 1)[k] |= 8;
        g_crtMbCodePage = c;
        g_crtMbLocale = Crt_CpToLcid(c);
    } else {
        g_crtMbCodePage = 0;
        g_crtMbLocale = 0;
    }
    g_crtMbCaseInfo[0] = 0;
    g_crtMbCaseInfo[1] = 0;
    g_crtMbCaseInfo[2] = 0;
    return 0;
known:
    memset(g_crtMbType, 0, 0x101);
    for (j = 0; j < 4; j++) {
        const uint8_t *pairs = g_crtCodePages[i].ranges[j];

        if (pairs[0] != 0)
            flag_ranges(pairs, &g_crtCtypeFlags[j], 0);
    }
    g_crtMbCodePage = c;
    g_crtMbLocale = Crt_CpToLcid(c);
    g_crtMbCaseInfo[0] = g_crtCodePages[i].caseInfo[0];
    g_crtMbCaseInfo[1] = g_crtCodePages[i].caseInfo[1];
    g_crtMbCaseInfo[2] = g_crtCodePages[i].caseInfo[2];
    return 0;
}

// FUNCTION: HGSIM 0x10108010
int32_t __cdecl Crt_InitMbcTable(void)
{
    return Crt_SetMbcp(0xfffffffdu);
}

/* The "C" locale only (the locale path through LCMapString, 0x101053c0, is gone: no locale is ever set). */
// FUNCTION: HGSIM 0x1010d180
char *__cdecl Crt_StrUpper(char *s)
{
    char *p;

    for (p = s; *p != 0; p++)
        if (*p >= 'a' && *p <= 'z')
            *p -= 0x20;
    return s;
}
