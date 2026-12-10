#include "render_take.h"
#include "../data/teximage.h"
#include "plugindisp_refresh.h"
#include "render_defs.h"
#include "model_get.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/debug.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../crt/str_compare.h"


// FUNCTION: HGSIM 0x10006ba7
int __cdecl Texture_Register(const char *name, int group, int value)
{
    char local[0x20];
    int slot = 0;
    int found = 0;

    Str_Copy(local, name);
    if (g_renderOptions.lightLevel != 0) {
        if ((signed char)local[0] == 'W' || (signed char)local[0] == 'w') {
            if ((signed char)local[1] == 'X' || (signed char)local[1] == 'x')
                local[1] = 'G';
        }
    }
    if (((int32_t)g_textureTableState) == -2)
        Texture_ResetAll();
    if (group == -1) {
        if (g_texGroups.groupRestart != 0) {
            g_texGroups.group = g_texGroups.group + 1;
            g_texGroups.groupRestart = 0;
        }
        group = ((int32_t)g_texGroups.group);
    }
    if (name == 0 || group < 0 || group >= 0x200)
        return -1;
    /* 1.2 (0x1000189d) loads nothing here in 3D mode: the preload loads the .TEX images */
    if ((signed char)W31_NAME(group, 0)[0] != 0) {
        g_texGroups.known = 1;
        while (!found) {
            slot++;
            if (slot >= 0x20)
                return -1;
            if ((signed char)W31_NAME(group, slot)[0] == 0)
                found = 1;
        }
    } else {
        g_texGroups.known = 0;
    }
    TFRAME(W31_NAME(group, slot))->image = 0;
    TFRAME(W31_NAME(group, slot))->value = (int16_t)value;
    TFRAME(W31_NAME(group, slot))->kind = 0;
    Str_Copy((char *)W31_NAME(group, slot), local);
    return 0;
}
