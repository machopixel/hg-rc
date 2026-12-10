#ifndef HG_SIM_MENU_MENU_KEY_H
#define HG_SIM_MENU_MENU_KEY_H
#include <stdint.h>
#include "../misc/menu_key.h"
#include "../util/access.h"

struct Menu;
void __cdecl Menu_KeyMatches(const void *a, const void *b, int value, uint32_t d, uint32_t e, struct Menu *obj);

#endif
