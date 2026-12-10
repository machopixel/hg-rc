# Launcher (HG.exe)

`src/launcher` is the start of the program: `WinMain` and the loop that alternates between the menus (the shell,
`src/shell`) and the simulation (`src/sim`). It is a C rewrite of the original `HG.EXE`. In 1.2 the launcher loaded
`HGSHELL.DLL`, `HGSIM.DLL` and `ANET2.DLL`; here the shell, the sim, the network helpers (`src/net`) and the Vulkan
renderer (`src/plugins/hgvk`) are compiled into `HG.exe` and no original DLL is loaded.

## Files

| File | What is in it |
| --- | --- |
| `main.c` | `WinMain`, the window, the shell / sim loop, the crash log, the sim's child process. |
| `simrun.c` | `Sim_Begin` and `Sim_End`: the set-up and clean-up around each run of the sim. |
| `strtable.c` | The translation table (`StrTable_Load`, `StrTable_Lookup`, `StrTable_Free`). |
| `debug.c` | `DebugPrintf` and its output modes. |
| `launcher.rc.in` | The icon resources, used only when the build is configured with `HG_ICON_DIR`. |

## What it does

1. Reads `HG_DEBUG`, installs the crash log (`CrashFilter`) and registers the built-in Vulkan renderer
   (`Hgvk_RegisterBuiltin`).
