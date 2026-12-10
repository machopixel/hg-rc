#ifndef HG_SIM_INPUT_KEYBOARD_FLUSH_H
#define HG_SIM_INPUT_KEYBOARD_FLUSH_H
#include <stdint.h>
#include "../world/keyboard_flush.h"

/* A new sim start: the input state starts again (1.2 loaded the DLL afresh for every mission). */
void W28_InputReset(void);

/* The sim has returned: the mouse is let go and the input backend closed. */
void W28_InputExit(void);

/*
 * Hands the key events the input backend has collected to the sim's key handling, as the sim's Windows key
 * message handler 0x10057b4e did: a press sets the key state (Key_SetState(vk, lParam, 1)), a release queues the
 * typed key (Input_QueueKey) and clears the state; lParam carries the PC scancode in bits 16..23 and the extended
 * flag in bit 24. Pumps the backend first. Returns the number of key events handed on.
 */
int __cdecl W28_PumpKeys(void);

/* Keyboard device slot 5 (table 0x10143d70): pumps the keys, then empties the typed-key queue (write index
 * 0x1016686c, read index 0x10166868). Returns 0. The original peeks one key message and runs 0x10057b4e on it. */
int __cdecl Keyboard_Flush(void);

/* Mouse device slot 3 (table 0x10149cc0): the mouse is let go (the original: ClipCursor(0)), clip flag 0x10179d64
 * cleared. Returns 0. */
int __cdecl Mouse_Release(void);

/* Mouse device slot 4: with the game window active ([0x1017b920]) one axis of the mouse position goes back to the
 * middle of the screen-mode box ([0x1017b918] x [0x1017b91c]): axis 0 the vertical, 1 the horizontal. Returns 0. */
int __cdecl Mouse_Recentre(int unused, int axis);

/*
 * Mouse device slot 5: the buttons (bit 0 left, 1 middle, 2 right) and the position, 16.16 fixed point from -1 to
 * +1 around the middle of the box (pos[0] vertical, pos[1] horizontal). With the window inactive the mouse is let
 * go, the clip flag cleared and the buttons 0. When the box is not set up ([0x10179d64] 0) or must be again
 * ([0x10179d68]) the mouse is captured and centred. The original kept the Windows cursor in the box and read it;
 * here the backend's movement is added to a position kept inside the box. Returns 0.
 */
int __cdecl Mouse_Read(int unused, int32_t *pos, uint32_t *buttons);

/*
 * The sim's message loop step: waits for an OS event while the window is inactive, nothing more after the quit
 * flag [0x1017b8b8] is set; on the first call with a game window ([0x1017b8f0]) the input backend is opened around
 * it with the game's message rules (quit flag, cursor shown [0x1017b93c]); then pumps the keys.
 */
void __cdecl Window_MessageStep(void);

#endif
