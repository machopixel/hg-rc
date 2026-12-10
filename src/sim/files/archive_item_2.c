#include "../render/archive_item.h"
#include "archive_find.h"
#include "draw_alloc.h"
#include "archive_alloc.h"
#include "../world/node_clear.h"
#include "../world/node_turn.h"
#include "../util/access.h"
#include "../render/render_screen.h"
#include "../world/box_new.h"
#include "../ai/target_mark.h"
#include "../ai/ai_aim_2.h"
#include "../ai/ai_state.h"
#include "../world/str_compare.h"
#include "../crt/crt_str_2.h"
#include "../gear/heap_alloc.h"
#include "../crt/crt_ch.h"
#include "../world/keyboard_flush.h"
#include "../data/scene.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/box_new.h"
#include "../crt/str_compare.h"
#include "../debug/error_system.h"
#include "archive_free.h"
#include "archive_item_2.h"
#include "file_read_2.h"
#include "path_in.h"
#include "tar_after.h"
#include "tar_seek.h"
#include "../render/draw_set.h"
#include "tar_open.h"

/* Archive_ReadItem (1.0 0x100a8238, 1.2 0x10093d08) and Archive_ItemSize (1.0 0x100a8405, 1.2 0x10093ed5) were deleted
   as dead code. */

// FUNCTION: HGSIM 0x100a836e
int __cdecl Archive_Read(int index, const char *key, uint32_t sub, void *buffer)
{
    int n;
    int got;

    if ((sub & 0xffff) < 0xf000)
        return -1;  /* 1.2 read the archive (Archive_ReadItem, deleted) */
    n = Tar_SeekEntry(g_archiveTable, (int)((sub & 0xffff) - 0xf000));
    if (n == -1)
        return -1;
    got = Tar_Read(g_archiveTable, buffer, (uint32_t)n);
    Tar_AfterRead();
    if (got != n)
        return -1;
    return 0;
}
