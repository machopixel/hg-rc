/* The resource pack reader's state, named (was HGSIM.DLL data 0x1017dfb8..0x1017e1d3). */
#ifndef HG_SIM_DATA_PACK_H
#define HG_SIM_DATA_PACK_H


#include <stdint.h>

#define PACK_UNPACKERS 16

/* The unpacker kinds (the original kept each method's Uncompress function pointer; ours are called by name,
   Pack_Unpack in input/force_exit.c) */
enum {
    PACK_UNPACKER_UNSET = 0,    /* never set up */
    PACK_UNPACKER_UNKNOWN,      /* a method that is neither of ours: every entry packed with it fails */
    PACK_UNPACKER_PKWARE,       /* "pkware.dll" */
    PACK_UNPACKER_ZLIB          /* "zlib.dll" */
};

/* An unpacker of the archive (32 bytes; methods 1.. the archive's unpackerCount) */
typedef struct PackUnpacker {
    char name[16];              /* +0x00: its DLL's name */
    uint8_t unused10[8];
    uint32_t library;           /* +0x18: the library handle (0: none is loaded) */
    uint32_t kind;              /* +0x1c: PACK_UNPACKER_* */
} PackUnpacker;

#ifndef _WIN32
#define __cdecl
#endif
/* the routine each item read from the pack goes to (Cache_Add; Pack_OpenArchive) */
typedef uint32_t(__cdecl *PackItemHandlerFn)(void *data, const uint32_t *key, const char *type, uint32_t size);

typedef struct PackState {
    PackUnpacker unpackers[PACK_UNPACKERS];   /* method i at [i] (was 0x1017dfb8) */
    uint8_t language;           /* the letter added to a type when looking for a name (was 0x1017e1b8) */
    uint8_t unused[3];
    uint32_t unpackerCount;     /* (was 0x1017e1bc) */
    void *file;                 /* the open pack file (FILE *), 0 none (was 0x1017e1c0) */
    uint32_t groupCount;        /* (was 0x1017e1c4) */
    void *groups;               /* the 12-byte group records: name (4), position, count (was 0x1017e1c8) */
    PackItemHandlerFn itemHandler; /* not 0: each loaded item goes to Cache_Add (was 0x1017e1cc) */
    struct PtrArray *types;     /* the pointer array of type records (was 0x1017e1d0) */
} PackState;

extern PackState g_pack;

/* The archive's records. An item's header in the archive (packed): */
#pragma pack(push, 1)
typedef struct PackItemHeader {
    char name[8];               /* +0x0 */
    char ext[4];                /* +0x8 */
    uint16_t method;            /* +0xc: 0 stored, else the unpacker */
    uint32_t size;              /* +0xe: unpacked */
    uint32_t packed;            /* +0x12: the bytes that follow the header */
} PackItemHeader;
#pragma pack(pop)
/* g_pack.groups: a run of items of one type (Pack_LoadType) */
typedef struct PackGroup {
    char tag[4];                /* +0x0 */
    uint32_t pos;               /* +0x4: the first item's header */
    uint32_t count;             /* +0x8 */
} PackGroup;
/* g_pack.types' records: a type and its sorted entries (a pointer array; Pack_Find) */
typedef struct PackTypeList {
    char tag[4];                /* +0x0 */
    struct PtrArray *entries;   /* +0x4 */
} PackTypeList;
/* an entry of a type's list (Pack_CompareNames compares the name) */
typedef struct PackEntry {
    char name[8];               /* +0x0 */
    uint32_t pos;               /* +0x8: its header */
} PackEntry;
typedef char PackItemHeader_Size[sizeof(PackItemHeader) == 0x16 ? 1 : -1];
typedef char PackGroup_Size[sizeof(PackGroup) == 0xc ? 1 : -1];
typedef char PackEntry_Size[sizeof(PackEntry) == 0xc ? 1 : -1];
#define PACK_GROUP(i) (&((PackGroup *)(uintptr_t)g_pack.groups)[(i)])

#endif
