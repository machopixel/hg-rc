#include "../gear/look_find.h"
#include "../data/looknode.h"
#include "str_compare.h"
#include "../util/access.h"
#include "../crt/str_compare.h"
#include "look_find.h"

// FUNCTION: HGSIM 0x100e2837
LookNode *__cdecl Look_Find(const char *name, void *const *table)
{
    int32_t key;
    int idx;
    LookNode *cur;
    int missing = 0;
    int cmp;

    Mem_Move(&key, name, 4);
    idx = (int)(int8_t)name[0] - 0x41;
    if (idx < 0 || idx > 0x19)
        idx = 0x1a;
    cur = table[idx];
    if (cur == 0) {
        missing = 1;
    } else {
        if (key < cur->key) {
            cur = cur->lower;
            while (cur != 0) {
                int32_t ck = cur->key;

                if (key == ck)
                    break;
                if (key > ck) {
                    missing = 1;
                    break;
                }
                cur = cur->lower;
            }
        } else if (key > cur->key) {
            cur = cur->higher;
            while (cur != 0) {
                int32_t ck = cur->key;

                if (key == ck)
                    break;
                if (key < ck) {
                    missing = 1;
                    break;
                }
                cur = cur->higher;
            }
        }
        if (!missing && cur != 0) {
            cmp = Str_Compare(name, cur->name);
            if (cmp < 0) {
                cur = cur->nameHigher;
                while (cur != 0) {
                    cmp = Str_Compare(name, cur->name);
                    if (cmp == 0)
                        break;
                    if (cmp > 0) {
                        missing = 1;
                        break;
                    }
                    cur = cur->nameHigher;
                }
            } else if (cmp > 0) {
                cur = cur->nameLower;
                while (cur != 0) {
                    cmp = Str_Compare(name, cur->name);
                    if (cmp == 0)
                        break;
                    if (cmp < 0) {
                        missing = 1;
                        break;
                    }
                    cur = cur->nameLower;
                }
            }
        }
        if (cur == 0)
            missing = 1;
    }
    return missing ? 0 : cur;
}
