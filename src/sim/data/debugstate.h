/* The mono debug monitor's state: the fields that only src/sim/debug uses. They were single globals of 1.2's data
   (1.2 0x10105240.. and 0x1012d408..). Put back to its starting value by Data_ResetAll. */
#ifndef HG_SIM_DATA_DEBUGSTATE_H
#define HG_SIM_DATA_DEBUGSTATE_H

#include <stdint.h>

typedef struct MonoMonitor {
    /* the log rows on the mono screen (Mono_PrintText, Mono_ClearLog); the rows start as 3 */
    uint32_t lastRow;
    uint32_t firstRow;
    uint32_t row;
    uint32_t column;
    uint8_t clearMark;
    /* where the three status boxes go, as 16.16 screen points (Mono_LayoutPoints) */
    int32_t frameRateAt[2];
    int32_t memoryAt[2];
    int32_t positionAt[2];
    /* what Mono_Dispatch shows; the debug keys switch these (Debug_OnKey) */
    uint32_t showMemory;
    uint32_t showWordTable;
    uint32_t showFrameRate;
    uint32_t showCounts;
    uint32_t showPosition;
    uint32_t showCacheItems;
    uint32_t positionOn;
    uint32_t memoryShown;
    uint32_t clearFrameRate;
    uint32_t clearPosition;
    uint32_t clearMemory;
    /* the spinner (Mono_TickSpinner); starts on, delay 4, glyph 3 */
    uint32_t spinnerOn;
    uint32_t spinnerDelay;
    uint32_t spinnerGlyph;
    /* the page shown and the mission list on it (Mono_ShowPage, Mono_ShowMissions); start as 0xffffffff */
    uint32_t page;
    uint32_t listLast;
    uint32_t listFirst;
    uint32_t pageShown;
    uint32_t objectiveRow;
    /* the object counts (Mono_CountObjects, Mono_AddObjectTotals) */
    uint32_t countVertices;
    uint32_t countCurpolys;
    uint32_t countObjects;
    uint32_t countPolygons;
    uint32_t countAlways;
    uint32_t countsSummary;
    /* the frame rate (Mono_ShowFrameRate) */
    uint32_t countFrames;
    uint32_t frameRateWhole;
    uint32_t frameRateFrac;
    uint32_t frameTicks;
    uint32_t frameCount;
    /* Mono_Dispatch's tick */
    uint32_t tickNext;
    uint32_t tickOn;
    uint32_t tickOut;
    uint32_t tickIn;
} MonoMonitor;

extern MonoMonitor g_mono;

#endif
