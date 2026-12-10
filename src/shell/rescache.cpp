/*
 * The shell's resource cache (rescache.h), ported from 1.2 hgshell.dll as it is. Deviations:
 *   - the key of a name is its first 8 bytes with zeros after the end of the name; 1.2 read whatever followed the
 *     name in the caller's buffer, so the same name could land in another hash chain (a cache miss, never a wrong
 *     resource);
 *   - the processor check (0x101871e0) always answers not "GenuineIntel", so the clock is timeGetTime
 *     (Plat_TimeMs); the high half of the stamp is 0 (1.2 stored whatever edx held);
 *   - the pack's unpackers are ours by the DLL name (pkware.dll, zlib.dll; Unpack_Pkware, Unpack_Zlib) in place of
 *     LoadLibrary + GetProcAddress("Uncompress"); a method naming another DLL fails each entry packed with it (1.2
 *     slept and retried LoadLibrary for ever), as the sim's pack reader;
 *   - fixed 1.2 bugs: a language line without "language =" read an unset pointer (here 'X', the shipped value is
 *     read only when present and the missing-file answer 'X' otherwise); a CACHE.INI line with a word missing freed a
 *     type still in the list (here only a type made by that line is freed); a release or drop for a type that does
 *     not exist read through a null pointer (here 0); the index name was changed in the caller's string (here a copy).
 *   - lang.ini is read as Windows text mode reads it (a '\r' before the line end is dropped), so Linux and Mac read
 *     the same letter.
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>

#include "rescache.h"

extern "C" {
#include "../platform/plat.h"
#include "../sim/util/unpack.h"
}

/* 0x10189edf: a list of pointers with a fixed room (0xc bytes) */
struct ResList {
    int room;           /* +0 */
    int count;          /* +4 */
    void **items;       /* +8 */
};

/* a cached resource (0x24 bytes) */
struct ResItem {
    char key[8];        /* +0x00: the name, 8 bytes */
    int32_t uses;       /* +0x08 */
    uint32_t size;      /* +0x0c */
    uint64_t stamp;     /* +0x10: last use */
    void *data;         /* +0x18 */
    ResItem *next;      /* +0x1c: in its hash chain */
    ResItem *prev;      /* +0x20 */
};

/* a cache type (0x24 bytes) */
struct ResType {
    int32_t hashSize;   /* +0x00 */
    uint32_t limit;     /* +0x04: bytes */
    int32_t count;      /* +0x08 */
    uint32_t bytes;     /* +0x0c */
    ResItem **hash;     /* +0x10 */
    ResList *spare;     /* +0x14: made, never used */
    char name[8];       /* +0x18 */
    /* +0x20: the free routine, never set in 1.2 (the data goes with free) */
};

/* a type of the "where" file (0xc bytes) */
struct ResWhere {
    char name[8];       /* +0 */
    ResList *folders;   /* +8: strings */
};

/* a pack entry (0xc bytes) */
struct PackEntry {
    char name[8];       /* +0 */
    uint32_t offset;    /* +8 */
};

/* a pack type (8 bytes) */
struct PackType {
    char ext[4];        /* +0 */
    ResList *entries;   /* +4: PackEntry, in the index's order (sorted by name) */
};

/* 0x10259de0 + i * 0x20, i = 1 .. count: a packing method */
enum PackUnpacker { PACK_UNKNOWN, PACK_PKWARE, PACK_ZLIB };
struct PackMethod {
    char dll[16];       /* +0x00 */
    PackUnpacker kind;  /* +0x18 / +0x1c: the library and its Uncompress in 1.2 */
};

static char g_resLetter;            /* 0x10259dc8: the language letter of the last load */
static int g_resPackOpen;           /* 0x10259dcc */
static ResList *g_resWhere;         /* 0x10259dd0: ResWhere */
static ResList *g_resTypes;         /* 0x10259dd4: ResType, sorted by name */
static char g_packLetter;           /* 0x10259fe0 */
static uint32_t g_packMethodCount;  /* 0x10259fe4 */
static PackMethod g_packMethods[17]; /* 0x10259de0: 1-based (the index has at most 16 in the space 1.2 kept) */
static FILE *g_packFile;            /* 0x10259fe8 */
static uint32_t g_packExtraCount;   /* 0x10259fec */
static uint8_t *g_packExtra;        /* 0x10259ff0: 0xc bytes each, not used */
static ResList *g_packTypes;        /* 0x10259ff8: PackType */

