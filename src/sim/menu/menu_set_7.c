#include "../gear/anim_is.h"
#include "../util/access.h"
#include "../data/missions.h"
#include "../data/crt.h"
#include "../data/menus.h"
#include "menu_set_7.h"

// FUNCTION: HGSIM 0x10010145
/* b is the menu option (MenuOption_Setup passes the item); 1.2 read its +8 dword, the list (through the typed
   field), and stored the routine in the list's first dword, its routine */
void __cdecl Menu_SetRecordRoutine(const void *a, const void *b)
{
    MenuList0 *list;

    if (a == 0 || b == 0)
        return;
    list = (MenuList0 *)((const MenuOption *)b)->list;
    if (list == 0)
        return;
    list->routine = g_recordFieldRoutine;
}
