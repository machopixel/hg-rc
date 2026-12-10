#include "../hud/cache_load.h"
#include "../data/crtstream.h"
#include "cache_compare.h"
#include "array_binary.h"
#include "ai_partner.h"
#include "ptrarray_create.h"
#include "../util/access.h"
#include "../world/str_compare.h"
#include "crt_str.h"
#include "../crt/crt_c.h"
#include "../crt/crt_fmt.h"
#include "../crt/crt_get_2.h"
#include "../crt/hg_rest.h"
#include "crt_f.h"
#include "../crt/crt_f_2.h"
#include "../data/pack.h"
#include "../gear/heap_alloc.h"
#include "../data/game9.h"
#include "../data/strings10.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "cache_load.h"
#include "pack_read.h"
#include "../misc/ptrarray_create.h"
#include "../win/win_unpack.h"
static const char g_strTagMapArray[16] = "tag->mapArray";  /* tag->mapArray (was 0x10151608) */
static const char g_strTagB[4] = "tag";  /* tag (was 0x1015168c) */
static const char g_strTag[4] = "tag";  /* tag (was 0x101515e4) */
static const char g_strRbF[4] = "rb";  /* rb (was 0x1015156c) */
static const char g_strPmaArray[12] = "pmaArray";  /* pmaArray (was 0x10151638) */
static const char g_strMapTypeList[12] = "mapTypeList";  /* mapTypeList (was 0x101515b8) */
static const char g_strItemG[8] = "item";  /* item (was 0x10151544) */
static const char g_strItemF[8] = "item";  /* item (was 0x101514f0) */
static const char g_strFmtSFmtC[8] = "%s%c";  /* %s%c (was 0x1015154c) */
static const char g_strData[8] = "data";  /* data (was 0x10151664) */
static const char g_strCompBufferB[12] = "compBuffer";  /* compBuffer (was 0x10151518) */
static const char g_strCompBuffer[12] = "compBuffer";  /* compBuffer (was 0x101514c4) */
static const char g_strCProjxCodeSimMemSysfileCK[20] = "C:\\hg\\Mem\\sysfile.c";  /* C:\\projx\\Code\\sim\\Mem\\sysfile.c (was 0x1015166c) */
static const char g_strCProjxCodeSimMemSysfileCJ[20] = "C:\\hg\\Mem\\sysfile.c";  /* C:\\projx\\Code\\sim\\Mem\\sysfile.c (was 0x10151644) */
static const char g_strCProjxCodeSimMemSysfileCI[20] = "C:\\hg\\Mem\\sysfile.c";  /* C:\\projx\\Code\\sim\\Mem\\sysfile.c (was 0x10151618) */
static const char g_strCProjxCodeSimMemSysfileCH[20] = "C:\\hg\\Mem\\sysfile.c";  /* C:\\projx\\Code\\sim\\Mem\\sysfile.c (was 0x101515e8) */
static const char g_strCProjxCodeSimMemSysfileCG[20] = "C:\\hg\\Mem\\sysfile.c";  /* C:\\projx\\Code\\sim\\Mem\\sysfile.c (was 0x101515c4) */
static const char g_strCProjxCodeSimMemSysfileCF[20] = "C:\\hg\\Mem\\sysfile.c";  /* C:\\projx\\Code\\sim\\Mem\\sysfile.c (was 0x10151598) */
static const char g_strCProjxCodeSimMemSysfileCE[20] = "C:\\hg\\Mem\\sysfile.c";  /* C:\\projx\\Code\\sim\\Mem\\sysfile.c (was 0x10151570) */
static const char g_strCProjxCodeSimMemSysfileCD[20] = "C:\\hg\\Mem\\sysfile.c";  /* C:\\projx\\Code\\sim\\Mem\\sysfile.c (was 0x10151524) */
static const char g_strCProjxCodeSimMemSysfileCC[20] = "C:\\hg\\Mem\\sysfile.c";  /* C:\\projx\\Code\\sim\\Mem\\sysfile.c (was 0x101514f8) */
static const char g_strCProjxCodeSimMemSysfileCB[20] = "C:\\hg\\Mem\\sysfile.c";  /* C:\\projx\\Code\\sim\\Mem\\sysfile.c (was 0x101514d0) */
static const char g_strCProjxCodeSimMemSysfileC[20] = "C:\\hg\\Mem\\sysfile.c";  /* C:\\projx\\Code\\sim\\Mem\\sysfile.c (was 0x101514a4) */
static const char g_strBuffer[8] = "buffer";  /* buffer (was 0x10151590) */


