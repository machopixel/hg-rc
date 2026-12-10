#include "hud_draw.h"
#include "../data/crtstream.h"
#include "../util/access.h"
#include "crt_f.h"
#include "crt_str.h"
#include "../crt/crt_f.h"
#include "../world/str_compare.h"
#include "../crt/crt_c.h"
#include "../data/lang.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
static const char g_nameLangIni[12] = "lang.ini";  /* "lang.ini" (was 0x10150e88) */
static const char g_modeReadIni[4] = "r";  /* "r" (was 0x10150e84) */
static const char g_keyLanguage[12] = "language =";  /* "language =" (was 0x10150e94) */

/* The C library of the DLL: fopen, fgets, fclose, strstr, strlen, toupper. */

// FUNCTION: HGSIM 0x100b9dde
int __cdecl Lang_ReadLanguageIni(void)
{
    char line[0x100];
    const char *p;
    CrtStream *fp = Crt_FOpen(g_nameLangIni, g_modeReadIni);

    if (fp == 0)
        return 0x58;
    line[0] = 0;    /* start value: an empty line when fgets reads nothing */
    p = line;       /* start value: the line's start when it has no "language =" */
    Stream_ReadLine(line, 0x100, fp);
    Crt_FClose(fp);
    if (Crt_StrStr(line, g_keyLanguage) != 0) {
        for (p = line + Str_Length(line) - 1; *p == '\n' || *p == ' '; p--)
            ;
    }
    return Crt_ToUpper((int)(signed char)*p);
}