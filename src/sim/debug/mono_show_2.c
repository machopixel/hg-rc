#include "../sound/mono_show.h"
#include "../data/screenmode.h"
#include "../sound/mono_clear.h"
#include "../gear/sound_pan.h"
#include "../ai/mono_show.h"
#include "debug_slot.h"
#include "../ai/cache_clear.h"
#include "../ai/ai_pick.h"
#include "../ai/ai_target.h"
#include "../fx/shot_unwatch.h"
#include "mono_clear.h"
#include "../net/hud_save.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../mission/mercs_load.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "../data/strings9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../crt/crt_f_4.h"
#include "debug_draw.h"
#include "mono_count.h"
#include "mono_page.h"
#include "mono_show.h"
#include "mono_show_2.h"
#include "mono_show_4.h"
#include "../files/cache_clear.h"
#include "../hud/hud_save.h"
#include "../menu/mercs_load.h"
static const char g_monoFormatTitle[32] = "WarThink / Heavy Gear %s %ld";  /* "WarThink / Heavy Gear %s %ld" (was 0x1012de8c) */
static const char g_monoFormatResolution[24] = "%s  Res:%dx%d  Mem:%ld";  /* "%s  Res:%dx%d  Mem:%ld" (was 0x1012de74) */
static const char g_monoFormatMem[8] = "%8.8ld";  /* "%8.8ld" (was 0x1012de58) */
static const char g_monoTextMem[8] = "Mem ";  /* "Mem " (was 0x1012de50) */
static const char g_monoFormatFrameStats[32] = "F:%ld.%ld P:%ld T:%ld V:%ld\n";  /* "F:%ld.%ld P:%ld T:%ld V:%ld\n" (was 0x1012dcc8) */
static const char g_monoFormatFrameRate[24] = "Framerate %2.2ld.%1.1ld";  /* "Framerate %2.2ld.%1.1ld" (was 0x1012dcb0) */
static const char g_monoFmtTxyzFmt07fFmt07fFmt07fRxyzFmt07fFmt07fFm[44] = "txyz: %07f %07f %07f\nrxyz: %07f %07f %07f ";  /* txyz: %07f %07f %07f\nrxyz: %07f %07f %07f  (was 0x1012ddd8) */
static const char g_monoFmtTxyzFmt044fFmt044fFmt044f[28] = "txyz: %04.4f %04.4f %04.4f";  /* txyz: %04.4f %04.4f %04.4f (was 0x1012dda0) */
static const char g_monoFmtRxyzFmt044fFmt044fFmt044f[28] = "rxyz:  %04.4f %04.4f %04.4f";  /* rxyz:  %04.4f %04.4f %04.4f (was 0x1012ddbc) */

// FUNCTION: HGSIM 0x10007890
void __cdecl Mono_Dispatch(void)
{
    if (g_mono.showWordTable != 0)
        Debug_DrawPaletteLines();
    if (g_mono.spinnerOn != 0)
        Mono_TickSpinner();
    if (g_mono.showFrameRate != 0)
        Mono_ShowFrameRate();
    else if (g_mono.clearFrameRate != 0)
        Mono_ShowBlankLine();
    if (g_mono.showCounts != 0)
        Mono_CountObjects();
    else if (g_mono.countsSummary != 0)
        Mono_ShowBlankWide();
    if (g_mono.showPosition != 0)
        Mono_ShowPosition((const float *)g_camera);
    else if (g_mono.clearPosition != 0)
        Mono_ShowStatusLines();
    if (g_mono.showMemory != 0)
        Mono_ShowMemory();
    else if (g_mono.clearMemory != 0)
        Mono_ShowStatusShort();
    if (g_mono.showCacheItems != 0)
        Cache_ShowItemCount();
    else if (g_monoClearCacheItems != 0)
        Cache_ClearItemCount();
    if (g_mono.tickIn != 0)
        g_mono.tickOut = 1;
    if (g_mono.tickOn != 0 && ((s32a)g_simTime) > ((int32_t)g_mono.tickNext)) {
        g_mono.tickNext = g_simTime + 0xb5;
        /* the original also pushes [0x1014cf8c], which Mono_PageNone does not read */
        Mono_PageNone();
    }
}

