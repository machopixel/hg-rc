/*
 * The story missions and the briefing reader and writer (missions.h), ported from HGSHELL 1.2.
 */
#include <cstdio>
#include <cstring>

#include "missions.h"
#include "rescache.h"

static_assert(sizeof(ShellMission) == 0x7f, "a mission record is 0x7f bytes, as in 1.2");

/* 0x101ace60 (and its copy 0x101c6800, which hgprm.cfg's reading at start used) */
const ShellMission g_shellMissions[SHELL_MISSION_COUNT] = {
    {"", "M00_BRF1", "B51MOVIE", ""}, // 0
    {"M01_SCN1", "M01_BRF1", "ZL_CUT01", "Mission 1"}, // 1
    {"M02_SCN1", "M02_BRF1", "", "Mission 2"}, // 2
    {"M03_SCN1", "M03_BRF1", "ZL_CUT02", "Mission 3"}, // 3
    {"M04_SCN1", "M04_BRF1", "ZL_CUT03", "Mission 4"}, // 4
    {"M05_SCN1", "M05_BRF1", "", "Mission 5"}, // 5
    {"M06_SCN1", "M06_BRF1", "ZL_CUT04", "Mission 6"}, // 6
    {"M07_SCN1", "M07_BRF1", "ZL_CUT05", "Mission 7"}, // 7
    {"M08_SCN1", "M08_BRF1", "", "Mission 8"}, // 8
    {"M09_SCN1", "M09_BRF1", "ZL_CUT06", "Mission 9"}, // 9
    {"M10_SCN1", "M10_BRF1", "", "Mission 10"}, // 10
    {"M11_SCN1", "M11_BRF1", "", "Mission 11"}, // 11
    {"M12_SCN1", "M12_BRF1", "", "Mission 12"}, // 12
    {"M13_SCN1", "M13_BRF1", "ZL_CUT07", "Mission 13"}, // 13
    {"M14_SCN1", "M14_BRF1", "", "Mission 14"}, // 14
    {"M15_SCN1", "M15_BRF1", "", "Mission 15"}, // 15
    {"M16_SCN1", "M16_BRF1", "", "Mission 16"}, // 16
    {"M17_SCN1", "M17_BRF1", "ZL_CUT08", "Mission 17"}, // 17
    {"M18_SCN1", "M18_BRF1", "ZL_CUT09", "Mission 18"}, // 18
    {"M19_SCN1", "M19_BRF1", "", "Mission 19"}, // 19
    {"M20_SCN1", "M20_BRF1", "", "Mission 20"}, // 20
    {"M21_SCN1", "M21_BRF1", "", "Mission 21"}, // 21
    {"M22_SCN1", "M22_BRF1", "ZL_CUT10", "Mission 22"}, // 22
    {"M23_SCN1", "M23_BRF1", "ZL_CUT11", "Mission 23"}, // 23
    {"M24_SCN1", "M24_BRF1", "", "Mission 24"}, // 24
    {"M25_SCN1", "M25_BRF1", "", "Mission 25"}, // 25
    {"M26_SCN1", "M26_BRF1", "ZL_CUT12", "Mission 26"}, // 26
    {"M27_SCN1", "M27_BRF1", "", "Mission 27"}, // 27
    {"M28_SCN1", "M28_BRF1", "ZL_CUT13", "Mission 28"}, // 28
    {"M29_SCN1", "M29_BRF1", "", "Mission 29"}, // 29
    {"M30_SCN1", "M30_BRF1", "ZL_CUT14", "Mission 30"}, // 30
    {"M31_SCN1", "M31_BRF1", "", "Mission 31"}, // 31
    {"M32_SCN1", "M32_BRF1", "ZL_CUT15", "Mission 32"}, // 32
    {"", "", "ZL_CUT16", ""}, // 33
    {"RANDSCN1", "RANDBRF1", "", ""}, // 34
    {"M33_SCN1", "M33_BRF1", "", "Gear Piloting"}, // 35
    {"M34_SCN1", "M34_BRF1", "", "Weapons and Targeting"}, // 36
    {"M35_SCN1", "M35_BRF1", "", "Recon and Communications"}, // 37
    {"M36_SCN1", "M36_BRF1", "", "Battle"}, // 38
};

/* FUNCTION: HGSHELL 0x101100b6: a briefing resource into the briefing record: the two names (0xd bytes each), the
 * text (0x400), the count and records of 0x4a0 bytes, the count and records of 0x2d, the count and records of 0x33
 * (their names at +8 upper-cased), four words, the second text (0x400), a word, the count and records of 0x15 (their
 * names at +8 cut at the '.'). The counts are the file's, as in 1.2. */
