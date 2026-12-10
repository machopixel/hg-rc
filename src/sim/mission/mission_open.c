#include "../world/node_set_3.h"
#include "../render/render_defs.h"
#include "../files/archive_find.h"
#include "../world/bits_of.h"
#include "../world/obj_height.h"
#include "../hud/hudobj_replay.h"
#include "../world/str_compare.h"
#include "../render/archive_item.h"
#include "../world/node_turn.h"
#include "../ai/ai_state.h"
#include "../view/detail.h"
#include "../data/view.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/records9.h"
#include "../crt/str_compare.h"
#include "../files/res_collect_2.h"
#include "../files/tar_close.h"
#include "mission_open.h"
#include "../files/tar_open.h"

// FUNCTION: HGSIM 0x100a7880
struct TarArchive *__cdecl Mission_OpenArchive(const char *name)
{
    Res_CollectAll();
    if (g_archiveTable != 0)
        Tar_Close(g_archiveTable);
    Str_Copy((char *)((uint8_t *)g_missionName), name);
    g_archiveTable = Tar_Open(name);
    return g_archiveTable;
}
