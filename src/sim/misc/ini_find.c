#include "../hud/hud_draw_8.h"
#include "../hud/hud_draw_6.h"
#include "../util/access.h"
#include "../world/str_compare.h"
#include "../menu/str_c.h"
#include "../crt/crt_str.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../crt/crt_f.h"
#include "../files/crt_f.h"
#include "../crt/crt_f_2.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "ini_find.h"
#include "../util/str_trim_2.h"
static const char g_strRtB[4] = "rt";  /* rt (was 0x1013f120) */
static const char g_strRt[4] = "rt";  /* rt (was 0x1013f110) */
static const char g_strHGINIB[8] = "HG.INI";  /* HG.INI (was 0x1013f124) */
static const char g_strHGINI[8] = "HG.INI";  /* HG.INI (was 0x1013f114) */
static const char g_strEmptyI[4] = ";";  /* ; (was 0x1013f130) */
static const char g_strEmptyH[4] = " \t";  /*  \t (was 0x1013f12c) */
static const char g_strEmptyG[4] = " \t";  /*  \t (was 0x1013f11c) */

/* The file position just after the "[section]" line found last, -1 when none. */
#define SECTION_POS g_iniSectionPos

/*
 * Looks for the line "[section]" in HG.INI (blanks around the name are ignored, the case too) and keeps the file
 * position after it. Returns 0, 0x41 when HG.INI cannot be opened, 0x4a when there is no such section.
 */
// FUNCTION: HGSIM 0x100531e0
int __cdecl Ini_FindSection(const char *section)
{
    char line[0x88];
    char *p, *q;
    CrtStream *f;

    SECTION_POS = -1;
    f = Crt_FOpen((g_strHGINI), (g_strRt));
    if (f == 0)
        return 0x41;
    section = Str_TrimSpace((char *)section);
    for (;;) {
        if (Stream_ReadLine(line, 0x85, f) == 0) {
            Crt_FClose(f);
            return 0x4a;
        }
        p = line + Crt_StrSpn(line, (g_strEmptyG));
        if (*p != '[')
            continue;
        p++;
        q = Crt_StrChr(p, ']');
        if (q == 0)
            continue;
        *q = 0;
        if (Str_CompareNoCase(Str_TrimSpace(p), section) == 0)
            break;
    }
    SECTION_POS = Crt_FTell(f);
    Crt_FClose(f);
    return 0;
}

/*
 * The value of "key = value" in the section found by Ini_FindSection (the line buffer is 0x1015f3b8), with the
 * line end removed and, unless raw, cut at ';' and trimmed. When the key is missing the text at 0x1015f444 is
 * returned (0x1015f440 when there is no section or no HG.INI).
 */
// FUNCTION: HGSIM 0x10053323
char *__cdecl Ini_GetValue(const char *key, int raw)
{
    char *const line = (g_iniLine);
    char *p, *value;
    uint32_t n;
    CrtStream *f;

    if (SECTION_POS == -1)
        return (g_iniKey);
    f = Crt_FOpen((g_strHGINIB), (g_strRtB));
    if (f == 0)
        return (g_iniKey);
    Crt_FSeek(f, SECTION_POS, 0);
    key = Str_TrimSpace((char *)key);
    for (;;) {
        value = (g_iniValue);
        if (Stream_ReadLine(line, 0x85, f) == 0)
            break;
        p = line + Crt_StrSpn(line, (g_strEmptyH));
        if (*p == '[')
            break;
        value = Crt_StrChr(p, '=');
        if (value == 0)
            continue;
        *value = 0;
        value++;
        if (Str_CompareNoCase(Str_TrimSpace(p), key) == 0)
            break;
    }
    Crt_FClose(f);
    n = Str_Length(value);
    if (n > 0)
        value[n - 1] = 0;
    if (raw == 0) {
        value[Str_CSpan(value, (g_strEmptyI))] = 0;
        value = Str_TrimSpace(value);
    }
    return value;
}
