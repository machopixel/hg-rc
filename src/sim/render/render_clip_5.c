#include "../world/node_world.h"
#include "../data/scenenode.h"
#include "../world/attach_free.h"
#include "../util/access.h"
#include "../world/cell_insert.h"
#include "../world/fns.h"
#include "../crt/crt_f_2.h"
#include "../crt/crt_f.h"
#include "../crt/heap_alloc.h"
#include "../world/matrix_to.h"
#include "render_clip_3.h"
#include "../util/hudobj_init.h"
#include "../world/world_interp.h"
#include "../util/math_build.h"
#include "../world/node_find.h"
#include "../world/node_set_3.h"
#include "../world/keyboard_flush.h"
#include "../debug/debug_print.h"
#include "../data/scene.h"
#include "../data/records10.h"
#include "render_clip_5.h"

// FUNCTION: HGSIM 0x100a6009
ProjVertex *__cdecl Render_ClipEdgeNearCall(SceneVertex *a, SceneVertex *b)
{
    return Render_ClipEdgeNear(a, (const uint32_t *)(0), b, (const uint32_t *)(0));
}
