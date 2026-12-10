#ifndef HG_SIM_GEAR_GEARWORD_FIELD0_H
#define HG_SIM_GEAR_GEARWORD_FIELD0_H
#include <stdint.h>
#include "../misc/fns_1004.h"

/* Nibble fields of a packed word, each plus a constant. Bits 0-3, 4-7, 8-11, 12-15, 16-19. */
int __cdecl GearWord_Field0Plus6(unsigned word);

/* +6 */
int __cdecl GearWord_Field1Plus9(int word);

/* +9 */
int __cdecl GearWord_Field2PlusB(int word);

/* +0xb */
int __cdecl GearWord_High(int word);

/* word >> 16, arithmetic */
int __cdecl GearWord_Field0PlusE(unsigned word);

/* +0xe */
int __cdecl GearWord_Field1PlusE(int word);

/* +0xe */
int __cdecl GearWord_Field2PlusE(int word);

/* +0xe */
int __cdecl GearWord_Field3Plus16(int word);

/* +0x16 */
int __cdecl GearWord_Field4Plus13(int word);

/* +0x13 */
int __cdecl GearWord_Field0Plus18(unsigned word);

/* +0x18 */
int __cdecl GearWord_Field1Plus18(int word);

/* +0x18 */
int __cdecl GearWord_Field2Plus18(int word);

/* +0x18 */
int __cdecl GearWord_Field3Plus1D(int word);

/* +0x1d */
int __cdecl GearWord_Field4Plus20(int word);

/* Whether bit 0, 1, 4, 5 of a flag word is set. */
int __cdecl GearFlags_Bit0(unsigned flags);

int __cdecl GearFlags_Bit1(unsigned flags);

int __cdecl GearFlags_Bit4(unsigned flags);

int __cdecl GearFlags_Bit5(unsigned flags);

#endif
