#include "../misc/netsave_load.h"
#include "../util/access.h"
#include "../gear/obj_tree.h"
#include "../world/str_compare.h"
#include "../data/display.h"
#include "../crt/str_compare.h"
#include "netsave_load.h"
#include "netsave_read.h"
#include "../data/netgame.h"
static const char g_displayNameNmSave[12] = "NMSAVE.CFG";  /* "NMSAVE.CFG" (was 0x1014b6f4) */

// FUNCTION: HGSIM 0x10086ebf
/* the network game record from NMSAVE.CFG (src/net/nmsave.h), the same fields 1.2
   copied from its 0x66-byte header: the session, the count, the players, the transport path, then the 0x12 bytes
   1.2 copied from header +0x14 (its word 0x12, zeros, the transport slot, the two side counts, the missions left,
   the next type, the region), the players' ids into the key table and this machine's key */
void __cdecl NetSave_Load(void *obj)
{
    NetGame *g = (NetGame *)obj;
    NmSaveHeader h;
    NetGamePlayer *players;
    char path[NMSAVE_PATH_SIZE + 1];
    int32_t i;

    if (g->keys == 0)
        return;
    NetSave_Read(g_displayNameNmSave, &h, &players);
    g->session = h.token;    /* the network helpers' session token (1.2: ANET's dp_t*), src/net/hgnet.h H2 */
    g->playerCount = (int32_t)h.count;
    g->players = players;
    Mem_Move(path, h.path, NMSAVE_PATH_SIZE);
    path[NMSAVE_PATH_SIZE] = 0;
    Str_Copy(g->name, path);
    Mem_Fill(g->unknown12a, 0, sizeof(g->unknown12a));
    g->unknown12a[0] = 0x12;
    g->kind = h.slot;
    g->sideCount[0] = h.sides[0];
    g->sideCount[1] = h.sides[1];
    g->unknown139[0] = h.missionsLeft;
    g->unknown139[1] = h.nextType;
    g->unknown139[2] = h.region;
    for (i = 0; i < g->playerCount; i++)
        g->keys[i] = (uint16_t)(((const NetGamePlayer *)(const void *)players)[i].unknown00[0x18] |
                                ((const NetGamePlayer *)(const void *)players)[i].unknown00[0x19] << 8);
    g->ownKey = g->keys[h.own];
}