/* _stricmp: compares as lower case */
static int StrICmp(const char *a, const char *b)
{
    for (;; a++, b++) {
        int x = tolower((unsigned char)*a), y = tolower((unsigned char)*b);

        if (x != y || x == 0)
            return x - y;
    }
}

/* ---- the pointer list (0x10189edf .. 0x1018a547) ---- */

/* 0x10189edf (0x10189e40 is the same with room 0x10) */
static ResList *List_New(int room)
{
    ResList *list = (ResList *)malloc(sizeof(ResList));

    if (list != nullptr) {
        list->count = 0;
        list->items = (void **)malloc((size_t)room * sizeof(void *));
        if (list->items == nullptr) {
            free(list);
            return nullptr;
        }
    }
    list->room = room;
    for (int i = 0; i < list->room; i++)
        list->items[i] = nullptr;
    return list;
}

/* 0x1018a054 without an order: appends while there is room */
static int List_Append(ResList *list, void *item)
{
    if (item == nullptr)
        return 0;
    if (list->count >= list->room)
        return 0;
    list->items[list->count] = item;
    list->count++;
    return 1;
}

/* 0x1018a334 */
static void List_Clear(ResList *list)
{
    if (list != nullptr)
        list->count = 0;
    for (int i = 0; i < list->room; i++)
        list->items[i] = nullptr;
}

/* 0x10189f82 with no free routine: frees the items, the room and the list */
static void List_Free(ResList *list)
{
    if (list == nullptr)
        return;
    for (int i = 0; i < list->count; i++) {
        if (list->items[i] != nullptr)
            free(list->items[i]);
    }
    if (list->items != nullptr)
        free(list->items);
    free(list);
}

/* ---- the cache types ---- */

/* 0x10187837 / 0x10187bcc: the first 4 characters of the type names */
static int Type_Compare(const ResType *type, const char *name)
{
    return strncmp(type->name, name, 4);
}

/* 0x10189470 (0x1018a389 with 0x10187837): binary search of the type list */
static ResType *Type_Find(const char *name)
{
    ResList *list = g_resTypes;

    if (list->count != 0) {
        int low = 0, high = list->count - 1;

        while (low <= high) {
            int mid = (high + low) >> 1;
            int c = Type_Compare((ResType *)list->items[mid], name);

            if (c == 0)
                return (ResType *)list->items[mid];
            if (c < 0)
                low = mid + 1;
            else
                high = mid - 1;
        }
    }
    return nullptr;
}

/* 0x1018a054 with 0x10187bcc: inserted before the first type whose name sorts after it */
static int Type_InsertLinear(ResType *type)
{
    ResList *list = g_resTypes;
    int at = 0;

    if (list->count >= list->room)
        return 0;
    while (at < list->count && Type_Compare((ResType *)list->items[at], type->name) < 1)
        at++;
    for (int i = list->count; at < i; i--)
        list->items[i] = list->items[i - 1];
    list->items[at] = type;
    list->count++;
    return 1;
}

/* 0x1018a547 with 0x10187bcc: inserted at its binary-search place */
static int Type_InsertBinary(ResType *type)
{
    ResList *list = g_resTypes;
    int low, high, mid = 0, c = 0;

    if (list->count >= list->room)
        return 0;
    if (list->count == 0) {
        list->items[0] = type;
        list->count++;
        return 1;
    }
    low = 0;
    high = list->count - 1;
    while (low <= high) {
        mid = (high + low) >> 1;
        c = Type_Compare((ResType *)list->items[mid], type->name);
        if (c == 0)
            break;
        if (c < 0)
            low = mid + 1;
        else
            high = mid - 1;
    }
    if (c < 0)
        mid++;
    for (int i = list->count; mid < i; i--)
        list->items[i] = list->items[i - 1];
    list->items[mid] = type;
    list->count++;
    return 1;
}

/* the key of a name: its first 8 bytes, zeros after its end (see the top) */
static void Key_Of(const char *name, char key[8])
{
    strncpy(key, name, 8);
}

static int Key_Slot(const char key[8], int hashSize)
{
    int32_t a, b;

    memcpy(&a, key, 4);
    memcpy(&b, key + 4, 4);
    return (a ^ b) % hashSize;
}