2. Deletes `nmsave.cfg` and `hgprm.cfg` (not in the sim's child process, see below) and loads the messages
   (`LoadMessages`).
3. Stops with a message when the desktop has fewer than 8 bits per pixel, or when a "Heavy Gear" window already
   exists (`IsAlreadyRunning`).
4. Creates the 640x480 game window (`CreateMainWindow`): captioned and centred, or borderless when the desktop is
   no larger than that. The window is handed to the platform layer with `Plat_SetGameWindow`.
5. Runs the shell with the script `intro` (`RunShell`). The shell writes the chosen mission to `hgprm.cfg`
   (0x344 bytes); the bytes from 0x240 on are the sim's command line.
6. Stops the network helpers (`Net_Unload`, which calls `HgNet_Shutdown`) unless that command line contains `/N`
   or `-N` (a network game). 1.2 unloaded ANET2 at this point.
7. Runs the sim with that command line, then the shell again with the script `sim`, and loops. A result of -1 is
   fatal; a result whose low byte is 0xFF means the player quit.

Running `HG.exe <args>` skips the shell: the command line is upper-cased and the sim starts directly with it.

## The sim's child process

For a game that is not a network game, the launcher starts a second copy of `HG.exe` for the sim
(`RunSimIsolated`). The child gets the sim's command line and the environment with `HG_CHILD=1` added and
`__COMPAT_LAYER` removed. It takes the direct-to-sim path above and returns the sim's result as its exit code. The
parent hides the game window, keeps handling messages until the child ends, then shows the window again and takes
the focus back. When the child cannot be started, and for network games, the sim runs in the launcher's own process
(`RunSim`).

## Entry points the launcher calls

| Function | Declared in | Signature |
| --- | --- | --- |
| `ShellMain` | `src/shell/shell.h` | `int ShellMain(void *instance, int unused, const char *script, int flags, void *window)` |
| `ShellWindowProc` | `src/shell/shell.h` | `int32_t ShellWindowProc(void *window, uint32_t message, uint32_t wParam, uint32_t lParam)` |
| `SimMain` | `src/sim/misc/misc_defs_2.h` | `uint32_t SimMain(uint32_t instance, uint32_t unused1, char *cmdline, uint8_t *net, uint32_t unused2, uint32_t window)` |
| `Window_Proc` | `src/sim/platform/window_proc.h` | `intptr_t Window_Proc(void *window, uint32_t message, uintptr_t wParam, intptr_t lParam)` |

The shell and the sim share the launcher's window. `MainWndProc` passes its messages to the sim's `Window_Proc`,
to the shell's `ShellWindowProc` or to the default handler, switched by the messages `WM_USER+30` (default),
`WM_USER+31` (sim) and `WM_USER+32` (shell).

The last argument of `SimMain` is `HG_LAUNCH_FLAGS & 2`, 1.2's "no CD" bit; the shell gets 0. `SimMain` takes the
instance and the window as 32-bit words, as in 1.2, so both are cut short in the 64-bit program; the sim stores the
instance in `g_instance` and never reads it.

`Sim_Begin` (`simrun.c`) runs before `SimMain`: the sim's own C runtime state (`Crt_StartUp`), the settings
`nosubpixel` and `fx10` from `hgrc.cfg` / `hgrc_extra.cfg`, the input, HUD and damage-log set-up (`src/hooks`), and
the replay test (`Replay_Start`). `Sim_End` undoes them after `SimMain` returns and closes the sound.

## Function map

Each function that comes from the original `HG.EXE` carries a `// FUNCTION: HG 0x...` line with its address there.

| Address | Function | File |
| --- | --- | --- |
| 0x401000 | MonoScroll | debug.c |
| 0x401020 | MonoClearLastRow | debug.c |
| 0x401040 | MonoPutLine | debug.c |
| 0x401090 | MonoPrint | debug.c |
| 0x4010d0 | DebugLogWrite | debug.c |
| 0x401130 | DebugPrintf | debug.c |
| 0x4011e0 | Net_Unload (1.2: UnloadAnet) | main.c |
| 0x401370 | Decrypt | strtable.c |
| 0x401400 | DecryptFile | strtable.c |
| 0x4014b0, 0x401500, 0x401540 | EncOpen, EncRead, EncClose | strtable.c |
| 0x401570 | StrTable_Load | strtable.c |
| 0x401700 | CompareEntries | strtable.c |
| 0x401740 | ReadEntry | strtable.c |
| 0x401990 | ReadBlock | strtable.c |
| 0x401ae0 | Unescape | strtable.c |
| 0x401d80 | ApplyOptions | strtable.c |
| 0x401f90 | StrTable_Free | strtable.c |
| 0x401ff0 | StrTable_Lookup | strtable.c |
| 0x402030 | ReadShellFileName | main.c |
| 0x402150 | LoadMessages | main.c |
| 0x4022a0 | MainWndProc | main.c |
| 0x402330 | CreateMainWindow | main.c |
| 0x4024b0 | RunSim | main.c |
| 0x402550 | RunShell | main.c |
| 0x402600 | IsAlreadyRunning | main.c |
| 0x402640 | WinMain | main.c |

1.2's `LoadAnet` (0x401350) has no counterpart: the network helpers start when a network screen first opens them.

## Translation files

`lang.ini` names the launcher's translation file (`shell file = shell.txt`); without that line the name is
`shell.txt`. A name without `.txt` is decrypted to `temp.txt` first, and `temp.txt` is removed after reading. The
format is blocks separated by blank lines:

```
:OPTIONS:
linenum

:ENGLISH:
Heavy Gear is already running.

:TRANSLATED:
(the same message in the other language)
```

Lines in a block are joined with spaces and C escapes (`\n`, `\x41`, `\101`) are resolved. Options apply to every
later entry: `elbonian` / `xtdelbon` (an accented letter added after each vowel, and `&` at the end), `stars` (the
text replaced by `*`, framed by `$`), `linenum` (the source line number in front). `StrTable_Lookup` returns the
English text when the file or the entry is missing.

## Differences from the original

Repaired memory bugs:

- **Message table freed too early.** The original freed the translation table right after looking up its messages,
  leaving translated messages pointing at freed memory. The table is kept.
- **strcat onto a looked-up string.** The original appended the "See Technical Help" text onto the looked-up
  256-colour message. Untranslated, that wrote over the literals stored after it. The two are joined in a buffer.
- **Elbonian buffer one byte short.** One more byte is allocated.
- **Shell file name buffer.** The original wrote the name from `lang.ini` over the 12-byte `"shell.txt"` literal;
  it is now a `MAX_PATH` buffer.

Added:

- **`crash.log`.** An unhandled exception is appended to `crash.log` in the current folder: the exception code, the
  faulting address as `MODULE+offset`, the registers, and the stack values that point into loaded modules. Windows
  still shows its own crash report afterwards.
- **`HG_DEBUG`.** The environment variable sets `DebugPrintf`'s mode: 2 sends the text to the debugger
  (`OutputDebugStringA`), 4 appends it to `debug.log`.
- **`trace.log`.** The sim's fatal error report (code and message format) is appended to `trace.log` before the
  game handles it.
- **The sim's child process**, described above.

Kept as found:

- The fatal error box passes the number 0x485 where `MessageBoxA` expects the message text.
- `GetDC(NULL)` is never released.
- The direct-to-sim path tests the command line for `/N` and `-N` and ignores the result, so the network is always
  stopped there.
- `IsAlreadyRunning` looks for the window twice.
- Debug mode 1 writes to the DOS monochrome screen at 0xB0000, an address that is not mapped under Windows;
  nothing turns it on.
