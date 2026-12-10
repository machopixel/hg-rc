/*
 * The gear models' data (gearmodel.h), ported from HGSHELL 1.2. Deviations:
 *   - a gear template's items keep their links (+0x54 the next sibling, +0x78 the first child) as item numbers, 0
 *     for none, as the port's gear files do (gear.cpp; 1.2 kept pointers and wrote them out as these numbers);
 *   - a template file is read in binary mode, its words at most 199 characters (1.2: text mode, a 200-byte buffer
 *     for any word), and the names copied into the 0x20-byte fields are cut to fit (1.2 copied them whole); its
 *     head and items start zeroed (1.2 left what was not set unset); a group with no items in it is skipped (1.2
 *     read through the null item); the template's tree is freed once its items are made (1.2 kept it, unused, to
 *     the process's end);
 *   - an ODF object keeps its attach points' pointer outside its 0x1a1-byte record (1.2 stored it at +0x131), and an
 *     ODF file too short for its counts gives no object (1.2 read past it); its name is cut to its 9 bytes.
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "gearmodel.h"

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

/* ---------------------------------------------------------------- the 3D library's tree node */

/* FUNCTION: HGSHELL 0x10035b70 */
ShellNode *Node_New(void *data)
{
    ShellNode *node = static_cast<ShellNode *>(malloc(sizeof(ShellNode)));

    node->data = data;
    node->parent = nullptr;
    node->last = nullptr;
    node->first = nullptr;
    node->next = nullptr;
    node->prev = nullptr;
    return node;
}

/* FUNCTION: HGSHELL 0x10035bc3 */
void Node_Unlink(ShellNode *node)
{
    if (node->parent == nullptr)
        return;
    if (node->next == nullptr)
        node->parent->last = node->prev;
    else
        node->next->prev = node->prev;
    if (node->prev == nullptr)
        node->parent->first = node->next;
    else
        node->prev->next = node->next;
    node->next = nullptr;
    node->prev = nullptr;
    node->parent = nullptr;
}

/* FUNCTION: HGSHELL 0x10035c5e */
void Node_Free(ShellNode *node)
{
    if (node == nullptr)
        return;
    Node_Free(node->first);
    Node_Free(node->next);
    if (node->data != nullptr)
        free(node->data);
    free(node);
}

/* FUNCTION: HGSHELL 0x10035c41 */
void Node_Delete(ShellNode *node)
{
    Node_Unlink(node);
    Node_Free(node);
}

/* FUNCTION: HGSHELL 0x10035d47: the whole sibling chain nodes is in, from its first, added after parent's last child;
 * its last node returned */
ShellNode *Node_AddChildren(ShellNode *parent, ShellNode *nodes)
{
    ShellNode *first = nodes;
    ShellNode *last = nodes;

    while (first->prev != nullptr)
        first = first->prev;
    while (last->next != nullptr)
        last = last->next;
    for (ShellNode *node = first; node != nullptr; node = node->next)
        node->parent = parent;
    first->prev = parent->last;
    parent->last = last;
    if (parent->first == nullptr)
        parent->first = first;
    else
        first->prev->next = first;
    return last;
}

/* FUNCTION: HGSHELL 0x10035f80 */
void Node_ClearData(ShellNode *node)
{
    if (node == nullptr)
        return;
    node->data = nullptr;
    Node_ClearData(node->first);
    Node_ClearData(node->next);
}

/* ---------------------------------------------------------------- the gear templates (*.VDF) */

/* 0x1020b358: the template words (0 .. 11) */
static const char *const g_vdfWords[12] = {
    "#VDF", "#VERSION", "#NAME", "user", "pre", "optional", "group", "AND", "OR", ";", "{", "}",
};

