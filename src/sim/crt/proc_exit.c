#include "crt_c.h"
#include "../util/access.h"
#include "hg_rest.h"
#include "../data/crt.h"
#include "crt_get_2.h"

/* The exit sequence by name. The original walked three lists in
   HGSIM.DLL's own data: the onexit list ([0x10ac4bc8] .. [0x10ac4bb8], filled only by atexit / _onexit, which
   nothing in the game calls), the pre-terminators 0x1012d514..0x1012d724 (its stdio end 0x101056d0, here
   Crt_EndStdio, and its console handles' close 0x1010d3b0, for handles the game never opens) and the terminators
   0x1012d828..0x1012d92c (empty). Those lists, the start-up's 0x100ff380 (the initializer tables, run by the DLL's
   own start-up only), Crt_CallTable (0x100ff4c0) and the two returning forms 0x100ff3f0 / 0x100ff400 (no callers)
   are gone; what the lists did for the game's own state is Crt_EndStdio. */

// FUNCTION: HGSIM 0x100ff410
void __cdecl Proc_DoExit(uint32_t code, int quick, int returnToCaller)
{
    if (g_crtExitDone == 1)
        hg_terminate_process(code);     /* C runtime replacement, the rest (crt/hg_rest.h) */
    g_crtExiting = 1;
    g_crtExitReturn = (uint8_t)returnToCaller;
    if (quick == 0)
        Crt_EndStdio();                 /* the pre-terminators' stdio end (the onexit list is always empty) */
    if (returnToCaller == 0) {
        g_crtExitDone = 1;
        hg_exit_process(code);          /* C runtime replacement, the rest (crt/hg_rest.h) */
    }
}

// FUNCTION: HGSIM 0x100ff3b0
void __cdecl Proc_Exit(uint32_t code)
{
    Proc_DoExit(code, 0, 0);
}

// FUNCTION: HGSIM 0x100ff3d0
void __cdecl Proc_ExitQuick(uint32_t code)
{
    Proc_DoExit(code, 1, 0);
}
