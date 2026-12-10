/* A resource file opened as a chunk stream (Res_ParseEntry, 0x1f bytes on the caller's stack, packed): where it came
   from, the loaded file, and the chunk Res_StreamNextBlock reads next. */
#ifndef HG_SIM_DATA_RESSTREAM_H
#define HG_SIM_DATA_RESSTREAM_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

typedef struct ResStream {
    uint32_t cached;        /* +0x0: 1 loaded through the cache (Res_FreeData releases it there), 0 a heap block */
    int16_t id;             /* +0x4 */
    char name[9];           /* +0x6: the file's name (8 characters) */
    uint32_t size;          /* +0xf: the file's own size word (+4) */
    int32_t limit;          /* +0x13: the largest chunk (the file's +8) */
    uint8_t *base;          /* +0x17: the loaded file */
    uint8_t *cursor;        /* +0x1b: the current chunk */
} ResStream;




/* The key Res_ParseEntry looks a resource up by: a number (-1: none, use the name) and
   a 12-character name, zero-ended at +0xe. Res_Load and NameGroup_Ensure build it on the stack. */
#pragma pack(push, 1)
typedef struct ResKey {
    int16_t id;             /* +0x0 */
    char name[0xd];         /* +0x2 */
} ResKey;
#pragma pack(pop)
typedef char ResKey_Size[sizeof(ResKey) == 0xf ? 1 : -1];
/* a world-file chunk naming a resource (NameRecord_Build's src): the chunk head, then the key */
#pragma pack(push, 1)
typedef struct ResRefChunk {
    uint32_t tag;           /* +0x0 */
    uint32_t size;          /* +0x4 */
    ResKey key;             /* +0x8 */
} ResRefChunk;
#pragma pack(pop)
typedef char ResRefChunk_Size[sizeof(ResRefChunk) == 0x17 ? 1 : -1];


/* a name node (made by the deleted Name_NewNode, 0xf bytes; the g_listBlock list, g_linkHead's first word the last node): next, the id, an 8-character name */
#pragma pack(push, 1)
typedef struct NameNode {
    struct NameNode *next;  /* +0x0 */
    uint16_t id;            /* +0x4 */
    char name[9];           /* +0x6 */
} NameNode;
#pragma pack(pop)
#if UINTPTR_MAX == 0xffffffffu
typedef char NameNode_Size[sizeof(NameNode) == 0xf ? 1 : -1];
#endif
/* the last node of the list: g_linkHead's first word */
#define NAME_LAST (*(NameNode **)(void *)g_linkHead)

#endif
