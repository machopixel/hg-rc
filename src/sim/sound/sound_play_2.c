#include "mono_show.h"
#include "../data/soundnames.h"
#include "../data/animtask.h"
#include "../data/scenenode.h"
#include "../debug/model_add.h"
#include "obj_free.h"
#include "../files/res_collect.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../ai/ai_fire.h"
#include "../ai/ai_state_2.h"
#include "sdl_sound.h"
#include "../world/cache_dump.h"
#include "../data/sight.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../files/cache_dump.h"
#include "sound_distance.h"
#include "sound_stop.h"
#include "../util/vec_to.h"
static const float g_sightHundredB = 100.0f;  /* (was 0x101110d4) */
static const float g_sight65535 = 65535.0f;  /* (was 0x101110d0) */


// FUNCTION: HGSIM 0x1000e737
int32_t __cdecl Sound_StartSlot(int32_t a0, uint32_t a1, int32_t a2, const uint8_t *a3, int32_t a4, int32_t a5, uint32_t a6,
                             int32_t a7, int32_t a8, uint32_t a9, uint32_t a10, UnitPtr a11)
{
    float scale;
    int32_t v, slot;

    (void)a7;   /* the original only stores a word of table 0x109f1524 (or [0x1012df44]) into this argument */
    if (g_soundState == 0 || g_soundDevice == 0)
        return -2;
    if (g_soundState->started == 0)
        return -2;
    scale = (float)((double)(int32_t)((uint32_t)a4 - 0x2710u) / (double)g_sight65535);
    v = Render_Ftol((double)a4 - (double)(int32_t)((uint32_t)a5 - 0xffffu) * (double)scale);
    if (v < -0x1770)
        return 0;
    if (v > 0)
        v = 0;
    a9 &= 0xff00;
    if (a2 < 1) {
        if (a3 == 0)
            return -6;
        a9 |= 0x32;
    } else if (SOUND_NAME(a2)->prio != -1) {
        a9 |= (uint32_t)(int32_t)SOUND_NAME(a2)->prio;
    } else {
        a9 |= 0x32;
    }
    slot = SndSdl_1000e0d9(a2, a3, (uint16_t)a9, (uint32_t)(-1), a8, a10, a11);
    if (slot < 0)
        return slot;
    g_soundState->startTick[slot] = g_simTime;
    if (a0 > ((s32a)g_frameTime))
        g_soundState->startTick[slot] += (uint32_t)a0;
    if (a8 >= 0)
        g_soundState->next[slot] = a8;
    else
        g_soundState->next[slot] = -1;
    g_soundState->pan[slot] = a6;
    g_soundState->position[slot] = a1;
    g_soundState->volume[slot] = v;
    g_soundState->state[slot] = 1;
    return slot;
}

// FUNCTION: HGSIM 0x1000eb12
int32_t __cdecl Sound_PlayAtPoint(float x, float y, float z, const char *name, int quieter, uint32_t a5, UnitPtr a6)
{
    float r14, r18, r4, rc;     /* the four results of 0x100cbc6b */
    float d;

    if (name == 0)
        return 0;
    if (name[0] == 0)
        return 0;
    Vec_ToAngles(x, y, z, &r14, &r18, &r4, &rc);
    d = (float)((double)r18 / (double)g_sightHundredB);
    if ((double)g_dayLimit > (double)d || g_dayLimit == 0) {
        int32_t vol = Sound_DistanceToVolume(d);

        if (vol <= 0) {
            int32_t pan;

            if (quieter != 0)
                vol -= 1000;
            if (vol < -10000)
                vol = -10000;
            pan = Render_Ftol((double)r18 * (double)g_soundPanScale);
            Sound_PlayAt3D((uint32_t)pan, (uint32_t)Render_Ftol(r14), (const void *)name, (uint32_t)vol,
                         0xffffffffu, (uint16_t)a5, a6);
        }
    }
    return Render_Ftol(r18);
}

// FUNCTION: HGSIM 0x1000ee23
void __cdecl Sound_UpdatePositional(SoundTask *obj)
{
    int started = 0;
    float px, py, pz;
    float r1c, r18, r28;
    int32_t vol;

    if (g_soundState == 0)
        return;
    if (obj->restart != 0) {
        obj->restart = 0;
        return;
    }
    Node_GetPosition(obj->node, (uint32_t *)&px, (uint32_t *)&py, (uint32_t *)&pz);
    px = (float)((double)g_camera->x - (double)px);
    py = (float)((double)g_camera->y - (double)py);
    pz = (float)((double)g_camera->z - (double)pz);
    Vec_ToAngles(px, py, pz, &r1c, &r18, &r28, &r28);
    if (!((double)obj->range >= (double)r18)) {
        Sound_StopPositional(obj);
        return;
    }
    if (obj->channel == -1) {
        int i;

        for (i = 0xb; i < 0x10; i++) {
            if (g_soundState->state[i] == 0) {
                obj->channel = i;
                break;
            }
        }
        if (obj->channel == -1)
            return;
        if (obj->sample == 0)
            /* the original also pushes a fourth argument (0); 0x100282d4 reads three */
            obj->sample = Cache_UseItem(0, (int)obj->sound,
                                                             (const void *)FILE_EXT(FX_WAV));
        if (obj->sample == 0) {
            if (obj->sound != -1)
                Res_Unuse((int)obj->sound, (const void *)FILE_EXT(FX_WAV));
            obj->channel = -1;
            obj->sample = 0;
            return;
        }
        g_soundState->id[obj->channel] = (int32_t)obj->sound;
        g_soundState->mode[obj->channel].word = 0x1000;
        started = 1;
    }
    vol = Sound_DistanceToVolume(r18);
    if (vol <= -10000) {
        Sound_StopPositional(obj);
        return;
    }
    if (started != 0 || g_soundState->state[obj->channel] == 0)
        g_soundState->state[obj->channel] = 1;
}
