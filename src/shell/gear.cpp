/*
 * The shell's gear files (gear.h), ported from HGSHELL 1.2. Deviations:
 *   - the reads stop at the end of the file's data: a file too short for what its counts say is not a gear file
 *     (1.2 read on past it); 1.2 compared the end of the parts with a size its gear lists never set (an unset word
 *     for the stock gears), the port with the resource's size;
 *   - the items' links (+0x54, +0x78: item numbers 1.2 turned into pointers) are kept as numbers: only the 3D gear
 *     model, left out with the shell's 3D engine, follows them; the writers write them as they are (1.2 turned its
 *     pointers back into the same numbers), and the VDF loader (gearmodel.cpp) makes numbers too;
 *   - a part type outside the 470 types counts nothing, and a level index outside the 48 levels counts nothing
 *     (1.2 read past both tables).
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "gear.h"
#include "rescache.h"

static int32_t Get32(const uint8_t *p)
{
    int32_t value;

    memcpy(&value, p, 4);
    return value;
}

static void Put32(uint8_t *p, int32_t value)
{
    memcpy(p, &value, 4);
}

int32_t ShellGdf::ItemCount() const { return Get32(head + 0x84); }
const char *ShellGdf::Name() const { return reinterpret_cast<const char *>(tail + 4); }
int32_t ShellGdf::PartCount() const { return Get32(tail + 0x24); }
uint32_t ShellGdf::Side() const { return (uint32_t)Get32(tail + 0x2c); }
int32_t ShellGdf::PartType(int part) const { return Get32(parts + part * 0x6c + 4); }
uint32_t ShellGdf::PartWord(int part) const { return (uint32_t)Get32(parts + part * 0x6c + 0xc); }
int32_t ShellGdf::PartAmount(int part) const { return Get32(parts + part * 0x6c + 8); }

/* FUNCTION: HGSHELL 0x1005a460: the model kind of an item type (written to each item's +0x10 when loaded) */
int Gdf_ModelKind(int itemType)
{
    switch (itemType) {
    case 0:
        return 0;
    case 1:
    case 2:
    case 0x42:
        return 2;
    case 3:
        return 1;
    case 5:
    case 6:
    case 7:
    case 8:
    case 0x5e:
        return 4;
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
        return 3;
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x3d:
    case 0x3e:
    case 0x4c:
    case 0x4d:
        return 6;
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x3f:
    case 0x40:
    case 0x4e:
    case 0x4f:
        return 5;
    case 0x20:
        return 7;
    case 0x21:
        return 0xe;
    case 0x22:
        return 0x10;
    case 0x23:
        return 0xd;
    case 0x24:
        return 0xf;
    case 0x26:
        return 0xb;
    case 0x27:
        return 9;
    case 0x29:
        return 0xc;
    case 0x2a:
        return 10;
    case 0x2c:
        return 8;
    default:        /* 4, 9 .. 0xc, 0x11 .. 0x15, 0x19, 0x1a, 0x1e, 0x1f, 0x25, 0x28, 0x2b, 0x2d .. 0x2f, ... */
        return 0;
    }
}

/*
 * FUNCTION: HGSHELL 0x1005b156: a gear file read from its bytes: the word 0 first, the 0x88-byte head, its items
 * (0x438 bytes each, +0x10 set to the model kind of +8), the word 1 or 2 that starts the 0x3c-byte tail, the tail's
 * parts (0x6c bytes each), then, when bytes are left, the size of the model data and the data. Null when it is not
 * a gear file (see the top for the reads past the end).
 */
