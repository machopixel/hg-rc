#include <string.h>
#include "../../platform/plat.h"
#include "crt_str_2.h"
#include "crt_ld12.h"
#include "../util/access.h"
#include "crt_ch.h"
#include "fmt_double.h"
#include "crt_get_2.h"
#include "crt_get.h"
#include "../data/crt.h"
#include "../data/crt9.h"
#include "../data/records10.h"




/* The platform's message box (SDL3, the same buttons and answers as MessageBoxA's types). The original loaded
   user32.dll on first use (LoadLibraryA, GetProcAddress of MessageBoxA, GetActiveWindow and GetLastActivePopup,
   kept in g_crtMessageBox and the two after it) and owned the box by the active window's last popup; the platform
   box has no owner window. */
// FUNCTION: HGSIM 0x10107840
int32_t __cdecl Crt_MessageBox(const char *text, const char *caption, uint32_t type)
{
    return Plat_MessageBox(NULL, text, caption, type);
}

// FUNCTION: HGSIM 0x10107f20
uint32_t __cdecl Crt_GetSystemCp(uint32_t cp)
{
    g_crtCodePageFromSystem = 0;
    if (cp == (uint32_t)-2) {
        g_crtCodePageFromSystem = 1;
        return 437;     /* GetOEMCP in the original; the Western OEM page on every system */
    }
    if (cp == (uint32_t)-3) {
        g_crtCodePageFromSystem = 1;
        return 1252;    /* GetACP in the original; the Western ANSI page on every system */
    }
    if (cp == (uint32_t)-4) {
        cp = g_crtCodePage;
        g_crtCodePageFromSystem = 1;
    }
    return cp;
}

// FUNCTION: HGSIM 0x101083f0
void __cdecl Crt_MsgBanner(void)
{
    uint32_t mode = g_crtErrorMode;
    void *callback;

    if (mode == 1 || (mode == 0 && g_crtAppType == 1)) {
        Crt_NMsgWrite(0xfc);
        callback = g_crtBannerHook;
        if (callback != 0)
            ((void (__cdecl *)(void))callback)();
        Crt_NMsgWrite(0xff);
    }
}