#define ASSERT_AT(expr, file, line) Crt_Assert((expr), (file), line)
#define PACK_FILE g_pack.file

// FUNCTION: HGSIM 0x100bc70d
void *__cdecl Pack_ReadItem(uint32_t pos, uint32_t *size, uint32_t *packed, char *name, char *ext)
{
    PackItemHeader header;
    uint32_t method;
    void *out;
    void *temp;
    int failed;

    Crt_FSeek(PACK_FILE, pos, 0);
    Crt_FRead(&header, 1, sizeof(header), PACK_FILE);
    if (name != 0)
        Str_CopyN(name, header.name, 8);
    if (ext != 0) {
        Str_CopyN(ext, header.ext, 4);
        ext[3] = 0;
    }
    method = header.method;
    *size = header.size;
    *packed = header.packed;
    if (method == 0) {
        if (g_heapUnpack != 0)
            g_heapCurrent = g_heapUnpack;
        out = Heap_Malloc(*packed);
        if (out == 0)
            ASSERT_AT(g_strItemG, g_strCProjxCodeSimMemSysfileCD, 0x1c7);
        g_heapCurrent = g_heapDefault;
        g_heapUnpack = 0;
        Crt_FRead(out, 1, *packed, PACK_FILE);
        return out;
    }
    if (g_replayBuffer != 0 && (int32_t)*packed < g_replayBufferSize) {
        Crt_FRead((void *)(uintptr_t)g_replayBuffer, 1, *packed, PACK_FILE);
        if (g_heapUnpack != 0)
            g_heapCurrent = g_heapUnpack;
        out = Heap_Malloc(*size);
        if (out == 0)
            ASSERT_AT(g_strCompBuffer, g_strCProjxCodeSimMemSysfileC, 0x177);
        failed = Pack_Unpack(g_pack.unpackers[method].kind, out, size, (const void *)g_replayBuffer, *packed);
        if (failed != 0) {
            if (out != 0)
                Heap_FreeBlock((void *)out);
            g_heapCurrent = g_heapDefault;
            g_heapUnpack = 0;
            return 0;
        }
        g_heapCurrent = g_heapDefault;
        g_heapUnpack = 0;
        return out;
    }
    temp = Heap_Malloc(*packed);
    if (temp == 0)
        ASSERT_AT(g_strItemF, g_strCProjxCodeSimMemSysfileCB, 0x18d);
    Crt_FRead(temp, 1, *packed, PACK_FILE);
    if (g_heapUnpack != 0)
        g_heapCurrent = g_heapUnpack;
    out = Heap_Malloc(*size);
    if (out == 0)
        ASSERT_AT(g_strCompBufferB, g_strCProjxCodeSimMemSysfileCC, 0x195);
    failed = Pack_Unpack(g_pack.unpackers[method].kind, out, size, (const void *)temp, *packed);
    g_heapCurrent = g_heapDefault;
    if (temp != 0)
        Heap_FreeBlock((void *)temp);
    if (failed != 0) {
        if (g_heapUnpack != 0)
            g_heapCurrent = g_heapUnpack;
        if (out != 0)
            Heap_FreeBlock((void *)out);
        g_heapCurrent = g_heapDefault;
        g_heapUnpack = 0;
        return 0;
    }
    return out;
}

// FUNCTION: HGSIM 0x100bca49
void *__cdecl Pack_Find(const char *name, const char *ext, uint32_t *outSize)
{
    char key[8];
    uint32_t size;
    uint32_t unused;
    const PackTypeList *list;
    const PackEntry *e;

    Crt_SPrintf(key, (g_strFmtSFmtC), ext, (int)(int8_t)g_pack.language);
    list = Pack_FindString(key, g_pack.types);
    if (list == 0) {
        list = Pack_FindString(ext, g_pack.types);
        if (list == 0)
            return 0;
    }
    e = Array_BinarySearch(list->entries, (const void *)name,
                     ((ArrayCompareFn)Pack_CompareNames));
    if (e == 0) {
        list = Pack_FindString(ext, g_pack.types);
        if (list == 0)
            return 0;
        e = Array_BinarySearch(list->entries, (const void *)name,
                         ((ArrayCompareFn)Pack_CompareNames));
        if (e == 0)
            return 0;
    }
    if (outSize != 0)
        return Pack_ReadItem(e->pos, outSize, &unused, 0, 0);
    return Pack_ReadItem(e->pos, &size, &unused, 0, 0);
}

