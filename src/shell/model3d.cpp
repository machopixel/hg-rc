/*
 * The gear models (model3d.h), ported from 1.2 hgshell.dll. The 3D library is the shell's own copy (lib3d.h).
 * Deviation: a model whose WTB resource is missing is skipped (1.2 marked
 * the hidden ones through the null model).
 */
#include <cstdlib>
#include <cstring>

#include "framework.h"
#include "hgstring.h"
#include "lib3d.h"
#include "model3d.h"
#include "rescache.h"
#include "text.h"

static float GetFloat(const uint8_t *p)
{
    float value;

    memcpy(&value, p, 4);
    return value;
}

static int32_t GetInt(const uint8_t *p)
{
    int32_t value;

    memcpy(&value, p, 4);
    return value;
}

using Lib3d::ModelObject;
using Lib3d::Model_SetOwner;
using Lib3d::Node_New;
using Lib3d::Node_SetLocalPosition;
using Lib3d::Node_SetObject;
using Lib3d::Node_SetRotation;

static uint32_t Bits(float value)
{
    uint32_t bits;

    memcpy(&bits, &value, 4);
    return bits;
}

/* ---------------------------------------------------------------- counting an ODF tree */

/* FUNCTION: HGSHELL 0x1011ca16: the nodes the tree makes from node on (its children and the siblings after it): an
 * object or a group with children is one, an empty leaf (an attach point) none */
static int CountNodes(const ShellNode *node)
{
    if (node == nullptr)
        return 0;
    if (node->data == nullptr && node->first == nullptr)
        return CountNodes(node->next);
    return CountNodes(node->first) + 1 + CountNodes(node->next);
}

/* FUNCTION: HGSHELL 0x1011c9be: the attach points (empty leaves) from node on */
static int CountAttach(const ShellNode *node)
{
    if (node == nullptr)
        return 0;
    if (node->data == nullptr && node->first == nullptr)
        return CountAttach(node->next) + 1;
    return CountAttach(node->first) + CountAttach(node->next);
}

/* FUNCTION: HGSHELL 0x1011ca6d: the item types the tree is for: one for an object at its top, else one per child of
 * the top group */
static int CountTypes(const ShellNode *node)
{
    int count = 0;

    if (node->data != nullptr)
        return 1;
    for (const ShellNode *child = node->first; child != nullptr; child = child->next)
        count++;
    return count;
}

/* FUNCTION: HGSHELL 0x1011cab7: the objects from node on */
static int CountObjects(const ShellNode *node)
{
    if (node == nullptr)
        return 0;
    if (node->data == nullptr)
        return CountObjects(node->first) + CountObjects(node->next);
    return CountObjects(node->first) + 1 + CountObjects(node->next);
}

/* FUNCTION: HGSHELL 0x1011ce06: the tree's objects freed from node on (the node data cleared) */
static void FreeTree(ShellNode *node)
{
    if (node == nullptr)
        return;
    if (node->data != nullptr) {
        Odf_Free(static_cast<ShellOdf *>(node->data));
        node->data = nullptr;
    }
    FreeTree(node->first);
    FreeTree(node->next);
}

/* ---------------------------------------------------------------- the gear model */

/*
 * FUNCTION: HGSHELL 0x1011c6c3: a template from an ODF tree: the counts (nodes, attach points, item types, objects),
 * the vdf (a chassis' gear template) and the tree kept, the arrays made, the item types (the top object's, or each
 * top child's), no scene nodes yet, the attach points empty (-1), then the nodes read from the tree (0x1011c3a9).
 */
