#ifndef HG_SIM_RENDER_LIGHT_FREE_H
#define HG_SIM_RENDER_LIGHT_FREE_H
#include <stdint.h>
#include "../world/light_free.h"

struct PointLight;
/* Appends the entry at the end of the list (does nothing for null). */
void __cdecl Light_ListAppend(struct PointLight *entry);

/* Unlinks the entry from the list and clears its two links (does nothing for null, or when either end of the list is empty). */
void __cdecl Light_ListUnlink(struct PointLight *entry);

/*
 * When 0 <= number < [0x109b0eac] and the stack is not full: pushes `number`,
 * unlinks the entry from the list (Light_ListUnlink) and returns it; otherwise
 * returns null.
 */
struct PointLight *__cdecl Light_Take(int number);

/* When the stack is not empty: appends the entry of the number on top to the list (Light_ListAppend), pops it and returns it; otherwise null. */
struct PointLight *__cdecl Light_Give(void);

/*
 * Adds [0x1015dc80] to the count (+0x48) of every listed entry whose limit
 * (+0x44) is not -1. The numbers (+0xc) of the ones whose count then exceeds
 * the limit are collected in the order of the list (buffer at 0x109b0ec0), and
 * each is given to Light_Free.
 */
void __cdecl Light_TickTimers(void);

/* When [0x10143fd8] is set and Light_Give returns an entry: clears its count (+0x48) and returns its number (+0xc). Otherwise -1. */
int __cdecl Light_FreeOne(void);

/* Light_Take(number). */
struct PointLight *__cdecl Light_Free(int number);

#endif