ShellGdf *Gdf_Parse(const uint8_t *data, uint32_t size)
{
    ShellGdf *gdf;
    uint32_t at;
    int32_t count;

    if (data == nullptr)
        return nullptr;
    if (size < 0x88 || Get32(data) != 0)
        return nullptr;
    gdf = static_cast<ShellGdf *>(calloc(1, sizeof(ShellGdf)));
    memcpy(gdf->head, data, 0x88);
    at = 0x88;
    count = gdf->ItemCount();
    if (count != 0) {
        if (count < 0 || (uint32_t)count > (size - at) / 0x438) {
            free(gdf);
            return nullptr;
        }
        gdf->items = static_cast<uint8_t *>(malloc((size_t)count * 0x438));
        memcpy(gdf->items, data + at, (size_t)count * 0x438);
        at += (uint32_t)count * 0x438;
        for (int i = 0; i < count; i++) {
            uint8_t *item = gdf->items + i * 0x438;

            Put32(item + 0x10, Gdf_ModelKind(Get32(item + 8)));
            /* +0x78 and +0x54: item numbers, kept (see the top) */
        }
    }
    if (size - at < 4 || (Get32(data + at) != 1 && Get32(data + at) != 2) || size - at < 0x3c) {
        free(gdf->items);
        free(gdf);
        return nullptr;
    }
    memcpy(gdf->tail, data + at, 0x3c);
    at += 0x3c;
    count = gdf->PartCount();
    if (count != 0) {
        if (count < 0 || (uint32_t)count > (size - at) / 0x6c) {
            free(gdf->items);
            free(gdf);
            return nullptr;
        }
        gdf->parts = static_cast<uint8_t *>(malloc((size_t)count * 0x6c));
        memcpy(gdf->parts, data + at, (size_t)count * 0x6c);
        at += (uint32_t)count * 0x6c;
    }
    if (at == size) {
        gdf->extraSize = 0;
        gdf->extra = nullptr;
    } else {
        uint32_t extra = size - at < 4 ? 0 : (uint32_t)Get32(data + at);

        if (size - at < 4 || extra > size - at - 4) {
            Gdf_Free(gdf);
            return nullptr;
        }
        gdf->extraSize = extra;
        gdf->extra = static_cast<uint8_t *>(malloc(extra == 0 ? 1 : extra));
        memcpy(gdf->extra, data + at + 4, extra);
    }
    return gdf;
}

/* FUNCTION: HGSHELL 0x1005b0c1: the GDF resource of name (cut at its '.'), read, then given back to the cache and
 * dropped from it */
ShellGdf *Gdf_Load(const char *name)
{
    char own[20];
    char ext[] = "GDF";
    char ext2[] = "GDF";
    char ext3[] = "GDF";
    char *dot;
    uint32_t size = 0;
    void *data;
    ShellGdf *gdf = nullptr;

    memset(own, 0, sizeof(own));
    strncpy(own, name, sizeof(own) - 1);     /* 1.2: strcpy into 20 bytes */
    dot = strchr(own, '.');
    if (dot != nullptr)
        *dot = '\0';
    data = ShellRes_Load(own, ext, &size);
    if (data != nullptr) {
        gdf = Gdf_Parse(static_cast<const uint8_t *>(data), size);
        ShellRes_Release(own, ext2);
        ShellRes_Drop(own, ext3);
    }
    return gdf;
}

/* FUNCTION: HGSHELL 0x1005bafe */
void Gdf_Free(ShellGdf *gdf)
{
    if (gdf == nullptr)
        return;
    free(gdf->items);
    free(gdf->parts);
    free(gdf->extra);
    free(gdf);
}

/* FUNCTION: HGSHELL 0x1005c410: kind 0 -> 0, 1 -> 1, 3 -> 2, 4 -> 3, 2 -> 4, 5 .. 10 -> 5, else -1 */
int Gdf_PartClass(int type)
{
    int kind;

    if (type < 0 || type >= SHELL_PART_TYPES)    /* 1.2 read past the table */
        return -1;
    kind = g_shellPartTypes[type].kind;
    if (kind == 0)
        return 0;
    if (kind == 1)
        return 1;
    if (kind == 3)
        return 2;
    if (kind == 4)
        return 3;
    if (kind == 2)
        return 4;
    if (kind < 5 || kind > 10)
        return -1;
    return 5;
}

/* the level index's combat priority taken when higher (an index outside the table counts nothing, see the top) */
static void Raise(int *priority, int level)
{
    if (level >= 0 && level < SHELL_PRIORITY_LEVELS && *priority < g_shellPriorityLevels[level])
        *priority = g_shellPriorityLevels[level];
}

static void RaiseTo(int *priority, int set, int value)
{
    if (set && *priority < value)
        *priority = value;
}