ShellGearModel::ShellGearModel(ShellNode *tree, ShellVdf *vdf, int kind)
{
    int count = 0;
    int8_t attachCount = 0;

    m_count = CountNodes(tree);
    m_attachCount = CountAttach(tree);
    m_typeCount = CountTypes(tree);
    m_objectCount = CountObjects(tree);
    m_vdf = vdf;
    m_tree = tree;
    m_a = nullptr;
    m_b = nullptr;
    m_nodes = new HgNode *[m_count];
    m_names = new HgString *[m_count];
    m_parents = new int32_t[m_count];
    m_x = new float[m_count];
    m_y = new float[m_count];
    m_z = new float[m_count];
    m_types = new int32_t[m_typeCount];
    if (m_typeCount == 1 && tree->data != nullptr) {     /* the port's: a group of one child as below (1.2 read
                                                            through its null object) */
        m_types[0] = static_cast<ShellOdf *>(tree->data)->ItemType();
    } else {
        int i = 0;

        for (ShellNode *child = tree->first; child != nullptr; child = child->next) {
            const ShellOdf *odf = static_cast<const ShellOdf *>(child->data);

            m_types[i++] = odf != nullptr ? odf->ItemType() : 0;    /* the port's: 1.2 read a missing object */
        }
    }
    for (int i = 0; i < m_count; i++)
        m_nodes[i] = nullptr;
    if (m_attachCount == 0) {
        m_attach = nullptr;
    } else {
        m_attach = new ShellAttach[m_attachCount];
        for (int i = 0; i < m_attachCount; i++) {
            m_attach[i].node = -1;
            m_attach[i].types = new ShellList();
            m_attach[i].x = 0.0f;
            m_attach[i].y = 0.0f;
            m_attach[i].z = 0.0f;
        }
    }
    m_kind = kind;
    ReadTree(tree, nullptr, -1, &count, &attachCount);
}

/* FUNCTION: HGSHELL 0x1011cb18: a twin weapon's model: its two templates, nothing of its own */
ShellGearModel::ShellGearModel(ShellGearModel *a, ShellGearModel *b)
    : m_nodes(nullptr), m_names(nullptr), m_types(nullptr), m_tree(nullptr), m_vdf(nullptr), m_a(a), m_b(b),
      m_attach(nullptr), m_parents(nullptr), m_kind(0), m_x(nullptr), m_y(nullptr), m_z(nullptr), m_count(0),
      m_attachCount(0), m_typeCount(0), m_objectCount(0)
{
}

/* the scene node a copy hangs from: the parent's node at its attach point (null without a parent) */
static HgNode *ParentNode(ShellGearModel *parent, int attach)
{
    if (parent == nullptr || parent->Attach(attach)->node < 0)    /* the port's: 1.2 read before the nodes */
        return nullptr;
    return parent->Node(parent->Attach(attach)->node);
}

/* the attach point's item types copied */
static ShellList *CopyTypes(ShellList *types)
{
    ShellList *copy = new ShellList();
    int more = types->First();

    while (more != 0) {
        copy->InsertAfter(new int32_t(*static_cast<int32_t *>(types->Get())));
        more = types->Next();
    }
    return copy;
}

/*
 * FUNCTION: HGSHELL 0x1011b5fd: a copy of model (its counts, kind, vdf and tree; no names, no twins), hung on
 * parent's attach point attach (none for a chassis): each node a new scene node (Node_New, flags 0x14) under its
 * parent node (the top one under the parent's node at the attach point) carrying the template's model (now owned by
 * the new node), placed as in the template (the top one also by the attach point's place; turned 180 degrees about y
 * without a parent); the attach points copied.
 */
