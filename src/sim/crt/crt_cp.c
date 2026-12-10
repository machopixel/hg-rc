#include "crt_cp.h"
#include "../util/access.h"
#include "../data/crt.h"
#include "../data/records10.h"
#include "../data/strings10.h"

// FUNCTION: HGSIM 0x101071a0
char *__cdecl Text_PutTwoDigits(char *dst, int n)
{
    dst[0] = (char)(n / 10 + '0');
    dst[1] = (char)(n % 10 + '0');
    return dst + 2;
}

// FUNCTION: HGSIM 0x101070b0
char *__cdecl Time_FormatTm(const int32_t *tm)
{
    const uint8_t *weekday = (const uint8_t *)g_strSunMonTueWedThuFriSat + (uint32_t)S32(tm, 0x18) * 3u;
    const uint8_t *month = (const uint8_t *)g_strJanFebMarAprMayJunJulAugSepOctNovDec + (uint32_t)S32(tm, 0x10) * 3u;
    char *p;

    g_crtTimeText[3] = 0x20;
    g_crtTimeText[7] = 0x20;
    U16(g_crtTimeText + 4, 0) = U16(month, 0);
    U16(g_crtTimeText, 0) = U16(weekday, 0);
    U8(g_crtTimeText + 6, 0) = U8(month, 2);
    U8(g_crtTimeText + 2, 0) = U8(weekday, 2);
    p = Text_PutTwoDigits(g_crtTimeText + 8, S32(tm, 0xc));
    *p++ = ' ';
    p = Text_PutTwoDigits(p, S32(tm, 8));
    *p++ = ':';
    p = Text_PutTwoDigits(p, S32(tm, 4));
    *p++ = ':';
    p = Text_PutTwoDigits(p, S32(tm, 0));
    *p++ = ' ';
    p = Text_PutTwoDigits(p, S32(tm, 0x14) / 100 + 19);
    p = Text_PutTwoDigits(p, S32(tm, 0x14) % 100);
    p[0] = '\n';
    p[1] = 0;
    return g_crtTimeText;
}

// FUNCTION: HGSIM 0x10107f70
uint32_t __cdecl Crt_CpToLcid(uint32_t codePage)
{
    switch (codePage) {
    case 932:
        return 0x411;
    case 936:
        return 0x804;
    case 949:
        return 0x412;
    case 950:
        return 0x404;
    default:
        return 0;
    }
}
