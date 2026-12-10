#ifndef HG_SIM_GEAR_ANIM_LOADING_H
#define HG_SIM_GEAR_ANIM_LOADING_H
#include <stdint.h>
#include "../world/keyboard_flush.h"

/*
 * The game window's event handler (the window procedure, stdcall). The OS events the game handles, by their
 * Windows numbers (the Windows backend delivers them; another backend calls the same handling for its events):
 *   0x100..0x108 keys: left alone, the keys come from W28_PumpKeys (the original: 0x10057b4e); 0.
 *   0x0f paint: with the window shown ([0x1017b924]) in renderer mode ([0x1015e9bc] 2) the display driver's
 *        refresh (driver [0x1015e68c] +0x18) and Plat_WindowPainted; 0. Otherwise the OS default.
 *   0x02 destroyed: Plat_RequestQuit; 0.
 *   0x1c activated / deactivated (wParam 1 / 0), unless the quit flag [0x1017b8b8] is set (then the OS default):
 *        [0x1017b928] = [0x1017b920] = wParam. Activated: after a pause of its own (g_w28FocusPaused) the game
 *        resumes (Game_ResumeTimers), then the key state is cleared (Input_ClearModifiers) and the window restored. Then the sound
 *        resumes ([0x109e3d5c], with [0x1017b934]). Deactivated: unless the clock is already held (timer flag 0x200:
 *        the HUD menu, Clock_Frame) or in a network game ([0x1015ecd0]), the game pauses (Game_PauseTimers: clock and
 *        music) and g_w28FocusPaused is set; then the sound pauses ([0x109e3d60]) and the window is minimised. Both:
 *        the palette is set again (driver [0x1015e688] +0x14 with (0, 0x100, 0x1015e6a0, 1)). 0. (The original's
 *        handling of modes up to 640x480 without the renderer, which also set the screen mode again, is gone: round
 *        42.)
 *   0x10 close: quit flag 1, [0x1017b8bc] += 2; 0.
 *   0xa0 mouse over the frame: the pointer is shown (flag [0x1017b93c]) in renderer mode; then the OS default.
 *   0x46 position changing: while the position lock [0x1017b938] holds, the new position (lParam +8..+0x14) is
 *        set to the kept one (0x109e3780..); the lock ends once the event time is past [0x1015dbc8] (with the
 *        wrap of [0x1015da2c]); 0. Without the lock the OS default.
 *   0x200 mouse move: the pointer is hidden when shown (unless [0x1017b92c] and Screen_State(5) is not 1); 0.
 *   0x30f palette wanted: the palette is set again as above, 1; 0 without a driver.
 * Anything else: the OS default.
 */
/*
 * StartSupanim, the loading animation (flag: the long wait, 0x3c, else 2): the animation files are found from the
 * current folder's drive letter ("%c:\launch\supanm6.shp", or netmech6 in a network game; [0x1017d5dc] and
 * [0x1017d5e0] are cleared first, so the other names are never used) but then named "LAUNCH_H" and "TERR0001"
 * (Str_Copy over the built paths, as the original). LAUNCH_H is loaded (Cache_Load) into [0x1017d5d0], its
 * palette set through the display driver, the 640x480 picture box centred on the screen ([0x10199440],
 * [0x10199444]), and with the display buffer ready (driver +0x20 answering 0) the first frame drawn; TERR0001, when
 * it loads, becomes the second layer ([0x1017d5d4], [0x1017d5d8] frames). An exclusive display driver
 * ([[0x1015e688]] 1) shows it once. Otherwise the original started a Windows timer (250 ms, a second thread) that
 * ran the tick 0x100b8834; here no timer: W28_AnimPoll runs the tick on the game's own thread (deliberate change).
 * [0x10199448] = 10 (the timer period the original picks on a PC), [0x1017d5cc] (the timer)
 * stays 0.
 */
void __cdecl Anim_StartLoading(int longWait);

/* The loading animation's tick (the original's timer callback, stdcall with 5 unused arguments): with the
 * animation loaded ([0x1015e538], [0x1017d5d0]) and the display buffer ready, the next frame is drawn and shown. */
void __cdecl Anim_LoadingTick(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);

/* Runs the loading animation's tick when 250 ms have passed since the last one; called by the file loader
 * (Cache_Load) between files. Nothing unless Anim_StartLoading started the animation. */
void __cdecl W28_AnimPoll(void);

#endif
