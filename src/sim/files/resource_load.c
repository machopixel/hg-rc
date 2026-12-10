#include "resource_load.h"
#include "../util/access.h"
#include "../crt/crt_ch.h"
#include "camera_mode.h"
#include "../world/str_compare.h"
#include "../world/cache_release.h"
#include "../hud/cache_load.h"
#include "../hud/ai_choose.h"
#include "../gear/heap_alloc.h"
#include "../crt/heap_alloc_3.h"
#include "../crt/str_compare.h"
#include "cache_load.h"
#include "cache_release.h"
#include "lang_key.h"
#include "path_in.h"


// FUNCTION: HGSIM 0x100b8d6c
void *__cdecl Resource_Load(int16_t *key, const char *table, const char *ext, int unused, uint32_t *size,
                           const uint32_t *copy)
{
    char name[9];
    int16_t loose = 0;      /* the original leaves this word unset on the cache path */
    void *data, *cached;
    int fd, i;

    (void)unused;
    data = Cache_Load((char *)(key + 1), (char *)(table), size);
    if (data == 0) {
        loose = -1;
        /* the original appends the extension (strncat, 4) to 8 never-written bytes: taken as empty here */
        for (i = 0; i < 4 && ext[i] != 0; i++)
            name[i] = ext[i];
        name[i] = 0;
        fd = File_ReadAll(Path_InFolder(name), size, (void **)&data, (const uint32_t *)(0));
        if (fd == -1)
            data = 0;
        else
            Crt_Close(fd);
    }
    if (data != 0 && copy != 0 && (int32_t)*size > 0) {
        cached = data;
        data = Heap_AllocRaw(*size);
        if (data != 0)
            Mem_Move(data, cached, *size);
        Name_Release((const uint32_t *)(key + 1), (const char *)(table));
        Cache_Release((char *)(key + 1), (char *)(table));
    }
    key[0] = loose;
    return data;
}