/* 0x10206a30: the item names (0x44-byte records: the name, then its number) */
static const char *const g_itemNames[0x42] = {
    "none", "torso", "hips", "head", "arm", "left_arm", "left_shoulder", "left_upper_arm", "left_lower_arm",
    "left_hand", "left_thumb", "left_upper_knuckle", "left_lower_knuckle", "right_arm", "right_shoulder",
    "right_upper_arm", "right_lower_arm", "right_hand", "right_thumb", "right_upper_knuckle", "right_lower_knuckle",
    "leg", "left_leg", "left_upper_leg", "left_lower_leg", "left_front_toe", "left_rear_toe", "right_leg",
    "right_upper_leg", "right_lower_leg", "right_front_toe", "right_rear_toe", "engine", "torso_weapon_left_upper",
    "torso_weapon_left_lower", "torso_weapon_right_upper", "torso_weapon_right_lower", "torso_weapon",
    "arm_weapon_left", "arm_weapon_right", "arm_weapon", "hand_weapon_left", "hand_weapon_right", "hand_weapon",
    "engine_weapon", "clip", "shell_eject", "sole", "left_sole", "right_sole", "pof", "pof_engine_weapon",
    "pof_arm_weapon_right", "pof_arm_weapon_left", "pof_hand_weapon_right", "pof_hand_weapon_left",
    "pof_torso_weapon_left_upper", "pof_torso_weapon_left_lower", "pof_torso_weapon_right_upper",
    "pof_torso_weapon_right_lower", "eye", "left_front_armor", "left_rear_armor", "right_front_armor",
    "right_rear_armor", "group",
};

int32_t ShellVdf::ItemCount() const { return Get32(head + 0x84); }
const char *ShellVdf::Name() const { return reinterpret_cast<const char *>(head + 4); }

/* the word's number among the template words, or 12 */
static int WordIndex(const char *word)
{
    int i;

    for (i = 0; i < 12; i++) {
        if (strcmp(g_vdfWords[i], word) == 0)
            break;
    }
    return i;
}

/* a word read (at most 199 characters; empty at the file's end) */
static void ReadWord(FILE *file, char *word)
{
    word[0] = '\0';
    if (fscanf(file, "%199s", word) != 1)
        word[0] = '\0';
}

/* a ';' stuck to a name: the name cut before it and the file put back to it */
static void UnreadSemicolon(FILE *file, char *word)
{
    char *semicolon = strstr(word, g_vdfWords[9]);

    if (semicolon != nullptr) {
        long at = ftell(file);

        fseek(file, at - (long)strlen(semicolon), SEEK_SET);
        *semicolon = '\0';
    }
}

static char *CopyWord(const char *word)
{
    char *copy = static_cast<char *>(malloc(strlen(word) + 1));

    strcpy(copy, word);
    return copy;
}

/* FUNCTION: HGSHELL 0x1005a978: the next word's number among the template words; -1 for a name, then copied to
 * *name when name is not null (a ';' stuck to it left for the next read); *name null for a template word */
static int Vdf_Word(FILE *file, char **name)
{
    char word[200];
    int index;

    ReadWord(file, word);
    index = WordIndex(word);
    if (index == 12) {
        index = -1;
        UnreadSemicolon(file, word);
        if (name != nullptr)
            *name = CopyWord(word);
    } else if (name != nullptr) {
        *name = nullptr;
    }
    return index;
}

/* FUNCTION: HGSHELL 0x1005aa9c: 1 when the next word is template word index (read), else 0 (the file put back) */
static int Vdf_Expect(FILE *file, int index)
{
    char word[200];
    long at = ftell(file);
    int same;

    ReadWord(file, word);
    same = strcmp(word, g_vdfWords[index]) == 0;
    if (!same)
        fseek(file, at, SEEK_SET);
    return same;
}

/* FUNCTION: HGSHELL 0x1005ad64: 1 and a copy of the next word in *name when it is a name (a ';' stuck to it left for
 * the next read); 0 and null when it is a template word (the file put back) */
static int Vdf_Name(FILE *file, char **name)
{
    char word[200];
    long at = ftell(file);

    ReadWord(file, word);
    if (WordIndex(word) == 12) {
        UnreadSemicolon(file, word);
        *name = CopyWord(word);
        return 1;
    }
    *name = nullptr;
    fseek(file, at, SEEK_SET);
    return 0;
}

