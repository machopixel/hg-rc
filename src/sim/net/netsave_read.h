#ifndef HG_SIM_NET_NETSAVE_READ_H
#define HG_SIM_NET_NETSAVE_READ_H
#include <stdint.h>
#include "../gear/obj_tree.h"
#include "../libm/hg_math.h"

#include "../data/netgame.h"
#include "../../net/nmsave.h"

/*
 * Reads NMSAVE.CFG (src/net/nmsave.h): its header into *h and, with a player count, a heap block of NetGamePlayer
 * records into *players. Returns 1 when the players were read, else 0 (missing file, wrong magic / version, no
 * players: *h zeroed or partly set, *players 0).
 */
int32_t __cdecl NetSave_Read(const char *name, NmSaveHeader *h, NetGamePlayer **players);

#endif
