/*
 * Original 0x10033c24..0x1003ac07. The first group writes to the text screen at physical address 0xB0000 (the
 * monochrome adapter, 80 columns by 25 rows of character/attribute byte pairs) which the debug output of the DLL
 * uses; every use is guarded by the dword at 0x10a3ade8. These functions touch that address directly, so they must
 * only run where it is mapped.
 */
#ifndef HG_SIM_UNSORTED_1003_W2E_H
#define HG_SIM_UNSORTED_1003_W2E_H
#include "../sound/mono_clear.h"
#include "../world/grid_floor.h"
#include "../world/mono_clear.h"

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Writes the characters of s at (col, row) of the text screen with the attribute
 * byte attr (low 8 bits). Does nothing for a column outside 0..79, a row outside
 * 0..24 or an empty string; at most 80 characters are written and a long string
 * continues into the next row's cells.
 */
void __cdecl Mono_PutText(const char *s, short col, short row, short attr);
/* Fills the whole screen (0xFA0 bytes) with 0x20. */
void __cdecl Mono_Clear(void);

/* The debug text screen (the original's 0xB0000): offset = row * 0xA0 + column * 2. */
#define MONO_SCREEN_BYTES (26u * 0xA0u)
extern uint8_t g_monoScreen[MONO_SCREEN_BYTES];

/*
 * Sets the dword 0x10a3ade8 to 1 (text screen in use), clears the screen, sets
 * [0x1015f1e8] to 1 and fills the 80-character line at 0x10a3ae20 with spaces.
 */
void __cdecl Mono_Enable(void);

/*
 * Counts [0x1012dca4] down; at 0 it restarts at 4 and writes the next of the four
 * glyphs at 0x1012dca0 (index [0x1012dca8], counting down from 3) at column 79 of row 0.
 */
void __cdecl Mono_TickSpinner(void);

/* Writes s (at most 78 characters, padded with spaces, one leading space) on row 0 with attribute 0x78. */
void __cdecl Mono_PutTopLine(const char *s);

/* Blanks rows 3..23 with the spaces line at 0x10a3ae20 and resets the cursor row [0x1012dc7c], [0x1012dc78] to 3 and [0x1015d024] to 0. */
void __cdecl Mono_ClearLog(void);

/*
 * Prints s character by character at the cursor (column [0x1015d080], row [0x1012dcac],
 * attribute 7); a newline or column 80 moves to the next row, and past row 23 the log is
 * cleared and starts again at row 3. Ends with [0x1012dc78] = the row.
 */
void __cdecl Mono_PrintText(const char *s);

#endif
