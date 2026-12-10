#include "../world/model_point.h"
#include "../data/unitparts.h"
#include "../util/access.h"
#include "../data/weapons.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "texture_set_2.h"

// FUNCTION: HGSIM 0x10006db8
int __cdecl Texture_SetGroup(int a, int b)
{
    TextureSlot *e;

    if (b == -1) {
        b = ((int32_t)g_texGroups.group);
        g_texGroups.groupRestart = 1;
    }
    if (b < 0 || b >= 0x200 || a < 0 || a >= 0x200)
        return 0;
    e = &g_textureSlots[a];
    e->group = (int16_t)b;
    e->flags = 1;
    e->mode = 1;
    e->frame = 0;
    if (g_texGroups.known != 0)
        e->period = 0x2d;
    return 1;
}
