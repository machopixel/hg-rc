#ifndef HG_SIM_MENU_MENU_MISSION_H
#define HG_SIM_MENU_MENU_MISSION_H
#include <stdint.h>

/* The mission flow in 1.2's form. */

/*
 * The in-mission / mission-end menu, every frame (1.0 0x10048f02, 1.2 0x1003ad72). Unless [0x1017b92c]: the
 * mission-end timers ([0x1015f1d4] music, [0x1015f1d0] end), the end message, the "continue / quit" phase
 * ([0x1015f1e4], [0x1015f208], [0x1015ef10] pending), then the frame's key (Input_KeyByte of [0x1015fd4c]) to the
 * key handler Input_Command or, in the end phase, to its own choices: 0x4b, 0x6b (continue: the player's gear back
 * through the respawn), 0x76 (quit). 1.2's changes: byte +8 of the game settings [0x1017b8c4] is no longer cleared;
 * the end phase's main choices are skipped while [0x1015ef10] is set (its own pending branch takes the key); the
 * continue path resets three view globals (View_ResetModes12) before the respawn. The arguments are not read; the
 * third one's stack slot holds the key.
 */
void __cdecl Menu_MissionFrame(uint32_t a, uint32_t b, uint32_t c);

#endif