/* [0x10259ddc]: 0x1018728b timeGetTime (not a "GenuineIntel" processor, see the top) */
static uint64_t Res_Stamp(void)
{
    return Plat_TimeMs();
}

/* 0x10187774: an item and its data */
static void Item_Free(ResItem *item)
{
    if (item->data != nullptr)
        free(item->data);
    free(item);
}

/* 0x101877e0: 1 when a was used after b */
static int Item_After(const ResItem *a, const ResItem *b)
{
    if (a->stamp < b->stamp || a->stamp == b->stamp)
        return 0;
    return 1;
}

/* 0x1018a054 with 0x101877e0: by last use, oldest first */
static int Sorted_InsertByUse(ResList *list, ResItem *item)
{
    int at = 0;

    if (list->count >= list->room)
        return 0;
    while (at < list->count && Item_After((ResItem *)list->items[at], item) < 1)
        at++;
    for (int i = list->count; at < i; i--)
        list->items[i] = list->items[i - 1];
    list->items[at] = item;
    list->count++;
    return 1;
}

/*
 * 0x101874be: with a name, drops that item when it is not in use (1 when dropped); without, drops the free items of
 * the type, the least recently used first, until its bytes are under its limit (1). The unlinking is 1.2's: an item
 * first in its chain empties the whole chain.
 */
static int Res_Drop(const char *name, char *typeName)
{
    char key[8];
    ResType *type;

    if (typeName != nullptr) {
        for (char *p = typeName; *p != 0; p++)
            *p = (char)toupper((unsigned char)*p);
    }
    type = Type_Find(typeName);
    if (type == nullptr)
        return 0;   /* 1.2 read through a null pointer (see the top) */
    if (name == nullptr) {
        ResList *old = List_New(0x400);

        for (int i = 0; i < type->hashSize; i++) {
            ResItem *item = type->hash[i];

            while (item != nullptr && (item->uses > 0 || Sorted_InsertByUse(old, item) != 0))
                item = item->next;
        }
        for (int i = 0; i < old->count; i++) {
            ResItem *item = (ResItem *)old->items[i];

            type->bytes -= item->size;
            type->count--;
            if (item->prev == nullptr)
                type->hash[Key_Slot(item->key, type->hashSize)] = nullptr;
            else
                item->prev->next = item->next;
            if (item->next != nullptr)
                item->next->prev = item->prev;
            Item_Free(item);
            if (type->bytes < type->limit)
                break;
        }
        List_Clear(old);
        List_Free(old);
        return 1;
    }
    Key_Of(name, key);
    int slot = Key_Slot(key, type->hashSize);
    for (ResItem *item = type->hash[slot]; item != nullptr; item = item->next) {
        if (strncmp(item->key, key, 8) == 0 && item->uses < 1) {
            if (item->prev == nullptr)
                type->hash[slot] = nullptr;
            else
                item->prev->next = item->next;
            if (item->next != nullptr)
                item->next->prev = item->prev;
            type->count--;
            type->bytes -= item->size;
            Item_Free(item);
            return 1;
        }
    }
    return 0;
}

/* 0x10187a0a: files data (size bytes) under name in type typeName (made with hash 0x400 and limit 0x100000 when
 * missing), dropping the type's free items first when it would reach its limit */
static void Res_Add(void *data, const char *name, const char *typeName, uint32_t size)
{
    ResType *type = Type_Find(typeName);
    ResItem *item;
    char key[8];
    int slot;

    if (type == nullptr) {
        type = (ResType *)malloc(sizeof(ResType));
        strncpy(type->name, typeName, 8);
        type->hashSize = 0x400;
        type->limit = 0x100000;
        type->count = 0;
        type->bytes = 0;
        type->hash = (ResItem **)malloc((size_t)type->hashSize * sizeof(ResItem *));
        memset(type->hash, 0, (size_t)type->hashSize * sizeof(ResItem *));
        type->spare = List_New(0x10);
        Type_InsertBinary(type);
    }
    if (type->limit <= size + type->bytes)
        Res_Drop(nullptr, type->name);
    type->count++;
    type->bytes += size;
    Key_Of(name, key);
    slot = Key_Slot(key, type->hashSize);
    item = (ResItem *)malloc(sizeof(ResItem));
    item->uses = 1;
    item->prev = nullptr;
    item->next = type->hash[slot];
    if (item->next != nullptr)
        item->next->prev = item;
    memcpy(item->key, key, 8);
    type->hash[slot] = item;
    item->size = size;
    item->data = data;
    item->stamp = Res_Stamp();
}

