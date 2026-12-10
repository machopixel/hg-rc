/*
 * The C runtime state the sim's C code uses (its stdio streams and their
 * table, the handle table, the heap, the command line and environment, argv / envp, the multibyte code page) is named
 * in the C data. In 1.2 HGSIM.DLL's own start-up (DllMain -> _CRT_INIT, 0x101007c0, at LoadLibrary) filled it.
 * Crt_StartUp does what _CRT_INIT's process attach did; Crt_ShutDown what its process detach did. The launcher
 * calls them before SimMain and after it returns (src/launcher/simrun.c).
 *
 * Left out (no C data, or not C code): GetVersion's words 0x1017e894..0x1017e8a0 (no C reader), the pre-init
 * routine 0x100fc610 (the DLL's own floating-point helpers and the FPU control word, which the process shares) and
 * the console handles' close 0x1010d3b0 (the C opens none). The DLL's init / exit tables held DLL routines; their
 * one entry for the C state, the stdio set-up 0x10105610 / 0x101056d0, is here.
 */
#include "../../platform/plat.h"
#include "crt_get_2.h"
#include "crt_get.h"
#include "crt_cp.h"
#include "fmt_double.h"
#include "crt_c.h"
#include "../files/crt_f.h"
#include "../util/access.h"
#include "../data/crt.h"
#include "../data/records10.h"
#include "../data/data_reset.h"
#include "crt_f_4.h"





// FUNCTION: HGSIM 0x10105610
void __cdecl Crt_InitStdio(void)
{
    int32_t i;

    if (g_crtStreamCount == 0)
        g_crtStreamCount = 0x200;
    else if (g_crtStreamCount < 0x14)
        g_crtStreamCount = 0x14;
    g_crtStreams = (void **)Heap_Calloc((uint32_t)g_crtStreamCount, (uint32_t)sizeof(void *));
    if (g_crtStreams == 0) {
        g_crtStreamCount = 0x14;
        g_crtStreams = (void **)Heap_Calloc(0x14, (uint32_t)sizeof(void *));
        if (g_crtStreams == 0)
            Crt_AMsgExit(0x1a);
    }
    for (i = 0; i < 0x14; i++)
        g_crtStreams[i] = &g_crtIob[i];
    /* stdin, stdout, stderr without an open handle: no file */
    for (i = 0; i < 3; i++) {
        uint32_t handle = U32(g_crtHandleBlocks[i >> 5], (uint32_t)(i & 0x1f) * 8u);

        if (handle == 0xffffffffu || handle == 0)
            g_crtIob[i].file = -1;
    }
}

// FUNCTION: HGSIM 0x10109d60
int __cdecl Crt_FCloseAll(void)
{
    int32_t i;
    int closed = 0;

    for (i = 3; i < g_crtStreamCount; i++) {
        void *s = g_crtStreams[i];

        if (s == 0)
            continue;
        if ((U8(s, 0xc) & 0x83) != 0 && Crt_FClose(s) != -1)
            closed++;
        if (i >= 0x14) {
            Heap_FreeBlock(g_crtStreams[i]);
            g_crtStreams[i] = 0;
        }
    }
    return closed;
}

// FUNCTION: HGSIM 0x101056d0
void __cdecl Crt_EndStdio(void)
{
    Crt_FlushAll(1);
    if (g_crtExitReturn != 0)
        Crt_FCloseAll();
}

/* _CRT_INIT's process attach (0x101007c0, reason 1) for the C copy; 1 when it succeeds */
int __cdecl Crt_StartUp(void)
{
    /* Every writable named data object back to its starting value (data/data_reset.c, kept by
       hand: every writable object must be listed there).
       The original got fresh data from each load of HGSIM.DLL; our named data lives in HG.exe and is not reloaded,
       so it is reset here, at every sim start. Several missions run in one process in network games and in the
       in-process fallback (the sim's child process could not start); once the DLL is gone this takes the reload's
       place on every platform. The first call (the first sim start of the process) only takes the starting values. */
    Data_ResetAll();
    /* a fresh load of the DLL starts with these clear (the C data stays between two runs of SimMain) */
    g_crtExiting = 0;
    g_crtExitReturn = 0;
    /* The original set the app type here from GetVersion (Win32s: 2) and from kernel32's IsTNT (a DOS extender:
       1); on every Windows the game runs on now neither holds and the type stays 0, which it is (data reset
       above). The tests are gone with their Windows calls. */
    /* no C runtime heap of its own (0x101065b0 made one with its small-block heap): malloc and free are the
       standard library's since the C runtime replacement, and the old heap went with HGSIM.DLL's start-up blocks */
    g_crtCommandLine = Plat_CommandLine();
    g_crtEnvAt = (char *)Crt_GetEnvStrings();
    if (g_crtCommandLine == 0 || g_crtEnvAt == 0)
        return 0;
    Crt_IoInit();
    Crt_InitMbcTable();
    Crt_SetArgv();
    Crt_SetEnvP();
    Crt_InitStdio();            /* the initializer table's one entry (0x1012d30c) */
    return 1;
}

/* _CRT_INIT's process detach (reason 0) for the C copy: _cexit (its exit table's stdio end) and the handle table
   (no C runtime heap to destroy) */
void __cdecl Crt_ShutDown(void)
{
    if (g_crtExiting == 0) {
        g_crtExiting = 1;       /* _cexit: doexit(0, 0, 1) */
        g_crtExitReturn = 1;
        Crt_EndStdio();
    }
    Crt_IoTerm();
}
