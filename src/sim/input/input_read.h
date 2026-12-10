#ifndef HG_SIM_INPUT_INPUT_READ_H
#define HG_SIM_INPUT_INPUT_READ_H
#include <stdint.h>

/* ---- input/input_read.c ---- */
/*
 * Reads one input mapping file (inputw.map or a device's .std) from the stream until its end: each block is a
 * line "<control> {" naming an entry of the channel table (Input_BindingByName; "walk_backward"/"walk_forward" also
 * set 0x10179ce4). An analog entry (dword +8 == 0) takes a line " [+-] <device> <key>" (sign, Input_ChannelIndex of
 * the device's channel, Input_AddAnalog, the sign at slot +0x10 and the chord of the slot by Input_ReadChord;
 * with an unknown key the block is skipped up to its "}"). Other entries are discrete controls (0x6e bytes at
 * 0x101620c0, count 0x1015fdf0, at most 100 for kind 1): the chord, the entry's dword +4, the kind byte (0 for
 * kind 1, else 1) and the "menu_" flag; for kind 1 a name ending in _plus/_minus also registers the base
 * (or base_delta) channel as an analog control. Returns 1 at the end of the file, 0 after an error (reported
 * with SystemError 0x11 and the line number 0x1015fdf8).
 * Buffers are sized like the original's (name and device 0x28, key 0x14 bytes): longer words overflow them
 * there and here differently.
 */
struct CrtStream;
int __cdecl Input_ReadMap(struct CrtStream *stream);

#endif
