#include "../world/node_turn.h"
#include "archive_alloc.h"
#include "../world/node_clear.h"
#include "../util/access.h"
#include "../render/plugindisp_refresh.h"
#include <stdint.h>
#include "../render/render_screen.h"
#include "../view/view.h"
#include "../debug/mono_layout.h"
#include "../world/cell_insert.h"
#include "../net/hud_save.h"
#include "rect_to.h"
#include "../misc/fns_100d.h"
#include "../hud/weapon_muzzle.h"
#include "../world/str_compare.h"
#include "crt_str.h"
#include "../crt/crt_c.h"
#include "../crt/crt_str_2.h"
#include "../crt/crt_ch.h"
#include "../mission/mercs_load.h"
#include "../render/render_draw_2.h"
#include "../view/detail.h"
#include "../data/views.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../render/plugin.h"
#include "../data/strings9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "archive_free.h"
#include "file_read_2.h"
static const char g_strRbC[4] = "rb";  /* rb (was 0x1014d1e4) */

/* Archive_FreeRecord (1.0 0x100a7c4c, 1.2 0x1009371c) and Archive_LoadEntries (1.0 0x100a7e55, 1.2 0x10093925) were
   deleted as dead code. */

/* the renderer's state call [0x109e3d40], 1.0's numbering */

// FUNCTION: HGSIM 0x100ae2e0
FileRec *__cdecl File_OpenRead(const char *name)
{
    FileRec *handle = Heap_Malloc(sizeof(FileRec));

    if (handle == 0)
        return 0;
    handle->stream = Crt_FOpen(name, (g_strRbC));     /* "rb" */
    if (handle->stream == 0) {
        Heap_FreeBlock(handle);
        return 0;
    }
    handle->pos = 0;
    handle->mode = 0;
    return handle;
}