// FUNCTION: HGSIM 0x10007ae3
void __cdecl Mono_ShowFrameRate(void)
{
    char text[0x100];

    if (g_mono.countFrames == 0)
        return;
    g_mono.frameCount += 1;
    g_mono.frameTicks += g_frameTime;
    if (((int32_t)g_mono.frameCount) >= 10) {
        if (((int32_t)g_mono.frameTicks) > 0) {
            int32_t rate = (int32_t)(g_mono.frameCount * 0x712u) / ((int32_t)g_mono.frameTicks);

            g_mono.frameRateWhole = (uint32_t)(int32_t)(rate / 10);
            g_mono.frameRateFrac = (uint32_t)(int32_t)((int32_t)((uint32_t)rate - g_mono.frameRateWhole * 10u));
            Crt_SPrintf(text, g_monoFormatFrameRate, g_mono.frameRateWhole, g_mono.frameRateFrac);
            if (g_monoEnabled != 0)
                Mono_PutText(text, 0x2f, 0, 0x78);
        }
        g_mono.frameCount = 0;
        g_mono.frameTicks = 0;
    }
    if (g_mono.countFrames != 0 && ((int32_t)g_mono.frameRateWhole) > 0) {
        Crt_SPrintf(text, g_monoFormatFrameStats, g_mono.frameRateWhole, g_mono.frameRateFrac, g_monoObjectCount,
                         g_triangleCount, g_vertexProjCount);
        Text_DrawBox((char *)(g_monoBackgroundA), (char *)(g_statusText), text, (uint32_t)g_mono.frameRateAt[0], (uint32_t)g_mono.frameRateAt[1]);
    }
    g_mono.clearFrameRate = 1;
}

// FUNCTION: HGSIM 0x10007fba
void __cdecl Mono_ShowPosition(const float *pos)
{
    char text[0x84];

    if (g_mono.positionOn == 0 && g_monoEnabled == 0)
        return;
    Crt_SPrintf(text, (const char *)((uint8_t *)g_monoFmtTxyzFmt044fFmt044fFmt044f), (double)pos[0], (double)pos[1], (double)pos[2]);
    if (g_monoEnabled != 0)
        Mono_PutText(text, 0x32, 1, 0xf);
    Crt_SPrintf(text, (const char *)((uint8_t *)g_monoFmtRxyzFmt044fFmt044fFmt044f), (double)pos[4], (double)pos[3], (double)pos[5]);
    if (g_monoEnabled != 0)
        Mono_PutText(text, 0x32, 2, 0xf);
    if (g_mono.positionOn != 0) {
        Crt_SPrintf(text, (const char *)((uint8_t *)g_monoFmtTxyzFmt07fFmt07fFmt07fRxyzFmt07fFmt07fFm), (double)pos[0], (double)pos[1], (double)pos[2],
                         (double)pos[4], (double)pos[3], (double)pos[5]);
        Text_DrawBox((char *)(g_monoBackgroundB), (char *)(g_statusText), text, (uint32_t)g_mono.positionAt[0], (uint32_t)g_mono.positionAt[1]);
    }
    g_mono.clearPosition = 1;
}

// FUNCTION: HGSIM 0x10008221
void __cdecl Mono_ShowMemory(void)
{
    char text[0x28];

    if (g_mono.clearMemory == 0) {
        if (g_monoEnabled != 0)
            Mono_PutText(g_monoTextMem, 0x40, 0, 0x78);
        g_mono.clearMemory = 1;
    }
    Crt_SPrintf(text, g_monoFormatMem, 0);
    if (g_monoEnabled != 0)
        Mono_PutText(text, 0x44, 0, 0x78);
    if (g_mono.memoryShown != 0)
        Text_DrawBox((char *)(g_monoBackgroundC), (char *)(g_statusText), text, (uint32_t)g_mono.memoryAt[0], (uint32_t)g_mono.memoryAt[1]);
}

// FUNCTION: HGSIM 0x100085b7
void __cdecl Mono_ShowVersion(const char *name, uint32_t mem)
{
    char text[0x50];
    const ScreenMode *res = g_screen.modeRecord;

    Crt_SPrintf(text, g_monoFormatResolution, name, res->width, res->height, mem);
    Hud_ShowMessage(text, 0, 0x4f3, 0x50);
    if (g_monoEnabled == 0)
        return;
    Crt_SPrintf(text, g_monoFormatTitle, name, mem);
    Mono_PutTopLine(text);
}
