/*
 * The command-line switch parser of HGSIM.DLL at 0x1002ad50.
 */
#ifndef HG_SIM_UNSORTED_1002_W9D_H
#define HG_SIM_UNSORTED_1002_W9D_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

typedef void(__cdecl *W9dErrorFn)(int code, ...);

/* ---- misc/cmdline_parse.c ---- */
/*
 * Splits `cmdline` into tokens (strtok with the delimiters at 0x101354e4; the token state is the C runtime's
 * at g_crtTokenNext). A token that starts with '/' or '-' is a switch: the words at 0x10135518.. (compared without
 * case) set the flags 0x1017b944 and 0x1017b940 ("3dfx"; "d3d" does nothing), g_world.gridOn (nogrid clears it),
 * g_world.drawMarkers, g_world.oneCell, the display driver name at 0x109e89e4 (two names, bit 0 of 0x109e89e0) and 0x1017b954; else
 * the upper-cased second character selects: B/G = text after '=' into 0x1017d5dc / 0x1017d5e0, C opts[0] = 1, D
 * 0x1015f1e8 = 1, E deletes hgdebug.txt and sets 0x1015dc28, F 0x1015dc94 = 0xb5 / (value after '=', default 10), J
 * (with '=') 0x1017d154 = text and like L 0x101668f4 = 1, M mono on and 0x1015f1e8 = 1, N network (0x1015ec58, bit 2 of
 * 0x109e89e0, name after '=' into 0x109e89fe, loads ANET2.DLL), O (with '=' third) E/F texts into 0x1017e6b4 /
 * 0x1017e6b0, P 0x1015dc24 = 1, Q Collide_NoModelBox, R 0x1017b8d4 = 1, S opts[1] = 0, T Mission_OpenArchive(text after '='), V G =
 * driver name after '=' / '=' digit (ctype class 4) = 0x1013a00c, X '=' F/G/M/P/S = Nav_SetMode(4 / 1 / 1 / 1 / 2)
 * with 0x1017b3bc and 0x1015d06c, then mono on, 0x1015f1e8 = 1, opts[1] = 0, Z: nothing; anything else
 * reports error 10 with the token. Every other token is copied over `rest`. Finally the rest goes to the mono top line.
 * Returns 1, or 0 when `cmdline` is NULL (then a message is printed first and the previous token state continues).
 */
int __cdecl CmdLine_Parse(char *cmdline, uint32_t *opts, char *rest);

#endif
