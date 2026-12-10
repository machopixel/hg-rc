#include "../files/rect_to.h"
#include "rect_to.h"

/*
 * (value << 16) / divisor, the 64-bit signed division of the original (cdq,
 * shld, shl, idiv) done with 32-bit operations: with value = whole * divisor +
 * rest (both truncated toward zero, so of the same sign) the quotient is
 * whole * 65536 + rest * 65536 / divisor, and the second term fits easily.
 */
static int32_t Fraction(int32_t value, int32_t divisor)
{
    int32_t whole = value / divisor;
    int32_t rest = value % divisor;

    return (int32_t)((uint32_t)whole * 65536u + (uint32_t)(rest * 65536 / divisor));
}

// FUNCTION: HGSIM 0x1008cf1f
ScreenRect *__cdecl Rect_ToFraction(const ScreenRect *src, ScreenRect *dst)
{
    dst->left = Fraction(src->left, 0x13F);
    dst->top = Fraction(src->top, 0xC7);
    dst->right = Fraction(src->right, 0x13F);
    dst->bottom = Fraction(src->bottom, 0xC7);
    return dst;
}