/* 0x10188be0: the cached data of name.ext, one use more */
static void *Res_Find(const char *name, const char *ext, uint32_t *size)
{
    ResType *type = Type_Find(ext);
    char key[8];

    if (type == nullptr)
        return nullptr;
    Key_Of(name, key);
    for (ResItem *item = type->hash[Key_Slot(key, type->hashSize)]; item != nullptr; item = item->next) {
        if (strncmp(item->key, key, 8) == 0) {
            item->uses++;
            item->stamp = Res_Stamp();
            *size = item->size;
            return item->data;
        }
    }
    return nullptr;
}

/* ---- text helpers (0x10187fa7, 0x10187fdd, 0x10188010) ---- */

static void Text_EndAtSpace(char *text)
{
    while (*text != 0 && *text != ' ' && *text != '\t')
        text++;
    *text = 0;
}

static char *Text_SkipSpace(char *text)
{
    while (*text != 0 && (*text == ' ' || *text == '\t'))
        text++;
    return text;
}

static void Text_TrimEnd(char *text)
{
    int n = (int)strlen(text);

    while (n > 0 && (text[n] == ' ' || text[n] == 0 || text[n] == '\r' || text[n] == '\n' || text[n] == '\t'))
        n--;
    text[n + 1] = 0;
}

/* 0x10187bfb: the language letter of lang.ini ("language = x"), upper case; 'X' without the file */
static char Res_LanguageLetter(void)
{
    char line[0x100];
    FILE *file = fopen("lang.ini", "r");

    if (file == nullptr)
        return 'X';
    line[0] = 0;
    fgets(line, sizeof(line), file);
    fclose(file);
    if (strstr(line, "language =") == nullptr)
        return 'X'; /* 1.2 read an unset pointer (see the top) */
    char *last = line + (strlen(line) - 1);
    while (*last == '\n' || *last == ' ' || *last == '\r') /* '\r': Windows text mode (see the top) */
        last--;
    return (char)toupper((unsigned char)*last);
}

/* 0x10187dc8: the file "where": "type=folder;folder;..." lines (not starting with '#') */
static void Res_ReadWhere(void)
{
    char line[0x100];
    FILE *file;

    g_resWhere = List_New(0x40);
    file = fopen("where", "r");
    if (file == nullptr)
        return;
    memset(line, 0, sizeof(line));
    while (fgets(line, sizeof(line), file) != nullptr) {
        if (line[0] == '#')
            continue;
        Text_TrimEnd(line);
        char *word = strtok(line, "=");
        Text_EndAtSpace(word);
        ResWhere *where = nullptr;
        for (int i = 0; i < g_resWhere->count; i++) {   /* 0x10187f53 */
            ResWhere *w = (ResWhere *)g_resWhere->items[i];

            if (StrICmp(w->name, word) == 0) {
                where = w;
                break;
            }
        }
        if (where == nullptr) {
            where = (ResWhere *)malloc(sizeof(ResWhere));
            strncpy(where->name, word, 8);
            where->folders = List_New(0x10);
            List_Append(g_resWhere, where);
        }
        word = strtok(nullptr, ";");
        while (word != nullptr) {
            char *folder = Text_SkipSpace(word);
            char *copy = (char *)malloc(strlen(folder) + 1);

            strcpy(copy, folder);
            List_Append(where->folders, copy);
            word = strtok(nullptr, ";");
        }
    }
    fclose(file);
}

