/*
 * The gear models (HGSHELL 1.2's gear model class 0x1011b5fd .. 0x1011e206, 0x44 bytes): a part type's model made
 * from a tree of ODF part objects (gearmodel.h) as scene nodes of the 3D library carrying the parts' WTB models (a
 * template, made once per part type by HGApp's model loaders, hgapp_models.cpp), and the copies of a template the
 * 3D views hang on one another (view3d.h). The library is the shell's own copy (lib3d.h).
 */
#ifndef HG_SHELL_MODEL3D_H
#define HG_SHELL_MODEL3D_H

#include <cstdint>

#include "gear.h"
#include "gearmodel.h"

class HgString;
class ShellList;
struct HgNode;

/* the part types' models (the part type table 0x101aff98: +0x70 the model's base name, +0x7a .. +0x82 its place) */
struct ShellPartModel {
    char name[10];          /* +0x70 */
    float x, y, z;          /* +0x7a, +0x7e, +0x82 */
};
extern const ShellPartModel g_shellPartModels[SHELL_PART_TYPES];   // 0x101aff98 + 0x70

/* an attach point of a model (0x11 bytes in 1.2) */
struct ShellAttach {
    int8_t node;            /* +0x00: the node it hangs from, -1 for none */
    float x, y, z;          /* +0x01, +0x05, +0x09: where on it */
    ShellList *types;       /* +0x0d: the item types (int32_t each) that fit it */
};

class ShellGearModel {
public:
    ShellGearModel(ShellNode *tree, ShellVdf *vdf, int kind);                    // 0x1011c6c3: a template
    ShellGearModel(ShellGearModel *a, ShellGearModel *b);                        // 0x1011cb18: a twin's two
    ShellGearModel(ShellGearModel *model, ShellGearModel *parent, int attach);   // 0x1011b5fd: a copy, hung on
    ShellGearModel(ShellGearModel *model, int group, ShellGearModel *parent, int attach); // 0x1011bbc7: one group
    ~ShellGearModel();                                                           // 0x1011cbc5

    HgNode *Root();                                 // 0x1011ce6b: the first node without a parent
    void Turn(uint32_t a, uint32_t b, uint32_t c);  // 0x1011d6eb: the root turned (Node_Rotate; float words)
    void SetPlace(uint32_t x, uint32_t y, uint32_t z); // 0x1011d7ff: the root's place (float words)
    void MakeNodes();                               // 0x1011d887: the scene nodes and their models made
    void DrawPicked();                              // 0x1011d362: each shown model drawn alone (the picked part)
    HgNode *AttachNode(int8_t attach);              // 0x1011cedd: the scene node attach point hangs from
    HgNode *AttachPlace(int8_t attach, float *x, float *y, float *z); // 0x1011cf37: the same and where on it
    int FitsOn(ShellGearModel *model, int8_t *attach);              // 0x1011d0d2: model's attach points on this
    void FitsTwinOn(ShellGearModel *model, int *a, int *b, int8_t *attachA, int8_t *attachB); // 0x1011d2c7
    int IsChassis() const;                          // 0x1011d33e: a template's own model with a gear template
    int NodeCount();                                // 0x1011dd30
    HgNode *NodeAt(int index);                      // 0x1011dcfe
    int32_t PartKind();                             // 0x1011ddcc: the part type's kind
    int TypeCount();                                // 0x1011dd57
    int32_t Type(int index);                        // 0x1011ddf3
    ShellNode *Tree();                              // 0x1011dda5
    ShellGearModel *A() const { return m_a; }       // 0x1011de26
    ShellGearModel *B() const { return m_b; }       // 0x1011de37
    int IsTwin() const;                             // 0x1011de48
    ShellVdf *Vdf() const { return m_vdf; }         // 0x1011de7a
    int32_t Kind() const { return m_kind; }
    HgNode *Node(int index) const { return m_nodes[index]; }
    const ShellAttach *Attach(int index) const { return &m_attach[index]; }

private:
    void ReadTree(ShellNode *node, const uint8_t *attach, int parent, int *count, int8_t *attachCount); // 0x1011c3a9
    HgNode *SetAttach(int index, int node, float x, float y, float z);  // 0x1011cfdf
    void AddAttachType(int index, int32_t type);                        // 0x1011d079
    void MakeNodesAt(HgNode *parent);                                   // 0x1011d8bd
    void FreeNodes();                                                   // 0x1011dc3c

    HgNode **m_nodes;       // +0x00: the scene nodes
    HgString **m_names;     // +0x04: the models' names (templates only)
    int32_t *m_types;       // +0x08: the item types it is for
    ShellNode *m_tree;      // +0x0c: the ODF tree (the template's)
    ShellVdf *m_vdf;        // +0x10: the gear template, for a chassis
    ShellGearModel *m_a;    // +0x14: a twin's two
    ShellGearModel *m_b;    // +0x18
    ShellAttach *m_attach;  // +0x1c
    int32_t *m_parents;     // +0x20: each node's parent node, -1 for none
    int32_t m_kind;         // +0x24: the part type's kind
    float *m_x;             // +0x28: each node's place on its parent
    float *m_y;             // +0x2c
    float *m_z;             // +0x30
    int32_t m_count;        // +0x34: nodes
    int32_t m_attachCount;  // +0x38
    int32_t m_typeCount;    // +0x3c
    int32_t m_objectCount;  // +0x40: the ODF objects
};

#endif
