#include "../misc/fns_1004.h"
#include "../data/camera.h"
#include "../data/state9.h"
#include "state.h"

// FUNCTION: HGSIM 0x100448cd
void __cdecl Camera_SetMode(int mode)
{
    if (*((int *)&g_missionOver) != 0) {
        if (g_cameraState.lockedMode == -1)
            g_cameraState.lockedMode = 1;
        mode = g_cameraState.lockedMode;
    }
    *((int *)&g_camMotion.mode) = mode;
}

// FUNCTION: HGSIM 0x100448ff
int __cdecl Camera_Mode(void)
{
    return *((int *)&g_camMotion.mode);
}

// FUNCTION: HGSIM 0x10044992
int __cdecl Camera_CopyRecord(const uint32_t *src, uint32_t *dst)
{
    /* volatile keeps the original's word-by-word order if the two overlap */
    const volatile uint32_t *s = src;
    volatile uint32_t *d = dst;

    if (dst == 0 || src == 0)
        return 0;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = 1;
    return 1;
}