/* 0x1018808f: the cache types: "type hashsize limit" lines (not starting with '#'), -1 for 0x400 / 0x100000 */
static void Res_ReadTypes(const char *name)
{
    char line[0x100];
    FILE *file;

    g_resTypes = List_New(0x20);
    file = fopen(name, "r");
    if (file == nullptr)
        return;
    while (fgets(line, sizeof(line), file) != nullptr) {
        if (line[0] == '#')
            continue;
        char *word = strtok(line, " \t");
        Text_EndAtSpace(word);
        ResType *type = Type_Find(word);
        int made = 0;
        if (type == nullptr) {
            type = (ResType *)malloc(sizeof(ResType));
            for (char *p = word; *p != 0; p++)
                *p = (char)toupper((unsigned char)*p);
            strncpy(type->name, word, 8);
            made = 1;
        }
        word = strtok(nullptr, " \t");
        if (word == nullptr) {
            if (made)   /* 1.2 freed a listed type too (see the top) */
                free(type);
            continue;
        }
        type->hashSize = atoi(word);
        if (type->hashSize == -1)
            type->hashSize = 0x400;
        word = strtok(nullptr, " \t");
        if (word == nullptr) {
            if (made)
                free(type);
            continue;
        }
        type->limit = (uint32_t)atoi(word);
        if (type->limit == 0xffffffffu)
            type->limit = 0x100000;
        if (type->hashSize == 0) {
            type->hash = nullptr;
        } else {
            type->hash = (ResItem **)malloc((size_t)type->hashSize * sizeof(ResItem *));
            memset(type->hash, 0, (size_t)type->hashSize * sizeof(ResItem *));
        }
        type->spare = List_New(0x10);
        type->count = 0;
        type->bytes = 0;
        Type_InsertLinear(type);
    }
    fclose(file);
}

/* ---- the pack (0x10189470 .. 0x10189d2a) ---- */

/* 0x10189811: the pack type of ext (first 4 characters) */
static PackType *Pack_Type(const char *ext)
{
    for (int i = 0; i < g_packTypes->count; i++) {
        PackType *type = (PackType *)g_packTypes->items[i];

        if (strncmp(ext, type->ext, 4) == 0)
            return type;
    }
    return nullptr;
}

/* 0x1018a389 with 0x10189867: binary search of a type's entries by name (8 characters) */
static PackEntry *Pack_Entry(const PackType *type, const char *name)
{
    ResList *list = type->entries;

    if (list->count != 0) {
        int low = 0, high = list->count - 1;

        while (low <= high) {
            int mid = (high + low) >> 1;
            int c = strncmp(((PackEntry *)list->items[mid])->name, name, 8);

            if (c == 0)
                return (PackEntry *)list->items[mid];
            if (c < 0)
                low = mid + 1;
            else
                high = mid - 1;
        }
    }
    return nullptr;
}

/* 0x101899c1: the extension after the last '.' replaced */
static void Pack_SetExt(char *name, const char *ext)
{
    size_t n = strlen(name);
    char *p = name + n;

    while (n != 0) {
        if (*p == '.') {
            strcpy(p + 1, ext);
            return;
        }
        p--;
        n--;
    }
}

static uint32_t Get32(const uint8_t *p)
{
    uint32_t v;

    memcpy(&v, p, 4);
    return v;
}

/* 0x10189a23: the index. Entry count, type count, types {ext[4], room}, the unused 0xc-byte records, the methods
 * (DLL names, 16 bytes), then the entries {name[8], ext[4], offset, (unused)}. */
static int Pack_ReadIndex(const char *name)
{
    FILE *file = fopen(name, "rb");
    uint8_t *data, *p;
    uint32_t entries, types;
    long size;

    if (file == nullptr)
        return 0;
    fseek(file, 0, SEEK_END);   /* _filelength */
    size = ftell(file);
    fseek(file, 0, SEEK_SET);
    data = (uint8_t *)malloc((size_t)size);
    fread(data, 1, (size_t)size, file);
    entries = Get32(data);
    types = Get32(data + 4);
    p = data + 8;
    g_packTypes = List_New((int)types);
    for (uint32_t i = 0; i < types; i++) {
        PackType *type = (PackType *)malloc(sizeof(PackType));

        strncpy(type->ext, (const char *)p, 4);
        p += 4;
        type->entries = List_New((int)Get32(p));
        p += 4;
        List_Append(g_packTypes, type);
    }
    g_packExtraCount = Get32(p);
    p += 4;
    g_packExtra = g_packExtraCount == 0 ? nullptr : (uint8_t *)malloc(g_packExtraCount * 0xc);
    for (uint32_t i = 0; i < g_packExtraCount; i++) {
        memcpy(g_packExtra + i * 0xc, p, 0xc);  /* 1.2: strncpy of the first 4, then 2 dwords */
        p += 0xc;
    }
    g_packMethodCount = Get32(p);
    p += 4;
    for (uint32_t i = 1; i < g_packMethodCount + 1; i++) {
        if (i < sizeof(g_packMethods) / sizeof(g_packMethods[0]))
            strncpy(g_packMethods[i].dll, (const char *)p, 0x10);
        p += 0x10;
    }
    for (uint32_t i = 0; i < entries; i++) {
        PackEntry *entry = (PackEntry *)malloc(sizeof(PackEntry));
        char ext[5];

        strncpy(entry->name, (const char *)p, 8);
        p += 8;
        strncpy(ext, (const char *)p, 4);
        ext[4] = 0;
        entry->offset = Get32(p + 4);
        p += 0xc;
        List_Append(Pack_Type(ext)->entries, entry);
    }
    free(data);
    fclose(file);
    return 1;
}

