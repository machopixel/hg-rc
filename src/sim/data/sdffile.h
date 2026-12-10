/* A scene object's SDF file (Cache_Load "SDF"): up to 10 part names (the first is the
   object's own WTB), and each part's WTB key (g_wtbKey while it is read). Read by SceneObj_Load and World_PlaceObject. */
#ifndef HG_SIM_DATA_SDFFILE_H
#define HG_SIM_DATA_SDFFILE_H

#include <stdint.h>
#include "../util/access.h"

#define SDF_PARTS 10

typedef struct SdfFile {
    uint8_t head[0xc];          /* +0x0 */
    char parts[SDF_PARTS][0x20];    /* +0xc: names, an empty one ends the list */
    uint32_t keys[SDF_PARTS];       /* +0x14c */
} SdfFile;

typedef char SdfFile_Size[sizeof(SdfFile) == 0x174 ? 1 : -1];


#endif
