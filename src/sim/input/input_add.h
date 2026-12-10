/*
 * Input device / channel set-up (0x1005366e..0x10057c1a) and the entry loader at 0x1005a91a.
 *
 * Input device records: 0x74 bytes at 0x1015f880 (at most 5, count [0x10164bc0]); the device name given by the
 * caller is kept in the 0x28-byte slots at 0x1015fc58, the driver that opened it at 0x1015fd20 and an "opened"
 * flag at 0x1015f868 (one dword per record). A driver (table of three at 0x1013f150) is a block of function
 * pointers: +0 count(), +4 name(index, record) (0 = the record now holds that device's name), +8 open(record)
 * (0 = success), +0xc close(record).
 */
#ifndef HG_SIM_UNSORTED_1005_W7N_H
#define HG_SIM_UNSORTED_1005_W7N_H

#include <stdint.h>
#include "../data/input.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Looks for the device `name` in every driver of the table 0x1013f150: asks each driver for its device names one
 * by one into the next free record; a name that is not the wanted one is closed again (+0xc). On a match the name
 * and driver are stored, "joystick1" also sets [0x1013f144], the count goes up and the driver opens the record:
 * returns the record index, or -1 (error 0x70 reported) when opening fails. With five records in use it reports
 * "Too many input devices specified" and returns -1. A name no driver knows takes a record anyway (flag 0, error
 * 0x6e reported) and gives -1.
 */
int __cdecl Input_AddDevice(const char *name);
/*
 * The record of device `name` if it is already listed (its index, or -1 when it did not open), else
 * Input_AddDevice(name). For "keyboard" the result is also kept in [0x1015fdf4] ("Keyboard initialization error"
 * reported when it is -1).
 */
int __cdecl Input_GetDevice(const char *name);
/*
 * Index of the channel `name` in the name list at record +0x64 (count +0x58) of device `device`; a name that
 * starts with a digit is a number (atoi). -1 when the device is -1, when it has no list ("No input channel"
 * reported with the line number [0x1015fdf8]) or when the name is not in it (error 0x6f reported).
 */
int __cdecl Input_ChannelIndex(int device, const char *name);
/* The same with the name list at record +0x6c (count +0x5c). */
int __cdecl Input_ButtonIndex(int device, const char *name);
/*
 * Reads lines from the stream into buf (at most n bytes, counting them in [0x1015fdf8]) and cuts each at the first
 * '\n' or '#', until a line has a character that is not white space: returns 1, or 0 at the end of the stream.
 */
struct CrtStream;
int __cdecl Input_ReadLine(char *buf, int n, struct CrtStream *stream);
/*
 * The 0x32-byte record at 0x10161700 (count [0x1015fdec], at most 0x32) for the source whose id (+4) matches, or a
 * new one filled from the source (+0 name, +0xc, +0x10, +0x14 range, +0x18, +0x1c byte) and the channel table
 * entries name_plus, name_minus, name_set and name_reset ("_delta" cut off the name for the first two). Returns 0
 * ("Too many analog sinks" reported) when the table is full.
 */
uint8_t *__cdecl Input_AddAnalogSink(const InputBinding *src);
/*
 * Queues the character of virtual key `key` (table 0x10143a00, else MapVirtualKeyA type 2 passed through
 * 0x100ff280) with 0x100 / 0x400 / 0x200 added while GetKeyState(0x11 / 0x12 / 0x10) has bit 0x1000 set, in the
 * 64-entry ring at 0x10165ee0 (write index [0x1016686c], read index [0x10166868]). Nothing for character 0.
 */
void __cdecl Input_QueueKey(int key);

#endif
