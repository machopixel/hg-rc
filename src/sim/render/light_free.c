#include "../world/light_free.h"
#include "../data/pointlight.h"
#include "../util/access.h"
#include "../data/pool.h"
#include "../data/renderstate.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "light_free.h"

#define FIRST g_lighting.list
#define LAST g_lighting.listLast
#define ENTRY_COUNT (((int32_t)g_lightPool.count))
#define TOP (((int32_t)g_lightPool.top))
#define STACK g_lightPool.stack
#define ENTRY(n) (PLIGHT_AT(n))

// FUNCTION: HGSIM 0x100581a0
void __cdecl Light_ListAppend(PointLight *entry)
{
    if (entry == 0)
        return;
    if (FIRST == 0 && LAST == 0) {
        entry->prev = 0;
        entry->next = 0;
        FIRST = entry;
        LAST = entry;
        return;
    }
    entry->prev = LAST;
    entry->next = 0;
    LAST->next = entry;
    LAST = entry;
}

// FUNCTION: HGSIM 0x1005820d
void __cdecl Light_ListUnlink(PointLight *entry)
{
    if (entry == 0 || FIRST == 0 || LAST == 0)
        return;
    if (FIRST == (void *)entry) {
        if (LAST == (void *)entry) {
            FIRST = 0;
            LAST = 0;
        } else {
            FIRST = entry->next;
            FIRST->prev = 0;
        }
    } else if (LAST == (void *)entry) {
        LAST = entry->prev;
        LAST->next = 0;
    } else {
        PointLight *prev = entry->prev;
        PointLight *next = entry->next;

        prev->next = next;
        next->prev = prev;
    }
    entry->prev = 0;
    entry->next = 0;
}

// FUNCTION: HGSIM 0x100582d2
PointLight *__cdecl Light_Take(int number)
{
    PointLight *entry = 0;

    if (TOP != ENTRY_COUNT - 1 && number >= 0 && number < ENTRY_COUNT) {
        entry = ENTRY(number);
        g_lightPool.top = (uint32_t)(int32_t)(TOP + 1);
        STACK[TOP] = number;
        Light_ListUnlink(entry);
    }
    return entry;
}

// FUNCTION: HGSIM 0x1005833d
PointLight *__cdecl Light_Give(void)
{
    PointLight *entry = 0;

    if (TOP >= 0) {
        entry = ENTRY(STACK[TOP]);
        Light_ListAppend(entry);
        g_lightPool.top = (uint32_t)(int32_t)(TOP - 1);
    }
    return entry;
}

// FUNCTION: HGSIM 0x10058493
void __cdecl Light_TickTimers(void)
{
    int32_t found = 0;
    int32_t i;

    if (FIRST == 0)
        return;
    {
        PointLight *node = FIRST;

        for (; node != 0; node = node->next) {
            if (node->p.life == 0xFFFFFFFFu)
                continue;
            node->age = node->age + g_frameTime;
            if ((int32_t)node->age > (int32_t)node->p.life) {
                g_lightPool.owners[found] = node->number;
                found++;
            }
        }
    }
    if (found == 0)
        return;
    for (i = 0; i < found; i++)
        Light_Free((int)g_lightPool.owners[i]);
}

// FUNCTION: HGSIM 0x10058575
int __cdecl Light_FreeOne(void)
{
    int32_t result = -1;

    if (g_lighting.shade != 0) {
        PointLight *entry = Light_Give();

        if (entry != 0) {
            result = (int32_t)entry->number;
            entry->age = 0;
        }
    }
    return result;
}

// FUNCTION: HGSIM 0x100585b3
PointLight *__cdecl Light_Free(int number)
{
    return Light_Take(number);
}
