#include "../fx/node_set.h"
#include "../data/scenenode.h"
#include "../world/node_next.h"
#include "draw_alloc.h"
#include "../world/hg_heap.h"
#include "../world/str_compare.h"
#include "../world/hudobj_hide.h"
#include "../world/cell_relink.h"
#include "../ai/tar_entry.h"
#include "../crt/hg_winheap.h"
#include "../crt/crt_ch.h"
#include "../world/matrix_to.h"
#include "../world/node_set_3.h"
#include "../crt/crt_c.h"
#include "../data/scene.h"
#include "../data/game9.h"
#include "archive_item.h"
#include "file_write.h"
#include "tar_entry.h"

// FUNCTION: HGSIM 0x100a8068
int __cdecl Archive_FindItem(int a, const char *b, int c)
{
    uint32_t word = (uint32_t)c & 0xffff;

    if (word < 0xf000)
        return 0;   /* 1.2 looked in the archive (Archive_ItemPos, deleted): not found */
    return Tar_EntryOffset(g_archiveTable, (int)((word - 0xf000u) & 0xffff));
}
