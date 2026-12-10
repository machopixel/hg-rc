#include "../ai/gear_apply.h"
#include "../data/units.h"
#include "input_set.h"
#include "../misc/fns_1004.h"
#include "../world/node_world.h"
#include "../view/mat3x4_invert.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "input_add.h"
#include "../data/world.h"
#include "../data/texts.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "../data/input.h"
#include "input_setup_2.h"
static const char g_fmtKeyboardB[12] = "keyboard";  /* keyboard (was 0x10143d94) */
static const char g_fmtKeyboard[12] = "keyboard";  /* keyboard (was 0x10143d88) */

// FUNCTION: HGSIM 0x1005790a
int __cdecl Input_SetupKeyboard(uint32_t unused, char *rec)
{
    (void)unused;
    Input_SetKeyNames(((const LangCharMaps *)g_langRecord)->p_16, ((const LangCharMaps *)g_langRecord)->p_1a);
    ((InputDevice *)rec)->channelCount = 0;
    ((InputDevice *)rec)->buttonCount = 0x7d;
    Crt_SPrintf(((InputDevice *)rec)->name, (g_fmtKeyboard));
    Crt_SPrintf(((InputDevice *)rec)->longName, g_text.keyboard2);
    Crt_SPrintf(((InputDevice *)rec)->shortName, (g_fmtKeyboardB));
    ((InputDevice *)rec)->channelNames = 0;
    ((InputDevice *)rec)->channelShort = 0;
    ((InputDevice *)rec)->buttonNames = g_keyNameSet.longNames;
    ((InputDevice *)rec)->buttonShort = g_keyNames;
    ((InputDevice *)rec)->state = 0;
    return 0;
}
