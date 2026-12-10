#include "error_fatal.h"
#include "../crt/crt_c.h"
#include "../../platform/plat.h"
#include "../util/access.h"
#include "../ai/debug_file.h"
#include "../menu/lang_find.h"
#include "../files/ptrarray_create.h"
#include "../files/crt_f.h"
#include "../world/str_compare.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/view9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../core/game_shutdown_2.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_compare.h"
#include "debug_file.h"
#include "../files/lang_find.h"
static const char g_strMouse[8] = "Mouse";  /* Mouse (was 0x10141da4) */
static const char g_strFmtSFmtSFmtSFmtSFmtSFmtSFmtSFmtSB[28] = "%s %s %s %s %s %s %s.\n\n %s";  /* %s %s %s %s %s %s %s.\n\n %s (was 0x10141ddc) */
static const char g_strFmtSFmtSFmtSFmtSFmtSFmtSFmtSFmtS[24] = "%s %s %s %s %s %s %s %s";  /* %s %s %s %s %s %s %s %s (was 0x10141dc4) */
static const char g_strFmtSFmtSFmtSFmtSFmtSFmtSFmtS[24] = "%s %s %s %s %s. %s\n\n %s";  /* %s %s %s %s %s. %s\n\n %s (was 0x10141dac) */
static const char g_strFmtSFmtSB[8] = "%s %s";  /* %s %s (was 0x10141df8) */

typedef int(__cdecl *W11StrcmpFn)(const char *a, const char *b);
typedef int(__cdecl *W11SprintfFn)(char *out, const char *fmt, ...);

#define W11_BUF (g_errorTextB)
#define W11_TEXT(key) Lang_Find(g_langTextTable, (key))

// FUNCTION: HGSIM 0x1005573d
void __cdecl Error_FatalBox(int code, const char *value, const char *key)
{
    int hidden = 0;
    const char *t1, *t2;

    if (g_keyTextOnce != 0)
        return;
    g_keyTextOnce = 1;
    if (Str_Compare((g_strMouse), key) == 0)
        return;
    /* the texts are looked up in the order the original pushes them (the later argument first) */
    switch (code) {
    case 0x6e:
        t1 = W11_TEXT(key);
        t2 = W11_TEXT(key);
        Crt_SPrintf(W11_BUF, (g_strFmtSFmtSFmtSFmtSFmtSFmtSFmtS), g_text.theInputDevice, t2, g_text.doesNotExistOrIs, g_text.toEliminateTheProblemYou,
                    g_text.reconfigureYourCockpitControlsWithou, t1, g_text.pushOkToDisableThis);
        break;
    case 0x6f:
        Crt_SPrintf(W11_BUF, (g_strFmtSFmtSFmtSFmtSFmtSFmtSFmtSFmtS), g_text.theInputChannel, value, g_text.onDevice, key, g_text.doesNotExist,
                    g_text.ifYouHaveChangedYour, g_text.cockpitControls, g_text.pushOkToDisableThis2);
        break;
    case 0x70:
        t1 = W11_TEXT(key);
        t2 = W11_TEXT(key);
        Crt_SPrintf(W11_BUF, (g_strFmtSFmtSFmtSFmtSFmtSFmtSFmtSFmtSB), g_text.theInputDevice2, t2, g_text.isNotConnectedProperly, g_text.toEliminateTheProblemYou2,
                    g_text.andCheckTheWindowsControl, g_text.yourCockpitControlsWithoutUsing, t1, g_text.pushOkToDisableThis3);
        break;
    default:
        Crt_SPrintf(W11_BUF, (g_strFmtSFmtSB), g_text.anInputDeviceHasCaused, g_text.isAvailablePushOkTo);
        break;
    }
    Debug_FileText(W11_BUF);
    /* the original's ShowCursor loops (shown, remembering it was hidden) and MessageBoxA over the focus window
       (GetFocus): SDL3, over the game window */
    if (!Plat_CursorShown()) {
        hidden = 1;
        Plat_CursorVisible(1);
    }
    if (Plat_MessageBox(Plat_GameWindow(), W11_BUF, g_text.heavyGearMessage2, 0x12041) == 2) {
        Game_ShutdownAll();
        Proc_Exit((uint32_t)code);      /* exit, 0x100ff3b0 */
    }
    if (hidden != 0)
        Plat_CursorVisible(0);
}
