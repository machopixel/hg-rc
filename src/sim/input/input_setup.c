#include "input_setup.h"
#include "../util/access.h"
#include "../world/hg_heap.h"
#include "../files/crt_f.h"
#include "../mission/panel_close.h"
#include "../data/texts.h"
#include "../data/strings9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../crt/crt_f_4.h"
#include "../data/input.h"
static const char g_fmtMouseB[8] = "mouse";  /* mouse (was 0x10149ce8) */
static const char g_fmtMouse[8] = "mouse";  /* mouse (was 0x10149ce0) */

// FUNCTION: HGSIM 0x1007d8ba
int __cdecl Input_SetupMouse(uint32_t unused, uint8_t *obj)
{
    ((InputDevice *)obj)->channelCount = 2;
    ((InputDevice *)obj)->buttonCount = 3;
    Crt_SPrintf(((InputDevice *)obj)->name, (g_fmtMouse));
    Crt_SPrintf(((InputDevice *)obj)->longName, g_text.mouse2);
    Crt_SPrintf(((InputDevice *)obj)->shortName, (g_fmtMouseB));
    ((InputDevice *)obj)->channelNames = g_mouseAxisTexts;
    ((InputDevice *)obj)->channelShort = g_mouseAxisShort;
    ((InputDevice *)obj)->buttonNames = g_mouseButtonTexts;
    ((InputDevice *)obj)->buttonShort = g_mouseButtonShort;
    ((InputDevice *)obj)->state = 0;
    return 0;
}
