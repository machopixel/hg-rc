#include "cache_compare.h"
#include "../data/ptrarray.h"
#include "../data/cachetype.h"
#include "../data/pack.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../crt/str_compare.h"

// FUNCTION: HGSIM 0x100b971d
int __cdecl Cache_CompareTypeKey(const CacheType *a, const char *b)
{
    return Str_CompareN(a->name, b, 4);
}

// FUNCTION: HGSIM 0x100b9db0
int __cdecl Cache_CompareTypes(const CacheType *a, const CacheType *b)
{
    return Str_CompareN(a->name, b->name, 4);
}

// FUNCTION: HGSIM 0x100bcb52
const PackTypeList *__cdecl Pack_FindString(const char *key, const struct PtrArray *list)
{
    int i;

    for (i = 0; i < list->count; i++) {
        const PackTypeList *s = PARR_ITEM(list, i);

        if (Str_CompareN(key, s->tag, 4) == 0)
            return s;
    }
    return 0;
}

// FUNCTION: HGSIM 0x100bcba7
int __cdecl Pack_CompareNames(const char *a, const char *b)
{
    return Str_CompareN(a, b, 8);
}

// FUNCTION: HGSIM 0x100bccff
void __cdecl Path_ReplaceExtension(char *path, const char *ext)
{
    int len = (int)Str_Length(path);
    char *p = path + len;

    while (len != 0) {
        if (*p == '.') {
            Str_Copy(p + 1, ext);
            return;
        }
        p--;
        len--;
    }
}
