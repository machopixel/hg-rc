/*
 * The sim's 2D drawing library (the HUD's lines, shapes, fills and text) in C.
 */
#ifndef HG_SIM_RENDER_W30_H
#define HG_SIM_RENDER_W30_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

struct HudApi;
extern const struct HudApi *(*g_w30HudApi)(void);
extern uint16_t *(*g_w30Scratch)(uint32_t bytes);
extern uint16_t *(*g_w30Cells)(uint32_t cells);

#endif
