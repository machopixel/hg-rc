#include "../world/obj_height.h"
#include "../data/resnode.h"
#include "../world/poly_contains.h"
#include "../world/node_next.h"
#include "draw_alloc.h"
#include "../util/access.h"
#include "../world/collide_segment.h"
#include "../ai/entry_collect.h"
#include "../world/node_set_2.h"
#include "../data/weapons.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/strings10.h"
#include "res_build.h"
#include "res_collect_2.h"

// FUNCTION: HGSIM 0x10027df4
void __cdecl Res_CollectAll(void)
{
    int bucket;

    if (g_resItems.hashChains == 0)
        return;
    for (bucket = 0; bucket < RES_BUCKETS; bucket++) {
        ResNode *node = RES_CHAIN(bucket);

        while (node != 0) {
            ResNode *next = node->hashNext;

            if (node->id >= 0xf000)
                Res_FreeNode(node);
            node = next;
        }
    }
}
