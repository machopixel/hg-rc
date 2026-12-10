/*
 * The shell's settings files (cfgfiles.h), ported from 1.2 as they are.
 */
#include <cstdio>
#include <cstring>

#include "cfgfiles.h"

/* 0x101c5888 (cfgfiles.h) */
const CpuDefaults g_cpuDefaults[] = {
    {88, -1, {0, 0, 1}, {0, 0, 0, 0, 0, 0, 0}},
    {131, -1, {0, 0, 1}, {1, 1, 0, 0, 0, 0, 0}},
    {164, -2, {0, 0, 1}, {1, 1, 0, 0, 0, 0, 0}},
    {198, -2, {0, 0, 1}, {1, 1, 1, 1, 1, 1, 0}},
    {0, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0}},
};

static void Put32(uint8_t *data, int offset, int32_t value)
{
    memcpy(data + offset, &value, sizeof(value));
}

/*
 * 0x1003521c / 0x10023101: 1.2 read the speed from the registry (HKLM\HARDWARE\DESCRIPTION\System\
 * CentralProcessor\0, ~MHz) or measured it, and asked cpuid for the vendor. As the sim's processor check
 * (0x100b8f30), the answers are fixed: an AMD processor, faster than 198 MHz; every
 * speed above 198 MHz gives the same defaults (the table's fastest row is 198).
 */
int Shell_CpuMhz(int unused)
{
    (void)unused;
    return 3700;
}

int Shell_CpuType()
{
    return 0x8000 | 6;
}

/* 0x1011e263 */
int Cfg_ReadSmall(const char *name, uint8_t *data)
{
    int result = -1;
    FILE *file = fopen(name, "rb");

    if (file != nullptr) {
        if (fread(data, CFG_DIFFICULTY_SIZE, 1, file) == 1)
            result = 1;
        fclose(file);
    } else {
        int mhz = Shell_CpuMhz(0);
        int best = 0;
        int row = 0;
        int i;

        /* 1.2 keeps the fastest row whose speed is not below the processor's; none on a fast processor: row 0 */
        for (i = 0; g_cpuDefaults[i].mhz != 0; i++) {
            if (mhz <= g_cpuDefaults[i].mhz && best < g_cpuDefaults[i].mhz) {
                best = g_cpuDefaults[i].mhz;
                row = i;
            }
        }
        memset(data, 0, CFG_DIFFICULTY_SIZE);
        data[0] = g_cpuDefaults[row].net[0];
        data[1] = g_cpuDefaults[row].net[1];
        data[5] = g_cpuDefaults[row].net[2];
    }
    return result;
}

/* 0x1011dfa3 */
int Cfg_ReadDisplay(const char *name, uint8_t *data)
{
    int result = -1;
    FILE *file = fopen(name, "rb");

    if (file != nullptr) {
        if (fread(data, CFG_DISPLAY_SIZE, 1, file) == 1)
            result = 1;
        fclose(file);
    } else {
        int type = Shell_CpuType() & 0xffff;
        int mhz;
        int best = 0;
        int row = 0;
        int i;

        if (type & 0x8000)          /* 1.2 tests its "not Intel" flag 0x102fd300, which sets this bit */
            mhz = 0xa6;
        else if (type > 5)
            mhz = 0xc8;
        else
            mhz = Shell_CpuMhz(0);
        /* the fastest row the processor reaches */
        for (i = 0; g_cpuDefaults[i].mhz != 0; i++) {
            if (mhz >= g_cpuDefaults[i].mhz && best < g_cpuDefaults[i].mhz) {
                best = g_cpuDefaults[i].mhz;
                row = i;
            }
        }
        memset(data, 0, CFG_DISPLAY_SIZE);
        Put32(data, 0x00, 0x10000);
        Put32(data, 0x04, 0x10000);
        Put32(data, 0x08, 0x10000);
        Put32(data, 0x0c, 0x10000);
        Put32(data, 0x10, 0xb);
        Put32(data, 0x14, g_cpuDefaults[row].detail[0]);
        Put32(data, 0x18, g_cpuDefaults[row].detail[0]);
        Put32(data, 0x34, g_cpuDefaults[row].detail[0]);
        Put32(data, 0x28, g_cpuDefaults[row].detail[1]);
        Put32(data, 0x2c, g_cpuDefaults[row].detail[2]);
        Put32(data, 0x30, g_cpuDefaults[row].detail[3]);
        Put32(data, 0x38, g_cpuDefaults[row].detail[4]);
        Put32(data, 0x3c, g_cpuDefaults[row].detail[5]);
        Put32(data, 0x40, g_cpuDefaults[row].detail[6]);
        Put32(data, 0x44, 8);
        strcpy((char *)data + 0x48, g_cpuDefaults[row].driver == -1 ? "mcga.dll" : "vesa480.dll");
        Put32(data, 0x58, g_cpuDefaults[row].driver);
        Put32(data, 0x5c, 0);
        Put32(data, 0x60, 0);
        Put32(data, 0x64, 0);
        Put32(data, 0x68, 0);
    }
    return result;
}

