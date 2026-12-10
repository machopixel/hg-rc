#include "../world/sceneobj_frame.h"
#include "../util/access.h"
#include "../world/sceneobj_list.h"
#include "../sound/mono_clear.h"
#include "../files/cache_compare.h"
#include "../files/crt_f.h"
#include "../crt/crt_fmt.h"
#include "../ai/debug_file.h"
#include "../hud/cache_load.h"
#include "../world/sceneobj_load.h"
#include "../world/keyboard_flush.h"
#include "../view/detail.h"
#include "../data/platform.h"
#include "../data/scene.h"
#include "../data/texts.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../debug/error_system.h"
#include "model_pop_2.h"

// FUNCTION: HGSIM 0x100b3f94
void __cdecl Model_PopTransform(const void *unused)
{
    (void)unused;
    g_slotCount = g_slotCount - 1;
    if (((int32_t)g_slotCount) > -1)
        g_nodeNext = (int32_t)g_nodeSlotLinks[1 + (int32_t)g_slotCount];
    else
        Error_System(0x22, (const char *)(0));
}
