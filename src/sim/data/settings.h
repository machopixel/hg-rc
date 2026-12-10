/* The CD track and the live game settings. */
#ifndef HG_SIM_DATA_SETTINGS_H
#define HG_SIM_DATA_SETTINGS_H

#include "soundstate.h"

#include <stddef.h>
#include <stdint.h>

/* the live settings (27 words; NetSave_LoadFile copies all of them to and from the saved record) */
typedef struct GameSettings {
    uint32_t audioOption3;  /* audio option 3 */
    uint32_t soundVolume;  /* audio option 0, every sound plays at it */
    uint32_t voiceVolume;  /* audio option 1 */
    uint32_t musicVolume;  /* audio option 2 */
    uint32_t audioFlags;  /* bit 1 voice / option 4, bits 2-3 music on */
    uint32_t textures;      /* +0x14: View_SetTextures */
    uint32_t terrainTextures; /* +0x18: View_SetTerrainTextures */
    uint32_t detail;        /* +0x1c: Settings_SetDetail */
    uint32_t cells;         /* +0x20: Settings_SetCells (Cell_RelinkAll) */
    uint32_t model;         /* +0x24: Settings_SetModel */
    uint32_t particles;     /* +0x28: Settings_SetParticles */
    uint32_t lights;        /* +0x2c: Settings_SetLights */
    uint32_t shadows;       /* +0x30: Settings_SetShadows */
    uint32_t at034;
    uint32_t at038;         /* +0x38: non-zero: the sky pass sets the clear-depth render state */
    uint32_t at03c;         /* +0x3c: non-zero: SimMain adds 0x200 to the display driver flags */
    uint32_t at040;
    int32_t volume;         /* +0x44: the saved master volume (g_volumeScaled) */
    char driverName[0x1c];  /* +0x48: the display driver chosen ("scan": none) */
    uint32_t at064;         /* +0x64: Settings_SetWord64; 0: the joystick pan / tilt channels are handled by Input_Poll */
    uint32_t forceFeedback; /* +0x68: non-zero: SimMain starts force feedback */
} GameSettings;
typedef char GameSettingsSize[sizeof(GameSettings) == 0x6c ? 1 : -1];
typedef char GameSettings_driverName_At[offsetof(GameSettings, driverName) == 0x48 ? 1 : -1];
extern GameSettings g_settings;  /* (was 0x101321b0) */
/* the saved settings record (g_settingsRecord) has the same layout */
#define SETREC ((GameSettings *)g_settingsRecord)

#endif
