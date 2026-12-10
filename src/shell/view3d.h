/*
 * The shell's 3D view item (HGSHELL 1.2 0x100be960, method table 0x101aa920, 0xae bytes): a gear's model tree (the
 * parts of a gear file's model data, each a gear model, model3d.h, hung on its parent's attach points) drawn in its
 * rectangle over its background through the 3D engine (engine.h), turned, and written back as a gear file's items,
 * parts and model data. The squad briefing's gear view (screens_squad.h) and the gear model item Launch writes
 * USERGEAR.GDF with (0x100c6faf) are made on it; the gear editor's view (0x100a6bb5) too: there a part is picked
 * with the pointer (slot 0x1c), a part dragged from the editor's parts list is offered the attach point nearest the
 * pointer (slot 0x2c) and hung there when dropped (slot 0x34), the picked part is dropped (slot 0x44) and the model
 * is saved as the player's gear file (slot 0x48).
 */
#ifndef HG_SHELL_VIEW3D_H
#define HG_SHELL_VIEW3D_H

#include <cstdint>

#include "framework.h"

class HGApp;
class HgString;
class ShellDisplay;
class ShellGearModel;
struct HgNode;
struct ShellGdf;
struct ShellNode;
struct ShellVdf;

/* a part's record (0x12 bytes, as in a gear file's model data) */
struct ShellPartRec {
    /* +0x00 int16: the part type << 1, bit 0 set for a twin's first; +0x02 int16: its parent's number in the tree
       (0x100c025b); +0x04: 1.2's pointer to the parent tree node (see parent; written 0); +0x08: the attach points
       (4 bytes); +0x0c int16: the part's amount; +0x0e: its word */
    uint8_t bytes[0x12];
    ShellNode *parent;      /* 1.2's +0x04 */
};

/* a node of the model tree (0x26 bytes in 1.2): one per attach point a part takes */
struct ShellPartNode {
    ShellGearModel *model;  /* +0x00: the part's model hung there */
    ShellNode *parent;      /* +0x04: the parent part's tree node */
    ShellPartNode *ring;    /* +0x08: the part's other nodes (a ring) */
    int32_t attach;         /* +0x0c: the parent's attach point */
    int32_t itemType;       /* +0x10: the item type the model is for there */
    ShellPartRec *rec;      /* +0x14: the part's record */
    int32_t written;        /* +0x18: written to the model data (0x100c03b9) */
    int32_t type;           /* +0x1c: the part type */
    int16_t amount;         /* +0x20 */
    uint32_t word;          /* +0x22 */
};

/* a part dragged over the view (slot 0x2c's query; the parts list's, 0x100b34b0 / 0x100b3673) */
struct ShellPartQuery {
    ShellGearModel *model;  /* +0x00: the part type's model (a twin's pair for a twin part) */
    int8_t attach[4];       /* +0x04: set to the attach points found */
    int32_t x;              /* +0x08: the pointer */
    int32_t y;              /* +0x0c */
    int32_t type;           /* +0x10: the part type */
};

/* slot 0x2c's answer */
struct ShellPartAnswer {
    ShellNode *parent;      /* +0x00: the tree node of the part it hangs on, null for a chassis */
    int first;              /* +0x04: a twin part: 1 when its first one fits there, 0 for its second one */
};

/* what a part is made from (0x100bec8a's argument) */
struct ShellPartSpec {
    ShellGearModel *model;  /* +0x00: the part type's model */
    ShellNode *parent;      /* +0x04: the parent part's tree node, null for the chassis */
    int8_t attach[4];       /* +0x08: the parent's attach points it takes */
    int32_t type;           /* +0x0c */
};

