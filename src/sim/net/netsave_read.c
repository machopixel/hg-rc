#include "../gear/obj_tree.h"
#include "../data/crtstream.h"
#include "../render/render_clip_3.h"
#include "../world/collide_nearest.h"
#include "../files/crt_str.h"
#include "../world/bits_of.h"
#include "../crt/hg_winheap.h"
#include "../files/crt_f.h"
#include "../crt/crt_f_2.h"
#include "../world/obj_tree.h"
#include "../data/world.h"
#include "../data/display.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "netsave_read.h"
#include "../data/netgame.h"
#include "../crt/str_compare.h"
#include "../../net/nmsave.h"
static const char g_displayModeReadBinary[4] = "rb";  /* "rb" (was 0x1014b6f0) */

// FUNCTION: HGSIM 0x10086e27
/* NMSAVE.CFG in its own layout (src/net/nmsave.h): the header into *h (zeroed
   when the file is missing or has a wrong magic or version: then nothing more is read); with a player count, a heap
   block of that many 0x1e-byte NetGamePlayer records (as 1.2's heap block) goes to *players, filled from the file's
   records (name, id, unit slot, side). Returns 1 when the players were read, else 0. */
int32_t __cdecl NetSave_Read(const char *name, NmSaveHeader *h, NetGamePlayer **players)
{
    int32_t done = 0;
    uint8_t buf[NMSAVE_HEADER_SIZE];
    CrtStream *file = Crt_FOpen(name, g_displayModeReadBinary);
    uint32_t i;

    Mem_Fill(h, 0, sizeof(*h));
    *players = 0;
    if (file != 0) {
        if (Crt_FRead(buf, NMSAVE_HEADER_SIZE, 1, file) == 1 && NmSave_DecodeHeader(buf, h) != 0 && h->count != 0) {
            NetGamePlayer *p = (NetGamePlayer *)Hg_HeapAlloc(g_heapCurrent, 1, h->count * (uint32_t)sizeof(NetGamePlayer));

            for (i = 0; i < h->count; i++) {
                uint8_t rec[NMSAVE_PLAYER_SIZE];
                NmSavePlayer f;

                Mem_Fill(rec, 0, sizeof(rec));
                Crt_FRead(rec, NMSAVE_PLAYER_SIZE, 1, file);
                NmSave_DecodePlayer(rec, &f);
                {
                    NetGamePlayer *q = &((NetGamePlayer *)(void *)p)[i];

                    Mem_Fill(q, 0, sizeof(NetGamePlayer));
                    Mem_Move(q->unknown00, f.name, NMSAVE_NAME_SIZE);
                    q->unknown00[0x18] = (uint8_t)f.id;          /* +0x18: the player's id */
                    q->unknown00[0x19] = (uint8_t)(f.id >> 8);
                    q->object = f.slot;
                    q->side = f.side;
                }
            }
            *players = p;
            done = 1;
        }
        Crt_FClose(file);
    }
    return done;
}
