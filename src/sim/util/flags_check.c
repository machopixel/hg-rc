#include <string.h>
#include "../ai/group_profile.h"
#include "../misc/fns_1004.h"
#include "access.h"
#include "../data/groups.h"
#include "../data/input.h"
#include "../data/pool.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "flags_check.h"

// FUNCTION: HGSIM 0x1005436d
int __cdecl Flags_CheckList(int32_t n, const InputChordKey *entries)
{
    int32_t i;

    for (i = 0; i < n; i++) {
        const InputChordKey *e = &((const InputChordKey *)entries)[i];    /* {the address of a flags word, a mask, 1: none may be set} */
        uint32_t bits = *(const u32a *)e->word & e->mask;

        if (e->up == 1) {
            if (bits != 0)
                return 0;
        } else if (bits == 0) {
            return 0;
        }
    }
    return 1;
}
