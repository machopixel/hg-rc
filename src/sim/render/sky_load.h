/*
 * Game functions of HGSIM.DLL around 0x100a0000..0x100affff that read uninitialised stack in the original; converted
 * with fixed start values.
 */
#ifndef HG_SIM_UNSORTED_100A_W12_H
#define HG_SIM_UNSORTED_100A_W12_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Sky and ground settings of the mission from skygnd.par (0x1014cb58, mode 0x1014cb54; the file is not closed, as
 * in the original). [0x1017d108] = 0; the mission key is Str_CopyUpper(mission) (32 bytes). Lines are read with
 * File_ReadLine (512 bytes; none left: return), cut at '#', empty ones skipped, each parsed with sscanf(format
 * 0x1014cb64) into the locals and the globals the format names, until the first 4 characters of its mission match
 * the key (Crt_StrNICmp). The locals keep their values from line to line; the intensities start at 0x80, the
 * hardware ambient at 0, everything else at 0 / empty (the original reads stack leftovers there).
 * Then the light, colour, horizon and fog globals are set as the original does, and Light_SetAmbient(intensity).
 */
void __cdecl Sky_Load(const char *mission);

#endif

/* 1.2's coloured light from SKYGND.PAR (1.2 0x10138d20..0x10138d74): colours 0..255, unit directions,
   and the directions in the camera's frame (1.2 0x101181a4 / 0x101181a8 ..) */
extern int32_t g_w33Ambient[3], g_w33Light1[3], g_w33Light2[3], g_w33Global[3];
extern float g_w33Light1Dir[3], g_w33Light2Dir[3], g_w33Light1Cam[3], g_w33Light2Cam[3];