/* the port's: a template tree freed with its names (1.2 kept it, see the top) */
static void FreeTree(ShellNode *node)
{
    if (node == nullptr)
        return;
    FreeTree(node->first);
    FreeTree(node->next);
    if (node->data != nullptr) {
        ShellVdfEntry *entry = static_cast<ShellVdfEntry *>(node->data);

        free(entry->name);
        free(entry->name2);
        free(entry);
    }
    free(node);
}

/*
 * FUNCTION: HGSHELL 0x1005ab24: one template line and what it holds: "user" / "pre" / "optional", then a name and
 * maybe a second name (an item, group -2), or "group" / "AND" / "OR", a name and maybe a second name; then ";" or
 * "{" with the lines inside up to "}" as the node's children. Null when the lines do not read so.
 */
static ShellNode *Vdf_ReadNode(FILE *file)
{
    ShellNode *node = nullptr;
    ShellNode *child;
    ShellVdfEntry *entry;
    char *name;
    char *name2;
    int kind;
    int group;
    int next;

    kind = Vdf_Word(file, nullptr);
    if (kind >= 3 && kind <= 5) {
        group = Vdf_Word(file, &name);
        if (group == -1) {
            if (name == nullptr || *name == '\0') {
                if (name != nullptr)
                    free(name);
            } else {
                Vdf_Name(file, &name2);
                entry = static_cast<ShellVdfEntry *>(malloc(sizeof(ShellVdfEntry)));
                entry->kind = kind;
                entry->group = -2;
                entry->name = name;
                entry->name2 = name2;
                node = Node_New(entry);
            }
        } else if (group >= 6 && group <= 8) {
            if (Vdf_Word(file, &name) == -1 && name != nullptr && *name != '\0') {
                Vdf_Name(file, &name2);
                entry = static_cast<ShellVdfEntry *>(malloc(sizeof(ShellVdfEntry)));
                entry->kind = kind;
                entry->group = group;
                entry->name = name;
                entry->name2 = name2;
                node = Node_New(entry);
            } else if (name != nullptr) {
                free(name);
            }
        }
    }
    if (node != nullptr) {
        next = Vdf_Word(file, nullptr);
        if (next != 9) {
            if (next == 10) {
                while ((child = Vdf_ReadNode(file)) != nullptr && Vdf_Expect(file, 11) == 0)
                    Node_AddChildren(node, child);
                if (child == nullptr) {
                    Node_Delete(node);
                    node = nullptr;
                } else {
                    Node_AddChildren(node, child);
                }
            } else {
                Node_Delete(node);
                node = nullptr;
            }
        }
    }
    return node;
}

/* FUNCTION: HGSHELL 0x1005aeb5: the items of the tree from node on (its children and the siblings after it): the
 * lines of group -2 */
static int Vdf_CountItems(const ShellNode *node)
{
    if (node == nullptr)
        return 0;
    if (static_cast<const ShellVdfEntry *>(node->data)->group == -2)
        return Vdf_CountItems(node->first) + 1 + Vdf_CountItems(node->next);
    return Vdf_CountItems(node->first) + Vdf_CountItems(node->next);
}

static int32_t ItemNumber(const uint8_t *items, const uint8_t *item)
{
    return item == nullptr ? 0 : (int32_t)((item - items) / 0x438);
}

/*
 * FUNCTION: HGSHELL 0x1005af22: the items of the tree from node on made in order (*count the next free one); the
 * first one made returned. An item: +0, +4 and +0x10 zero, +8 its name's number, +0xc 1 for "pre", +0x14 its name,
 * the six names at +0x7c empty, +0x78 its first child, +0x54 the next sibling. A group's items take its place among
 * its siblings (the last one's +0x54 the group's next sibling).
 */
