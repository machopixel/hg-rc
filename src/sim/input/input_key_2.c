#include <string.h>
#include "../ai/group_profile.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../data/groups.h"
#include "../data/input.h"
#include "../data/pool.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "input_key_2.h"

// FUNCTION: HGSIM 0x10057aa9
int __cdecl Input_KeyRingPop(uint16_t *out)
{
    if (g_keyRing.head == g_keyRing.tail) {
        *out = 0;
    } else {
        *out = g_keyQueue[g_keyRing.head];
        g_keyRing.head = g_keyRing.head + 1;
        if (g_keyRing.head == 0x40)
            g_keyRing.head = 0;
    }
    return 0;
}
