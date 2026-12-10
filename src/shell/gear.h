/*
 * The shell's gear files (HGSHELL 1.2, 0x1005a460 .. 0x1005c410): the GDF loader the gear lists and the gear view
 * read the 25 stock gears and the *.GDF files of the game's folder with, the combat priority a gear needs (from its
 * parts and the part tables), the gear file writers (0x1005b80c, 0x1005b4b1), the part words' makers (0x10119e00,
 * 0x1011a1b0 .. 0x1011b444) and the 1.2 data tables they read (gear_tables.cpp). The gear models' other data (the
 * VDF and ODF files, the part records) are in gearmodel.h.
 */
#ifndef HG_SHELL_GEAR_H
#define HG_SHELL_GEAR_H

#include <cstdint>

/* ---- the tables (gear_tables.cpp) ---- */

enum {
    SHELL_PART_TYPES = 470,        /* 0x101aff98 .. 0x101c37b4, 0xaa bytes each */
    SHELL_PRIORITY_LEVELS = 48,    /* 0x101ef3a0: the indexes the part words give (6 .. 0x2f) */
    SHELL_STOCK_GEARS = 25,        /* 0x101c40f0 */
    SHELL_TERRITORY_MISSIONS = 39, /* 0x101af0a0: one record per mission of the mission table */
};

/* the two fields of a part type the shell reads (1.2: 0xaa-byte records) */
struct ShellPartType {
    const char *name;     /* +0x00: the short name, looked up in the text table */
    int32_t kind;         /* +0x6c: 0 .. 4 the body classes, 5 .. 10 the weapons */
};

extern const ShellPartType g_shellPartTypes[SHELL_PART_TYPES];          // 0x101aff98
extern const int32_t g_shellPartPriority[SHELL_PART_TYPES];             // 0x101eec48
extern const int32_t g_shellPriorityLevels[SHELL_PRIORITY_LEVELS];      // 0x101ef3a0
extern const char g_shellStockGears[SHELL_STOCK_GEARS][13];             // 0x101c40f0: "GACHEETA.GDF" ..
extern const float g_shellTerritory[SHELL_TERRITORY_MISSIONS][0x13];    // 0x101af0a0
extern const int32_t g_shellPartRating[SHELL_PART_TYPES];               // 0x101aff98 + 0x9a
extern const int32_t g_shellPartRatingBase[SHELL_PART_TYPES];           // 0x101aff98 + 0x8e
extern const int32_t g_shellRatingLevels[SHELL_PRIORITY_LEVELS];        // 0x101c383c (0x98-byte records' first word)
extern const int32_t g_shellPartPower[SHELL_PART_TYPES];                // 0x101aff98 + 0x9e

/* the gear editor's statistics' tables (editor_stats.cpp); the part types' fields by their offset in the 0xaa-byte
   records, the level / material fields by theirs in the 0x98-byte records at 0x101c3824 (the part words' level
   indexes and the editor's two material spinners pick the same records) */
extern const char *const g_shellPartLongNames[SHELL_PART_TYPES];         // +0x0a (0x101affa2): the parts list's name
extern const int32_t g_shellPartListed[SHELL_PART_TYPES];               // +0x64 (0x101afffc): the parts list offers it
extern const uint32_t g_shellPartPlace[SHELL_PART_TYPES][3];            // +0x7a, +0x7e, +0x82: the model place (floats)
extern const int32_t g_shellPartWeaponWeight[SHELL_PART_TYPES];         // +0x86 (0x101b001e)
extern const int32_t g_shellPartLoad[SHELL_PART_TYPES];                 // +0x8a (0x101b0022)
extern const int32_t g_shellPartStructure[SHELL_PART_TYPES];            // +0x92 (0x101b002a)
extern const int32_t g_shellPartStrength[SHELL_PART_TYPES];             // +0x96 (0x101b002e): a weapon's power
extern const int32_t g_shellPartMaxSpeed[SHELL_PART_TYPES];             // +0xa2 (0x101b003a): a weapon's ammunition
extern const int32_t g_shellPartAmmoKind[SHELL_PART_TYPES];             // +0xa6 (0x101b003e): 2, 3, 4 = a weapon
                                                                        //   whose ammunition can be chosen; the other
                                                                        //   parts' base speed
extern const int32_t g_shellPartWeight[SHELL_PART_TYPES];               // 0x101ef470 (12-byte records, +0)
extern const int32_t g_shellLevelWeight[SHELL_PRIORITY_LEVELS];         // 0x101f0a78 (8-byte records, +0)
extern const int32_t g_shellLevelLoad[SHELL_PRIORITY_LEVELS];           // 0x101f0a7c (8-byte records, +4)
extern const int32_t g_shellMaterialWeight[SHELL_PRIORITY_LEVELS];      // 0x101c3824 + i * 0x98 (record +0)
extern const int32_t g_shellMaterialAmount[SHELL_PRIORITY_LEVELS];      // 0x101c382c + i * 0x98 (record +8)
extern const int32_t g_shellLevelStructure[SHELL_PRIORITY_LEVELS];      // 0x101c3830 (record +0xc)
extern const float g_shellLevelStructureFactor[SHELL_PRIORITY_LEVELS]; // 0x101c3834 (record +0x10)
extern const int32_t g_shellLevelStrength[SHELL_PRIORITY_LEVELS];       // 0x101c3838 (record +0x14)
extern const int32_t g_shellLevelMaxSpeed[SHELL_PRIORITY_LEVELS];       // 0x101c3840 (record +0x1c)
extern const int32_t g_shellLevelSpeed[SHELL_PRIORITY_LEVELS];          // 0x101c3844 (record +0x20)

