#include "grid_free_2.h"
#include "../debug/mono_clear.h"
#include "../gear/sound_pan.h"
#include "../net/hud_save.h"
#include "../input/input_setup.h"
#include "str_compare.h"
#include "../util/access.h"
#include "../data/quadnode.h"
#include "hg_heap.h"
#include "../net/net_send.h"
#include "../files/crt_f.h"
#include "mono_clear.h"
#include "../input/input_command.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/units.h"

// FUNCTION: HGSIM 0x10031917
void __cdecl Grid_FreeTree(QuadNode *p)
{
    int i;

    if (p == 0)
        return;
    if (p->count == 0) {
        for (i = 0; i < 4; i++)
            Grid_FreeTree(p->children[i]);
    }
    W4u_HeapFree((void *)p);
}
