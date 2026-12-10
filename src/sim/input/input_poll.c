#include "../hud/input_poll.h"
#include "../data/settings.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../hud/render_submit.h"
#include "../world/grid_free.h"
#include "../ai/group_profile.h"
#include "../gear/gear_scale.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "../platform/drivers.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/consts10.h"
#include "input_poll.h"
#include "input_read_2.h"
#include "../misc/misc_refresh.h"
#include "../util/flags_check.h"
static const float g_inputK1Point52588Em5 = 1.52587891e-05f;  /* (was 0x1012b470) */

/* The device methods: +0x10 (state, arg), +0x14 (state, buffer, buffer), +0x18 (&key word). */
typedef void(__cdecl *W12DevPollFn)(uint32_t state, uint32_t arg);
typedef void(__cdecl *W12DevReadFn)(uint32_t state, uint32_t a, uint32_t b);
typedef void(__cdecl *W12DevKeyFn)(int16_t *key);
#define W12_DEV_OPEN(d) g_inputMaps.devices.open[(d)]
#define W12_DEV_STATE(d) g_inputMaps.devices.record[(d)].state

// FUNCTION: HGSIM 0x10055048
void __cdecl Input_PollAnalogs(void)
{
    int16_t key = 0; /* start value: no key without an open keyboard */
    int32_t i;

    if (g_netActive == 0 || (g_netSetupFlags & 1) != 0) {
        for (i = 0; i < g_inputMaps.analogCount; i++) {
            InputAnalog *r = &g_inputMaps.analogs[i];
            InputSink *a = (InputSink *)r->sink;

            if (a->reset != 0 && (int8_t)*a->reset != 0) {
                if (r->source != 0) {
                    uint32_t d = r->device;

                    if (W12_DEV_OPEN(d) != 0)
                        Input_DriverPoll(g_inputMaps.devices.driver[d], W12_DEV_STATE(d), r->channel);
                }
                a->current.u32 = a->scale.u32;
                U32(a->value, 0) = 0;
                r->last.u32 = 0;
            } else if (a->set != 0 && (int8_t)*a->set != 0) {
                uint32_t raw = (uint32_t)Render_Ftol((double)FL(a->id, 0) * (double)g_inputK65536 +
                                                     (double)g_inputKHalf);
                double t = (double)(int32_t)(raw << ((uint32_t)(int32_t)(int8_t)a->shift & 31));

                t = t - (double)a->low.s32;
                t = t * g_inputKTwo;
                t = t / (double)a->range.s32;
                t = t - g_inputK65536B;
                U32(a->value, 0) = 0;
                a->current.s32 = Render_Ftol(t);
            }
            a->polled = 0;
        }
        for (i = 0; i < INPUT_BINDINGS; i++) {
            if (g_inputBindings[i].kind != 0)
                *(uint8_t *)g_inputBindings[i].target = 0;
        }
        for (i = 0; i < g_inputMaps.deviceCount; i++) {
            if (W12_DEV_OPEN(i) != 0 && ((int32_t)((u32a)g_chatTarget) == -2 || (uint32_t)i != (uint32_t)g_inputMaps.keyboard))
                Input_DriverRead(g_inputMaps.devices.driver[i], W12_DEV_STATE(i), g_inputMaps.devices.buffer[i].axes,
                                                                   (void *)g_inputMaps.devices.buffer[i].keyBits);
        }
        for (i = 0; i < g_inputMaps.discreteCount; i++) {
            InputDiscrete *b = &g_inputMaps.discretes[i];

            if (g_inputMaps.pollAll != 0 || b->menu != 0) {
                uint8_t v = (uint8_t)Flags_CheckList(b->chordCount, b->chord);

                if ((int8_t)b->mode == 0 || (int8_t)b->last == 0)
                    *(uint8_t *)b->target = (uint8_t)(*(uint8_t *)b->target | v);
                b->last = v;
            }
        }
        for (i = 0; i < g_inputMaps.analogCount; i++) {
            InputAnalog *r = &g_inputMaps.analogs[i];
            InputSink *a;
            int32_t w;

            if (g_inputMaps.pollAll == 0 && r->menu == 0)
                continue;
            if (Input_ReadAnalog(r) == 0 && r->source != 0 &&
                Flags_CheckList(r->chordCount, r->chord) != 0) {
                int32_t v = (int32_t)(U32(r->source, 0) * r->sign.u32);

                a = (InputSink *)(uintptr_t)r->sink;
                if (r->device == (uint32_t)g_inputMaps.joystick && SETREC->at064 == 0 &&
                    (r->channel == (uint32_t)g_inputMaps.joystickPan || r->channel == (uint32_t)g_inputMaps.joystickTilt)) {
                    if (r->last.s32 != v) {
                        if (a->current.s32 >= 0) {
                            if (v > a->current.s32)
                                a->current.s32 = v;
                            else if (v < 0)
                                a->current.u32 = a->current.u32 + (uint32_t)v;
                            else if (a->current.s32 == S32(a->value, 0))
                                a->current.s32 = v;
                        } else {
                            if (v < a->current.s32)
                                a->current.s32 = v;
                            else if (v >= 0)
                                a->current.u32 = a->current.u32 + (uint32_t)v;
                            else if (a->current.s32 == S32(a->value, 0))
                                a->current.s32 = v;
                        }
                        r->last.s32 = v;
                    }
                } else if (r->last.s32 != v) {
                    a->current.s32 = v;
                } else if (a->current.s32 == S32(a->value, 0)) {
                    a->current.s32 = v;
                }
                r->last.s32 = v;
            }
            a = (InputSink *)(uintptr_t)r->sink;
            w = a->current.s32;
            if (w > 0x10000)
                w = 0x10000;
            if (w < -0x10000)
                w = -0x10000;
            w = (int32_t)((uint32_t)(w + 0x10000) * a->range.u32);
            w = w / 2;
            w = (int32_t)((uint32_t)w + a->low.u32);
            w = w >> ((uint32_t)(int32_t)(int8_t)a->shift & 31);
            FL(a->id, 0) = (float)((double)w * (double)g_inputK1Point52588Em5);
        }
    }
    if (W12_DEV_OPEN(g_inputMaps.keyboard) != 0)
        Input_DriverKey(g_inputMaps.devices.driver[g_inputMaps.keyboard], &key);
    if ((int32_t)key == 0x40d)
        ToggleFullScreen();
    else
        g_playerControls.key = key;
}