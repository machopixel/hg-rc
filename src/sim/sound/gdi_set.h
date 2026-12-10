/*
 * Windows wrappers.
 *
 * (The CD audio wrappers of 0x1009dec0..0x1009eaa2 are gone: no CD audio.)
 *
 * Display (original 0x1007eda5..0x1008400d): the game's window and its device-independent bitmap (the GDI window
 * driver, display mode 5; the DISPDIB driver functions are gone).
 */
#ifndef HG_SIM_WIN_W4U_H
#define HG_SIM_WIN_W4U_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

#endif
