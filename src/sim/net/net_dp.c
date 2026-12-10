#include "net_dp.h"
#include "../util/access.h"
#include "../data/netgame.h"
#include "../../net/hgnet.h"

/* 1.2 called ANET's dpSend here; now the network helper HgNet_Send (src/net/hgnet.h H8: the frame, the host's
   routing and GNS SendMessageToConnection, reliable when flag & 1). dpSend took the two ids as 16-bit words; 1.2
   pushed them in registers whose upper halves held leftovers of len and buf (0x1006a860 / 0x1006a890), never read.
   Here: the ids are NetPlayerId, the leftovers gone. */

// FUNCTION: HGSIM 0x1007e920
int __cdecl Net_DpSend_1007e920(void *buf, int len, int flag)
{
    /* 1.2: dpSend(g_netSession, own key, 0, flag, buf, len) (HGSIM12 0x1006a879): to every other player */
    return HgNet_Send(g_netSession, g_netOwnKey, HGNET_ID_ALL, flag, buf, (uint32_t)len);
}

// FUNCTION: HGSIM 0x1007e950
int __cdecl Net_DpSend_1007e950(NetPlayerId to, void *buf, int len, int flag)
{
    /* 1.2: dpSend(g_netSession, own key, to, flag, buf, len) (HGSIM12 0x1006a8ad): to one player */
    return HgNet_Send(g_netSession, g_netOwnKey, to, flag, buf, (uint32_t)len);
}
