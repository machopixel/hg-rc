#ifndef HG_SIM_MENU_SCREEN_FIND_3_H
#define HG_SIM_MENU_SCREEN_FIND_3_H
#include <stdint.h>
#include "../view/screen_types.h"
#include "../view/view.h"

struct ScreenKey;
struct ScreenKey *__cdecl Screen_FindKey(int32_t key);

int32_t __cdecl Menu_Push(void *stack, void *value);

#endif
