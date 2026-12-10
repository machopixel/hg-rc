#ifndef HG_SIM_FILES_RESOURCE_LOAD_2_H
#define HG_SIM_FILES_RESOURCE_LOAD_2_H
#include <stdint.h>
#include "../gfx/resource_load.h"
#include "../libm/hg_math.h"
#include "../util/access.h"

/* Resource loaders: find the record named by key (a signed word -1 means "free it again with HeapFree"). */
int __cdecl Resource_LoadFloats(const int16_t *key, float *a, float *b, float *c, float *d, float *e, float *f, float *g);

int __cdecl Resource_LoadInts(const int16_t *key);

#endif
