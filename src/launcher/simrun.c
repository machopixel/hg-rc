/*
 * The sim's start and end around SimMain. RunSim (main.c) calls Sim_Begin, then the sim's SimMain by name, then
 * Sim_End: the set-up the sim needs from outside (its C runtime state, the settings, input, HUD, damage log, the
 * replay test) and its undoing.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <windows.h>

#include "simrun.h"
#include "debug.h"
#include "../hooks/hook.h"
#include "../sim/world/keyboard_flush.h"
#include "../sim/hud/render_submit.h"
#include "../sim/render/render_defs.h"
#include "../sim/gear/gearflags_bit10.h"
#include "../sim/gear/gearstat_ratio.h"
#include "../sim/hud/cache_load.h"
#include "../sim/crt/crt_get_2.h"
#include "../sim/view/detail.h"
#include "../sim/debug/replay.h"

/* Appends a line to trace.log, so a crash right after still leaves the trail. */
static void __cdecl TraceLog(const char *fmt, ...)
{
    char buf[512];
    va_list ap;
    FILE *fp;

    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    fp = fopen("trace.log", "at");
    if (fp != NULL) {
        fputs(buf, fp);
        fclose(fp);
    }
}

/* the game's fatal error report (Error_System tells it the code and format first) */
static void __cdecl TraceSystemError(uint32_t code, const char *format)
{
    const char *text = format;

    if (text == NULL)
        text = "(null)";
    else if (IsBadStringPtrA(text, 200))
        text = "(bad pointer)";
    TraceLog("SystemError code=0x%02lx %s\n", (unsigned long)code, text);
}

/* x87 control word log (diagnostic, never changes it; nothing in the 64-bit program, which has no x87 maths).
   1.2's HGSIM.DLL start-up set the word (0x101009f0). */
static void LogFpuControlWord(const char *when)
{
#if defined(_M_X64) || defined(__x86_64__)
    (void)when;     /* no x87 maths in a 64-bit build */
#else
    unsigned short cw;
    static const char *const kPrecision[4] = {"24", "reserved", "53", "64"};
    static const char *const kRounding[4] = {"nearest", "down", "up", "toward zero"};

#if defined(_MSC_VER)
    __asm fnstcw cw
#else
    __asm__ volatile("fnstcw %0" : "=m"(cw));
#endif
    DebugPrintf("FPU control word %s: 0x%04x (precision %s bits, rounding %s)\n", when, cw,
                kPrecision[(cw >> 8) & 3], kRounding[(cw >> 10) & 3]);
#endif
}

void Sim_Begin(void)
{
    g_w28ErrorTrace = TraceSystemError;
    /* the C runtime state of the sim's C code: what HGSIM.DLL's own start-up did for its copy in 1.2 */
    if (!Crt_StartUp())
        DebugPrintf("sim: the C runtime start-up failed\n");
    /* detail and view distance are always the maximum (src/sim/view/detail.c); the sub-pixel
       polygon corners (render/render_project.c) can still be turned off with "nosubpixel" */
    g_renderSubpixelOff = Hooks_ConfigWord("nosubpixel");
    if (g_renderSubpixelOff)
        DebugPrintf("sim: sub-pixel corners off (nosubpixel)\n");
    /* 1.2's game: the Patch folder (the .TEX textures and the particles
       have no switch) */
    g_w8yPatch = 1;
    g_w32Fx10 = Hooks_ConfigBool("fx10", 0);   /* optional 1.0 effects */
    if (g_w32Fx10)
        DebugPrintf("sim: 1.0 effects (fx10=true)\n");
    g_w31TexLoaded = g_w31TexFallback = g_w31TexMissing = 0;
    DebugPrintf("sim: 1.2 game (Patch folder, .TEX textures, particles) on\n");
    LogFpuControlWord("at sim load");
    W2k_FfTable12();                    /* the force-feedback table in 1.2's form */
    g_simLiveBrightness = 1;            /* the brightness slider also rebuilds the 3D texture palette */
    HooksInput_OnSimLoaded();
    HooksHud_OnSimLoaded();
    HooksDamageLog_OnSimLoaded();
    Replay_Start();                     /* the replay test (sim/debug/replay.h): record=, replay=, digest= */
}

void Sim_End(void)
{
    Replay_End();
    Crt_ShutDown();     /* the C runtime state of the C code */
    DebugPrintf("sim: textures this mission: %u .TEX, %u .XEL fallback, %u not found\n", (unsigned)g_w31TexLoaded,
                (unsigned)g_w31TexFallback, (unsigned)g_w31TexMissing);
    HooksDamageLog_OnSimExit();
    HooksAudio_OnSimExit();
    HooksInput_OnSimExit();
}