/*
 * FUNCTION: HGSHELL 0x1005bb6d: the highest combat priority the gear's parts need: each part type's own, then the
 * levels its word gives for its class (0x1011a201 .. 0x1011b45a: fields of 4 bits, a bit, or the high / low half).
 */
int Gdf_CombatPriority(const ShellGdf *gdf)
{
    int priority = 0;
    int count = gdf->PartCount();

    for (int i = 0; i < count; i++) {
        int type = gdf->PartType(i);
        uint32_t word = gdf->PartWord(i);

        if (type >= 0 && type < SHELL_PART_TYPES && priority < g_shellPartPriority[type])
            priority = g_shellPartPriority[type];
        switch (Gdf_PartClass(type)) {
        case 0:
            Raise(&priority, (int)(word & 0xf) + 6);
            Raise(&priority, (int)((word >> 4) & 0xf) + 9);
            Raise(&priority, (int)((word >> 8) & 0xf) + 0xb);
            RaiseTo(&priority, (word >> 0xc) & 1, 8);
            break;
        case 1:
            Raise(&priority, (int32_t)word >> 0x10);
            break;
        case 2:
            Raise(&priority, (int)(word & 0xf) + 0xe);
            Raise(&priority, (int)((word >> 4) & 0xf) + 0xe);
            Raise(&priority, (int)((word >> 8) & 0xf) + 0xe);
            Raise(&priority, (int)((word >> 0xc) & 0xf) + 0x16);
            Raise(&priority, (int)((word >> 0x10) & 0xf) + 0x13);
            break;
        case 3:
            Raise(&priority, (int)(word & 0xf) + 0x18);
            Raise(&priority, (int)((word >> 4) & 0xf) + 0x18);
            Raise(&priority, (int)((word >> 8) & 0xf) + 0x18);
            Raise(&priority, (int)((word >> 0xc) & 0xf) + 0x1d);
            Raise(&priority, (int)((word >> 0x10) & 0xf) + 0x20);
            break;
        case 4:     /* 0x1011af7d .. 0x1011b02d: one bit each */
            RaiseTo(&priority, (word & 1) != 0, 0);
            RaiseTo(&priority, (word & 2) != 0, 0);
            RaiseTo(&priority, (word & 4) != 0, 5);
            RaiseTo(&priority, (word & 8) != 0, 2);
            RaiseTo(&priority, (word & 0x10) != 0, 3);
            RaiseTo(&priority, (word & 0x20) != 0, 4);
            RaiseTo(&priority, (word & 0x40) != 0, 7);
            RaiseTo(&priority, (word & 0x80) != 0, 0x10);
            RaiseTo(&priority, (word & 0x200) != 0, 9);
            RaiseTo(&priority, (word & 0x400) != 0, 0x11);
            RaiseTo(&priority, (word & 0x800) != 0, 0xd);
            break;
        case 5:
            Raise(&priority, (int)(word & 0xffff));
            break;
        default:
            break;
        }
    }
    return priority;
}

/* the first word of the rating level record `level` (0x101c383c); an index outside the 48 read gives 0 (1.2 read
 * past them) */
static int RatingLevel(int level)
{
    if (level < 0 || level >= SHELL_PRIORITY_LEVELS)
        return 0;
    return g_shellRatingLevels[level];
}

/* FUNCTION: HGSHELL 0x1011a14e: -3 when amount equals base, else -2 from three quarters of it, -1 from half, else
 * 0 (the ratio as a float, as 1.2 stored it) */
static int AmountRating(int32_t amount, int32_t base)
{
    float ratio = (float)((double)amount / (double)base);

    if (amount == base)
        return -3;
    if (ratio >= 0.75)
        return -2;
    if (ratio >= 0.5)
        return -1;
    return 0;
}

/* FUNCTION: HGSHELL 0x1011a36d: the type's rating, the levels of the word's three 4-bit fields (0x1011a201 +6,
 * 0x1011a20f +9, 0x1011a220 +0xb) and the amount against the type's base. A type outside the table counts 0 (1.2
 * read past it). */
