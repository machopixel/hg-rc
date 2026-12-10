#include "../files/cache_compare.h"
#include "../world/str_compare.h"
#include "access.h"
#include "../crt/str_compare.h"
#include "str_compare.h"

// FUNCTION: HGSIM 0x100b6b87
int __cdecl Str_CompareIndirect(const char *const *a, const char *const *b)
{
    return Str_Compare(*a, *b);
}