static uint8_t *Vdf_MakeItems(const ShellNode *node, uint8_t *items, int *count)
{
    const ShellVdfEntry *entry;
    uint8_t *item;
    uint8_t *last;

    if (node == nullptr)
        return nullptr;
    entry = static_cast<const ShellVdfEntry *>(node->data);
    if (entry->group == -2) {
        item = items + *count * 0x438;
        Put32(item + 0, 0);
        Put32(item + 4, 0);
        Put32(item + 0xc, entry->kind == 4 ? 1 : 0);
        Put32(item + 0x10, 0);
        strncpy(reinterpret_cast<char *>(item + 0x14), entry->name, 0x1f);   /* 1.2: strcpy */
        Put32(item + 8, Vdf_ItemIndex(entry->name));
        for (int i = 0; i < 6; i++)
            item[0x7c + i * 0x20] = 0;
        *count += 1;
        Put32(item + 0x78, ItemNumber(items, Vdf_MakeItems(node->first, items, count)));
        Put32(item + 0x54, ItemNumber(items, Vdf_MakeItems(node->next, items, count)));
        return item;
    }
    item = Vdf_MakeItems(node->first, items, count);
    if (item == nullptr)                /* 1.2 read through the null item (see the top) */
        return Vdf_MakeItems(node->next, items, count);
    last = item;
    while (Get32(last + 0x54) != 0)
        last = items + Get32(last + 0x54) * 0x438;
    Put32(last + 0x54, ItemNumber(items, Vdf_MakeItems(node->next, items, count)));
    return item;
}

/*
 * FUNCTION: HGSHELL 0x1005a7b8: the gear template of the file: "#VDF", "#VERSION" and its number, "#NAME" and the
 * name, then its tree of lines, made into a gear file's head (the version, the name, three empty names, the item
 * count) and its items. Null when the file is not there or does not read so.
 */
ShellVdf *Vdf_Load(const char *path)
{
    FILE *file = fopen(path, "rb");     /* 1.2: "r" (see the top) */
    ShellVdf *vdf = nullptr;
    ShellNode *root;
    char *version = nullptr;
    char *name = nullptr;
    int count;

    if (file == nullptr)
        return nullptr;
    if (Vdf_Expect(file, 0) != 0 && Vdf_Expect(file, 1) != 0 && Vdf_Word(file, &version) == -1) {
        if (Vdf_Expect(file, 2) == 0 || Vdf_Word(file, &name) != -1) {
            free(version);
        } else {
            root = Vdf_ReadNode(file);
            if (root != nullptr) {
                vdf = static_cast<ShellVdf *>(calloc(1, sizeof(ShellVdf)));
                Put32(vdf->head, atoi(version));
                strncpy(reinterpret_cast<char *>(vdf->head + 4), name, 0x1f);   /* 1.2: strcpy */
                /* +0x24, +0x44, +0x64: empty names */
                Put32(vdf->head + 0x84, Vdf_CountItems(root));
                vdf->items = static_cast<uint8_t *>(calloc((size_t)vdf->ItemCount() + 1, 0x438));
                count = 0;
                Vdf_MakeItems(root, vdf->items, &count);
                FreeTree(root);
            }
            free(version);
            free(name);
        }
    }
    fclose(file);
    return vdf;
}

/* FUNCTION: HGSHELL 0x1005c3c6 */
int Vdf_ItemIndex(const char *name)
{
    for (int i = 0; i < 0x42; i++) {
        if (strcmp(g_itemNames[i], name) == 0)
            return i;
    }
    return -1;
}

/* ---------------------------------------------------------------- the parts' object files (ODF) */

int32_t ShellOdf::ItemType() const { return Get32(rec + 0xd); }
int32_t ShellOdf::AttachCount() const { return Get32(rec + 0x12d); }

/*
 * FUNCTION: HGSHELL 0x1005c21d: an object from an ODF file's bytes: its first 300 bytes at +9 (their word +0x124,
 * the object's +0x12d, the attach point count), the attach points (0x48 bytes each) after them, then the 0x6c-byte
 * part record at +0x135. The name (+0) is the caller's to set.
 */
ShellOdf *Odf_Parse(const uint8_t *data, uint32_t size)
{
    ShellOdf *odf;
    int32_t count;
    uint32_t at = 300;

    if (size < 300)
        return nullptr;
    count = Get32(data + 0x124);
    if (count < 0 || (uint32_t)count > (size - 300) / 0x48 || size - 300 - (uint32_t)count * 0x48 < 0x6c)
        return nullptr;
    odf = static_cast<ShellOdf *>(calloc(1, sizeof(ShellOdf)));
    memcpy(odf->rec + 9, data, 300);
    if (count == 0) {
        odf->attach = nullptr;
    } else {
        odf->attach = static_cast<uint8_t *>(malloc((size_t)count * 0x48));
        memcpy(odf->attach, data + 300, (size_t)count * 0x48);
        at = 300 + (uint32_t)count * 0x48;
    }
    memcpy(odf->rec + 0x135, data + at, 0x6c);
    return odf;
}

