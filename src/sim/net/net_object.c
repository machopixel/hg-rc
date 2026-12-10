#include "../misc/fns.h"
#include "../data/netgame.h"
#include "net_object.h"


/* ROOT+0x16 points at the players' key words; ROOT+0x126 at records of 0x1e bytes with a word id at +0x1a.
 * 1.2 (0x100312c6) looks at 10 keys (its shell's 10-player game); 1.0 looked at 8. */
#define NETL_KEYS 10
// FUNCTION: HGSIM 0x1003db56
uint32_t __cdecl Net_ObjectOfKey(int16_t key)
{
    if (g_netGameGiven != 0) {
        uint32_t i;

        for (i = 0; i < NETL_KEYS; i++) {
            if (g_netGame->keys[i] == (uint16_t)key)
                return g_netGame->players[i].object;
        }
    }
    return 0xFFFFFFFFu;
}

/* Index of the record (count at ROOT+0x12) whose id word equals the argument, else -1. */
// FUNCTION: HGSIM 0x1003dbc0
int __cdecl Net_PlayerOfObject(uint32_t id)
{
    if (g_netGameGiven != 0) {
        int i;

        for (i = 0; i < g_netGame->playerCount; i++) {
            if (id == g_netGame->players[(uint32_t)i].object)
                return i;
        }
    }
    return -1;
}
