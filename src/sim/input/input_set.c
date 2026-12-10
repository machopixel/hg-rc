#include "input_set.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "../files/crt_str.h"
#include "../menu/lang_find.h"
#include "../data/pool.h"
#include "../data/texts.h"
#include "../data/tables9.h"
#include "../data/records9.h"
#include "../crt/crt_str_2.h"
#include "../files/lang_find.h"

// FUNCTION: HGSIM 0x100579ad
void __cdecl Input_SetKeyNames(void *const *a, const char *const *b)
{
    int i;

    if (g_keyNameSet.set != 0)
        return;
    g_keyNameSet.set = 1;
    if (a != 0) {
        for (i = 0; i < 0x7d; i++)
            g_keyNames[i] = a[i];
    }
    if (b != 0) {
        for (i = 0; i < 0x7d; i++)
            g_keyNameSet.longNames[i] = (void *)Lang_Find(g_langTextTable, b[i]);
    }
}

// FUNCTION: HGSIM 0x1005ae79
NodePtr __cdecl Tree_FindByName(NodePtr node, const char *key)
{
    NodePtr found = 0;

    if (node != 0) {
        if (Crt_StrStr(node->name, key) != 0) {
            found = node;
        } else {
            found = Tree_FindByName(node->firstChild, key);
            if (found == 0)
                found = Tree_FindByName(node->next, key);
        }
    }
    return found;
}
