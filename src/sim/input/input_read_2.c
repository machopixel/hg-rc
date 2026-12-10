#include "../gear/gear_scale.h"
#include "../data/units.h"
#include "../render/render_defs_3.h"
#include "../hud/render_submit.h"
#include "../data/pof.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "../platform/drivers.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/consts10.h"
#include "input_read_2.h"

// FUNCTION: HGSIM 0x10054d98
int __cdecl Input_ReadAnalog(void *param)
{
    const InputAnalog *r = (const InputAnalog *)param;
    InputSink *p = (InputSink *)(uintptr_t)r->sink;
    int state = (int8_t)p->polled;
    const uint8_t *flag;

    flag = p->reset;
    if (flag != 0 && (int8_t)*flag != 0) {
        if (r->source != 0) {
            uint32_t slot = r->device;
            uint32_t arg = r->channel;

            Input_DriverPoll(g_inputMaps.devices.driver[slot], g_inputMaps.devices.record[slot].state, arg);
        }
        S32(p->value, 0) = 0;
        p->current.u32 = p->scale.u32;
        state = 1;
    } else {
        flag = p->set;
        if (flag != 0 && (int8_t)*flag != 0) {
            int32_t n = Render_Ftol((double)F32(p->id, 0) * (double)g_inputK65536 + (double)g_inputKHalf);
            double d;

            n = (int32_t)((uint32_t)n << ((int8_t)p->shift & 31));
            d = (double)n;
            d = d - (double)p->low.s32;
            d = d * g_inputKTwo;
            d = d / (double)p->range.s32;
            d = d - g_inputK65536B;
            S32(p->value, 0) = 0;
            p->current.s32 = Render_Ftol(d);
            state = 1;
        }
    }
    if ((int8_t)p->polled == 0) {
        flag = p->plus;
        if (flag != 0 && (int8_t)*flag != 0) {
            if (S32(p->value, 0) < 0)
                S32(p->value, 0) = 0;
            S32(p->value, 0) = (int32_t)((uint32_t)S32(p->value, 0) + ((g_frameTime * 3u) << (p->start & 31)));
            if (S32(p->value, 0) > 0x8000)
                S32(p->value, 0) = 0x8000;
            p->current.s32 = (int32_t)((uint32_t)p->current.s32 + (uint32_t)S32(p->value, 0));
            if (p->current.s32 > 0x10000)
                p->current.s32 = 0x10000;
            state = 1;
        }
        flag = p->minus;
        if (flag != 0 && (int8_t)*flag != 0) {
            if (S32(p->value, 0) > 0)
                S32(p->value, 0) = 0;
            S32(p->value, 0) = (int32_t)((uint32_t)S32(p->value, 0) - ((g_frameTime * 3u) << (p->start & 31)));
            if (S32(p->value, 0) < -0x8000)
                S32(p->value, 0) = -0x8000;
            p->current.s32 = (int32_t)((uint32_t)p->current.s32 + (uint32_t)S32(p->value, 0));
            if (p->current.s32 < -0x10000)
                p->current.s32 = (int32_t)0xffff0000u;
            state = 1;
        }
        if (state == 0)
            S32(p->value, 0) = 0;
    }
    p->polled = (uint8_t)state;
    return state;
}
