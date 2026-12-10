#include "../world/hud_shake.h"
#include "access.h"
#include "../world/bits_of.h"
#include "../world/world_interp.h"
#include "../fx/palette_load.h"
#include "mat_from.h"

// FUNCTION: HGSIM 0x10060656
void __cdecl Mat_FromAngles(float *a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)
{
    Mat3_FromAngles(
        a1, Float_OfBits(a2), Float_OfBits(a3), Float_OfBits(a4), a5, a6, a7, 0);
}
