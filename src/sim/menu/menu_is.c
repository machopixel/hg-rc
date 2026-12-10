#include "menu_is.h"
#include "../data/menus.h"
#include "../data/textpanels.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../data/texts.h"
#include "../data/state9.h"

// FUNCTION: HGSIM 0x10076676
int __cdecl Menu_IsEmpty(const struct TextPanel *p)
{
    return p->depth == 0;   /* no menu on the panel's stack */
}

// FUNCTION: HGSIM 0x1007dc1f
void __cdecl Menu_SetMouseTexts(void)
{
    g_mouseAxisTexts[0] = (void *)(uintptr_t)g_text.mouseDownUpMovement;
    g_mouseAxisTexts[1] = (void *)(uintptr_t)g_text.mouseLeftRightMovement;
    g_mouseAxisShort[0] = (void *)(uintptr_t)g_text.downUp2;
    g_mouseAxisShort[1] = (void *)(uintptr_t)g_text.leftRight2;
    g_mouseButtonTexts[0] = (void *)(uintptr_t)g_text.leftButton;
    g_mouseButtonTexts[1] = (void *)(uintptr_t)g_text.middleButton;
    g_mouseButtonTexts[2] = (void *)(uintptr_t)g_text.rightButton;
    g_mouseButtonShort[0] = (void *)(uintptr_t)g_text.leftbtn;
    g_mouseButtonShort[1] = (void *)(uintptr_t)g_text.middlebtn;
    g_mouseButtonShort[2] = (void *)(uintptr_t)g_text.rightbtn;
}