int Gdf_BodyRating(int type, uint32_t word, int32_t amount)
{
    int32_t w = (int32_t)word;
    int rating = 0;
    int base = 0;

    if (type >= 0 && type < SHELL_PART_TYPES) {
        rating = g_shellPartRating[type];
        base = g_shellPartRatingBase[type];
    }
    return AmountRating(amount, base) + rating + RatingLevel((w & 0xf) + 6) + RatingLevel(((w >> 4) & 0xf) + 9) +
           RatingLevel(((w >> 8) & 0xf) + 0xb);
}

/* FUNCTION: HGSHELL 0x1011a68d: the level of the word's high half (0x1011a574), one more for a low half (0x1011a57f)
 * under 400, one less from 600, two from 750, three from 950 */
int Gdf_EngineRating(uint32_t word)
{
    int low = (int)(word & 0xffff);
    int rating = RatingLevel((int32_t)word >> 0x10);

    if (low < 400)
        rating++;
    else if (low > 599) {
        if (low < 0x2ee)
            rating--;
        else if (low < 0x3b6)
            rating -= 2;
        else
            rating -= 3;
    }
    return rating;
}

/* FUNCTION: HGSHELL 0x1011b1a5: the type's rating, 3 more with bit 0x200 (0x1011b007), 3 less with bit 0x400
 * (0x1011b01a); the other bit reads (0x1011af7d .. 0x1011b02d) are not used */
int Gdf_SystemRating(int type, uint32_t word)
{
    int rating = type >= 0 && type < SHELL_PART_TYPES ? g_shellPartRating[type] : 0;

    if ((word & 0x200) != 0)
        rating += 3;
    if ((word & 0x400) != 0)
        rating -= 3;
    return rating;
}

/* ---------------------------------------------------------------- the gear files written */

/*
 * FUNCTION: HGSHELL 0x1005b80c: a gear file written to path ("wb"; nothing when it cannot be opened): the 0x88-byte
 * head, its items (head +0x84 of them, 0x438 bytes each, the links +0x54 / +0x78 as item numbers), the 0x3c-byte
 * tail, its parts (tail +0x24 of them, 0x6c bytes each), then, when extraSize > 0, extraSize and the model data.
 * 1.2 wrote each item field by field and turned its two link pointers into item numbers ((link - items) / 0x438,
 * 0 for none); the port's items already hold the numbers (see the top), so each item goes out whole: the same bytes.
 */
void Gdf_Write(const char *path, const uint8_t *head, const uint8_t *items, const uint8_t *tail,
               const uint8_t *parts, int32_t extraSize, const uint8_t *extra)
{
    FILE *file = fopen(path, "wb");
    int32_t count;

    if (file == nullptr)
        return;
    fwrite(head, 0x88, 1, file);
    count = Get32(head + 0x84);
    for (int32_t i = 0; i < count; i++)
        fwrite(items + i * 0x438, 0x438, 1, file);
    fwrite(tail, 0x3c, 1, file);
    count = Get32(tail + 0x24);
    if (count > 0)
        fwrite(parts, 0x6c, (size_t)count, file);
    if (extraSize > 0) {
        fwrite(&extraSize, 4, 1, file);
        fwrite(extra, (size_t)extraSize, 1, file);
    }
    fclose(file);
}

/* FUNCTION: HGSHELL 0x1005b4b1: the bytes Gdf_Write writes, copied to out instead (the session's gear files);
 * *written their count */
void Gdf_WriteBuffer(const uint8_t *head, const uint8_t *items, const uint8_t *tail, const uint8_t *parts,
                     int32_t extraSize, const uint8_t *extra, uint8_t *out, int32_t *written)
{
    uint8_t *at = out;
    int32_t count;

    memcpy(at, head, 0x88);
    at += 0x88;
    count = Get32(head + 0x84);
    for (int32_t i = 0; i < count; i++) {
        memcpy(at, items + i * 0x438, 0x438);
        at += 0x438;
    }
    memcpy(at, tail, 0x3c);
    at += 0x3c;
    count = Get32(tail + 0x24);
    if (count > 0) {
        memcpy(at, parts, (size_t)count * 0x6c);
        at += count * 0x6c;
    }
    if (extraSize > 0) {
        memcpy(at, &extraSize, 4);
        at += 4;
        memcpy(at, extra, (size_t)extraSize);
        at += extraSize;
    }
    *written = (int32_t)(at - out);
}