/* FUNCTION: HGSHELL 0x1005c32f: Odf_Parse, with *size then the object's size in 1.2 (0x1a1 and the attach points),
 * 0 without one */
ShellOdf *Odf_Read(const uint8_t *data, uint32_t *size)
{
    ShellOdf *odf = Odf_Parse(data, *size);

    *size = odf == nullptr ? 0 : (uint32_t)(odf->AttachCount() * 0x48 + 0x1a1);
    return odf;
}

/* the port's: an object freed (1.2 kept its objects to the process's end) */
void Odf_Free(ShellOdf *odf)
{
    if (odf == nullptr)
        return;
    free(odf->attach);
    free(odf);
}

/* ---------------------------------------------------------------- the part records */

static void MakePart(uint8_t *rec, int code, int type, uint32_t word, int amount, int a, int b)
{
    Put32(rec + 0, code);
    Put32(rec + 4, type);
    Put32(rec + 8, amount);
    Put32(rec + 0xc, (int32_t)word);
    Put32(rec + 0x64, a);
    Put32(rec + 0x68, b);
}

/* FUNCTION: HGSHELL 0x100bf46a */
void Part_MakeChassis(uint8_t *rec, int type, uint32_t word, int amount, int a, int b)
{
    MakePart(rec, 2, type, word, amount, a, b);
}

/* FUNCTION: HGSHELL 0x100bf4ad */
void Part_MakeLeftArm(uint8_t *rec, int type, uint32_t word, int amount, int a, int b)
{
    MakePart(rec, 4, type, word, amount, a, b);
}

/* FUNCTION: HGSHELL 0x100bf4f0 */
void Part_MakeRightArm(uint8_t *rec, int type, uint32_t word, int amount, int a, int b)
{
    MakePart(rec, 3, type, word, amount, a, b);
}

/* FUNCTION: HGSHELL 0x100bf533 */
void Part_MakeLeftLeg(uint8_t *rec, int type, uint32_t word, int amount, int a, int b)
{
    MakePart(rec, 6, type, word, amount, a, b);
}

/* FUNCTION: HGSHELL 0x100bf576 */
void Part_MakeRightLeg(uint8_t *rec, int type, uint32_t word, int amount, int a, int b)
{
    MakePart(rec, 5, type, word, amount, a, b);
}

/* FUNCTION: HGSHELL 0x100bf5b9 */
void Part_MakeKind2(uint8_t *rec, int type, uint32_t word, int amount, int a, int b)
{
    MakePart(rec, 1, type, word, amount, a, b);
}

/* FUNCTION: HGSHELL 0x100bf5fc */
void Part_MakeEngine(uint8_t *rec, int type, uint32_t word, int amount, int a, int b)
{
    MakePart(rec, 7, type, word, amount, a, b);
}

/* FUNCTION: HGSHELL 0x100bf63f */
void Part_MakeWeapon(uint8_t *rec, int type, uint32_t word, int amount, int code, int a, int b)
{
    MakePart(rec, code, type, word, amount, a, b);
}

/* FUNCTION: HGSHELL 0x100c01c9 */
void Gdf_ClearItem(uint8_t *items, uint8_t *item)
{
    int32_t link;

    if (item == nullptr)
        return;
    Put32(item + 0x10, 0);
    memset(item + 0x14, 0, 0x20);
    memset(item + 0x7c, 0, 0xc0);
    memset(item + 0x13c, 0, 0x2c);
    memset(item + 0x168, 0, 0x2d0);
    link = Get32(item + 0x54);
    Gdf_ClearItem(items, link == 0 ? nullptr : items + link * 0x438);
    link = Get32(item + 0x78);
    Gdf_ClearItem(items, link == 0 ? nullptr : items + link * 0x438);
}