void Briefing_Parse(const uint8_t *in, uint8_t *out)
{
    const uint8_t *p;
    int32_t count;
    int i;

    memcpy(out, in, 0xd);
    memcpy(out + 0xd, in + 0xd, 0xd);
    memcpy(out + 0x1a, in + 0x1a, 0x400);
    memcpy(out + 0x41a, in + 0x41a, 4);
    memcpy(&count, out + 0x41a, 4);
    memcpy(out + 0x41e, in + 0x41e, count * 0x4a0);
    p = in + 0x41e + count * 0x4a0;
    memcpy(out + 0x1b3e, p, 4);
    p += 4;
    memcpy(&count, out + 0x1b3e, 4);
    memcpy(out + 0x1b42, p, count * 0x2d);
    p += count * 0x2d;
    memcpy(out + 0x1d04, p, 4);
    p += 4;
    memcpy(&count, out + 0x1d04, 4);
    memcpy(out + 0x1d08, p, count * 0x33);
    p += count * 0x33;
    for (i = 0; i < count; i++) {
        char *name = reinterpret_cast<char *>(out + i * 0x33 + 0x1d10);

        for (; *name != 0; name++)      /* _strupr */
            if (*name >= 'a' && *name <= 'z')
                *name = (char)(*name - 'a' + 'A');
    }
    memcpy(out + 0x1f06, p, 4);
    memcpy(out + 0x1f0a, p + 4, 4);
    memcpy(out + 0x1f0e, p + 8, 4);
    memcpy(out + 0x1f12, p + 0xc, 4);
    memcpy(out + 0x1f16, p + 0x10, 0x400);
    memcpy(out + 0x2316, p + 0x410, 4);
    memcpy(out + 0x231a, p + 0x414, 4);
    memcpy(&count, out + 0x231a, 4);
    memcpy(out + 0x231e, p + 0x418, count * 0x15);
    for (i = 0; i < count; i++) {
        char *dot = strchr(reinterpret_cast<char *>(out + i * 0x15 + 0x2326), '.');

        if (dot != nullptr)
            *dot = '\0';
    }
}

/* FUNCTION: HGSHELL 0x10110010 */
int Briefing_Read(const char *name, uint8_t *out)
{
    char key[20];
    char ext[4];
    char *dot;
    char *c;
    uint8_t *data;
    uint32_t size;
    int result = 0;

    strcpy(key, name);
    dot = strchr(key, '.');
    if (dot != nullptr)
        *dot = '\0';
    for (c = key; *c != 0; c++)     /* _strupr */
        if (*c >= 'a' && *c <= 'z')
            *c = (char)(*c - 'a' + 'A');
    strcpy(ext, "BRF");
    data = static_cast<uint8_t *>(ShellRes_Load(key, ext, &size));
    if (data != nullptr) {
        Briefing_Parse(data, out);
        result = 1;
        strcpy(ext, "BRF");
        ShellRes_Release(key, ext);
        strcpy(ext, "BRF");
        ShellRes_Drop(key, ext);
    }
    return result;
}

/* FUNCTION: HGSHELL 0x101103d5: the two names, the text, the counted records (the third kind only when there are
 * some), the four words, the second text, a word and the steps, each part as 1.2 wrote it */
int Briefing_Write(const char *name, const uint8_t *briefing)
{
    char file[20];
    FILE *out;
    int32_t count;

    snprintf(file, sizeof(file), "%s", name);   /* 1.2: strcpy into the same 20 bytes */
    if (strchr(file, '.') == nullptr)
        strncat(file, ".BRF", sizeof(file) - strlen(file) - 1);
    out = fopen(file, "wb");
    if (out == nullptr)
        return 0;
    fwrite(briefing, 0xd, 1, out);
    fwrite(briefing + 0xd, 0xd, 1, out);
    fwrite(briefing + 0x1a, 0x400, 1, out);
    fwrite(briefing + 0x41a, 4, 1, out);
    memcpy(&count, briefing + 0x41a, 4);
    fwrite(briefing + 0x41e, 0x4a0, (size_t)count, out);
    fwrite(briefing + 0x1b3e, 4, 1, out);
    memcpy(&count, briefing + 0x1b3e, 4);
    fwrite(briefing + 0x1b42, 0x2d, (size_t)count, out);
    fwrite(briefing + 0x1d04, 4, 1, out);
    memcpy(&count, briefing + 0x1d04, 4);
    if (count != 0)
        fwrite(briefing + 0x1d08, 0x33, (size_t)count, out);
    fwrite(briefing + 0x1f06, 4, 1, out);
    fwrite(briefing + 0x1f0a, 4, 1, out);
    fwrite(briefing + 0x1f0e, 4, 1, out);
    fwrite(briefing + 0x1f12, 4, 1, out);
    fwrite(briefing + 0x1f16, 1, 0x400, out);
    fwrite(briefing + 0x2316, 4, 1, out);
    fwrite(briefing + 0x231a, 4, 1, out);
    memcpy(&count, briefing + 0x231a, 4);
    fwrite(briefing + 0x231e, 0x15, (size_t)count, out);
    fclose(out);
    return 1;
}
