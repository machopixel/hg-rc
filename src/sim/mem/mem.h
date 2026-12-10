/*
 * Functions of HGSIM.DLL's memory cache module (original source C:\projx\Code\sim\Mem\syscache.c). They call the
 * heap's free, assert and the list helper by name. Every function keeps the original calling convention (cdecl).
 */
#ifndef HG_SIM_MEM_H
#define HG_SIM_MEM_H

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* 1 when item a was used after item b (their time stamps, a 64-bit value in two halves). */
struct CacheItem;
int Cache_StampNewer(const struct CacheItem *a, const struct CacheItem *b);

/* The record of the list whose name (its first field) is `name`, case ignored; NULL when none. */
struct PtrArray;
struct CacheWhere;
struct CacheWhere *Cache_FindName(const struct PtrArray *table, const char *name);

/* Frees a "where" record and its list of directory names. */
void Cache_FreeRecord(struct CacheWhere *record);

/* Frees a cache type: every item of its bucket table (with the type's release routine, else the plain free), the
   table, its purge list and the type itself. */
struct CacheType;
void Cache_FreeHashTable(struct CacheType *table);

/* In-place text helpers used when reading cache description lines. */
void Str_CutAtBlank(char *s);
char *Str_SkipBlanks(char *s);
void Str_TrimEnd(char *s);

#endif
