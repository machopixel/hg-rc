#include "../../platform/plat.h"
#include "../world/part_list.h"
#include "../util/access.h"
#include "../sound/mono_clear.h"
#include "../world/str_compare.h"
#include "net_send.h"
#include "../crt/hg_winheap.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "../data/strings10.h"
#include "anet_unload.h"

static void free_block(void *block)
{
    Hg_HeapFree(g_heapCurrent, 1, BYTES(block));
}

// FUNCTION: HGSIM 0x1003edda
void __cdecl Net_FreeBuffers(void)
{
    Net_SendStart();
    if (g_netState == 0)
        return;
    if (g_netMsgDA != 0)
        free_block((void *)g_netMsgDA);
    if (g_netMsgSN != 0)
        free_block((void *)g_netMsgSN);
    if (g_netMsgWE != 0)
        free_block((void *)g_netMsgWE);
    if (g_netMsgShort != 0)
        free_block((void *)g_netMsgShort);
    if (g_netMsgCO != 0)
        free_block((void *)g_netMsgCO);
    if (g_netMsgCH != 0)
        free_block((void *)g_netMsgCH);
    free_block((void *)g_netRecv);
}
