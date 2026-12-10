/* The language text table (Lang_ReadFile, 8 bytes): the number of pairs and the pairs, each
   an English text and its translation, sorted by the English text (Lang_Find / Lang_Lookup search it). */
#ifndef HG_SIM_DATA_LANGTABLE_H
#define HG_SIM_DATA_LANGTABLE_H

#include <stdint.h>
#include "../util/access.h"

typedef struct LangPair {
    char *english;          /* +0x0 */
    char *translated;       /* +0x4 */
} LangPair;

typedef struct LangTable {
    uint32_t count;         /* +0x0 */
    LangPair *pairs;        /* +0x4: count LangPairs (Heap_Realloc'd as it grows) */
} LangTable;

#if UINTPTR_MAX == 0xffffffffu   /* the 32-bit layout of 1.2; built in memory only (Lang_ReadFile parses a text file) */
typedef char LangPair_Size[sizeof(LangPair) == 8 ? 1 : -1];
typedef char LangTable_Size[sizeof(LangTable) == 8 ? 1 : -1];
#endif

#define LANG_PAIR(t, i) (&(t)->pairs[(i)])

#endif