ShellGearModel::ShellGearModel(ShellGearModel *model, ShellGearModel *parent, int attach)
{
    HgNode *top = ParentNode(parent, attach);

    m_count = model->m_count;
    m_attachCount = model->m_attachCount;
    m_typeCount = model->m_typeCount;
    m_objectCount = model->m_objectCount;
    m_vdf = model->m_vdf;
    m_kind = model->m_kind;
    m_tree = model->m_tree;
    m_a = nullptr;
    m_b = nullptr;
    m_nodes = new HgNode *[m_count];
    m_names = nullptr;
    m_parents = new int32_t[m_count];
    m_x = new float[m_count];
    m_y = new float[m_count];
    m_z = new float[m_count];
    m_types = new int32_t[m_typeCount];
    for (int i = 0; i < m_typeCount; i++)
        m_types[i] = model->m_types[i];
    for (int i = 0; i < m_count; i++) {
        ModelObject *object;

        m_parents[i] = model->m_parents[i];
        m_x[i] = model->m_x[i];
        m_y[i] = model->m_y[i];
        m_z[i] = model->m_z[i];
        if (m_parents[i] == -1)
            m_nodes[i] = Node_New(top, 0x14);
        else
            m_nodes[i] = Node_New(m_nodes[m_parents[i]], 0x14);
        object = model->m_nodes[i] != nullptr ? model->m_nodes[i]->object : nullptr;
        Node_SetObject(m_nodes[i], object);
        if (object != nullptr)
            Model_SetOwner(object, m_nodes[i]);
        if (m_parents[i] == -1 && top == nullptr) {
            Node_SetLocalPosition(m_nodes[i], Bits(m_x[i]), Bits(m_y[i]), Bits(m_z[i]));
            Node_SetRotation(m_nodes[i], 0, 0x43340000u, 0, 0);
        } else if (m_parents[i] == -1) {
            const ShellAttach *at = parent->Attach(attach);

            Node_SetLocalPosition(m_nodes[i], Bits(m_x[i] + at->x), Bits(m_y[i] + at->y), Bits(m_z[i] + at->z));
        } else {
            Node_SetLocalPosition(m_nodes[i], Bits(m_x[i]), Bits(m_y[i]), Bits(m_z[i]));
        }
    }
    if (m_attachCount == 0) {
        m_attach = nullptr;
    } else {
        m_attach = new ShellAttach[m_attachCount];
        for (int i = 0; i < m_attachCount; i++) {
            m_attach[i].node = model->m_attach[i].node;
            m_attach[i].x = model->m_attach[i].x;
            m_attach[i].y = model->m_attach[i].y;
            m_attach[i].z = model->m_attach[i].z;
            m_attach[i].types = CopyTypes(model->m_attach[i].types);
        }
    }
}

/*
 * FUNCTION: HGSHELL 0x1011bbc7: a copy of one group of model (the group-th top child, the nodes from it up to the
 * next node hanging from node 0), hung on parent's attach point attach as 0x1011b5fd hangs a whole copy: its
 * first node the top one, the others' parents and attach points renumbered from it; one item type (the template's
 * first), the tree the group's ODF node.
 */
ShellGearModel::ShellGearModel(ShellGearModel *model, int group, ShellGearModel *parent, int attach)
{
    HgNode *top = ParentNode(parent, attach);
    int found = 0;
    int at = 1;
    int first;
    int end;

    m_vdf = model->m_vdf;
    m_kind = model->m_kind;
    m_a = nullptr;
    m_b = nullptr;
    m_typeCount = 1;
    m_types = new int32_t[1];
    m_types[0] = model->m_types[0];
    while (at < model->m_count && found <= group) {
        if (model->m_parents[at] == 0)
            found++;
        at++;
    }
    first = at - 1;
    m_count = 1;
    end = at;
    while (end < model->m_count && model->m_parents[end] != 0) {
        end++;
        m_count++;
    }
    m_nodes = new HgNode *[m_count];
    m_names = nullptr;
    m_parents = new int32_t[m_count];
    m_x = new float[m_count];
    m_y = new float[m_count];
    m_z = new float[m_count];
    for (int i = 0; i < m_count; i++) {
        ModelObject *object;

        if (i == 0)
            m_parents[0] = -1;
        else
            m_parents[i] = model->m_parents[first + i] - first;
        m_x[i] = model->m_x[first + i];
        m_y[i] = model->m_y[first + i];
        m_z[i] = model->m_z[first + i];
        if (m_parents[i] == -1)
            m_nodes[i] = Node_New(top, 0x14);
        else
            m_nodes[i] = Node_New(m_nodes[m_parents[i]], 0x14);
        object = model->m_nodes[first + i] != nullptr ? model->m_nodes[first + i]->object : nullptr;
        Node_SetObject(m_nodes[i], object);
        if (object != nullptr)
            Model_SetOwner(object, m_nodes[i]);
        if (m_parents[i] == -1 && top == nullptr) {
            Node_SetLocalPosition(m_nodes[i], Bits(m_x[i]), Bits(m_y[i]), Bits(m_z[i]));
            Node_SetRotation(m_nodes[i], 0, 0x43340000u, 0, 0);
        } else if (m_parents[i] == -1) {
            const ShellAttach *on = parent->Attach(attach);

            Node_SetLocalPosition(m_nodes[i], Bits(m_x[i] + on->x), Bits(m_y[i] + on->y), Bits(m_z[i] + on->z));
        } else {
            Node_SetLocalPosition(m_nodes[i], Bits(m_x[i]), Bits(m_y[i]), Bits(m_z[i]));
        }
    }
    m_attachCount = 0;
    for (int i = 0; i < model->m_attachCount; i++) {
        if (first <= model->m_attach[i].node && model->m_attach[i].node < end)
            m_attachCount++;
    }
    if (m_attachCount == 0) {
        m_attach = nullptr;
    } else {
        int k = 0;

        m_attach = new ShellAttach[m_attachCount];
        for (int i = 0; k < m_attachCount; i++) {
            if (first <= model->m_attach[i].node && model->m_attach[i].node < end) {
                m_attach[k].node = (int8_t)(model->m_attach[i].node - first);
                m_attach[k].x = model->m_attach[i].x;
                m_attach[k].y = model->m_attach[i].y;
                m_attach[k].z = model->m_attach[i].z;
                m_attach[k].types = CopyTypes(model->m_attach[i].types);
                k++;
            }
        }
    }
    m_objectCount = m_count;
    m_tree = model->m_tree->first;
    for (int i = 0; i < group; i++)
        m_tree = m_tree->next;
}

