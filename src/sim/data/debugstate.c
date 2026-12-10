/* The mono debug monitor's state (debugstate.h): starting values as in 1.2's data; members not named start at
   zero. */
#include "debugstate.h"

MonoMonitor g_mono = {
    .lastRow = 0x3,
    .firstRow = 0x3,
    .row = 0x3,
    .frameRateAt = { 0x51f, 0x147b },
    .memoryAt = { 0x51f, 0x2148 },
    .positionAt = { 0xccd, 0xb333 },
    .showMemory = 0x1,
    .spinnerOn = 0x1,
    .spinnerDelay = 0x4,
    .spinnerGlyph = 0x3,
    .page = 0xffffffff,
    .listLast = 0xffffffff,
    .listFirst = 0xffffffff,
    .pageShown = 0xffffffff,
};
