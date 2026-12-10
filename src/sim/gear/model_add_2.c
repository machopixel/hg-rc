#include "../menu/menu_set.h"
#include "../data/scene.h"
#include "../data/texts.h"
#include "../data/menus9.h"
#include "../data/state9.h"
#include "model_add_2.h"

// FUNCTION: HGSIM 0x100b367e
int __cdecl Model_AddPair(int a, MdlPtr b)
{
    int result = 0;

    if ((int32_t)g_modelPairs.next < (int32_t)g_modelPairs.count) {
        ModelPair *entry = &g_modelPairs.table[g_modelPairs.next];

        entry->key = (uint32_t)a;
        entry->model = b;
        g_modelPairs.next = g_modelPairs.next + 1;
        result = 1;
    }
    return result;
}
