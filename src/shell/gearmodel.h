/*
 * The gear models' data (HGSHELL 1.2), the part of the shell's 3D gear screens that does not draw: the 3D library's
 * node tree (0x10035b70 .. 0x10035f80, the VDF and ODF trees are built of it), the gear templates (*.VDF:
 * 0x1005a7b8, GEAR.VDF / NAGA.VDF / MAMMOTH.VDF), the parts' object files (ODF resources: 0x1005c21d), the part
 * records a gear model writes into a gear file (0x100bf46a .. 0x100bf63f) and the clearing of a gear file's items
 * (0x100c01c9). The 3D library itself is src/sim's (engine.h; the gear models: model3d.h).
 */
#ifndef HG_SHELL_GEARMODEL_H
#define HG_SHELL_GEARMODEL_H

#include <cstdint>

/* ---- the 3D library's tree node (0x18 bytes; the same code as the sim's library) ---- */

struct ShellNode {
    void *data;          /* +0x00: malloc'd, freed with the node */
    ShellNode *prev;     /* +0x04 */
    ShellNode *next;     /* +0x08 */
    ShellNode *first;    /* +0x0c: the first child */
    ShellNode *last;     /* +0x10: the last child */
    ShellNode *parent;   /* +0x14 */
};

ShellNode *Node_New(void *data);                           // 0x10035b70: a node of no tree
void Node_Unlink(ShellNode *node);                         // 0x10035bc3: taken out of its parent's children
void Node_Free(ShellNode *node);                           // 0x10035c5e: the node, its children, the siblings after it
void Node_Delete(ShellNode *node);                         // 0x10035c41: unlinked, then freed
ShellNode *Node_AddChildren(ShellNode *parent, ShellNode *nodes); // 0x10035d47: nodes' sibling chain added last
void Node_ClearData(ShellNode *node);                      // 0x10035f80: the data of node, its children and the
                                                           // siblings after it cleared (not freed)

/* ---- the gear templates (*.VDF) ---- */

/* a VDF line's data (the node data 0x1005ab24 makes, 0x10 bytes) */
struct ShellVdfEntry {
    int32_t kind;        /* +0x00: the keyword: 3 user, 4 pre, 5 optional */
    int32_t group;       /* +0x04: -2 for an item, else the keyword 6 group, 7 AND, 8 OR */
    char *name;          /* +0x08: the item's name */
    char *name2;         /* +0x0c: the name after it, or null */
};

/* a gear template (0x8c bytes in 1.2): its first 0x88 bytes are a gear file's head */
struct ShellVdf {
    uint8_t head[0x88];  /* +0x00: the version, the template's name (+4), three empty names, +0x84 the item count */
    uint8_t *items;      /* +0x88: the items, 0x438 bytes each, as in a gear file (the links are item numbers) */

    int32_t ItemCount() const;           /* +0x84 */
    const char *Name() const;            /* +0x04 */
};

ShellVdf *Vdf_Load(const char *path);                      // 0x1005a7b8: null when it is not a template
int Vdf_ItemIndex(const char *name);                       // 0x1005c3c6: the item name's number (0 .. 0x41), else -1

/* ---- the parts' object files (ODF resources) ---- */

/* a part's object (0x1a1 bytes in 1.2, then its attach points) */
struct ShellOdf {
    uint8_t rec[0x1a1];  /* +0x000: the name (9 bytes), the file's first 300 bytes (+9: +0xd the item type, +0x15 six
                            0x20-byte names, +0xd5 0x2c bytes, +0x12d the attach point count), its part record
                            (+0x135, 0x6c bytes) */
    uint8_t *attach;     /* 1.2's +0x131: the attach points, 0x48 bytes each (kept outside the record, see the .cpp) */

    int32_t ItemType() const;            /* +0x0d */
    int32_t AttachCount() const;         /* +0x12d */
};

ShellOdf *Odf_Parse(const uint8_t *data, uint32_t size);  // 0x1005c21d: null when the file is too short (the port's)
ShellOdf *Odf_Read(const uint8_t *data, uint32_t *size);  // 0x1005c32f: *size in: the file's, out: the object's
void Odf_Free(ShellOdf *odf);                              // the port's (1.2 kept its objects to the process's end)

/* ---- the part records (0x6c bytes) a gear model writes ---- */

/* each sets +0 its record code, +4 the type, +8 the amount, +0xc the word, +0x64 a and +0x68 b (1.2 passed the
   view's two colour bytes +0x31 and +0x30); the part type's kind (gear_tables.cpp) chooses the maker
   (0x100bf681): kind 0 chassis, 1 engine, 2 code 1, 3 the arms and 4 the legs (left on items 6 / 0x17), 5 .. 10 the
   weapons with their own code */
void Part_MakeChassis(uint8_t *rec, int type, uint32_t word, int amount, int a, int b);  // 0x100bf46a: code 2, kind 0
void Part_MakeLeftArm(uint8_t *rec, int type, uint32_t word, int amount, int a, int b);  // 0x100bf4ad: code 4, kind 3
void Part_MakeRightArm(uint8_t *rec, int type, uint32_t word, int amount, int a, int b); // 0x100bf4f0: code 3, kind 3
void Part_MakeLeftLeg(uint8_t *rec, int type, uint32_t word, int amount, int a, int b);  // 0x100bf533: code 6, kind 4
void Part_MakeRightLeg(uint8_t *rec, int type, uint32_t word, int amount, int a, int b); // 0x100bf576: code 5, kind 4
void Part_MakeKind2(uint8_t *rec, int type, uint32_t word, int amount, int a, int b);    // 0x100bf5b9: code 1, kind 2
void Part_MakeEngine(uint8_t *rec, int type, uint32_t word, int amount, int a, int b);   // 0x100bf5fc: code 7, kind 1
void Part_MakeWeapon(uint8_t *rec, int type, uint32_t word, int amount, int code, int a, int b); // 0x100bf63f

/* 0x100c01c9: the item's model fields cleared (+0x10, its name +0x14, the six names +0x7c, +0x13c, the attach
   points +0x168), then those of its siblings after it and its children (items: the gear file's items, whose links
   are item numbers) */
void Gdf_ClearItem(uint8_t *items, uint8_t *item);

#endif
