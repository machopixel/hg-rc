#include "../view/camera_path.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/camera.h"
#include "../data/netgame.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "cheat_matches.h"

// FUNCTION: HGSIM 0x10048762
int __cdecl Cheat_Matches(const char *s)
{
    int len = (int)Str_Length(s);
    const char *table = (const char *)((uint8_t *)((uint8_t *)g_keyRepeatQueue + 0x3e));
    const char *p = s + len - 1;

    while (len != 0) {
        if ((int)(int8_t)*table != ((int)(int8_t)*p ^ 9))
            return 0;
        len--;
        p--;
        table--;
    }
    return 1;
}

// FUNCTION: HGSIM 0x100487d0
void __cdecl Cheat_DecodeTexts(void)
{
    int i;

    for (i = 0; i < 0x10; i++) {
        const CheatCode *record = CHEAT(i);
        int field;

        for (field = 0; field < 2; field++) {
            char *str = (char *)BYTES(field == 0 ? record->on : record->off);
            int len, j;

            if (str == 0)
                continue;
            len = (int)Str_Length(str);
            for (j = 0; j < len; j++)
                str[j] = (char)(str[j] ^ 0xa);
        }
    }
}
