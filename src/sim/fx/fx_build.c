#include "view_request.h"
#include "../util/access.h"
#include "../data/fxdata.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x100905e8
void __cdecl Fx_BuildTables(void)
{
    int i;

    for (i = 0; i < 0x10; i++)
        ((u32a *)g_fxTables.cubes)[i] = (uint32_t)(i * 10 * i * i);
    for (i = 0; i < 0xf; i++)
        (g_fxFades.fade16)[i] = (uint8_t)(0xfe - i);
    (g_fxFades.fade16)[0xf] = 0xf0;
    for (i = 0; i < 0x10; i++)
        g_fxTables.shrinkA[i] = (uint8_t)((0xf - i) / 4);
    for (i = 0; i < 4; i++)
        (g_fxTables.fade1f)[i] = (uint8_t)(0x1f - i);
    for (i = 0; i < 4; i++)
        (g_fxFades.fade17)[i] = (uint8_t)(0x17 - i);
    for (i = 0; i < 4; i++)
        g_fxTables.shadeB[i] = (uint8_t)(0x27 - i);
    for (i = 0; i < 0x10; i += 2) {
        g_fxTables.frameRows.rows[0][i] = (uint32_t)(0x5f - i / 2);
        g_fxTables.frameRows.rows[0][i + 1] = (uint32_t)(0x5f - i / 2);
    }
    for (i = 0; i < 0x10; i += 2) {
        g_fxTables.frameRows.rows[1][i] = (uint32_t)(i + 0x78);
        g_fxTables.frameRows.rows[1][i + 1] = (uint32_t)(i + 0x78);
    }
    for (i = 0; i < 0x10; i++)
        g_fxTables.shadeC[i] = (uint8_t)(0xf7 - i / 2);
    for (i = 0; i < 0x10; i++)
        g_fxTables.shrinkB[i] = (uint8_t)((0xf - i) / 4);
    for (i = 0; i < 0x10; i++)
        g_fxTables.smokeShade[i] = (uint8_t)(0x1f - i / 2);
    for (i = 0; i < 0x10; i++)
        (g_fxTables.fadeF0)[i] = (uint8_t)(i + 0xf0);
    for (i = 0; i < 0xf; i++)
        (g_fxFades.fade15)[i] = (uint8_t)(0xfe - i);
    (g_fxFades.fade15)[i] = 0xf0;
    for (i = 0; i < 8; i++)
        (g_fxFades.fadeDe)[i] = (uint8_t)(0xde - i);
}
