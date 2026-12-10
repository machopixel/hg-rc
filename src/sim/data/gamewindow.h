/* The game window's state: whether it is active and shown, its locked position, the screen mode it shows and the
   mouse held in it (were globals of 1.2's data). */
#ifndef HG_SIM_DATA_GAMEWINDOW_H
#define HG_SIM_DATA_GAMEWINDOW_H

#include <stdint.h>

typedef struct GameWindowMode {
    int32_t w;                  /* the screen mode's width (1.2 0x1014a5bc) */
    int32_t h;                  /* the screen mode's height (1.2 0x1014a5c0) */
} GameWindowMode;

typedef struct GameWindowMouse {
    uint32_t clipped;           /* the mouse is held in the window (1.2 0x10148e94) */
    uint32_t captured;          /* the mouse is captured and centred (1.2 0x10148e98) */
    uint32_t cursorShown;       /* the mouse pointer is shown (1.2 0x1014a5e4) */
} GameWindowMouse;

typedef struct GameWindow {
    uint32_t active;            /* the game window is active (1.2 0x1014a5c4) */
    uint32_t shown;             /* the game window is shown (1.2 0x1014a5c8) */
    uint32_t activation;        /* the last activation message's wParam (1.2 0x1014a5cc) */
    uint32_t posLocked;         /* the window position is locked (1.2 0x1014a5dc) */
    uint32_t kept[4];           /* the window position kept while locked (1.2 0x107edf50) */
    GameWindowMode mode;
    GameWindowMouse mouse;
} GameWindow;

extern GameWindow g_window;

#endif