class ShellView3D : public ShellItem {
public:
    ShellView3D();                                           // 0x100be960
    ~ShellView3D() override;                                 // 0x100beb77 (deleting form 0x100c6f00)
    void Leave() override;                                   // slot 0x08, 0x100bec6c
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x100c0cb2
    void Draw() override;                                    // slot 0x20, 0x100c5013
    int Slot2c(int kind, void *query, void *answer) override; // slot 0x2c, 0x100c515d: where a dragged part goes
    void Slot30(int a, int b, int c) override;               // slot 0x30, 0x100c5c14: nothing
    void Slot34(void *point, int kind, void *spec) override; // slot 0x34, 0x100c5c21: a dragged part dropped
    virtual void DropPicked();                               // slot 0x44, 0x100bf2c0
    virtual void WriteModel(const HgString *name, const HgString *path); // slot 0x48, 0x100c04e5
    virtual void Load(const HgString *file);                 // slot 0x4c, 0x100c0bf3
    virtual void Unload();                                   // slot 0x50, 0x100c0c6a

    void Turn(int a, float b, int c);                        // 0x100bf3e0

protected:
    ShellPartNode *AddPart(ShellPartSpec *spec);             // 0x100bec8a
    void FreeParts(ShellNode *node);                         // 0x100bf0a6
    void DropAt(ShellNode *parent, int attach);              // 0x100bf1dd
    void MakeParts(ShellNode *node, uint8_t *items, uint8_t *item, uint8_t *parts, int *count); // 0x100bf681
    void MakeItems(const ShellPartNode *part, ShellNode *odf, uint8_t *items, uint8_t *item);    // 0x100bfa60
    void WriteModelData(uint8_t *out);                       // 0x100c025b
    uint8_t *ModelData(int32_t *size);                       // 0x100c0471
    void BuildModel(const ShellGdf *gdf);                    // 0x100c0a61
    void DrawPickedPart();                                   // 0x100c1205
    void PrepareCamera();                                    // 0x100c4588
    void DrawModel();                                        // 0x100c4a40
    void LogDraw(HgNode *root);                              // the port's: the 3D diagnostics (diag3d.h)

    ShellList *m_parts;          // +0x1c: the tree nodes' data (ShellPartNode)
    ShellList m_records;         // +0x20: the parts' records (ShellPartRec)
    uint8_t m_dataHead[2];       // +0x30: the model data's first two bytes (the part records' two colour bytes)
    uint8_t m_tail[0x3c];        // +0x32: a gear file's tail (the gear model item's)
    ShellVdf *m_vdf;             // +0x6e: the chassis' gear template (its head and items)
    int m_background;            // +0x72
    HGApp *m_app;                // +0x76
    ShellDisplay *m_display;     // +0x7a
    ShellNode *m_root;           // +0x7e: the model tree
    void *m_camera;              // +0x82: the library's camera
    void *m_screenRect;          // +0x86: its drawing surface record
    void *m_options;             // +0x8a: its render options
    void *m_screenSizes;         // +0x8e: its screen sizes
    ShellPartNode *m_picked;     // +0x92: the picked part, or the part a dragged one would hang on (none in the
                                 //        squad briefing)
    void *m_pickedNode;          // +0x96: that attach point's scene node (a dragged part's)
    int m_picked9a;              // +0x9a: 1 when the part was picked with the pointer (not by a dragged part)
    int m_dragging;              // +0x9e: something is dragged over the view
    uint32_t m_place[3];         // +0xa2 .. +0xaa: the chassis' place (float words)
};

/*
 * The gear model item (0x100c6faf, method table 0x101aaa00, 0xae bytes): a 3D view without a rectangle, background
 * or camera that loads a gear file into its model tree (slot 0x4c, the base's) and writes it back as a gear file
 * (slot 0x58): Launch writes the pilot's gear as USERGEAR.GDF with it.
 */
class ShellGearModelItem : public ShellView3D {
public:
    explicit ShellGearModelItem(HGApp *app);                 // 0x100c6faf
    void Draw() override {}                                  // slot 0x20, 0x100c712a: nothing
    int HitTest(int x, int y) override;                      // slot 0x38, 0x100c7135
    /* slot 0x54 (0x100c777d, a packed gear file) is not ported: Launch and the network screens do not call it */
    virtual void WriteGear(const HgString *path, uint32_t skills, int side); // slot 0x58, 0x100c72ba
    void LoadData(int32_t size, const uint8_t *data);        // 0x100c7161: a session's gear record's model data
};

#endif
