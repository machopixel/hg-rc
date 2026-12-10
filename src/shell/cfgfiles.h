/*
 * The shell's settings files (HGSHELL 1.2, 0x1011dfa3 .. 0x1011e641): read whole into the application's records,
 * with defaults picked by the processor's speed when a file is missing. The sim reads the same files.
 */
#ifndef HG_SHELL_CFGFILES_H
#define HG_SHELL_CFGFILES_H

#include <cstdint>

enum {
    CFG_DIFFICULTY_SIZE = 0x17,   /* hgdif.cfg */
    CFG_NET_SIZE = 0x17,          /* hgnet.cfg */
    CFG_DISPLAY_SIZE = 0x6c,      /* hgsnd.cfg (despite its name: the display driver and detail, then sound) */
    CFG_CAREER_SIZE = 0x21c,      /* hgcar.cfg */
    CFG_MISSIONS_SIZE = 0x15014,  /* hgmsn.cfg */
    CFG_PARAMS_SIZE = 0x344       /* hgprm.cfg: what the shell hands the sim; +0x240 the sim's command line */
};

int Cfg_ReadSmall(const char *name, uint8_t *data);       // 0x1011e263 (hgdif.cfg, hgnet.cfg)
int Cfg_ReadDisplay(const char *name, uint8_t *data);     // 0x1011dfa3 (hgsnd.cfg)
int Cfg_ReadAll(const char *difficulty, const char *net, const char *display, uint8_t *difficultyData,
                uint8_t *netData, uint8_t *displayData); // 0x1011e641
int Cfg_ReadParams(const char *name, uint8_t *data);      // 0x1011e43a (hgprm.cfg)
int Cfg_ReadCareer(const char *name, uint8_t *data);      // 0x1011e4bb (hgcar.cfg)
int Cfg_WriteCareer(const char *name, const uint8_t *data); // 0x1011e51b
int Cfg_ReadMissions(const char *name, uint8_t *data);    // 0x1011e57b (hgmsn.cfg)
int Cfg_WriteSmall(const char *name, const uint8_t *data);  // 0x1011e37d (always -1, as 1.2)
int Cfg_WriteDisplay(const char *name, const uint8_t *data); // 0x1011e206: 1, or -1
int Cfg_WriteAll(const char *difficulty, const char *net, const char *display, const uint8_t *difficultyData,
                 const uint8_t *netData, const uint8_t *displayData); // 0x1011e5db
int Cfg_WriteParams(const char *name, const uint8_t *data); // 0x1011e3da

/* 0x101c5888: the defaults by processor speed (0x27 bytes each in 1.2; a row with speed 0 ends the table); the
 * combat variables screen's Default button (0x100e7962) reads them too */
struct CpuDefaults {
    int mhz;              /* +0x00: the slowest processor the row is for */
    int driver;           /* +0x04: hgsnd.cfg +0x58: -1 MCGA (mcga.dll), else VESA (vesa480.dll) */
    uint8_t net[3];       /* +0x08: hgdif / hgnet.cfg bytes 0, 1 and 5 */
    int32_t detail[7];    /* +0x0b: hgsnd.cfg +0x14 / +0x18 / +0x34, +0x28, +0x2c, +0x30, +0x38, +0x3c, +0x40 */
};

extern const CpuDefaults g_cpuDefaults[];

/* 0x1003521c: the processor's speed in MHz (1.2: the registry's ~MHz, else measured) */
int Shell_CpuMhz(int unused);
/* 0x10023101: the processor type word, 0x8000 set for a processor that is not "GenuineIntel" */
int Shell_CpuType();

#endif
