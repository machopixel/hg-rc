#include "../hud/hud_reset.h"
#include "../util/access.h"
#include "../data/netgame.h"
#include "../hud/hudobj.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "net_receive.h"
#include "../../net/hgnet.h"

// FUNCTION: HGSIM 0x1007e984
uint32_t __cdecl Net_Receive(uint32_t *out)
{
    uint16_t a = 0, b = 0;
    int result = 0;
    int i;

    *out = 0x100;
    for (i = 0; i < 3; i++) {
        /* 1.2: dpReceive(g_netSession, &from, &to, [0x10372d98], g_netRecv, out) (HGSIM12 0x1006a904); now the network
           helper (src/net/hgnet.h H9-H11: GNS RunCallbacks and ReceiveMessages*, the host's relay, one message per
           call; the "player left" notices "d2" / "d6" come out of it with from 0, as ANET's did) */
        result = HgNet_Receive(g_netSession, &a, &b, (int)g_netReceiveSize, (void *)g_netRecv, out);
        if (result == 0)
            return a;
    }
    *out = 0;
    return ((uint32_t)result & 0xffff0000u) | 0xfa01u;
}