/* FUNCTION: HGSHELL 0x1011cbc5: the scene nodes freed (0x1011dc3c), a template's names and ODF tree too, the arrays
 * and the attach points' type lists */
ShellGearModel::~ShellGearModel()
{
    if (m_nodes != nullptr) {
        FreeNodes();
        delete[] m_nodes;
    }
    if (m_names != nullptr) {
        for (int i = 0; i < m_count; i++)
            delete m_names[i];
        delete[] m_names;
        FreeTree(m_tree);
        Node_Delete(m_tree);
    }
    delete[] m_types;
    delete[] m_parents;
    if (m_attach != nullptr) {
        for (int i = 0; i < m_attachCount; i++) {
            int more = m_attach[i].types->First();

            while (more != 0) {
                delete static_cast<int32_t *>(m_attach[i].types->Swap(nullptr));
                more = m_attach[i].types->Next();
            }
            delete m_attach[i].types;
        }
        delete[] m_attach;
    }
    delete[] m_x;
    delete[] m_y;
    delete[] m_z;
}

/*
 * FUNCTION: HGSHELL 0x1011c3a9: the nodes read from the tree from node on (its children; the siblings are read by
 * the caller): a group with children is a node without a model (placed at 0) whose children hang from it; an object
 * a node with its model's name (the object's first name, +0x15), placed by the attach point it hangs on (attach:
 * the point's place +0x24 less the object's own +0xf5; at the top: less its centre +0x121); its empty leaves are its
 * attach points (each the object's attach record of the same number: its place +0x24 and its item types +0x30 /
 * +0x34), its other children hang from it on their attach records. *count and *attachCount count on.
 */
void ShellGearModel::ReadTree(ShellNode *node, const uint8_t *attach, int parent, int *count, int8_t *attachCount)
{
    const ShellOdf *odf;
    int index;
    int k;

    if (node == nullptr)
        return;
    odf = static_cast<const ShellOdf *>(node->data);
    if (odf == nullptr) {
        if (node->first == nullptr)
            return;
        index = *count;
        m_names[index] = nullptr;
        m_parents[index] = parent;
        m_x[index] = 0.0f;
        m_y[index] = 0.0f;
        m_z[index] = 0.0f;
        (*count)++;
        for (ShellNode *child = node->first; child != nullptr; child = child->next)
            ReadTree(child, attach, index, count, attachCount);
        return;
    }
    index = *count;
    m_names[index] = new HgString(reinterpret_cast<const char *>(odf->rec + 0x15), g_shellLanguage);
    m_parents[index] = parent;
    if (attach == nullptr) {
        m_x[index] = -GetFloat(odf->rec + 0x121);
        m_y[index] = -GetFloat(odf->rec + 0x125);
        m_z[index] = -GetFloat(odf->rec + 0x129);
    } else {
        m_x[index] = GetFloat(attach + 0x24) - GetFloat(odf->rec + 0xf5);
        m_y[index] = GetFloat(attach + 0x28) - GetFloat(odf->rec + 0xf9);
        m_z[index] = GetFloat(attach + 0x2c) - GetFloat(odf->rec + 0xfd);
    }
    (*count)++;
    k = 0;
    for (ShellNode *child = node->first; child != nullptr; child = child->next) {
        static const uint8_t kNoPoint[0x48] = {0};
        /* the port's: a child past the object's attach records takes an empty one (1.2 read past them) */
        const uint8_t *point = odf->attach != nullptr && k < odf->AttachCount() ? odf->attach + k * 0x48 : kNoPoint;

        if (child->data == nullptr && child->first == nullptr) {
            SetAttach(*attachCount, index, GetFloat(point + 0x24), GetFloat(point + 0x28), GetFloat(point + 0x2c));
            for (int t = 0; t < GetInt(point + 0x30); t++)
                AddAttachType(*attachCount, GetInt(point + 0x34 + t * 4));
            (*attachCount)++;
        } else {
            ReadTree(child, point, index, count, attachCount);
        }
        k++;
    }
}

