#include "../hud/hud_draw_8.h"
#include "../data/design.h"
#include "../data/crtstream.h"
#include "../ai/debug_file.h"
#include "../util/access.h"
#include "../hud/ai_choose.h"
#include "../world/str_compare.h"
#include "../crt/crt_str.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../files/crt_f.h"
#include "../crt/crt_f_2.h"
#include "light_shade.h"
#include "../world/cache_release.h"
#include "../hud/cache_load.h"
#include "../data/pool.h"
#include "../data/strings9.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "../debug/debug_file.h"
#include "../files/cache_load.h"
#include "../files/cache_release.h"
#include "../files/lang_key.h"
#include "gear_load.h"
static const char g_strGDFC[4] = "GDF";  /* GDF (was 0x1014407c) */
static const char g_strGDFB[4] = "GDF";  /* GDF (was 0x10144078) */
static const char g_logStrWt[4] = "wt";  /* wt (was 0x101442f4) */
static const char g_logStrHgLog[8] = "hg.log";  /* hg.log (was 0x101442f8) */
static const char g_logStrHGEXEFmtSFmtS[16] = "HG.EXE %s  %s \n";  /* HG.EXE %s  %s \n (was 0x10144320) */
static const char g_logStrEndOfHGFmtS[16] = "\nend of HG  %s\n";  /* \nend of HG  %s\n (was 0x10144330) */
static const char g_logStrDate19950625154738[32] = "$Date: 1995/06/25 15:47:38 $";  /* $Date: 1995/06/25 15:47:38 $ (was 0x10144300) */

/* Loads the GDF resource `name` (any extension cut off) with 0x10059a34; returns its result or 0. */
// FUNCTION: HGSIM 0x100599a0
struct DesignRecord *__cdecl Gear_LoadDesign(const char *name)
{
    char buf[0x14];
    uint32_t size;
    struct DesignRecord *result = 0;
    char *dot;
    void *data;

    Str_Copy(buf, name);
    dot = Crt_StrChr(buf, '.');
    if (dot != 0)
        *dot = 0;
    data = Cache_Load(buf, (g_strGDF), &size);
    if (data != 0) {
        result = Model_Rebuild((const uint8_t *)(data), size);
        Name_Release((const uint32_t *)buf, (g_strGDFB));
        Cache_Release((char *)(buf), (char *)((g_strGDFC)));
    }
    return result;
}

#define LOG_FILE g_logFile

/* Opens hg.log (kept at 0x101668f8) and writes the start line with the date. Returns 1, or 0 when it fails. */
// FUNCTION: HGSIM 0x1005f8d0
int __cdecl Log_Open(void)
{
    char text[0x50];
    uint32_t now;
    CrtStream *f;

    f = Crt_FOpen((g_logStrHgLog), (g_logStrWt));
    if (f == 0)
        return 0;
    LOG_FILE = f;
    now = Crt_Time((int32_t *)(0));
    Crt_SPrintf(text, (g_logStrHGEXEFmtSFmtS), (g_logStrDate19950625154738), Crt_CTime(&now));
    Debug_FileText(text);
    return 1;
}

/* Writes the end line with the date to hg.log and closes it. Returns 1, or 0 when it is not open. */
// FUNCTION: HGSIM 0x1005f949
int __cdecl Log_Close(void)
{
    char text[0x50];
    uint32_t now;

    if (LOG_FILE == 0)
        return 0;
    now = Crt_Time((int32_t *)(0));
    Crt_SPrintf(text, (g_logStrEndOfHGFmtS), Crt_CTime(&now));
    Debug_FileText(text);
    Crt_FClose((CrtStream *)LOG_FILE);
    return 1;
}
