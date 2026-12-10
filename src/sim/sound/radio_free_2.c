#include "../misc/fx_spawn.h"
#include "../data/radio.h"
#include "../data/state9.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "../world/bits_of.h"
#include "../ai/unit_pick.h"
#include "../ai/image_free.h"
#include "../weapon/blast_damage.h"
#include "../weapon/obj_box.h"
#include "../world/grid_quad.h"
#include "../files/camera_mode.h"
#include <string.h>
#include "../data/shots.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "radio_free.h"
#include "radio_free_2.h"
#include "radio_play.h"

// FUNCTION: HGSIM 0x1002001f
void __cdecl Radio_FreeAll(void)
{
    RadioRequest *node = g_radioQueue.setup;

    if (node == 0)
        return;
    node = node->next;
    while (node != 0)
        node = Radio_FreeEntry(node);
}

// FUNCTION: HGSIM 0x10020441
int __cdecl Radio_QueueOne(void *a)
{
    return Radio_Queue((uint8_t *)(a), (uint8_t *)(0), (int32_t)(-1));
}
