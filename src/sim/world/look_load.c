#include "../fx/palette_load.h"
#include "../data/looknode.h"
#include "emitter_init.h"
#include "look_alloc.h"
#include "../hud/ai_choose.h"
#include "str_compare.h"
#include "cache_release.h"
#include "../hud/cache_load.h"
#include "../data/wtb.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/cache_release.h"
#include "../files/lang_key.h"
#include "look_load.h"
static const char g_strTLTI[4] = "TLT";  /* TLT (was 0x101524cc; the original read it as g_strTLTH + 4) */
static const char g_strTLTH[4] = "TLT";  /* TLT (was 0x101524c8) */
static const char g_strTLTG[4] = "TLT";  /* TLT (was 0x101524c4) */
static const char g_strTLTF[4] = "TLT";  /* TLT (was 0x101524c0) */
static const char g_strTLTE[4] = "TLT";  /* TLT (was 0x101524bc) */
static const char g_strMLTI[4] = "MLT";  /* MLT (was 0x101524b8; the original read it as g_strMLTH + 4) */
static const char g_strMLTH[4] = "MLT";  /* MLT (was 0x101524b4) */
static const char g_strMLTG[4] = "MLT";  /* MLT (was 0x101524b0) */
static const char g_strMLTF[4] = "MLT";  /* MLT (was 0x101524ac) */
static const char g_strMLTE[4] = "MLT";  /* MLT (was 0x101524a8) */

/*
 * The loader of Look_LoadMlt / Look_LoadTlt: `tag` is the value the resource's dword +0 must have, `size` the
 * record size, `at` the offset of the dword and name inside a record, the four extension strings, the list and
 * the counter.
 */
/* ext0..ext4: the five extension texts the original passed as four addresses and the fourth + 4 (the next text in
   its data); the fifth is an argument of its own (the C texts are separate objects) */
/* the head of a look file (Look_Load): its tag, then the record count at +0x28;
   the records follow at +0x2c */
typedef struct LookFileHead {
    uint32_t tag;           /* +0x0 */
    uint8_t at04[0x24];
    int32_t count;          /* +0x28 */
} LookFileHead;
typedef char LookFileHead_Size[sizeof(LookFileHead) == 0x2c ? 1 : -1];

/* the .TLT parser: the file record's names and slot into the in-memory record, whose
   material link starts empty (the file's word is 0 in every record; 1.2 copied the 0) */
static void Tlt_Parse(void *mem, const uint8_t *file)
{
    TltRecord *t = (TltRecord *)mem;

    Mem_Move(t->material, file + offsetof(TltFileRecord, material), sizeof t->material);
    Mem_Move(t->name, file + offsetof(TltFileRecord, name), sizeof t->name);
    Mem_Move(&t->slot, file + offsetof(TltFileRecord, slot), sizeof t->slot);
    t->mlt = NULL;
}

/* `size` is the file record's size, `memSize` the in-memory record's; `parse` fills the in-memory record from the
   file record (0: a plain copy, the record holds no addresses) */
static int W8z_LoadList(const char *name, uint32_t tag, uint32_t size, uint32_t memSize,
                        void (*parse)(void *mem, const uint8_t *file), uint32_t at, const char *ext0, const char *ext1,
                        const char *ext2, const char *ext3, const char *ext4, void **list, uint32_t *counter)
{
    int loaded = 0;
    int32_t count = 0;
    uint32_t out = 0;
    const uint8_t *res;
    const uint8_t *src;
    LookNode *node;
    uint8_t *copy;
    int32_t i;

    if (g_listBlockA == 0 || g_listBlockB == 0)
        Look_AllocLists();
    res = (const uint8_t *)Cache_Load((char *)(name), (char *)ext0, (uint32_t *)(&out));
    if (res != 0) {
        if (((const LookFileHead *)res)->tag != tag) {
            Name_Release((const uint32_t *)name, ext1);
            Cache_Release((char *)(name), (char *)ext2);
            return 0;
        }
        count = ((const LookFileHead *)res)->count;
        src = res + sizeof(LookFileHead);
        for (i = 0; i < count; i++) {
            node = (LookNode *)Hg_HeapAlloc(g_heapCurrent, 1, sizeof(LookNode));
            Mem_Fill(node, 0, sizeof(LookNode));
            copy = (uint8_t *)Hg_HeapAlloc(g_heapCurrent, 1, memSize);
            if (parse != 0)
                parse(copy, src);
            else
                Mem_Move(copy, src, size);
            node->data = copy;
            Mem_Move(&node->key, copy + at, 4);
            Str_Copy(node->name, (const char *)copy + at);
            if (Look_Insert(node, list) == 0) {
                Hg_HeapFree(g_heapCurrent, 1, node);
                Hg_HeapFree(g_heapCurrent, 1, copy);
                *counter -= 1;
            }
            src += size;
        }
        loaded = 1;
        Name_Release((const uint32_t *)name, ext3);
        Cache_Release((char *)(name), (char *)ext4);
    }
    *counter += (uint32_t)count;
    return loaded;
}


// FUNCTION: HGSIM 0x100da805
int __cdecl Look_LoadMlt(const char *name)
{
    return W8z_LoadList(name, 0, 0x60, sizeof(MltRecord), 0, 0, g_strMLTE, g_strMLTF, g_strMLTG, g_strMLTH, g_strMLTI, g_lookItems, &g_lookListLoaded);
}

// FUNCTION: HGSIM 0x100daa08
int __cdecl Look_LoadTlt(const char *name)
{
    return W8z_LoadList(name, 1, sizeof(TltFileRecord), sizeof(TltRecord), Tlt_Parse, 0x20, g_strTLTE, g_strTLTF, g_strTLTG, g_strTLTH, g_strTLTI, g_lookList, &g_lookListLoadedB);
}
