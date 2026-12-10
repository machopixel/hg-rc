#include "../misc/world_count.h"
#include "access.h"
#include "../data/world.h"
#include "../data/screen9.h"
#include "rect_scale_6.h"

/* 16.16 multiply, rounded: the 64-bit product shifted right 16 plus the last bit shifted out (shrd / adc). */
static int32_t FixMul(int32_t a, int32_t b)
{
    int64_t p = (int64_t)a * b;

    return (int32_t)((uint32_t)(p >> 16) + (uint32_t)((p >> 15) & 1));
}

