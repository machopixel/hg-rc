#ifndef HG_SIM_MENU_TEXT_DRAW_H
#define HG_SIM_MENU_TEXT_DRAW_H
#include <stdint.h>
#include "../view/screen_types.h"
#include "../hud/pane_angle.h"

/* Draws text into pane with font, wrapped at the pane's width: nothing when one of them is 0 or the text is
 * empty. A heap copy (HeapAlloc / HeapFree on [0x1017b8f8]) is cut into lines at newlines, or at the last space
 * or tab before the character that passes the width (character widths from 0x100f2cec / 0x100eccf3 by the display
 * mode; without a blank the overflowing character itself is cut off), starting at Rect_ScalePoint(pane, the point
 * 0x1014b9a8) and moving down by the font's height (0x100ecce0) while above the pane's height; each non-empty
 * line is drawn with the routine of the display mode. */
void __cdecl Text_DrawWrapped(const ScreenRect *pane, const char *text, void *font);

#endif