/* FUNCTION: HGSHELL 0x1011cfdf: attach point index set to hang from node at x, y, z; the scene node it hung from
 * before returned (null when it hung from none) */
HgNode *ShellGearModel::SetAttach(int index, int node, float x, float y, float z)
{
    HgNode *before = nullptr;

    if (m_attach[index].node != -1)
        before = m_nodes[m_attach[index].node];
    m_attach[index].node = (int8_t)node;
    m_attach[index].x = x;
    m_attach[index].y = y;
    m_attach[index].z = z;
    return before;
}

/* FUNCTION: HGSHELL 0x1011d079: an item type added to attach point index */
void ShellGearModel::AddAttachType(int index, int32_t type)
{
    m_attach[index].types->InsertAfter(new int32_t(type));
}

/* FUNCTION: HGSHELL 0x1011ce6b: the first node without a parent (a twin's first one's) */
HgNode *ShellGearModel::Root()
{
    HgNode *root = nullptr;

    if (m_a != nullptr)
        return m_a->Root();
    for (int i = 0; i < m_count && root == nullptr; i++) {
        if (m_parents[i] == -1)
            root = m_nodes[i];
    }
    return root;
}

/* FUNCTION: HGSHELL 0x1011d6eb: the first node without a parent turned by a, b, c (Node_Rotate, angle word 0) */
void ShellGearModel::Turn(uint32_t a, uint32_t b, uint32_t c)
{
    if (m_a != nullptr) {
        m_a->Turn(a, b, c);
        return;
    }
    for (int i = 0; i < m_count; i++) {
        if (m_parents[i] == -1) {
            Lib3d::Node_Rotate(m_nodes[i], a, b, c, 0);
            break;
        }
    }
}

/* FUNCTION: HGSHELL 0x1011d7ff: the first node without a parent placed at x, y, z */
void ShellGearModel::SetPlace(uint32_t x, uint32_t y, uint32_t z)
{
    if (m_a != nullptr) {
        m_a->SetPlace(x, y, z);
        return;
    }
    for (int i = 0; i < m_count; i++) {
        if (m_parents[i] == -1) {
            Node_SetLocalPosition(m_nodes[i], x, y, z);
            break;
        }
    }
}

/* FUNCTION: HGSHELL 0x1011d887: the scene nodes made (0x1011d8bd, at the top), a twin's both */
void ShellGearModel::MakeNodes()
{
    if (m_a == nullptr) {
        MakeNodesAt(nullptr);
    } else {
        m_a->MakeNodes();
        m_b->MakeNodes();
    }
}

/*
 * FUNCTION: HGSHELL 0x1011d8bd: each node's scene node made (Node_New, flags 0x14, under parent or its parent node)
 * with its model: the WTB resource of its name (through the resource cache, Wtb_LoadModel), hidden (flag 0x1000)
 * when the name starts with POF, EYE or SOL; placed; a top node under no parent turned 180 degrees about y.
 */
