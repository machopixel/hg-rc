#ifndef HG_SIM_MENU_TEXT_INIT_H
#define HG_SIM_MENU_TEXT_INIT_H
#include <stdint.h>
#include "../files/text_init.h"

/*
 * Resolves 630 text literals of the DLL ("NO MESSAGE", "Mission successful", the squad replies,
 * the weapon names, ...) through the text lookup table [0x1017d594] (Lang_Find: the table's value
 * for the literal, else the literal itself) and stores the results in the text pointer globals at
 * 0x101c42a8..0x101c5290; three results are copied (Str_Copy) into the buffers 0x101c4a40,
 * 0x101c5180 and 0x101c4860, and 30 globals get the address of a literal without a lookup (the
 * axis and button names "Down/Up", "HatUp", "Mouse", ...). Then it fills the tables that hold copies
 * of these pointers: Radio_SetReplyTexts, Menu_SetMouseTexts, Menu_SetSystemsTexts, Menu_SetAudioTexts, Menu_SetCombatTexts,
 * Menu_SetAbortTexts, Menu_SetFormationTexts, View_SetReadoutTexts and Weapon_SetNames, in that order.
 */
void __cdecl Text_InitStrings(void);

#endif
