/*
 * The shell's resource cache (1.2 hgshell.dll 0x10187000 .. 0x1018a700, the "syscache" library the sim also has):
 * resources by name and extension from the Patch folder, the current folder, the pack HEAVYG.PRJ (index
 * HEAVYG.MAP) or, without a pack, the folders of the file "where". Loaded resources stay cached per type (CACHE.INI)
 * with a use count; the least recently used free ones go when a type passes its byte limit.
 *
 * The shell keeps its own copy, as 1.2 did (hgshell.dll and hgsim.dll each had one): the sim's copy is reset at
 * every sim start (Data_ResetAll).
 */
#ifndef HG_SHELL_RESCACHE_H
#define HG_SHELL_RESCACHE_H

#include <cstdint>

/* 0x10187ccd: starts the cache: the pack (with packName; its index is the same name with extension "map") and the
 * cache types from cacheFile. Without a pack (none named, or it cannot be opened) the file "where" is read. */
void ShellRes_Start(const char *packName, const char *cacheFile);

/* 0x101884a3: the resource name.ext (both upper-cased in place), its size to *size when size is not null; the
 * cached copy when there is one (its use count goes up), else loaded and cached with a use count of 1. 0 when it
 * cannot be found. */
void *ShellRes_Load(char *name, char *ext, uint32_t *size);

/* 0x10188c86: name.ext (both upper-cased in place) from the cache, else from the pack only (nothing without a
 * pack); cached as ShellRes_Load caches. The gear lists' stock gears. */
void *ShellRes_LoadPacked(char *name, char *ext, uint32_t *size);

/* 0x10188dc7: one use of name.ext less (both upper-cased in place). 1 when it was cached, else 0. */
int ShellRes_Release(char *name, char *ext);

/* 0x101874be with a name: drops name.ext (both upper-cased in place) from the cache when it is not in use; 1 when
 * dropped, else 0. */
int ShellRes_Drop(char *name, char *ext);

/* 0x101882d4: ends the cache: the cache types with every cached resource, the "where" folders and, when it is open,
 * the pack (0x10189d2a). Everything is set back as at load (1.2's DLL was freed after it), so that
 * ShellRes_Start can run again when the shell comes back after a mission. */
void ShellRes_End(void);

#endif
