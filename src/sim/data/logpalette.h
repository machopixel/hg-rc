/* The window's GDI palette record (g_gdiPalette): 1.2 keeps a
 * LOGPALETTE at 0x1011dac0 (version 0x300, 256 entries), fills its entries from the display palette (Gdi_SetPalette
 * 0x1006ef5f..0x1006ef9f: each colour << 2, flags 4 = PC_NOCOLLAPSE) and passes it to CreatePalette (0x1006efb2) or
 * its entries to SetPaletteEntries (0x1006efdf). The port fills it the same way; the window's palette is set from
 * g_displayPalette (platform/picture.h). */
#ifndef HG_SIM_DATA_LOGPALETTE_H
#define HG_SIM_DATA_LOGPALETTE_H

#include <stddef.h>
#include <stdint.h>

typedef struct PaletteEntry {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t flags;
} PaletteEntry;

typedef struct LogPalette {
    uint16_t version;           /* +0x0: 0x300 */
    uint16_t count;             /* +0x2: 0x100 */
    PaletteEntry entries[256];  /* +0x4 */
} LogPalette;

typedef char PaletteEntry_Size[sizeof(PaletteEntry) == 4 ? 1 : -1];
typedef char LogPalette_Size[sizeof(LogPalette) == 0x404 ? 1 : -1];
typedef char LogPalette_entries_At[offsetof(LogPalette, entries) == 4 ? 1 : -1];

#endif
