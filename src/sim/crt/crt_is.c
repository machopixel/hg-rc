#include "crt_is.h"
#include "../util/access.h"
#include "crt_str.h"
#include "../data/crt.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x10107080
uint32_t __cdecl Crt_IsATty(unsigned handle)
{
    uint8_t *block;

    if (handle >= g_crtHandleCount)
        return 0;
    block = g_crtHandleBlocks[(int32_t)handle >> 5];
    return U8(block, (handle & 0x1F) * 8 + 4) & 0x40;
}
