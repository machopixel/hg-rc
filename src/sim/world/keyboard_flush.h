/*
 * The sim's platform functions on the platform layer. The game logic of each is the
 * original's; every OS service goes through src/platform (input.h, plat.h), never a Windows call. Installed with the
 * SDL3 platform (Hooks_SdlPlatform); without it the original Windows code runs.
 */
#ifndef HG_SIM_PLATFORM_W28_H
#define HG_SIM_PLATFORM_W28_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

extern void(__cdecl *g_w28ErrorTrace)(uint32_t code, const char *format);

/* 1.2 change with a fix: set while the game is paused by a focus loss. */
extern int g_w28FocusPaused;

#endif
