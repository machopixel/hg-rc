#include "music_resume.h"
#include "../util/access.h"
#include "gdi_set.h"
/* 1.2's WAV music (resume 0x10015f59, pause 0x10015f1b, stop 0x10015f97) with the Ogg files of platform/music.h in
 * place of the CD (the music plays from the music folder, the CD is ignored) */
#include "../../platform/music.h"
#include "../data/settings.h"
#include "../data/state9.h"
#define W4UC_PAUSE(on) Music_Pause(on)

// FUNCTION: HGSIM 0x1001f367
void __cdecl Music_Resume(void)
{
    if (g_music.paused != 0) {
        if (g_music.cdTrack != -1 && (g_settings.audioFlags & 8) != 0)
            W4UC_PAUSE(0);
        g_music.paused = 0;
    }
}

// FUNCTION: HGSIM 0x1001f335
void __cdecl Music_PauseCd(void)
{
    if (g_music.paused == 0) {
        if (g_music.cdTrack != -1 && (g_settings.audioFlags & 8) != 0)
            W4UC_PAUSE(1);
        g_music.paused = 1;
    }
}

// FUNCTION: HGSIM 0x1001f399
void __cdecl Music_StopCd(void)
{
    if (g_music.cdTrack != -1) {
        Music_Stop();
        g_music.paused = 0;    /* 1.2 also clears the pause */
    }
}

// FUNCTION: HGSIM 0x1001f4d3
void __cdecl Music_ResumeCall(void)
{
    Music_Resume();
}
