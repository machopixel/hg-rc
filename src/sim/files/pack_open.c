#include "../world/node_world.h"
#include "../data/filerec.h"
#include "../data/scenenode.h"
#include "../world/attach_free.h"
#include "../util/access.h"
#include "../world/cell_insert.h"
#include "../world/fns.h"
#include "../crt/crt_f_2.h"
#include "../crt/crt_f.h"
#include "../crt/heap_alloc.h"
#include "../world/matrix_to.h"
#include "../render/render_clip_3.h"
#include "../util/hudobj_init.h"
#include "../world/world_interp.h"
#include "../util/math_build.h"
#include "../world/node_find.h"
#include "../world/node_set_3.h"
#include "../world/keyboard_flush.h"
#include "../debug/debug_print.h"
#include "../data/scene.h"
#include "../data/records10.h"
#include "pack_open.h"

// FUNCTION: HGSIM 0x100ae64d
int __cdecl Pack_Open(FileRec *p, uint32_t a, uint32_t b)
{
    int r = Crt_FSeek(p->stream, a, b);

    if (r != 0)
        return r;
    p->pos = (uint32_t)Crt_FTell(p->stream);
    return 0;
}
