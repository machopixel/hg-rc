#include "../misc/fx_spawn.h"
#include "../data/matchstats.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "../world/bits_of.h"
#include "../ai/unit_pick.h"
#include "../ai/image_free.h"
#include "../weapon/blast_damage.h"
#include "../weapon/obj_box.h"
#include "../world/grid_quad.h"
#include "camera_mode.h"
#include <string.h>
#include "../data/shots.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "carcfg_load.h"
static const char g_nameCarConfig[12] = "HGCAR.CFG";

/* 1.2 (0x1001cf2c): HGCAR.CFG holds 1.2's 0x21c-byte record: our record's first 0x14c bytes, 1.2's 10 x 10 kill
   table (ours in g_w34Kills, 0xc8 bytes) and the two dwords that follow (ours at the record's +0x1cc / +0x1d0, 1.2's
   +0x214 / +0x218). The record is put together here and written by 0x10046f7f (1.2: 0x21c bytes). */
// FUNCTION: HGSIM 0x10025dac
int __cdecl CarCfg_Load(void)
{
    uint8_t rec[0x21c];

    memcpy(rec, &g_matchStats, 0x14c);
    memcpy(rec + 0x14c, g_w34Kills, 0xc8);
    memcpy(rec + 0x214, &STATS->scorer, 8);
    return File_SaveRecord(g_nameCarConfig, rec);
}
