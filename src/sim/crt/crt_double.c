#include "crt_double.h"

// FUNCTION: HGSIM 0x101003d0
int __cdecl Math_AbsInt_101003d0(int value)
{
    return value < 0 ? (int)(0u - (unsigned)value) : value;
}
