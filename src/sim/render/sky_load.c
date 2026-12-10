#include "sky_load.h"
#include "../data/crtstream.h"
#include "../util/access.h"
#include "light_set.h"
#include "../files/file_read.h"
#include "../fx/fx_step_2.h"
#include "../world/str_compare.h"
#include "../crt/crt_str.h"
#include "../files/crt_str.h"
#include "../files/crt_f.h"
#include "../crt/crt_str_2.h"
#include "../libm/hg_math.h"
#include "../data/pool.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../crt/str_compare.h"
#include "../util/segment_slab.h"

/* the DLL's C library sqrt (0x100fca04), on a double */
#define W12_SQRT hg_sqrt

/* 1.2's coloured light (SKYGND.PAR "hambient", "l1", "l2", "gl"; 1.2 0x1008ceab): the ambient colour (1.2
   0x10138d20), light 1's colour (0x10138d38) and unit direction (0x10138d2c), light 2's (0x10138d58 / 0x10138d4c)
   and the global light's colour (0x10138d6c); colours 0..255 */
int32_t g_w33Ambient[3], g_w33Light1[3], g_w33Light2[3], g_w33Global[3];
float g_w33Light1Dir[3], g_w33Light2Dir[3], g_w33Light1Cam[3], g_w33Light2Cam[3];

/* 1.2's line format (0x1011fa6c): 1.0's and the four new keys */
static const char kW33SkyFormat[] =
    "mission=%4s globalintensity=%d hardwareintensity=%d hardwareambient=%d gintensity=%d gambient=%d "
    "skytexture=%s horizontexture=%s hardwarehorizon=%s horizontile=%f skycolor=%d,%d,%d,%d,%d,%d fogswitch=%d "
    "fogcolor=%d,%d,%d,%d skyspeed=%f density=%f,%f,%f hambient=%d,%d,%d l1=%d,%d,%d,%d,%d,%d "
    "l2=%d,%d,%d,%d,%d,%d gl=%d,%d,%d";

/* 1.2: a light's direction made a unit vector, kept as it was when its length is below 1e-7 */
static void W12_UnitDir(float *out, int32_t x, int32_t y, int32_t z)
{
    double s = W12_SQRT((double)(int32_t)((uint32_t)x * (uint32_t)x + (uint32_t)y * (uint32_t)y +
                                          (uint32_t)z * (uint32_t)z));
    float len = (float)s;

    if (!(hg_fabs(s) >= 1.0000000116860974e-07))  /* fcomp / test ah, 1: below or unordered skips */
        return;
    out[0] = (float)((double)x / (double)len);
    out[1] = (float)((double)y / (double)len);
    out[2] = (float)((double)z / (double)len);
}

static int32_t W12_Byte(int32_t c)
{
    if (c < 0)
        c = 0;
    if (c > 0xff)
        c = 0xff;
    return c;
}

typedef union {
    float f;
    uint32_t u;
} W12SkyBits;

// FUNCTION: HGSIM 0x100a0063
void __cdecl Sky_Load(const char *mission)
{
    char key[32];
    char line[0x200];
    /* the sscanf targets on the stack; start values: 0 / empty unless the original sets them */
    char name[32] = {0}, horizon[32] = {0};
    int32_t intensity = 0x80, hwIntensity = 0x80, hwAmbient = 0, gIntensity = 0, gAmbient = 0;
    int32_t sky1 = 0, sky3 = 0, sky4 = 0, sky5 = 0, sky6 = 0;
    uint32_t density1 = 0, density2 = 0, density3 = 0;
    int32_t dir1[3] = {0, 0, 0}, dir2[3] = {0, 0, 0};
    CrtStream *fp;
    W12SkyBits v;

    g_fogSwitch = 0;
    Str_CopyUpper(key, mission);
    fp = Crt_FOpen(g_skyFileName, g_skyFileMode);
    if (fp == 0)
        return;
    for (;;) {
        char *hash;

        if (File_ReadLine(fp, line, 0x200) == 0)
            return;
        hash = Crt_StrChr(line, 0x23);
        if (hash != 0)
            *hash = 0;
        if (line[0] == 0)
            continue;
        /* 1.2: its own format, with the four new keys */
        Crt_SScanF(line, kW33SkyFormat, name, &intensity, &hwIntensity, &hwAmbient, &gIntensity,
                     &gAmbient, g_skyTextureName, g_horizonTextureName, horizon, &g_sky.horizonTile,
                     &sky1, &g_sky.colourA, &sky3, &sky4, &sky5, &sky6, &g_fogSwitch,
                     &g_fogColourA, &g_fogColourB, &g_fogColourC,
                     &g_fogColourD, &g_sky.speed, &density1, &density2, &density3,
                     &g_w33Ambient[0], &g_w33Ambient[1], &g_w33Ambient[2], &g_w33Light1[0], &g_w33Light1[1],
                     &g_w33Light1[2], &dir1[0], &dir1[1], &dir1[2], &g_w33Light2[0], &g_w33Light2[1], &g_w33Light2[2],
                     &dir2[0], &dir2[1], &dir2[2], &g_w33Global[0], &g_w33Global[1], &g_w33Global[2]);
        if (Crt_StrNICmp((const uint8_t *)key, (const uint8_t *)name, 4) == 0)
            break;
    }
    W12_UnitDir(g_w33Light1Dir, dir1[0], dir1[1], dir1[2]);
    W12_UnitDir(g_w33Light2Dir, dir2[0], dir2[1], dir2[2]);
    intensity = hwIntensity;
    Str_Copy(g_horizonTextureName, horizon);
    g_camera->ambient = (uint16_t)hwAmbient;
    g_skyColour = (uint32_t)sky5;
    g_groundColour = (uint32_t)sky6;
    if (g_renderOptions.lightLevel != 0) {
        g_skyColour = 0xc0;
        g_groundColour = 0xdf;
        intensity = gIntensity;
        g_camera->ambient = (uint16_t)gAmbient;
    }
    if (sky4 > 0x100)
        sky4 = 0x100;
    v.f = (float)sky4;
    *(uint32_t *)&g_sky.scale = v.u;
    *(uint32_t *)&g_sky.drift = *(uint32_t *)&g_sky.scale;
    v.f = (float)((double)g_sky.radius / (double)g_sky.scale);
    *(uint32_t *)&g_sky.cell = v.u;
    Light_SetAmbient(intensity);
    *(uint32_t *)&g_fogDensity = density1;
    *(uint32_t *)&g_sky.fogStart = density3;
    *(uint32_t *)&g_fogFloor = density2;
    {
        int i;

        for (i = 0; i < 3; i++) {
            g_w33Ambient[i] = W12_Byte(g_w33Ambient[i]);
            g_w33Light1[i] = W12_Byte(g_w33Light1[i]);
            g_w33Light2[i] = W12_Byte(g_w33Light2[i]);
            g_w33Global[i] = W12_Byte(g_w33Global[i]);
        }
    }
}