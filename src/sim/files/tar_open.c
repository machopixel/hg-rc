#include "../ai/ai_state.h"
#include "../data/tararchive.h"
#include "../data/crtstream.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../ai/nav_remove.h"
#include "../ai/entry_farther.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../ai/image_free.h"
#include "../misc/fns.h"
#include "../ai/entry_nearest.h"
#include "../ai/segment_compute.h"
#include <stdint.h>
#include "crt_str.h"
#include "../crt/crt_c.h"
#include "../crt/crt_f_2.h"
#include "../world/bits_of.h"
#include "../world/collide_segment.h"
#include "../ai/entry_collect.h"
#include "../ai/ai_state_2.h"
#include "../data/crt9.h"
#include "../data/strings9.h"
#include "../ai/entry_claim.h"
#include "../ai/nav_add.h"
#include "../crt/crt_str_2.h"
#include "tar_read_2.h"
#include "../util/segment_compute.h"
#include "../world/box_set.h"
#include "../world/grid_height.h"
#include "tar_open.h"
static const char g_strRbD[4] = "rb";  /* rb (was 0x10151cf0) */

// FUNCTION: HGSIM 0x100c6e27
TarArchive *__cdecl Tar_Open(const char *name)
{
    TarArchive *rec = Heap_Malloc(sizeof(TarArchive));

    if (rec == 0)
        return 0;
    rec->file = Crt_FOpen(name, (g_strRbD));
    if (rec->file == 0) {
        /* Bug fix: 1.0 and 1.2 return without freeing the record (a leak per failed open) */
        Heap_FreeBlock((void *)rec);
        return 0;
    }
    rec->count = 0;
    Tar_ReadIndex(rec);
    return rec;
}

// FUNCTION: HGSIM 0x100c6fbd
int __cdecl Tar_Read(TarArchive *rec, void *buffer, uint32_t n)
{
    uint32_t got = Crt_FRead(buffer, 1, n, (rec->file));

    if (got != n)
        return -1;
    return (int)got;
}
