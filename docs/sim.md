# Simulation code (`src/sim`)

`src/sim` is the simulation: the missions, the Gears, the weapons, the AI, the HUD and the 3D view. It is C written
from the game's `HGSIM.DLL`, function by function, and it is compiled into `HG.exe`; the DLL itself is not loaded
or needed. The game behaviour it follows is version 1.2's.

## How it is started

The launcher (`docs/launcher.md`) calls `Sim_Begin`, then `SimMain` (`misc/misc_simmain.c`), then `Sim_End`, once
per mission.

- `Sim_Begin` calls `Crt_StartUp`, which first runs `Data_ResetAll` (`data/data_reset.c`): every writable named
  data object goes back to its starting value. 1.2 got fresh data from each load of the DLL; here the data lives in
  `HG.exe` for the whole run of the program.
- `SimMain` parses the command line (`CmdLine_Parse`: the mission name and the switches), sets the display mode,
  starts the subsystems, runs the frame loop and shuts down. Its result tells the launcher whether the player quit.
- In the frame loop the simulation runs at a fixed rate: `Clock_RunSteps` (`core/tick.c`) runs one step for every
  5 ms of real time since the last frame, whatever the frame rate.
- Window messages reach the sim through `Window_Proc` (`platform/window_proc.c`).

## Folders

| Folder | What is in it |
| --- | --- |
| `ai/` | The computer-controlled units: targets, aiming, firing, orders, groups, unit movement and collision. |
| `core/` | The simulation clock, pause and resume, shutdown, the options, the random seed. |
| `crt/` | The C runtime routines the original carried in the DLL, and the game's heaps (`hg_winheap.c`). |
| `data/` | The named data: the game's tables, records and state, each object in a `.c` with its type in a `.h`. |
| `debug/` | Cheat codes, the debug screens and logs, and the replay test (`replay.c`). |
| `files/` | The game archive and the cache of loaded files, configuration files. |
| `fx/` | Debris, effect slots, particle emitters, screen fades. |
| `gear/` | The Gears and other units: building, animation, parts, pilots. |
| `gfx/` | The 2D drawing library the HUD uses. |
| `hud/` | The cockpit and the HUD panels. |
| `input/` | Keyboard, mouse, key bindings, commands, force feedback requests. |
| `libm/` | The maths functions (`hg_sqrt`, `hg_sin`, `hg_pow`, ...), from OpenLibm (`third_party/openlibm`). |
| `mem/` | The memory cache (`syscache.c`) and string helpers. |
| `menu/` | The in-mission menus. |
| `misc/` | `SimMain`, the command line, and the call tables that dispatch object methods by number. |
| `mission/` | Mission loading and saving, objectives, match scoring. |
| `net/` | The sim's side of network games. |
| `platform/` | The window procedure, the display and input drivers' routines called by name, the heap calls. |
| `render/` | The display driver interface, lights, projection, the frame's render loop. |
| `sound/` | Sound effects, radio messages, music (`docs/audio.md`). |
| `util/` | Small helpers used everywhere: angles, arrays, lists, lookups, the archive unpackers (`unpack.c`). |
| `view/` | Cameras and view set-up. |
| `weapon/` | Shots, weapons, damage. |
| `win/` | A few picture and window helpers. |
| `world/` | The world's cells and object links, boxes, attachments. |

`routines.h` lists the routines that game objects name in their method words. The original kept a function address
in the object; the word now holds a number from this list and the dispatcher calls the routine by name in a
`switch`.

## Conventions

- Plain C17.
- Every function written from the original has a comment line above it with its address there:
  `// FUNCTION: HGSIM 0x...`, or `// FUNCTION: HGSIM12 0x...` for a function taken from the 1.2 DLL. Comments that say "was 0x..." or "1.2 0x..." name the original's code or data at that address.
- A name describes a function only where the code shows what it is for.
- No operating-system call is made directly. Everything goes through the platform layer in `src/platform`
  (`plat.h` for the window, files, time and libraries; `input.h`, `audio.h`, `music.h`, `display.h`), which is built
  on SDL3. The heaps are the game's own (`sim_platform.h`, `crt/hg_winheap.c`).
- The renderer is asked for under the name `plugin\HGVK.DLL`, as 1.2 loaded its display plugins by name; the
  platform layer answers that name with the Vulkan renderer built into the program (`Plat_AddBuiltinLibrary`,
  `src/plugins/hgvk`).

## Settings and logs

Words in `hgrc.cfg` or `hgrc_extra.cfg` in the game folder (read with `Hooks_ConfigWord`, `Hooks_ConfigBool` and
`Hooks_ConfigString`, `src/hooks/hooks_audio.c`):

| Word | Effect |
| --- | --- |
| `fx10=true` | The optional 1.0 effects. |
| `nosubpixel` | Turns the sub-pixel polygon corners off. |
| `nohudhi` | Leaves the full-resolution HUD out (the 640x480 HUD is drawn). |
| `record=<file>` | Writes a recording of what reaches the simulation from outside during the run. |
| `replay=<file>` | Runs from a recording in place of the live clock and input. |
| `digest=<file>` | Writes a digest of the game state for every frame. |

With `HG_DEBUG=4` the sim's messages go to `debug.log`, among them the damage log: one line for every hit
(`ARMOR:... INTERNAL:... POWER:... DAMAGE:... TYPE:... GP_ID:...`) and one for every destroyed part.
