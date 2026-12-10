#ifndef HG_SIM_MISC_MENUCALLS_H
#define HG_SIM_MISC_MENUCALLS_H
#include "../data/menus.h"
#include <stdint.h>
#include "../menu/menucalls.h"
#include "../routines.h"

void __cdecl MenuOption_Setup(void *option, void *a, void *b);

/* +0x10 */
uint32_t __cdecl MenuOption_Get(void *option, uint32_t arg);

/* +0x14 */
void __cdecl MenuOption_Set(void *option, uint32_t arg, uint32_t value);

/* +0x18 */
uint32_t __cdecl MenuOption_Index(void *option, uint32_t arg, uint32_t value);

/* +0x1c */
void __cdecl MenuOption_Ctx(void *option, uint32_t arg);

/* +0x20 */
const char *__cdecl MenuList_Text(void *list, uint8_t *menu, MenuOption * item, int32_t row, uint32_t x, uint32_t y,
                                  struct Menu *state);

/* list +0 */
void __cdecl MenuItem_Draw(void *item, uint8_t *s, void *arg, int32_t row, int32_t x, int32_t y, struct Menu *menu);

/* A menu's check routine (+0x14) on a menu entry: routine(entry, menu); 0 for the empty number. */
int __cdecl Menu_Check(MenuCheckRt routine, void *entry, void *menu);

#endif
