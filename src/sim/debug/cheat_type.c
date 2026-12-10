#include "../view/camera_path_2.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "../crt/crt_c.h"
#include "../gfx/resource_load.h"
#include "../mission/objective_evaluate.h"
#include "../data/camera.h"
#include "../data/menu.h"
#include "../data/records9.h"
#include "cheat_type.h"

// FUNCTION: HGSIM 0x10048720
int __cdecl Cheat_TypeKey(short value)
{
    if (((int)value & 0xff00) != 0x700)
        return 0;
    Mem_Copy(((uint8_t *)g_keyRepeatQueue), ((uint8_t *)((uint8_t *)g_keyRepeatQueue + 0x1)), 0x3e);
    g_keyRepeatQueue[0x3e] = (uint8_t)value;
    return 1;
}
