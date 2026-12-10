#include "../ai/ai_state.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../ai/nav_remove.h"
#include "../ai/entry_farther.h"
#include "access.h"
#include "util.h"
#include "../ai/image_free.h"
#include "../misc/fns.h"
#include "../ai/entry_nearest.h"
#include "../ai/segment_compute.h"
#include <stdint.h>
#include "../files/crt_str.h"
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
#include "../files/tar_read_2.h"
#include "segment_compute.h"
#include "../world/box_set.h"
#include "../world/grid_height.h"
#include "str_parse.h"

static int is_space(const char *s)
{
    if (g_crtMbCurMax > 1)
        return Crt_IsCType((int)(signed char)*s, 8);
    return (int)(U16(((const uint8_t *)g_crtCtypeAt[0]), (uint32_t)(int32_t)(uint8_t)*s * 2) & 8); /* unsigned index: 1.2 used the signed character */
}

// FUNCTION: HGSIM 0x100c6b30
int __cdecl Str_ParseOctal(int n, const char *s)
{
    int value;

    while (is_space(s) != 0) {
        s++;
        n--;
        if (n <= 0)
            return -1;
    }
    value = 0;
    while (n > 0 && *s >= '0' && *s <= '7') {
        value = (value << 3) | (*s - '0');
        s++;
        n--;
    }
    if (n > 0 && *s != 0 && is_space(s) == 0)
        return -1;
    return value;
}
