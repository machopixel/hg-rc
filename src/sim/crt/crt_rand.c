#include "crt_ld12.h"
#include "../util/access.h"
#include "../data/crt.h"
#include "../data/crt9.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x101003a0
int __cdecl Crt_Rand(void)
{
    uint32_t seed = g_crtRandSeed * 214013u + 2531011u;

    g_crtRandSeed = seed;
    return (int)((seed >> 16) & 0x7fff);
}

// FUNCTION: HGSIM 0x1010cd90
int __cdecl Crt_SetMode(uint32_t fd, int mode)
{
    uint8_t *group;
    uint8_t *entry;
    uint8_t flags;
    uint32_t old;

    if (fd >= g_crtHandleCount) {
        g_crtErrno = 9;
        return -1;
    }
    group = g_crtHandleBlocks[(int32_t)fd >> 5];
    entry = BYTES(group) + (fd & 0x1f) * 8 + 4;
    flags = *entry;
    if ((flags & 1) == 0) {
        g_crtErrno = 9;
        return -1;
    }
    old = flags & 0x80;
    if (mode == 0x8000) {
        flags &= 0x7f;
    } else if (mode == 0x4000) {
        flags |= 0x80;
    } else {
        g_crtErrno = 0x16;
        return -1;
    }
    *entry = flags;
    return old != 0 ? 0x4000 : 0x8000;
}
