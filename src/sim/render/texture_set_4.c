#include "../util/util.h"
#include "../util/access.h"
#include "../data/readout.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/records10.h"
#include "texture_set_4.h"

// FUNCTION: HGSIM 0x1000711c
void __cdecl Texture_SetMode(short index, unsigned short value)
{
    TextureSlot *rec = &g_textureSlots[index];

    if (rec->flags != -2)
        rec->mode = value;
    if (rec->period == 0)
        rec->period = 0x2d;
}

// FUNCTION: HGSIM 0x100a88db
void __cdecl Scene_ResetSort(void)
{
    g_sortNext = g_sortBase;
    g_sortTop = g_sortBase + g_sortArenaBytes - 0x30;
}
