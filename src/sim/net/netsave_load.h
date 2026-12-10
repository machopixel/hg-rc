#ifndef HG_SIM_NET_NETSAVE_LOAD_H
#define HG_SIM_NET_NETSAVE_LOAD_H
#include <stdint.h>
#include "../misc/netsave_load.h"

/* ---- net/netsave_load.c ---- */
/*
 * When obj's dword +0x16 (a word table) is set: reads the NMSAVE.CFG record with NetSave_Read into a local
 * 0x6c-byte record (its result is not checked: without the file the record is whatever the stack held, as in
 * the original) and copies it into obj: dword +0 to +0xc, +4 (the count) to +0x12, +0x10 (the item table,
 * 0x1e bytes each) to +0x126, the text +0x26 to +0x1e, 0x12 bytes from +0x14 to +0x12a; then the word table
 * gets the word +0x18 of every item (count of them) and the word +0x10 is the table's entry at the record's
 * dword +8.
 */
void __cdecl NetSave_Load(void *obj);

#endif
