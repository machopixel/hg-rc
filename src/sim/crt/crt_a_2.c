#include <string.h>
#include "fmt_double.h"
#include "crt_str_2.h"
#include "../util/access.h"
#include "hg_rest.h"
#include "crt_get_2.h"
#include "../data/crt.h"
#include "../routines.h"
#include "../data/records10.h"

void __cdecl Proc_ExitQuick(uint32_t code);
int __cdecl Crt_ExitRoutine(int code);

/* the exit routine [0x101596fc] by name (a routine number, src/sim/routines.h); it does not return */
int __cdecl Crt_ExitRoutine(int code)
{
    switch (g_crtExitRoutine) {
    case RT_Proc_ExitQuick:
        Proc_ExitQuick((uint32_t)code);
        break;
    }
    return 0;
}

// FUNCTION: HGSIM 0x101009b0
int __cdecl Crt_AMsgExit(int code)
{
    uint32_t mode = g_crtErrorMode;

    if (mode == 1 || (mode == 0 && g_crtAppType == 1))
        Crt_MsgBanner();
    Crt_NMsgWrite(code);
    return Crt_ExitRoutine(0xff);
}
