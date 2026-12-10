/* Original 0x100b6b87..0x100bea42: string comparisons, two path/text helpers and an object reset. */
#ifndef HG_SIM_UNSORTED_100B_W2E_H
#define HG_SIM_UNSORTED_100B_W2E_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Str_CompareN(a + 0x18, b, 4) */
struct CacheType;
int __cdecl Cache_CompareTypeKey(const struct CacheType *a, const char *b);
/* Str_CompareN(a + 0x18, b + 0x18, 4) */
int __cdecl Cache_CompareTypes(const struct CacheType *a, const struct CacheType *b);
struct PtrArray;
/*
 * list has a signed count at +4 and a pointer to an array of string pointers at +8.
 * Returns the first string whose first four bytes equal those of key, or 0.
 */
struct PackTypeList;
const struct PackTypeList *__cdecl Pack_FindString(const char *key, const struct PtrArray *list);
/* Str_CompareN(a, b, 8) */
int __cdecl Pack_CompareNames(const char *a, const char *b);
/*
 * Looks for a '.' from the end of path towards (but not including) its first character; if
 * found, the text after it is replaced with ext (strcpy, no length check).
 */
void __cdecl Path_ReplaceExtension(char *path, const char *ext);

#endif
