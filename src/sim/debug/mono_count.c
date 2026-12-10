#include "../render/render_defs.h"
#include "../data/gearblock.h"
#include "../ai/ai_target.h"
#include "../ai/list_for.h"
#include "debug_slot.h"
#include "../hud/ai_choose.h"
#include "mono_clear.h"
#include "../net/hud_save.h"
#include "../files/crt_str.h"
#include "../view/view.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../files/crt_f.h"
#include "../gear/obj_tree.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/sight.h"
#include "../data/weapons.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "mono_count.h"
#include "../hud/hud_save.h"
#include "../world/world_all.h"
static const char g_monoFormatCounts[56] = "Objects: %d  Polygons: %d  Vertices: %d Curpolys: %d";  /* "Objects: %d  Polygons: %d  Vertices: %d Curpolys: %d" (was 0x1012dd3c) */
static const char g_monoTextPolygons[32] = "Polygons:       Curpolys:     ";  /* "Polygons:       Curpolys:     " (was 0x1012dd1c) */
static const char g_monoTextObjects[32] = "Objects:        Vertices:     ";  /* "Objects:        Vertices:     " (was 0x1012dcfc) */
static const char g_monoFmtFmt44dD[8] = "%4.4d";  /* %4.4d (was 0x1012dd8c) */
static const char g_monoFmtFmt44dC[8] = "%4.4d";  /* %4.4d (was 0x1012dd84) */
static const char g_monoFmtFmt44dB[8] = "%4.4d";  /* %4.4d (was 0x1012dd7c) */
static const char g_monoFmtFmt44d[8] = "%4.4d";  /* %4.4d (was 0x1012dd74) */

// FUNCTION: HGSIM 0x10007c9e
void __cdecl Mono_CountObjects(void)
{
    char text[0x50];
    int i = 0;
    CellHead *list;

    if (g_monoEnabled == 0 && g_mono.countAlways == 0)
        return;
    g_mono.countCurpolys = 0;
    g_mono.countPolygons = g_mono.countCurpolys;
    g_mono.countVertices = g_mono.countPolygons;
    g_mono.countObjects = g_mono.countVertices;
    World_AllCells();
    while ((list = g_visibleCells[i]) != 0) {
        List_ForEach(list, (void(__cdecl *)(void *))Mono_AddObjectTotals);
        i++;
    }
    List_ForEach(g_world.apartCell, (void(__cdecl *)(void *))Mono_AddObjectTotals);
    if (g_monoEnabled == 0)
        return;
    if (g_mono.countsSummary == 0) {
        if (g_monoEnabled != 0) {
            if (g_monoEnabled != 0)
                Mono_PutText(g_monoTextObjects, 0, 1, 0xf);
            if (g_monoEnabled != 0)
                Mono_PutText(g_monoTextPolygons, 0, 2, 0xf);
        }
        if (g_mono.countAlways != 0) {
            Crt_SPrintf(text, g_monoFormatCounts, g_mono.countObjects, g_mono.countPolygons, g_mono.countVertices,
                             g_monoObjectCount);
            Hud_ShowMessage(text, g_statusText, 0xb5, 0x50);
        }
        g_mono.countsSummary = 1;
    }
    if (g_monoEnabled == 0)
        return;
    Crt_SPrintf(text, (const char *)((uint8_t *)g_monoFmtFmt44d), g_mono.countObjects);
    if (g_monoEnabled != 0)
        Mono_PutText(text, 10, 1, 0xf);
    Crt_SPrintf(text, (const char *)((uint8_t *)g_monoFmtFmt44dB), g_mono.countVertices);
    if (g_monoEnabled != 0)
        Mono_PutText(text, 0x1a, 1, 0xf);
    Crt_SPrintf(text, (const char *)((uint8_t *)g_monoFmtFmt44dC), g_mono.countPolygons);
    if (g_monoEnabled != 0)
        Mono_PutText(text, 10, 2, 0xf);
    Crt_SPrintf(text, (const char *)((uint8_t *)g_monoFmtFmt44dD), g_monoObjectCount);
    if (g_monoEnabled != 0)
        Mono_PutText(text, 0x1a, 2, 0xf);
}