/* the DLL name against ours, letter case aside (as Windows matched the file name) */
static int Pack_SameName(const char *a, const char *b)
{
    return StrICmp(a, b) == 0;
}

/* 0x10189912: the methods' unpackers (see the top) */
static int Pack_SetupMethods(void)
{
    for (uint32_t i = 1; i < g_packMethodCount + 1 && i < sizeof(g_packMethods) / sizeof(g_packMethods[0]); i++) {
        PackMethod *method = &g_packMethods[i];

        if (Pack_SameName(method->dll, "pkware.dll"))
            method->kind = PACK_PKWARE;
        else if (Pack_SameName(method->dll, "zlib.dll"))
            method->kind = PACK_ZLIB;
        else
            method->kind = PACK_UNKNOWN;
    }
    return 1;
}

/* 0x10189890: opens the pack name (index: the same name, extension "map"); 1 when it is open */
static int Pack_Open(const char *packName, char letter)
{
    char name[0x100];

    snprintf(name, sizeof(name), "%s", packName);   /* 1.2 changed the caller's string (see the top) */
    g_packLetter = letter;
    Pack_SetExt(name, "map");
    if (Pack_ReadIndex(name) == 0)
        return 0;
    Pack_SetExt(name, "prj");
    g_packFile = fopen(name, "rb");
    if (g_packFile == nullptr)
        return 0;
    if (Pack_SetupMethods() == 0)
        return 0;
    return 1;
}

static int Pack_Unpack(uint32_t method, uint8_t *out, uint32_t *size, const uint8_t *packed, uint32_t packedSize)
{
    PackUnpacker kind = method < sizeof(g_packMethods) / sizeof(g_packMethods[0]) && method <= g_packMethodCount
                            ? g_packMethods[method].kind : PACK_UNKNOWN;

    switch (kind) {
    case PACK_PKWARE:
        return Unpack_Pkware(out, size, packed, packedSize);
    case PACK_ZLIB:
        return Unpack_Zlib(out, size, packed, packedSize);
    default:
        return 1;
    }
}

/* 0x1018958f: the entry at offset: header {name[8], ext[4], method (word), size, packed size} (0x16 bytes) then the
 * data, unpacked when the method is not 0 (0 when that fails) */
static void *Pack_ReadEntry(uint32_t offset, uint32_t *size, uint32_t *packedSize)
{
    uint8_t head[0x16];
    uint16_t method;
    void *packed, *data;

    fseek(g_packFile, (long)offset, SEEK_SET);
    fread(head, 1, sizeof(head), g_packFile);
    memcpy(&method, head + 0xc, 2);
    *size = Get32(head + 0xe);
    *packedSize = Get32(head + 0x12);
    if (method == 0) {
        data = malloc(*packedSize);
        fread(data, 1, *packedSize, g_packFile);
        return data;
    }
    packed = malloc(*packedSize);
    fread(packed, 1, *packedSize, g_packFile);
    data = malloc(*size);
    int failed = Pack_Unpack(method, (uint8_t *)data, size, (const uint8_t *)packed, *packedSize);
    if (packed != nullptr)
        free(packed);
    if (failed != 0) {
        if (data != nullptr)
            free(data);
        data = nullptr;
    }
    return data;
}

