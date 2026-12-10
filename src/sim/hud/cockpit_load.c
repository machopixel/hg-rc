#include "../fx/shot_unwatch.h"
#include "../util/access.h"
#include "../data/labels.h"
#include "../data/lang.h"
#include "../data/readout.h"
#include "../data/renderstate.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "cockpit_load.h"

/* Address of a piece of the DLL's data, as stored in its own tables. */

// FUNCTION: HGSIM 0x1002ba28
void __cdecl Cockpit_LoadLayout(int which)
{
    uint32_t set = (uint32_t)which + g_language * 2u;
    int i, k;

    g_panelSlide.offset = (uint32_t)g_cockpit.slideLimit[g_language];
    for (i = 0; i < 0x1e; i++) {
        g_panelRects2[i] = g_cockpit.layouts[set][i];    /* 1.2: five dwords; the record is larger with 8-byte pointers */
    }
    for (i = 0; i < 0x77; i++)
        g_hudShapeNames[(uint32_t)i] = g_hudLabels[set][i];
    if (g_renderOptions.lightLevel != 0)
        g_hudShapeNames[0x51][7] = 0x47;
    for (i = 0; i < 0x1e; i++) {
        uint32_t lo = (uint32_t)g_cockpit.points[set][i].x;
        uint32_t hi = (uint32_t)g_cockpit.points[set][i].y;

        g_cockpit.scaled[i].x = (int32_t)lo;
        g_cockpit.scaled[i].y = (int32_t)hi;
    }
    g_hudSegments[0].name = 7;
    g_hudSegments[1].name = 8;
    g_hudSegments[2].name = 9;
    g_hudSegments[3].name = 0xa;
    g_hudSegments[4].name = 0xb;
    g_hudSegments[5].name = 0xc;
    g_hudSegments[6].name = 0xd;
    g_statusText = g_languageFonts.names[g_language][0];   /* the language's status font name */
    g_hudFont.image = g_languageFonts.names[g_language][1];   /* the language's HUD font name */
    if (which == 0) {
        g_cockpit.setupRect[0] = 0;
        g_cockpit.setupRect[1] = 0;
        g_cockpit.setupRect[2] = 0xeb;
        g_cockpit.setupRect[3] = 0xbe;
    } else {
        g_cockpit.setupRect[0] = 0x17e;
        g_cockpit.setupRect[1] = 0;
        g_cockpit.setupRect[2] = 0x102;
        g_cockpit.setupRect[3] = 0xbe;
    }
}