void ShellGearModel::MakeNodesAt(HgNode *parent)
{
    if (m_a != nullptr) {
        m_a->MakeNodesAt(parent);
        m_b->MakeNodesAt(parent);
        return;
    }
    if (m_nodes == nullptr)
        return;
    for (int i = 0; i < m_count; i++) {
        ModelObject *model = nullptr;

        if (m_names[i] != nullptr) {
            char name[0x100];
            char ext[4] = "WTB";
            uint32_t size = 0;
            void *data;

            memset(name, 0, 8);
            m_names[i]->ToBytes(name);
            data = ShellRes_Load(name, ext, &size);
            if (data != nullptr)       /* the port's: 1.2 read a missing one through null (see the top) */
                model = Lib3d::Wtb_LoadModel(data, &size);
            strcpy(ext, "WTB");
            ShellRes_Release(name, ext);
            if (model != nullptr &&
                (strncmp("POF", name, 3) == 0 || strncmp("EYE", name, 3) == 0 || strncmp("SOL", name, 3) == 0))
                model->flags |= 0x1000;
        }
        if (m_parents[i] == -1) {
            m_nodes[i] = Node_New(parent, 0x14);
            Node_SetObject(m_nodes[i], model);
            if (model != nullptr)
                Model_SetOwner(model, m_nodes[i]);
            Node_SetLocalPosition(m_nodes[i], Bits(m_x[i]), Bits(m_y[i]), Bits(m_z[i]));
            if (parent == nullptr)
                Node_SetRotation(m_nodes[i], 0, 0x43340000u, 0, 0);
        } else {
            m_nodes[i] = Node_New(m_nodes[m_parents[i]], 0x14);
            Node_SetObject(m_nodes[i], model);
            if (model != nullptr)
                Model_SetOwner(model, m_nodes[i]);
            Node_SetLocalPosition(m_nodes[i], Bits(m_x[i]), Bits(m_y[i]), Bits(m_z[i]));
        }
    }
}

/* a template's models freed with its scene nodes (Node_DetachTree's callback, HGSHELL 0x10037ec3) */
static void FreeModel(ModelObject *model)
{
    Lib3d::Obj_FreeBlocks(model);
}

/* FUNCTION: HGSHELL 0x1011dc3c: the scene trees of the top nodes freed (Node_DetachTree; a template's models with
 * them), a twin's both */
void ShellGearModel::FreeNodes()
{
    if (m_a != nullptr) {
        m_a->FreeNodes();
        m_b->FreeNodes();
        return;
    }
    if (m_nodes == nullptr)
        return;
    for (int i = 0; i < m_count; i++) {
        if (m_nodes[i] != nullptr) {
            if (m_parents[i] == -1)
                Lib3d::Node_DetachTree(m_nodes[i], m_names == nullptr ? nullptr : FreeModel);
            m_nodes[i] = nullptr;
        }
    }
}

/*
 * FUNCTION: HGSHELL 0x1011d362: each node's model not hidden (flag 0x1000) drawn alone (Scene_DeferList of a list
 * holding it only, its owner cleared meanwhile), a twin's first one's
 */
void ShellGearModel::DrawPicked()
{
    if (m_a != nullptr) {
        m_a->DrawPicked();
        return;
    }
    for (int i = 0; i < m_count; i++) {
        ModelObject *model = m_nodes[i] != nullptr ? m_nodes[i]->object : nullptr;
        ModelObject list;

        if (model != nullptr && (model->flags & 0x1000) == 0) {    /* the port's: 1.2 read a null model */
            /* a list record (1.2: 0x24 bytes on the stack): +8 as a cell's object list, +0x20 its first object */
            memset(&list, 0, sizeof(list));
            list.cellNext = model;
            list.list2Next = model;
            Model_SetOwner(model, nullptr);
            Lib3d::Scene_DeferList(&list);
            Model_SetOwner(model, m_nodes[i]);
        }
    }
}

/* FUNCTION: HGSHELL 0x1011cedd: the scene node attach point hangs from, null when it hangs from none (a twin's first
 * one's) */
HgNode *ShellGearModel::AttachNode(int8_t attach)
{
    if (m_a != nullptr)
        return m_a->AttachNode(attach);
    if (m_attach[attach].node == -1)
        return nullptr;
    return m_nodes[m_attach[attach].node];
}