/* 0x10189707: name.ext from the pack: the type "ext<letter>" first, else "ext" */
static void *Pack_Load(const char *name, const char *ext, uint32_t *size)
{
    char lettered[8];
    PackType *type;
    PackEntry *entry;
    uint32_t ownSize, packedSize;

    snprintf(lettered, sizeof(lettered), "%s%c", ext, g_packLetter);
    type = Pack_Type(lettered);
    if (type == nullptr) {
        type = Pack_Type(ext);
        if (type == nullptr)
            return nullptr;
    }
    entry = Pack_Entry(type, name);
    if (entry == nullptr) {
        type = Pack_Type(ext);
        if (type == nullptr)
            return nullptr;
        entry = Pack_Entry(type, name);
        if (entry == nullptr)
            return nullptr;
    }
    return Pack_ReadEntry(entry->offset, size != nullptr ? size : &ownSize, &packedSize);
}

/* 0x10188aa7: name.ext from the "where" folders of ext: "folder\name.ext<letter>", then "folder\name.ext" */
static FILE *Res_OpenWhere(const char *name, const char *ext)
{
    char path[0x100];

    if (g_resWhere == nullptr)
        return nullptr;
    ResWhere *where = nullptr;
    for (int i = 0; i < g_resWhere->count; i++) {
        ResWhere *w = (ResWhere *)g_resWhere->items[i];

        if (StrICmp(w->name, ext) == 0) {
            where = w;
            break;
        }
    }
    if (where == nullptr)
        return nullptr;
    for (int i = 0; i < where->folders->count; i++) {
        const char *folder = (const char *)where->folders->items[i];
        FILE *file;

        snprintf(path, sizeof(path), "%s\\%s.%s%c", folder, name, ext, g_resLetter);
        file = fopen(path, "rb");
        if (file != nullptr)
            return file;
        snprintf(path, sizeof(path), "%s\\%s.%s", folder, name, ext);
        file = fopen(path, "rb");
        if (file != nullptr)
            return file;
    }
    return nullptr;
}

/* the read of a whole loose file into a new block, filed in the cache */
static void *Res_ReadWhole(FILE *file, const char *name, const char *ext, uint32_t *size)
{
    uint32_t n;
    void *data;

    fseek(file, 0, SEEK_END);
    n = (uint32_t)ftell(file);
    fseek(file, 0, SEEK_SET);
    data = malloc(n);
    fread(data, 1, n, file);
    fclose(file);
    Res_Add(data, name, ext, n);
    if (size != nullptr)
        *size = n;
    return data;
}

static void Upper(char *text)
{
    for (; *text != 0; text++)
        *text = (char)toupper((unsigned char)*text);
}

void ShellRes_Start(const char *packName, const char *cacheFile)
{
    /* 0x101871e0 / 0x10187261: the processor check and rdtsc are not used (see the top) */
    if (packName == nullptr)
        g_resPackOpen = 0;
    else
        g_resPackOpen = Pack_Open(packName, Res_LanguageLetter());
    if (g_resPackOpen == 0)
        Res_ReadWhere();
    Res_ReadTypes(cacheFile);
}

void *ShellRes_Load(char *name, char *ext, uint32_t *size)
{
    char lettered[8];
    char path[0x100];
    uint32_t n = 0;
    void *data;
    FILE *file;

    Upper(name);
    Upper(ext);
    data = Res_Find(name, ext, &n);
    if (data != nullptr) {
        if (size != nullptr)
            *size = n;
        return data;
    }
    g_resLetter = Res_LanguageLetter();
    snprintf(lettered, sizeof(lettered), "%s%c", ext, g_resLetter);
    snprintf(path, sizeof(path), "%s\\%s.%s", "Patch", name, lettered);
    file = fopen(path, "rb");
    if (file != nullptr)
        return Res_ReadWhole(file, name, ext, size);
    snprintf(path, sizeof(path), "%s\\%s.%s", "Patch", name, ext);
    file = fopen(path, "rb");
    if (file != nullptr)
        return Res_ReadWhole(file, name, ext, size);
    snprintf(path, sizeof(path), "%s.%s", name, lettered);
    file = fopen(path, "rb");
    if (file != nullptr)
        return Res_ReadWhole(file, name, ext, size);
    snprintf(path, sizeof(path), "%s.%s", name, ext);
    file = fopen(path, "rb");
    if (file != nullptr)
        return Res_ReadWhole(file, name, ext, size);
    if (g_resPackOpen == 0) {
        file = Res_OpenWhere(name, ext);
        if (file == nullptr)
            return nullptr;
        return Res_ReadWhole(file, name, ext, size);
    }
    data = Pack_Load(name, ext, &n);
    if (data != nullptr) {
        Res_Add(data, name, ext, n);
        if (size != nullptr)
            *size = n;
    }
    return data;
}

