#ifndef HG_SIM_FILES_LANG_FIND_H
#define HG_SIM_FILES_LANG_FIND_H
#include <stdint.h>
#include "../menu/lang_find.h"
#include "../data/langtable.h"

/*
 * table->count is a count, table->pairs points to that many 8-byte entries (text pointer, value) sorted for string compare
 * (the compare function Sim_100b6b87 gives strcmp of the two text pointers; the search is bsearch through
 * Sim_10100620). key is a text. Returns the value of the entry whose text equals key, otherwise key itself;
 * with a NULL table returns key.
 */
const char *__cdecl Lang_Find(const LangTable *table, const char *key);

#endif
