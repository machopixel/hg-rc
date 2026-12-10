/* The effects' tables and state. */
#include "fxdata.h"
#include "fxrecord.h"
const char g_sndFxWllc[12] = "AFXWLLLC";
const char g_sndFxWllcB[12] = "AFXWLLLC";
FxPool g_fxPool = {
    .limit = 1,
};
FxTables g_fxTables;
int32_t g_fxPanePoint[2] = { 0x28f, 0x28f };
char g_fxText[0x50] = {0};
struct FxRecord g_fxRecords[FX_POOL_RECORDS];
