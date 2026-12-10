/*
 * The new shell's entry points and its globals (HGSHELL 1.2's exports ShellMain and ShellWindowProc), for the
 * launcher (C) and the shell's own files.
 */
#ifndef HG_SHELL_SHELL_H
#define HG_SHELL_SHELL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 0x101735b0: runs the menus until the player starts a mission (0) or quits (0xff). flags: the launcher's 0 (see
 * launcher/main.c); script is not read, as in 1.2. */
int ShellMain(void *instance, int unused, const char *script, int flags, void *window);
/* 0x1002f4b4: the game window's messages while the shell runs (Windows message numbers, as plat.h) */
int32_t ShellWindowProc(void *window, uint32_t message, uint32_t wParam, uint32_t lParam);

#ifdef __cplusplus
}

class ShellDisplay;

extern ShellDisplay *g_shellDisplay;   // 0x1024774c
extern int g_shellCdCheck;             // 0x10259598: look for the movies before the intro (screen 0x49)
extern void *g_shellWindow;            // 0x102595a4
extern void *g_shellInstance;          // 0x102595a8
extern int g_shellWidth;               // 0x102595b8
extern int g_shellHeight;              // 0x102595bc
extern int g_shellQuit;                // 0x10247748
extern int g_shellPopupMovie;          // 0x10247754
extern int g_shellMovieMode;           // 0x10247758
extern int g_shellButtonDown;          // 0x1024775c
extern int g_shellKeyDown;             // 0x10247760
extern int g_shellStopMovie;           // 0x10247710
#endif

#endif
