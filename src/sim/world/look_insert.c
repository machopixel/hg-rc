#include "emitter_init.h"
#include "../data/looknode.h"
#include "str_compare.h"
#include "../util/access.h"
#include "../crt/str_compare.h"


// FUNCTION: HGSIM 0x100da4f7
int __cdecl Look_Insert(LookNode *node, void **table)
{
    int32_t key = node->key;
    int idx = (int)(int8_t)node->name[0] - 0x41;
    const char *name = node->name;
    LookNode *cur;
    int done = 0;
    int cmp;

    if (idx < 0 || idx > 0x19)
        idx = 0x1a;
    cur = table[idx];
    if (cur == 0) {
        table[idx] = node;
        return 1;
    }

    if (key < cur->key) {
        while (cur != 0) {
            int32_t ck = cur->key;

            if (key > ck) {
                node->lower = cur;
                node->higher = cur->higher;
                node->higher->lower = node;
                cur->higher = node;
                done = 1;
                break;
            }
            if (key == ck)
                break;
            if (cur->lower == 0) {
                node->higher = cur;
                cur->lower = node;
                done = 1;
                break;
            }
            cur = cur->lower;
        }
    } else if (key > cur->key) {
        while (cur != 0) {
            int32_t ck = cur->key;

            if (key < ck) {
                node->higher = cur;
                node->lower = cur->lower;
                node->lower->higher = node;
                cur->lower = node;
                done = 1;
                break;
            }
            if (key == ck)
                break;
            if (cur->higher == 0) {
                node->lower = cur;
                cur->higher = node;
                done = 1;
                break;
            }
            cur = cur->higher;
        }
    }
    if (done)
        return 1;

    cmp = Str_Compare(name, cur->name);
    if (cmp < 0) {
        while (cur != 0) {
            cmp = Str_Compare(name, cur->name);
            if (cmp > 0) {
                node->nameHigher = cur;
                node->nameLower = cur->nameLower;
                node->nameLower->nameHigher = node;
                cur->nameLower = node;
                break;
            }
            if (cmp == 0)
                return 0;
            if (cur->nameHigher == 0) {
                node->nameLower = cur;
                cur->nameHigher = node;
                break;
            }
            cur = cur->nameHigher;
        }
    } else if (cmp > 0) {
        while (cur != 0) {
            cmp = Str_Compare(name, cur->name);
            if (cmp < 0) {
                node->nameLower = cur;
                node->nameHigher = cur->nameHigher;
                node->nameHigher->nameLower = node;
                cur->nameHigher = node;
                break;
            }
            if (cmp == 0)
                return 0;
            if (cur->nameLower == 0) {
                node->nameHigher = cur;
                cur->nameLower = node;
                break;
            }
            cur = cur->nameLower;
        }
    } else {
        return 0;
    }
    return 1;
}
