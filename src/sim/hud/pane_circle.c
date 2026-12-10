#include "../render/palette_set.h"
#include "../view/screen_types.h"
#include "../../platform/picture.h"
#include "../world/hg_heap.h"
#include "../sound/gdi_set.h"
#include "../gear/gearword_low.h"
#include "../menu/screen_show.h"
#include "gfx_draw_2.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../gfx/gfx_draw_2.h"
#include "pane_circle.h"

typedef float HG_MAY_ALIAS w5b_f32;


/* The C library's _ftol: truncation toward zero to 64 bits, of which the low 32 are used. */
static int32_t Ftol(double value)
{
    return (int32_t)(int64_t)value;
}
