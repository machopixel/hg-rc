#include <string.h>
#include "../data/settings.h"
#include "../data/crtstream.h"
#include "filerec_copy.h"
#include "../util/access.h"
#include "../crt/crt_str_2.h"
#include "../files/crt_str.h"
#include "../world/node_set_2.h"
#include "../world/node_turn.h"
#include "filerec_open.h"
#include "../crt/hg_winheap.h"
#include "../crt/crt_ch.h"
#include "../files/crt_f.h"
#include "../crt/crt_f_2.h"
#include "../files/camera_mode.h"
#include "../data/files.h"
#include "../data/netgame.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../crt/crt_f_4.h"
#include "../files/archive_free.h"
#include "../files/archive_free_2.h"
#include "../files/path_in.h"
static const char g_nameMcgaDll[12] = "mcga.dll";  /* "mcga.dll" (was 0x1013b2c0) */
static const char g_cheatModeWb[4] = "wb";  /* wb (was 0x1013b37c) */

// FUNCTION: HGSIM 0x1004712a
int __cdecl NetSave_LoadFile(const char *name, void **out)
{
    uint32_t size;
    void *block;
    GameSettings rec;
    int h, i;

    h = File_ReadAll(Path_InFolder(name), &size, &block, (const uint32_t *)(0));
    if (h != -1) {
        *out = block;
        if (g_netActive != 0)
            ((GameSettings *)*out)->cells = 1;
        Crt_Close(h);
        return 1;
    }
    /* the default record: four 0x10000, 0xb, five 1, zeros, 8, the 9 bytes of g_nameMcgaDll, zeros */
    rec.audioOption3 = rec.soundVolume = rec.voiceVolume = rec.musicVolume = 0x10000;
    rec.audioFlags = 0xb;
    rec.textures = rec.terrainTextures = rec.detail = rec.cells = rec.model = 1;
    rec.particles = rec.lights = rec.shadows = rec.at034 = rec.at038 = rec.at03c = rec.at040 = 0;
    rec.volume = 8;
    memcpy(rec.driverName, g_nameMcgaDll, 9);      /* (the original moves it as two dwords and a byte) */
    for (i = 9; i < (int)sizeof(rec.driverName); i++)
        rec.driverName[i] = 0;
    rec.at064 = 0;
    rec.forceFeedback = 0;
    *out = Hg_HeapAlloc(g_heapCurrent, 1, 0x6c);
    memcpy(*out, &rec, sizeof(rec));
    return -1;
}

// FUNCTION: HGSIM 0x1004724c
int __cdecl NetSave_Save(const char *name, const void *data)
{
    int h = (int)Crt_Open((const void *)Path_InFolder(name), W8V_O_WRITE_NEW, 0x80);

    if (h == -1)
        return -1;
    Crt_Write(h, (const uint8_t *)(data), 0x6c);
    Crt_Close(h);
    return 0;
}

/* Copies the scrambled record file `name` byte by byte into the plain file `path`. */
// FUNCTION: HGSIM 0x10048613
int __cdecl FileRec_CopyToFile(const char *path, const char *name)
{
    uint8_t c[4];
    FileRec *rec;
    CrtStream *f;

    rec = File_OpenRead(name);
    if (rec == 0)
        return 1;
    f = Crt_FOpen(path, (g_cheatModeWb));
    if (f == 0)
        return 2;
    while (Pack_Read(rec, c, 1) == 1) {
        if (Crt_FWrite(c, 1, 1, f) != 1)
            return 3;
    }
    if (Crt_FClose(f) != 0)
        return 4;
    if (FileRec_Close(rec) != 0)
        return 5;
    return 0;
}