/* ---------------------------------------------------------------- the part words */

/* FUNCTION: HGSHELL 0x1011a1b0: a body part's word: a - 6, b - 9 and c - 0xb in the first three nibbles, 0x1000 for
 * flag */
uint32_t Part_BodyWord(int a, int b, int c, int flag)
{
    uint32_t word = (uint32_t)(a - 6) | (uint32_t)((b - 9) * 0x10) | (uint32_t)((c - 0xb) * 0x100);

    if (flag != 0)
        word |= 0x1000;
    return word;
}

/* FUNCTION: HGSHELL 0x1011a55e: an engine's word: the level in the high half, the power in the low half */
uint32_t Part_EngineWord(int level, uint32_t power)
{
    return (uint32_t)level << 0x10 | (power & 0xffff);
}

/* FUNCTION: HGSHELL 0x1011a75b: a class 2 part's word: a .. c less 0xe, d less 0x16 and e less 0x13 in the first five
 * nibbles */
uint32_t Part_ClassWord2(int a, int b, int c, int d, int e)
{
    return (uint32_t)(a - 0xe) | (uint32_t)((b - 0xe) * 0x10) | (uint32_t)((c - 0xe) * 0x100) |
           (uint32_t)((d - 0x16) * 0x1000) | (uint32_t)((e - 0x13) * 0x10000);
}

/* FUNCTION: HGSHELL 0x1011aaca: a class 3 part's word: a .. c less 0x18, d less 0x1d and e less 0x20 in the first
 * five nibbles */
uint32_t Part_ClassWord3(int a, int b, int c, int d, int e)
{
    return (uint32_t)(a - 0x18) | (uint32_t)((b - 0x18) * 0x10) | (uint32_t)((c - 0x18) * 0x100) |
           (uint32_t)((d - 0x1d) * 0x1000) | (uint32_t)((e - 0x20) * 0x10000);
}

/* FUNCTION: HGSHELL 0x1011aec9: a system's word: one bit per argument set (bits 0 .. 7, then 9 .. 11; bit 8 is not
 * made here) */
uint32_t Part_SystemWord(int b0, int b1, int b2, int b3, int b4, int b5, int b6, int b7, int b9, int b10, int b11)
{
    uint32_t word = b0 != 0 ? 1 : 0;

    if (b1 != 0)
        word |= 2;
    if (b2 != 0)
        word |= 4;
    if (b3 != 0)
        word |= 8;
    if (b4 != 0)
        word |= 0x10;
    if (b5 != 0)
        word |= 0x20;
    if (b6 != 0)
        word |= 0x40;
    if (b7 != 0)
        word |= 0x80;
    if (b9 != 0)
        word |= 0x200;
    if (b10 != 0)
        word |= 0x400;
    if (b11 != 0)
        word |= 0x800;
    return word;
}

/* FUNCTION: HGSHELL 0x1011b444: a weapon's word: high in the high half, low's low half below it */
uint32_t Part_WeaponWord(uint32_t low, int high)
{
    return (uint32_t)high << 0x10 | (low & 0xffff);
}

/* FUNCTION: HGSHELL 0x10119e00: the word a new part of the type starts with, by its class (0x1005c410): body
 * (6, 10, 0xb, no flag), engine (level 0x2d, the type's power), class 2 (0xe, 0xe, 0xe, 0x16, 0x13), class 3 (0x18,
 * 0x18, 0x18, 0x1d, 0x20), system (bit 1 only), weapon (0x2f in the low half); 0 for a type of no class */
uint32_t Part_NewWord(int type)
{
    switch (Gdf_PartClass(type)) {
    case 0:
        return Part_BodyWord(6, 10, 0xb, 0);
    case 1:
        return Part_EngineWord(0x2d, (uint32_t)g_shellPartPower[type]);
    case 2:
        return Part_ClassWord2(0xe, 0xe, 0xe, 0x16, 0x13);
    case 3:
        return Part_ClassWord3(0x18, 0x18, 0x18, 0x1d, 0x20);
    case 4:
        return Part_SystemWord(0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    case 5:
        return Part_WeaponWord(0x2f, 0);
    default:
        return 0;
    }
}
