/*
 * Game functions of HGSIM.DLL around 0x100e0000..0x100effff that read uninitialised stack in the original; converted
 * with fixed start values.
 */
#ifndef HG_SIM_UNSORTED_100E_W12_H
#define HG_SIM_UNSORTED_100E_W12_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

struct ModelObject;
/*
 * ReadWTB: one object of a WTB model at base + *offset (magic [0x1012bdc0]; else [0x1017e838] = -2, return -1).
 * Its name (+8, 16 bytes, negated bytes when the first is above 0x80) is copied and upper-cased; it sets the solid /
 * special flags. The model *out is created (Model_NewBlockRecord, named) or extended (Model_NewBlock); its vertices
 * (0x2c bytes from +0x20) are added with Model_AddPoint and summed into the checksum; each polygon (0x38 or 0x3e
 * bytes) gets its material (a 3-entry cache at g_wtb.recent, else Look_Find of g_lookList / 0x1017e6d0, with
 * "Missing ..." lines to the log file [g_wtbLog] when [0x1017b954] is set), its flags from the material kinds,
 * a polygon (Model_AddFace) with its normal and corners (Model_AddByte), colours for kind 4 and the edge flag for the
 * kinds 0xb000..0xe000. *offset moves past the object; a checksum different from +4 reports error 0x58 and returns
 * -1; else Model_UpdateCentre(*out), [0x1017e838] = 0, return 0. A name of exactly 16 characters ends at its 16th
 * character (the original runs on into the uninitialised stack after its buffer).
 */
int __cdecl Wtb_ReadObject(uint8_t *base, uint32_t *offset, struct ModelObject **out);

#endif