/* FUNCTION: HGSHELL 0x10188c86: name.ext from the cache, else from the pack only (the two names 1.2 printed here are
 * not used) */
void *ShellRes_LoadPacked(char *name, char *ext, uint32_t *size)
{
    uint32_t n = 0;
    void *data;

    Upper(name);
    Upper(ext);
    data = Res_Find(name, ext, &n);
    if (data != nullptr) {
        if (size != nullptr)
            *size = n;
        return data;
    }
    g_resLetter = Res_LanguageLetter();
    if (g_resPackOpen == 0)
        return nullptr;
    data = Pack_Load(name, ext, &n);
    if (data != nullptr) {
        Res_Add(data, name, ext, n);
        if (size != nullptr)
            *size = n;
    }
    return data;
}

int ShellRes_Drop(char *name, char *ext)
{
    if (name != nullptr)
        Upper(name);
    return Res_Drop(name, ext);
}

int ShellRes_Release(char *name, char *ext)
{
    ResType *type;
    char key[8];

    Upper(name);
    Upper(ext);
    type = Type_Find(ext);
    if (type == nullptr)
        return 0;   /* 1.2 read through a null pointer (see the top) */
    Key_Of(name, key);
    for (ResItem *item = type->hash[Key_Slot(key, type->hashSize)]; item != nullptr; item = item->next) {
        if (strncmp(item->key, key, 8) == 0) {
            item->uses--;
            return 1;
        }
    }
    return 0;
}

/* ---- the end ---- */

/* 0x10189f82 with a free routine: each item through it, then the room and the list */
static void List_FreeWith(ResList *list, void (*freeItem)(void *))
{
    if (list == nullptr)
        return;
    for (int i = 0; i < list->count; i++) {
        if (list->items[i] != nullptr)
            freeItem(list->items[i]);
    }
    if (list->items != nullptr)
        free(list->items);
    free(list);
}

/* 0x10188375: a cache type: every item of its hash chains with its data (the type's free routine is never set, so
   free), the chains, its spare list (emptied first, 0x1018a37a) and the type */
static void Type_Free(void *p)
{
    ResType *type = (ResType *)p;

    if (type->hash != nullptr) {
        for (int i = 0; i < type->hashSize; i++) {
            ResItem *item = type->hash[i];

            while (item != nullptr) {
                ResItem *next = item->next;

                Item_Free(item);
                item = next;
            }
        }
        free(type->hash);
    }
    if (type->spare != nullptr) {
        type->spare->count = 0;
        List_Free(type->spare);
    }
    free(type);
}

/* 0x10188334: a "where" type: its folder strings and itself */
static void Where_Free(void *p)
{
    ResWhere *where = (ResWhere *)p;

    if (where->folders != nullptr)
        List_Free(where->folders);
    free(where);
}

/* 0x10189deb: a pack type: its entries and itself */
static void PackType_Free(void *p)
{
    PackType *type = (PackType *)p;

    if (type->entries != nullptr) {
        List_Free(type->entries);
        type->entries = nullptr;
    }
    free(type);
}

/* 0x10189d2a: the pack's types, its unused records and its file; 0x10189dae then freed the method DLLs, of which
   none is loaded here (see the top) */
static void Pack_Close(void)
{
    if (g_packTypes != nullptr) {
        List_FreeWith(g_packTypes, PackType_Free);
        g_packTypes = nullptr;
    }
    if (g_packExtra != nullptr) {
        free(g_packExtra);
        g_packExtra = nullptr;
    }
    if (g_packFile != nullptr) {
        fclose(g_packFile);
        g_packFile = nullptr;   /* 1.2 left it set: its DLL was freed next */
    }
    g_packExtraCount = 0;
    g_packMethodCount = 0;
    memset(g_packMethods, 0, sizeof(g_packMethods));
}

void ShellRes_End(void)
{
    if (g_resTypes != nullptr) {
        List_FreeWith(g_resTypes, Type_Free);
        g_resTypes = nullptr;
    }
    if (g_resWhere != nullptr) {
        List_FreeWith(g_resWhere, Where_Free);
        g_resWhere = nullptr;
    }
    if (g_resPackOpen != 0)
        Pack_Close();
    g_resPackOpen = 0;  /* as at load (rescache.h) */
}
