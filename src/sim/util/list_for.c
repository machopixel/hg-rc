#include "../ai/list_for.h"
#include "util.h"
#include "util_defs.h"
#include "../data/sight.h"
#include "../data/weapons.h"
#include "../data/debug.h"
#include "../data/records9.h"

// FUNCTION: HGSIM 0x1000951c
void __cdecl List_ForEach(const void *list, void(__cdecl *fn)(void *node))
{
    void *node;

    if (list == 0)
        return;
    node = *(void *const *)((const uint8_t *)list + 8);   /* the list's and each node's link at +8 */
    while (node != 0) {
        void *next = *(void **)((uint8_t *)node + 8);

        fn(node);
        node = next;
    }
}
