#ifndef HG_SIM_FILES_PATH_IN_H
#define HG_SIM_FILES_PATH_IN_H
#include <stdint.h>

/* Builds the path in the 0x50-byte buffer at 0x1015ef50: "<dir>\<name>" from the string at 0x1015f050 when it is set and the name has no \ or /, else the name itself; returns the buffer. */
char *__cdecl Path_InFolder(const char *name);

#endif
