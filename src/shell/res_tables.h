/*
 * The shell's resource tables (1.2: 0x29-byte records): pictures and animations, fonts, menu sounds. Generated into
 * res_tables.cpp by tools/shell/gen_tables.py.
 */
#ifndef HG_SHELL_RES_TABLES_H
#define HG_SHELL_RES_TABLES_H

#include <cstdint>

struct ShellResRecord {
    char name[9];       /* +0x00 */
    char ext[4];        /* +0x09 */
    int32_t words[7];   /* +0x0d: per kind (pictures: kind, ?, state, left, top, right, bottom) */
};

extern const ShellResRecord g_shellFontTable[10];
extern const ShellResRecord g_shellSoundTable[7];
extern const ShellResRecord g_shellResTable[1691];

#endif
