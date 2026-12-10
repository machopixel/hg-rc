#include "../world/cell_insert.h"
#include "../view/view.h"
#include "access.h"
#include "../data/sim9.h"
#include "../gear/anim_frame.h"
#include "rect_scale_5.h"
#include "point_to.h"

/* Signed (num << 16) / den truncated toward zero, as the original's cdq/shld/idiv does (it traps where this wraps). */
static int32_t DivShifted16(int32_t num, int32_t den)
{
    uint32_t nmag = num < 0 ? 0u - (uint32_t)num : (uint32_t)num;
    uint32_t dmag = den < 0 ? 0u - (uint32_t)den : (uint32_t)den;
    uint64_t n = (uint64_t)nmag << 16;
    uint64_t rem = 0, quot = 0;
    int i;

    if (dmag == 0)
        return 0;
    for (i = 47; i >= 0; i--) {
        rem = (rem << 1) | ((n >> i) & 1);
        if (rem >= dmag) {
            rem -= dmag;
            quot |= (uint64_t)1 << i;
        }
    }
    return (num < 0) != (den < 0) ? (int32_t)(0u - (uint32_t)quot) : (int32_t)(uint32_t)quot;
}

// FUNCTION: HGSIM 0x1008d07b
int32_t *__cdecl Point_ToFraction(const int32_t *in, int32_t *out)
{
    int32_t x = in[0];
    int32_t y;

    out[0] = DivShifted16(x, 0x13f);
    y = in[1];
    out[1] = DivShifted16(y, 0xc7);
    return out;
}
