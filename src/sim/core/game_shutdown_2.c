#include "../files/ptrarray_create.h"
#include "../data/sceneobject.h"
#include "../world/sceneobj_reset.h"
#include "../gear/model_alloc.h"
#include "../hud/ai_choose.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../ai/clock_aux.h"
#include "../files/res_collect.h"
#include "../world/obj_bounds.h"
#include "../world/part_list.h"
#include "../ai/game_shutdown.h"
#include "../ai/input_close.h"
#include "../files/input_free.h"
#include "../files/mem_move30.h"
#include "../world/hud_shake.h"
#include "../world/node_set_3.h"
#include "../world/look_alloc.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../mem/mem.h"
#include "../crt/hg_rest.h"
#include "../files/crt_f.h"
#include "../hud/hud_draw_8.h"
#include "../hud/cache_load.h"
#include "../world/cache_dump.h"
#include "../data/pack.h"
#include "../data/texts.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/records9.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "clock_aux.h"
#include "game_shutdown.h"
#include "game_shutdown_2.h"
#include "../files/res_stream.h"
#include "../gear/gear_load.h"
#include "../input/input_close.h"
#include "../input/input_free.h"
#include "../mission/mission_free.h"
#include "../net/anet_unload.h"

// FUNCTION: HGSIM 0x100bc451
void __cdecl Game_ShutdownAll(void)
{
    Input_FreeBindings();
    Mission_FreeBlocks();
    Res_FreeAll();
    Net_FreeBuffers();
    Input_CloseAll();
    Log_Close();
    Game_Shutdown();
    Clock_Close();
}
