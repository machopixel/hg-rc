#include "../fx/fx_step_2.h"
#include "access.h"
#include "../world/bits_of.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_to.h"
#include "../data/renderconst.h"
#include "../data/crt9.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "segment_slab.h"


// FUNCTION: HGSIM 0x1009ffad
char *__cdecl Str_CopyUpper(char *dst, const char *src)
{
    int32_t n = (int32_t)Str_Length(src);
    int32_t i;

    for (i = 0; i < n; i++) {
        int c = (signed char)src[i];
        int letter;

        if (g_crtMbCurMax > 1)
            letter = Crt_IsCType(c, 0x103);
        else
            letter = U16(((const uint8_t *)g_crtCtypeAt[0]), (uint8_t)c * 2) & 0x103; /* unsigned index: 1.2 used the signed character */
        if (letter != 0)
            dst[i] = (char)Crt_ToLower(c);
        else
            dst[i] = src[i];
    }
    dst[i] = 0;
    return dst + i;
}

// FUNCTION: HGSIM 0x1009cfd4
int __cdecl Segment_SlabClip(float p, float d, float lo, float hi, uint32_t *outNear, uint32_t *outFar)
{
    float t1, t2;

    if (!(W7O_CALL_100fcb70((double)d) >= (double)g_renderTinyC)) {
        if (!(p >= lo))
            return 1;
        if (p > hi)
            return 1;
        t1 = Float_OfBits(0xff7fc99eu);     /* -3.4e38 */
        t2 = Float_OfBits(0x7f7fc99eu);     /* 3.4e38 */
    } else {
        float a = (float)((double)lo - (double)p);
        float b = (float)((double)hi - (double)p);

        t1 = (float)((double)a / (double)d);
        t2 = (float)((double)b / (double)d);
    }
    if (t1 > t2) {
        *(u32a *)outNear = Bits_OfFloat(t2);
        *(u32a *)outFar = Bits_OfFloat(t1);
    } else {
        *(u32a *)outNear = Bits_OfFloat(t1);
        *(u32a *)outFar = Bits_OfFloat(t2);
    }
    return 0;
}
