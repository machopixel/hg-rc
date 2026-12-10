#ifndef HG_SIM_FILES_IMAGE_LOAD_H
#define HG_SIM_FILES_IMAGE_LOAD_H
#include <stdint.h>
#include "../ai/image_load.h"

/*
 * Loads the cached file `name` (cache loader 0x10003413, with the string
 * constant at 0x10131944) into the slot `obj` (0x320 bytes): the name goes to
 * obj+4, the image pointer to obj+0x14 and obj+0x18, then the image is parsed
 * in place: its dword +0xc is a count of blocks of {0x20 bytes whose first
 * string is padded to at least 8 characters with the string at 0x10131948,
 * a count and 16-byte entries, a count and 20-byte entries}, pointers to the
 * blocks go to obj+0x1c + 0xc * i (and +0x20, +0x24); obj+0x31c gets the pointer
 * that follows them. Sets obj+0 to 1 and increments the counter at 0x1015d18c.
 * Returns 1 for a null argument or when the file cannot be loaded, else 0.
 */
int __cdecl Image_LoadIntoSlot(const char *name, void *obj);

/* Loads the file into the first of the 0x80 slots (0x320 bytes from 0x10a1eaa0) whose dword +0 is 0; returns the slot or NULL. */
void *__cdecl Image_Load(const char *name);

#endif
