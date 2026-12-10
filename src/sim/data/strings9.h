/* Format texts, file modes, tags and names the game code uses (were HGSIM.DLL .data). */
#ifndef HG_SIM_DATA_STRINGS9_H
#define HG_SIM_DATA_STRINGS9_H

#include <stdint.h>

extern char g_dumpFmt3DI[4];  /* 3DI (was 0x10131944) */
extern char g_strGDF[4];  /* GDF (was 0x10144074) */
extern const char g_soundARMORFmtFINTERNALFmtFPOWERFmtDDAMAGEFmtL[60];  /* ARMOR:%f INTERNAL:%f POWER:%d DAMAGE:%ld TYPE:%d G (was 0x10145344) */
extern char g_strVPWPN[8];  /* VP_WPN (was 0x10149b04) */
extern char g_strVPDWN[8];  /* VP_DWN (was 0x10149b0c) */
extern char g_strVPRER[8];  /* VP_RER (was 0x10149b14) */

#endif
