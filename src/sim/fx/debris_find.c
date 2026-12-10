#include "../world/debris_find.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../data/debris.h"
#include "../data/radio.h"
#include "../data/records9.h"
#include "debris_find.h"

// FUNCTION: HGSIM 0x10028b50
int __cdecl Debris_IsFull(void)
{
    int i;

    for (i = 0; i < 0x80 && g_debris[i].object != 0; i++)
        ;
    return i == 0x80;
}

// FUNCTION: HGSIM 0x1002997e
int __cdecl Debris_Find(const void *key)
{
    int i;

    for (i = 0; i < 0x80; i++) {
        if ((const void *)g_debris[i].object == key)
            return i;
    }
    return -1;
}
