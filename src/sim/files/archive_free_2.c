#include "../world/node_set_2.h"
#include "../data/filerec.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "res_collect.h"
#include "../world/model_radius.h"
#include "../fx/data_unscramble.h"
#include "../world/camera_load.h"
#include "../crt/crt_f_2.h"
#include "../world/bits_of.h"
#include "../gear/flashtext_start.h"
#include "../world/node_find.h"
#include "../fx/node_set.h"
#include "../hud/cache_load.h"
#include "../hud/ai_choose.h"
#include "../world/cache_dump.h"
#include "../world/node_turn.h"
#include "../world/world_interp.h"
#include "../data/records10.h"
#include "archive_free.h"
#include "archive_free_2.h"
#include "cache_dump.h"
#include "cache_load.h"
#include "lang_key.h"
#include "../util/data_unscramble.h"

/* Archive_FreeCache (1.0 0x100a773b, 1.2 0x1009326b) was deleted as dead code. */

// FUNCTION: HGSIM 0x100ae470
uint32_t __cdecl Pack_Read(FileRec *f, void *buf, uint32_t count)
{
    uint32_t r = Crt_FRead(buf, 1, count, f->stream);

    Data_Unscramble(buf, r, f->pos);
    f->pos = f->pos + r;
    return r;
}
