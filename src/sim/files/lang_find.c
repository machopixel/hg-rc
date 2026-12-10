#include "../menu/lang_find.h"
#include "../data/langtable.h"
#include "../util/access.h"
#include "cache_compare.h"
#include "../crt/crt_fmt.h"
#include "lang_find.h"
#include "../util/str_compare.h"

// FUNCTION: HGSIM 0x100b7834
const char *__cdecl Lang_Find(const LangTable *table, const char *key)
{
    const char *search_key = key;
    const LangPair *found;

    if (table != 0) {
        found = Search_Binary(&search_key, (uint8_t *)table->pairs, table->count, (uint32_t)sizeof(LangPair), (int(__cdecl *)(const void *, const void *))(((uint8_t *)(uintptr_t)Str_CompareIndirect)));
        if (found != 0)
            key = found->translated;
    }
    return key;
}
