#include "lang_read.h"
#include "../data/crtstream.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../world/str_compare.h"
#include "../misc/math_abs.h"
#include "../crt/crt_str.h"
#include "crt_str.h"
#include "../crt/crt_c.h"
#include "crt_f.h"
#include "../data/crt9.h"
#include "../data/strings10.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/math_abs.h"
#include "../crt/str_compare.h"
static const char g_strSimFile[12] = "sim file =";  /* sim file = (was 0x10144250) */
static const char g_strR[4] = "r";  /* r (was 0x10144234) */
static const char g_strLangIni[12] = "lang.ini";  /* lang.ini (was 0x10144238) */
static const char g_strEmptyK[4] = "\t\r\n";  /* \t\r\n (was 0x1014425c) */
static const char g_strEmptyJ[4] = "\t\r\n";  /* \t\r\n (was 0x1014424c) */
static const char g_strDll[8] = "dll =";  /* dll = (was 0x10144244) */


/* Class 0x103 (the CRT's letter class: upper, lower or 0x100) of a character, read as signed like the
   original. A digit is not a letter: the skip below walks past a value with no letter, even past the line's
   end, like the original. */
static int IsLetter(char c)
{
    if (g_crtMbCurMax > 1)
        return Crt_IsCType((int)(int8_t)c, 0x103);
    return U16(((const uint8_t *)g_crtCtypeAt[0]), (int)(uint8_t)c * 2) & 0x103; /* unsigned index: 1.2 used the signed character */
}

/* The first letter after the '=' of the line's first token (the original reads through a 0 result of
   Crt_StrChr, like the C does). */
static char *Value(char *line, const char *delims)
{
    char *p = Str_NextToken_100fd560(line, delims);

    p = Crt_StrChr(p, '=');
    while (IsLetter(*p) == 0)
        p++;
    return p;
}

// FUNCTION: HGSIM 0x1005f4e0
void __cdecl Lang_ReadIni(char *dll, char *simFile)
{
    CrtStream *file = Crt_FOpen((g_strLangIni), (g_strR));
    char line[0x100];
    char *p;

    if (file == 0)
        return;
    Mem_Fill(line, 0, sizeof(line));       /* once: a shorter line keeps the tail of the previous one after its 0 */
    for (;;) {
        if (Stream_ReadLine(line, 0x100, file) == 0)
            break;
        if (Crt_StrStr(line, (g_strDll)) != 0) {
            p = Value(line, (g_strEmptyJ));
            if (p != 0)
                Str_Copy(dll, p);
        } else if (Crt_StrStr(line, (g_strSimFile)) != 0) {
            p = Value(line, (g_strEmptyK));
            if (p != 0)
                Str_Copy(simFile, p);
        }
    }
    Crt_FClose(file);
}
