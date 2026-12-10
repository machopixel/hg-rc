# hg-rc: Heavy Gear recompilation

## 1. What it is and current state

A source port of Activision's Heavy Gear (1997), version 1.2, to modern Windows. The game's own code was
decompiled function by function and rewritten as C and C++ that behaves like the original; the parts that talked
to 1997 Windows (DirectDraw, Direct3D and 3dfx plugins, DirectSound, the CD, the network library) are replaced.

What the code in this repository does today:

- One program, `HG.exe`, holds the launcher (`src/launcher`), the menus (`src/shell`, converted from 1.2's
  HGSHELL.DLL) and the simulation (`src/sim`, converted from HGSIM.DLL). It does not load the original HGSIM.DLL,
  HGSHELL.DLL or ANET2.DLL.
- The 3D picture, the menus and the HUD are drawn through a Vulkan renderer that is part of the program
  (`src/plugins/hgvk`). Window, input and sound go through SDL3 (`src/platform`).
- Movies play from WebM files (AV1 video, Opus sound) and music from Ogg Vorbis files; both are made from your own
  disc with the scripts in `tools/rip`.
- Network games use GameNetworkingSockets in place of ANET2 (`src/net`).
- The game is a 64-bit program, built for Windows x64 with Visual C++. The network libraries are configured for
  Visual C++ only, and the launcher is a Windows program; there is no Linux or Mac build yet.