/* 0x1011e641: 1 when all three files were there */
int Cfg_ReadAll(const char *difficulty, const char *net, const char *display, uint8_t *difficultyData,
                uint8_t *netData, uint8_t *displayData)
{
    int result = 1;

    if (Cfg_ReadSmall(difficulty, difficultyData) == -1)
        result = 0;
    if (Cfg_ReadSmall(net, netData) == -1)
        result = 0;
    if (Cfg_ReadDisplay(display, displayData) == -1)
        result = 0;
    return result;
}

/* 0x1011e43a: without the file, zeros and -1 in the first word */
int Cfg_ReadParams(const char *name, uint8_t *data)
{
    int result = 0;
    FILE *file = fopen(name, "rb");

    if (file != nullptr) {
        result = fread(data, CFG_PARAMS_SIZE, 1, file) == 1;
        fclose(file);
    }
    if (!result) {
        memset(data, 0, CFG_PARAMS_SIZE);
        Put32(data, 0, -1);
    }
    return result;
}

/* 0x1011e4bb */
int Cfg_ReadCareer(const char *name, uint8_t *data)
{
    int result = 0;
    FILE *file = fopen(name, "rb");

    if (file != nullptr) {
        if (fread(data, CFG_CAREER_SIZE, 1, file) == 1)
            result = 1;
        fclose(file);
    }
    return result;
}

/* 0x1011e51b */
int Cfg_WriteCareer(const char *name, const uint8_t *data)
{
    int result = -1;
    FILE *file = fopen(name, "wb");

    if (file != nullptr) {
        if (fwrite(data, CFG_CAREER_SIZE, 1, file) == 1)
            result = 1;
        fclose(file);
    }
    return result;
}

/* 0x1011e57b */
int Cfg_ReadMissions(const char *name, uint8_t *data)
{
    int result = -1;
    FILE *file = fopen(name, "rb");

    if (file != nullptr) {
        if (fread(data, CFG_MISSIONS_SIZE, 1, file) == 1)
            result = 1;
        fclose(file);
    }
    return result;
}

/* 0x1011e37d: answers -1 whether or not the file was written (1.2) */
int Cfg_WriteSmall(const char *name, const uint8_t *data)
{
    FILE *file = fopen(name, "wb");

    if (file != nullptr) {
        fwrite(data, CFG_DIFFICULTY_SIZE, 1, file);
        fclose(file);
    }
    return -1;
}

/* 0x1011e206 */
int Cfg_WriteDisplay(const char *name, const uint8_t *data)
{
    int result = -1;
    FILE *file = fopen(name, "wb");

    if (file != nullptr) {
        if (fwrite(data, CFG_DISPLAY_SIZE, 1, file) == 1)
            result = 1;
        fclose(file);
    }
    return result;
}

/* 0x1011e5db: nonzero when all three were written (never, as Cfg_WriteSmall answers -1) */
int Cfg_WriteAll(const char *difficulty, const char *net, const char *display, const uint8_t *difficultyData,
                 const uint8_t *netData, const uint8_t *displayData)
{
    int a = Cfg_WriteSmall(difficulty, difficultyData);
    int b = Cfg_WriteSmall(net, netData);
    int c = Cfg_WriteDisplay(display, displayData);

    return c != -1 && b != -1 && a != -1;
}

/* 0x1011e3da */
int Cfg_WriteParams(const char *name, const uint8_t *data)
{
    int result = 0;
    FILE *file = fopen(name, "wb");

    if (file != nullptr) {
        result = fwrite(data, CFG_PARAMS_SIZE, 1, file) == 1;
        fclose(file);
    }
    return result;
}
