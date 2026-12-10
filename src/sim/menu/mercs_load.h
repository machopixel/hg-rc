#ifndef HG_SIM_MENU_MERCS_LOAD_H
#define HG_SIM_MENU_MERCS_LOAD_H
#include <stdint.h>
#include "../mission/mercs_load.h"

/*
 * Sets up the panel s (+0 frame rectangle record, +0x18 text rectangle record): the image named at s+0x10 (with
 * 'L' at index 2 when [0x101c64f0] is 0 and 'G' at index 7 with [0x1014cb38]) sizes the text rectangle
 * (Rect_ScaleAroundCenter with 16.16 factors), the steps +0x64, +0x6c, +0x74, +0x7c come from s+0x54, code 5
 * scales both rectangles to the screen, and the points +0x58, +0x60, +0x68, +0x70, +0x78 are scaled to the frame.
 * With bit 0x10 in s+4 the text rectangle is moved to the frame's x.
 */
void __cdecl Menu_DrawTextPanel(uint8_t *s, int32_t code);

/*
 * Draws the panel s: Screen_LoadImages, a fill (bit 0x20 of s+4), the image s+0x14, a frame (bit 4), 0x1007581a;
 * returns 1 when Menu_IsEmpty(s) is 0, else 0 (0 also for a panel without its records).
 */
int32_t __cdecl Screen_DrawPanel(uint8_t *s);

/* Sets [0x10179d20], refreshes the values 0x1096fc00.. and writes the 10 dwords to "mercs.hud". */
void __cdecl Mercs_Save(void);

/* Reads the 10 dwords of "mercs.hud" (into 0x1096fc40.., 0x1096fbec, 0x1096fc1c, 0x1096fc20); [0x10179d20] = found. */
void __cdecl Mercs_Load(void);

/*
 * Lays out the two title panels of the table at 0x10149d28 (0x3c bytes each): rectangle scaled to the screen and
 * fitted to its image, mirrored to the left or right, the point +4 scaled, and the font name (0x101380a0 + 0x12 *
 * [0x101c64f0], "FONT" renamed "FNT") loaded to centre the text vertically (+8).
 */
void __cdecl Title_Layout(void);

/*
 * Draws the text in the rectangle measured with font name2 (0x1008de0a) moved by (dx, dy) or centred for a
 * negative value, with the image name1 behind it when name1 is not empty.
 */
void __cdecl Text_DrawBox(char *name1, char *name2, const char *text, int32_t dx, int32_t dy);

/*
 * Registers the saved games "keating\*.sfl" (also on the CD drive when they are not found) with
 * ProjFile_FindEntry and leaves the directory path at 0x1017aeb0.
 */
void __cdecl SaveGame_Register(void);

/* Opens "<dir at 0x1017aeb0>\<name>.sfl" with 0x100461e8 when the saved game is registered; else returns 0. */
void *__cdecl SaveGame_Open(const char *name);

#endif