It is work in progress. The work log of the port is kept privately (see `DECISIONS.md`). This port was produced
with AI assistance (Anthropic's Claude) under the direction of machopixel.

## 2. Legal note

- This repository contains no game files: no data, no pictures, no sound, no original binaries. You need your own
  copy of Heavy Gear, patched to version 1.2.
- The project is not affiliated with, or endorsed by, Activision or Dream Pod 9. Heavy Gear is a trademark of its
  owner.
- The GPL version 3 in `LICENSE` covers only the code written for this port. The game logic in that code is
  derived from the original game.
- The libraries in `third_party` keep their own licences: see `THIRD_PARTY.md`.

## 3. What you need

- Windows 10 or 11, 64-bit (x64).
- A graphics driver with Vulkan 1.4 (the renderer refuses older versions).
- Visual Studio 2022 Build Tools (or Visual Studio 2022) with the "Desktop development with C++" workload.
- CMake 3.21 or newer.
- An internet connection for the first configure: CMake downloads SDL3 3.2.30. Everything else is in `third_party`.
- For the rip scripts: an ffmpeg "full" build on the PATH (with libsvtav1, libopus, libvorbis and libcdio), the
  original CD and a CD drive.

## 4. Prepare the game folder

Work on a copy of your Heavy Gear 1.2 install, not on the install itself: the port replaces `HG.EXE` in that folder.
In the rest of this file that copy is "the game folder".

### What a 1.2 install holds and what the port uses

The top level of a complete Heavy Gear 1.2 install, and whether the port reads each entry. "No" entries can be left
out of the game folder.

| Name | Kind | Needed? | Note |
| --- | --- | --- | --- |
| `HEAVYG.PRJ` | file | Yes | the game archive: missions, models, textures, sounds, texts |
| `HEAVYG.MAP` | file | Yes | the index of `HEAVYG.PRJ` |
| `PATCH` | folder | Yes | loose resource files that take precedence over the archive |
| `SMK` | folder | Yes | the menus' animations |
| `B20UNDER.PCX` | file | Yes | a menu picture read as a loose resource |
| `M51DUES1.BWD`, `M51DUES2.BWD`, `M99MSCN1.BWD` | files | Yes | mission files read as loose resources |
| `GEAR.VDF`, `NAGA.VDF`, `MAMMOTH.VDF` | files | Yes | the gear templates of the gear editor |
| `SKYGND.PAR` | file | Yes | sky and ground settings of the missions |
| `PARTSPEC.INI` | file | Yes | settings of 1.2's particle effects |
| `CACHE.INI` | file | Yes | settings of the resource cache |
| `HG.INI` | file | Yes | settings the simulation reads |
| `LANG.INI` | file | Yes | the language letter |
| `GAMEKEY.MAP` | file | Yes | the keys of the simulation's fixed actions |
| `INPUTW.MAP` | file | Yes | the key map the simulation reads; the menus write it again from the control configuration |
| `ACTION.CCT`, `SIM.CCT`, `CURRENT.CCT` | files | Yes | control configurations; `CURRENT.CCT` is written by the menus |
| `CHARINFO.HG1` | file | Yes | the pilots; written by the menus |
| `HGDIF.CFG`, `HGNET.CFG`, `HGSND.CFG` | files | Yes | difficulty, network and display / sound settings; written by the menus |
| `SHELLNET.INI` | file | No | address of the Internet game server; read when present, the port has no Internet play |
| `COOKIE.INI`, `SERVERS.DAT`, `ANET.INF` | files | No | Internet game service and ANET settings |
| `HG.EXE` | file | No | replaced by the port's `HG.EXE` |
| `HGSHELL.DLL`, `HGSIM.DLL` | files | No | the menus and the simulation, now part of `HG.EXE` |
| `PLUGIN` | folder | No | the Direct3D, 3dfx and software renderers |
| `VFX` | folder | No | the software display drivers |
| `ANET2.DLL`, `ANET`, `DKUPDDLL.DLL` | files, folder | No | the ANET network library, its transports and its updater |
| `SMACKW32.DLL`, `PKWARE.DLL`, `ZLIB.DLL`, `MSVCRT.DLL` | files | No | libraries whose work is done inside `HG.EXE` |
| `KEYBOARD.DLL` | file | No | keyboard layout library, not loaded |
| `FFORCE.DLL`, `IFORCE2.DLL`, `HG.IFR`, `HG_*.FRC`, `FEIF.DAT` | files | No | force feedback |
| `KEYBOARD.MAP`, `MOUSE.MAP`, `JOYSTICK.MAP`, `FLTSTCK.MAP`, `MSJSTICK.MAP` | files | No | per-device key maps, not read |
| `GIDDIWIN`, `CFGS` | folders | No | joystick profiles; the port has no joystick support |
| `LANGUAGE.INI`, `DLLFILE.INI`, `SHELLDLL.INI` | files | No | not read |
| `HELP`, `SPLASH` | folders | No | the help files and the installer's splash screen files |
| `README1_1.DOC`, `README1_2.TXT`, `UPDATE.TXT`, `UNINST.ISU` | files | No | documents and the uninstaller's record |

The game also writes `HGCAR.CFG`, `HGMSN.CFG`, `HGPRM.CFG`, `NMSAVE.CFG` and the generated missions' files into the
game folder as it runs. The folders `VIDEO` and `MUSIC` are not part of the install: the rip scripts of section 5
make them.

## 5. Rip videos and music

The port does not read the movies and the music from the CD. Two scripts convert them once into the game folder.

Movies: every `.AVI` of the CD's `VIDEO` folder becomes `VIDEO\NAME.webm` in the game folder.

```
tools\rip\rip_videos.cmd E:\VIDEO "D:\Games\HeavyGear"
```

Music: the CD's audio tracks 2 to 12 become `MUSIC\Track02.ogg` to `MUSIC\Track12.ogg` in the game folder. The first
argument is the letter of the CD drive.

```
tools\rip\rip_music.cmd E "D:\Games\HeavyGear"
```

Both scripts skip files that already exist, so they can be run again after a failure. `rip_music.cmd` has not been
tested against a real disc yet.

## 6. Build

The game is built as a 64-bit program (Windows x64).

With the script (finds Visual Studio, configures once, builds; with a folder as argument it also copies the result
there as `HG.EXE`):

```
build.cmd
build.cmd "D:\Games\HeavyGear"
```

By hand, from a "Developer Command Prompt for VS 2022":

```
cmake -S . -B build
cmake --build build --config Release
```

The program is `build\src\launcher\Release\HG.exe`.

Optional, the original icons (needs Python with `pefile`; use your own HG.EXE of the original game):

```
python tools\res\extract_icons.py "D:\Games\HeavyGear-original\HG.EXE" build\icons
cmake -S . -B build -DHG_ICON_DIR=%CD%\build\icons
```

## 7. Run

Copy `HG.exe` into the game folder as `HG.EXE` (over the original one in your copy) and start it from that folder.
Started with arguments, it skips the menus and runs the simulation with them as its command line, for example
`HG.EXE M01_SCN1 /HIGH`.

Settings of the port are plain words in the text files `hgrc.cfg` and `hgrc_extra.cfg` in the game folder, separated
by spaces or line ends. Both are read, `hgrc_extra.cfg` last; neither has to exist.

| Word | Effect |
| --- | --- |
| `fx10=true` | 1.0's effects instead of 1.2's particle systems |
| `nosubpixel` | polygon corners at whole pixels, as the game's own projection gives them |
| `nozbuf` | Vulkan depth buffer off (read from `hgrc.cfg` only) |
| `nohudhi` | the original 640x480 HUD instead of the full-resolution one (read from `hgrc.cfg` only) |
| `netport=N` | UDP port of network games, default 27215 |
| `netdiscport=N` | UDP port of the LAN search for games, default 27216 |
| `record=FILE`, `replay=FILE`, `digest=FILE` | the replay test: record a run's input and clock, run from a recording, write a per-frame digest of the game state |
| `shell3dlog` | diagnostics of the menus' 3D gear views in `debug.log` |

The environment variable `HG_DEBUG=4` makes the program write `debug.log` in the game folder. An unhandled crash
is written to `crash.log`.

LAN multiplayer: every machine needs both UDP ports open in its firewall (27215 for the game, 27216 for finding
games on the LAN, unless changed with the two words above). Every machine of a game talks to every other one
directly.

## 8. Differences from 1.2

The aim is the behaviour of version 1.2. The deliberate differences were each decided and recorded during the port; the
full log is not part of this repository (see `DECISIONS.md`), and the comment next to the code states what differs.
The main ones:

- Vulkan is the only renderer; the original Direct3D, 3dfx and software plugins are not used.
- The 3D view always uses the maximum detail and view distance, and the HUD is drawn at the window's resolution.
- Movies and music come from files in the game folder (section 5), not from the CD, and the game does not ask for
  the CD.
- The network runs on GameNetworkingSockets over UDP instead of ANET2's transports, with a broadcast search on the
  LAN.
- No joystick support.
- A number of bugs of 1.2 are fixed; each fix is noted in a comment at the code.

## 9. Repository layout and third-party credits

| Path | Contents |
| --- | --- |
| `src/launcher/` | the program's start, its window and the hand-over between menus and simulation; the CMake target `HG` |
| `src/shell/` | the menus, campaign and network screens (from 1.2's HGSHELL.DLL) |
| `src/sim/` | the simulation and its engine (from HGSIM.DLL) |
| `src/net/` | the network helpers on GameNetworkingSockets |
| `src/platform/` | window, input, sound, music and movie player on SDL3 |
| `src/plugins/hgvk/` | the Vulkan renderer |
| `src/hooks/` | the port's settings reader and the glue for the full-resolution HUD and input |
| `third_party/` | libraries built into the program |
| `tools/prj/` | lists, verifies and extracts the game archive HEAVYG.PRJ (Python) |
| `tools/res/` | extracts the original icons for the build |
| `tools/shell/` | generators of tables in `src/shell` from 1.2's hgshell.dll |
| `tools/ghidra/` | decompiles the original DLLs with Ghidra for reading |
| `tools/rip/` | converts movies and music from the original CD |
| `docs/` | notes on file formats and on the original code; some describe earlier stages of the port |
| `DECISIONS.md` | a short note on the decision log, which is kept privately |

The port is written by machopixel. Third-party libraries and their licences are listed in `THIRD_PARTY.md`.