/* FUNCTION: HGSHELL 0x1011cf37: the scene node attach point hangs from and where on it (x, y, z), null (and the place
 * untouched) when it hangs from none (a twin's first one's) */
HgNode *ShellGearModel::AttachPlace(int8_t attach, float *x, float *y, float *z)
{
    if (m_a != nullptr)
        return m_a->AttachPlace(attach, x, y, z);
    if (m_attach[attach].node == -1)
        return nullptr;
    *x = m_attach[attach].x;
    *y = m_attach[attach].y;
    *z = m_attach[attach].z;
    return m_nodes[m_attach[attach].node];
}

/*
 * FUNCTION: HGSHELL 0x1011d0d2: whether model (not a twin's pair) hangs on this one: for each item type it is for, the
 * first of this one's attach points that takes it (or, for item type 0x49, takes 0x22 or 0x24) goes into attach (its
 * number); 0 as soon as one type finds none (or this one has no attach points: then attach[0] is left)
 */
int ShellGearModel::FitsOn(ShellGearModel *model, int8_t *attach)
{
    int found = 0;
    int type = 0;

    if (model->m_a != nullptr)
        return 0;
    do {
        if (m_attachCount != 0) {
            int point = 0;

            do {
                ShellList *types = m_attach[point].types;
                int more = types->First();

                found = 0;
                while (more != 0 && found == 0) {
                    int32_t fit = *static_cast<int32_t *>(types->Get());
                    int32_t want = model->m_types[type];

                    /* 1.2 also looked up both types' names (0x1005c3a9) and did nothing with them */
                    found = (want == fit || (want == 0x49 && (fit == 0x22 || fit == 0x24))) ? 1 : 0;
                    more = types->Next();
                }
                if (found != 0)
                    break;
                point++;
            } while (point < m_attachCount);
            if (found != 0)
                attach[type] = (int8_t)point;
        }
        type++;
    } while (type < model->m_typeCount && found != 0);
    return found;
}

/* FUNCTION: HGSHELL 0x1011d2c7: whether a twin pair's two hang on this one (not a pair itself): *a for its first one
 * (attach points in attachA), *b for its second one (attachB); both 0 for a model that is no pair */
void ShellGearModel::FitsTwinOn(ShellGearModel *model, int *a, int *b, int8_t *attachA, int8_t *attachB)
{
    if (m_a == nullptr && model->m_a != nullptr) {
        *a = FitsOn(model->m_a, attachA);
        *b = FitsOn(model->m_b, attachB);
    } else {
        *a = 0;
        *b = 0;
    }
}

/* FUNCTION: HGSHELL 0x1011d33e: a model of its own (no pair) with a gear template: a chassis */
int ShellGearModel::IsChassis() const
{
    return m_a == nullptr ? m_vdf != nullptr : 0;
}

/* FUNCTION: HGSHELL 0x1011dd30: the scene nodes (a twin's first one's) */
int ShellGearModel::NodeCount()
{
    return m_a != nullptr ? m_a->NodeCount() : m_count;
}

/* FUNCTION: HGSHELL 0x1011dcfe: scene node index (a twin's first one's) */
HgNode *ShellGearModel::NodeAt(int index)
{
    return m_a != nullptr ? m_a->NodeAt(index) : m_nodes[index];
}

/* FUNCTION: HGSHELL 0x1011ddcc: the part type's kind (a twin's first one's) */
int32_t ShellGearModel::PartKind()
{
    return m_a != nullptr ? m_a->PartKind() : m_kind;
}

/* FUNCTION: HGSHELL 0x1011dd57 */
int ShellGearModel::TypeCount()
{
    return m_a != nullptr ? m_a->TypeCount() : m_typeCount;
}

/* FUNCTION: HGSHELL 0x1011ddf3 */
int32_t ShellGearModel::Type(int index)
{
    return m_a != nullptr ? m_a->Type(index) : m_types[index];
}

/* FUNCTION: HGSHELL 0x1011dda5 */
ShellNode *ShellGearModel::Tree()
{
    return m_a != nullptr ? m_a->Tree() : m_tree;
}

/* FUNCTION: HGSHELL 0x1011de48 */
int ShellGearModel::IsTwin() const
{
    return m_a != nullptr && m_b != nullptr;
}
