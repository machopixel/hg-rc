#include "../gear/net_on.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../data/groups.h"
#include "../data/hud.h"
#include "../data/gear.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "lang_map.h"

// FUNCTION: HGSIM 0x10048bd6
void __cdecl Lang_MapChar(uint8_t *p)
{
    int found = 0;
    int i;

    for (i = 0; i < 0xc; i += 2) {
        if (*p == g_langCharPairs[i]) {
            *p = g_langCharPairs[1 + i];
            found = 1;
            break;
        }
    }
    if (!found) {
        if (*p >= 0x2b && *p <= 0x3c)
            *p = g_langCharMaps.at_22[*p - 0x21];   /* 1.2 0x1003aac2: [c + 0x1011834d], the shift map from +0x18 */
        else if (*p >= 0x5b && *p <= 0x5d)
            *p = (uint8_t)(*p + 0x20);
    }
}