/* the gear editor's part popups (0x34 / 0x35 / 0x37 / 0x38, editor_popups.h): the same 0x98-byte records from their
   start (0x101c37b8 + i * 0x98; the popups read the first 0x34, Jump Jets 0x33 included, past the 48 above) with the
   combat priority each needs (0x101ef3a0 + i * 4, read past SHELL_PRIORITY_LEVELS the same way) */
enum { SHELL_UPGRADES = 0x34 };
struct ShellUpgrade {
    const char *name;      /* +0x00: the short name (the popups' list of what the part has) */
    const char *longName;  /* +0x14: through the text table (the popups' list of what can be added) */
    int32_t offered;       /* +0x64: the popups offer it */
    int32_t weight;        /* +0x6c (g_shellMaterialWeight's field) */
    int32_t maxLoad;       /* +0x70 */
    int32_t structure;     /* +0x78 (g_shellLevelStructure's) */
    int32_t strength;      /* +0x80 (g_shellLevelStrength's) */
    int32_t stealth;       /* +0x84 */
    int32_t maxSpeed;      /* +0x88 (g_shellLevelMaxSpeed's) */
    int32_t speed;         /* +0x8c (g_shellLevelSpeed's) */
    int32_t sensors;       /* +0x90 */
    int32_t priority;      /* 0x101ef3a0 + i * 4 */
};
extern const ShellUpgrade g_shellUpgrades[SHELL_UPGRADES];

/* ---- a gear file in memory (0xd4 bytes in 1.2) ---- */

struct ShellGdf {
    uint8_t head[0x88];     /* +0x00: the file's head; +0x84 the item count */
    uint8_t *items;         /* +0x88: the items, 0x438 bytes each */
    uint8_t tail[0x3c];     /* +0x8c: +4 the gear's name, +0x24 the part count, +0x2c the side */
    uint8_t *parts;         /* +0xc8: the parts, 0x6c bytes each (+4 the part type, +0xc its word) */
    uint32_t extraSize;     /* +0xcc */
    uint8_t *extra;         /* +0xd0: the model data after the parts; a gear without it is not listed */

    int32_t ItemCount() const;           /* +0x84 */
    const char *Name() const;            /* +0x90 */
    int32_t PartCount() const;           /* +0xb0 */
    uint32_t Side() const;               /* +0xb8 */
    int32_t PartType(int part) const;    /* part's +4 */
    uint32_t PartWord(int part) const;   /* part's +0xc */
    int32_t PartAmount(int part) const;  /* part's +8 */
};

int Gdf_ModelKind(int itemType);                          // 0x1005a460: an item type's model kind
ShellGdf *Gdf_Parse(const uint8_t *data, uint32_t size);  // 0x1005b156: null when it is not a gear file
ShellGdf *Gdf_Load(const char *name);                     // 0x1005b0c1: name (cut at '.') as a GDF resource
void Gdf_Free(ShellGdf *gdf);                             // 0x1005bafe
int Gdf_PartClass(int type);                              // 0x1005c410: 0 .. 5 from the type's kind, else -1
int Gdf_CombatPriority(const ShellGdf *gdf);              // 0x1005bb6d: the combat priority the gear needs
/* the debriefing's rating of a part (summed over the gear's parts by class: 0, 1 and 4) */
int Gdf_BodyRating(int type, uint32_t word, int32_t amount);  // 0x1011a36d: class 0
int Gdf_EngineRating(uint32_t word);                      // 0x1011a68d: class 1
int Gdf_SystemRating(int type, uint32_t word);            // 0x1011b1a5: class 4

/* the gear files written (the items' links are item numbers, 0 for none: see gear.cpp's top) */
/* 0x1005b80c: the file path (head, its items, tail, parts, then the model data when extraSize > 0) */
void Gdf_Write(const char *path, const uint8_t *head, const uint8_t *items, const uint8_t *tail,
               const uint8_t *parts, int32_t extraSize, const uint8_t *extra);
/* 0x1005b4b1: the same bytes into out; *written their count */
void Gdf_WriteBuffer(const uint8_t *head, const uint8_t *items, const uint8_t *tail, const uint8_t *parts,
                     int32_t extraSize, const uint8_t *extra, uint8_t *out, int32_t *written);

/* the part words (a part record's +0xc) made from their fields (the debriefing's ratings above read them) */
uint32_t Part_BodyWord(int a, int b, int c, int flag);                 // 0x1011a1b0: class 0
uint32_t Part_EngineWord(int level, uint32_t power);                   // 0x1011a55e: class 1
uint32_t Part_ClassWord2(int a, int b, int c, int d, int e);           // 0x1011a75b: class 2
uint32_t Part_ClassWord3(int a, int b, int c, int d, int e);           // 0x1011aaca: class 3
uint32_t Part_SystemWord(int b0, int b1, int b2, int b3, int b4, int b5, int b6, int b7, int b9, int b10,
                         int b11);                                     // 0x1011aec9: class 4
uint32_t Part_WeaponWord(uint32_t low, int high);                      // 0x1011b444: class 5
uint32_t Part_NewWord(int type);                                       // 0x10119e00: a new part's word

#endif