/* the next word of the directory, and the cursor past it */
static uint32_t Next32(uint8_t **p)
{
    uint32_t v = *(const u32a *)(const void *)*p;

    *p += 4;
    return v;
}

// FUNCTION: HGSIM 0x100bcd61
int __cdecl Pack_ReadDirectory(const char *name)
{
    char type[5];
    CrtStream *f;
    uint8_t *buf;
    uint8_t *p;
    uint32_t files, types, i;
    uint8_t *rec;
    const PackTypeList *list;
    int32_t len;

    f = Crt_FOpen(name, (g_strRbF));
    if (f == 0)
        return 0;
    len = File_GetLength((uint32_t)f->file);
    buf = (uint8_t *)Heap_Malloc((uint32_t)len);
    if (buf == 0)
        ASSERT_AT(g_strBuffer, g_strCProjxCodeSimMemSysfileCE, 0xeb);
    Crt_FRead(buf, 1, (uint32_t)len, f);
    p = buf;
    files = Next32(&p);
    types = Next32(&p);
    g_pack.types = PtrArray_CreateSized((int)types);
    if (g_pack.types == 0)
        ASSERT_AT(g_strMapTypeList, g_strCProjxCodeSimMemSysfileCF, 0xf8);
    for (i = 0; i < types; i++) {
        rec = (uint8_t *)Heap_Malloc(sizeof(PackTypeList));
        if (rec == 0)
            ASSERT_AT(g_strTag, g_strCProjxCodeSimMemSysfileCG, 0xfe);
        Str_CopyN((char *)rec, (const char *)p, 4);
        p += 4;
        ((PackTypeList *)(void *)rec)->entries = PtrArray_CreateSized((int)Next32(&p));
        if (((PackTypeList *)(void *)rec)->entries == 0)
            ASSERT_AT(g_strTagMapArray, g_strCProjxCodeSimMemSysfileCH, 0x103);
        PtrArray_Insert(g_pack.types, rec, 0);
    }
    g_pack.groupCount = Next32(&p);
    if (g_pack.groupCount != 0) {
        g_pack.groups = Heap_Malloc(g_pack.groupCount * sizeof(PackGroup));
        if (g_pack.groups == 0)
            ASSERT_AT(g_strPmaArray, g_strCProjxCodeSimMemSysfileCI, 0x10e);
    } else {
        g_pack.groups = 0;
    }
    for (i = 0; i < g_pack.groupCount; i++) {
        Str_CopyN(PACK_GROUP(i)->tag, (const char *)p, 4);
        p += 4;
        PACK_GROUP(i)->pos = Next32(&p);
        PACK_GROUP(i)->count = Next32(&p);
    }
    g_pack.unpackerCount = Next32(&p);
    for (i = 1; i < g_pack.unpackerCount + 1; i++) {
        Str_CopyN(g_pack.unpackers[i].name, (const char *)p, 0x10);
        p += 0x10;
    }
    for (i = 0; i < files; i++) {
        rec = (uint8_t *)Heap_Malloc(sizeof(PackEntry));
        if (rec == 0)
            ASSERT_AT(g_strData, g_strCProjxCodeSimMemSysfileCJ, 0x12d);
        Str_CopyN((char *)rec, (const char *)p, 8);
        p += 8;
        Str_CopyN(type, (const char *)p, 4);
        type[4] = 0;
        p += 4;
        ((PackEntry *)(void *)rec)->pos = Next32(&p);
        p += 4;
        list = Pack_FindString(type, g_pack.types);
        if (list == 0)
            ASSERT_AT(g_strTagB, g_strCProjxCodeSimMemSysfileCK, 0x140);
        PtrArray_Insert(list->entries, rec, 0);
    }
    Heap_FreeBlock((void *)buf);
    Crt_FClose(f);
    return 1;
}
