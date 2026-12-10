#include "node_free.h"
#include "../data/chainnode.h"
#include "../misc/fns_100d.h"
#include "str_compare.h"
#include "../util/access.h"
#include "../hud/ai_choose.h"
#include "../crt/crt_f.h"
#include "../crt/crt_c.h"
#include "../hud/cache_load.h"
#include "../fx/palette_load.h"
#include "../data/tables9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"

// FUNCTION: HGSIM 0x100d15fd
void __cdecl Node_FreeChain(ChainNode *node)
{
    if (node != 0) {
        Node_FreeChain((void *)(uintptr_t)node->first);
        Node_FreeChain((void *)(uintptr_t)node->next);
        if (node->data != 0)
            Heap_FreeBlock((void *)(uintptr_t)node->data);
        Heap_FreeBlock(node);
    }
}
