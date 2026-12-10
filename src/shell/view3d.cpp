/*
 * The shell's 3D view item (view3d.h), ported from 1.2 hgshell.dll. Deviations:
 *   - the model is drawn through the shell's copy of the 3D library (lib3d.h) and the Vulkan renderer (engine.h): at
 *     the moment 1.2's software renderer drew into the menu picture, the polygons are put into the picture
 *     (ShellEngine_RenderRefresh), so what is drawn after the view comes on top as in 1.2; the screen palette is the
 *     library's palette meanwhile (the picked part's lines, placed and clipped by 1.2's own line drawer and drawn by
 *     the Vulkan renderer, go into the picture at DrawPickedPart's own frame end, after the model's polygons were put
 *     into it, as 1.2);
 *   - picking reads no screen pixels, as in 1.2: a click (slot 0x1c) takes the part whose polygon's projected corners'
 *     box holds the pointer, the nearest by depth (0x100c0efb); a dragged part (slot 0x2c) the attach point nearest
 *     the pointer on the screen (0x100c5659), both through the library's projection (View_TransformPoint);
 *   - a scene node without a model object, an attach point hanging from no node and a polygon corner past the
 *     vertices are skipped (1.2 read through null; its projected-vertex buffer held 256);
 *   - a part record's +4 (1.2: its parent's tree node, a pointer) is written as 0 into the model data; the records
 *     and tree nodes keep it outside their bytes (ShellPartRec:parent);
 *   - a model tree without a chassis (no gear template) is not drawn from or written (1.2 read through null), and a
 *     part's attach records are cut to the item's 10 (1.2 copied as many as the object had).
 */
#include <cstring>

#include "display.h"
#include "engine.h"
#include "gear.h"
#include "gearmodel.h"
#include "hgapp.h"
#include "hgstring.h"
#include "lib3d.h"
#include "model3d.h"
#include "pilot.h"
#include "text.h"
#include "view3d.h"
#include "diag3d.h"


#include <cmath>

using Lib3d::Camera_BuildMatrix;
using Lib3d::Camera_MakeCurrent;
using Lib3d::Camera_Viewport;
using Lib3d::ModelObject;
using Lib3d::ModelPoly;
using Lib3d::SceneVertex;
using Lib3d::View_TransformPoint;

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

static int16_t Get16(const uint8_t *p)
{
    int16_t value;

    memcpy(&value, p, 2);
    return value;
}

static void Put16(uint8_t *p, int16_t value)
{
    memcpy(p, &value, 2);
}

static uint32_t Bits(float value)
{
    uint32_t bits;

    memcpy(&bits, &value, 4);
    return bits;
}

/* an item's link (+0x54 the next sibling, +0x78 the first child): item numbers here, 0 for none */
static uint8_t *ItemLink(uint8_t *items, uint8_t *item, int at)
{
    int32_t link;

    if (item == nullptr)      /* the port's: 1.2 read through a missing item */
        return nullptr;
    link = Get32(item + at);
    return link == 0 ? nullptr : items + link * 0x438;
}

static ShellPartNode *PartOf(const ShellNode *node)
{
    return static_cast<ShellPartNode *>(node->data);
}

/* ---------------------------------------------------------------- the 3D view */

/* FUNCTION: HGSHELL 0x100be960: no model, no part list (the item that is made on it makes one), nothing picked */
ShellView3D::ShellView3D()
    : m_parts(nullptr), m_vdf(nullptr), m_background(0), m_app(nullptr), m_display(nullptr), m_root(nullptr),
      m_camera(nullptr), m_screenRect(nullptr), m_options(nullptr), m_screenSizes(nullptr), m_picked(nullptr),
      m_pickedNode(nullptr), m_picked9a(0), m_dragging(0)
{
    memset(m_dataHead, 0, sizeof(m_dataHead));
    memset(m_tail, 0, sizeof(m_tail));
    m_place[0] = m_place[1] = m_place[2] = 0;
}

/* FUNCTION: HGSHELL 0x100beb77: the part list's nodes' data freed with the list, the model tree's nodes freed with
 * their data cleared (0x10035f80); the records' list goes with the item. (The port's: the part nodes' models and
 * the records are freed too: 1.2 left them when the view went with a model still loaded.) */
ShellView3D::~ShellView3D()
{
    if (m_root != nullptr)
        FreeParts(m_root);
    if (m_parts != nullptr) {
        int more = m_parts->First();

        while (more != 0) {
            delete static_cast<ShellPartNode *>(m_parts->Swap(nullptr));
            more = m_parts->Next();
        }
        delete m_parts;
    }
    if (m_root != nullptr) {
        Node_ClearData(m_root);
        Node_Delete(m_root);
    }
}

/* FUNCTION: HGSHELL 0x100bec6c */
void ShellView3D::Leave()
{
    Unload();
    ShellItem::Leave();
}

/* 0x10002f00: (x, y) inside the rectangle, its edges included */
static int Inside(int32_t x, int32_t y, int32_t left, int32_t top, int32_t right, int32_t bottom)
{
    return x >= left && x <= right && y >= top && y <= bottom;
}

/*
 * FUNCTION: HGSHELL 0x100c0efb: whether the point (in the view) is on the model object: its vertices' world places
 * projected (those with a world z above 0), then the first polygon whose corners' (those with z above 0) box holds
 * the point; *depth the smallest of those corners' z (truncated)
 */
static int HitModel(ModelObject *model, const int32_t *point, int32_t *depth)
{
    Lib3d::MeshBlock *block = model->block;
    const SceneVertex *vertices = Lib3d::MeshVerts(block);
    int count = block->vertexCount;
    int polys = block->polyCount;
    float *x = new float[count > 0 ? count : 1];
    float *y = new float[count > 0 ? count : 1];
    int hit = 0;

    for (int i = 0; i < count; i++) {
        float z = vertices[i].world[2];

        x[i] = vertices[i].world[0];
        y[i] = vertices[i].world[1];
        if (0.0f < z)
            View_TransformPoint(&x[i], &y[i], &z);
    }
    for (int p = 0; hit == 0 && p < polys; p++) {
        ModelPoly *poly = &Lib3d::MeshPolys(block)[p];
        const uint8_t *corners = Lib3d::PolyCorners(poly);
        int32_t left = 5000, top = 5000, right = 0, bottom = 0;
        float nearest = 1e10f;

        for (int c = 0; c < (int)poly->count; c++) {
            int v = corners[c];
            float z;

            if (v >= count)         /* the port's: see the top */
                continue;
            z = vertices[v].world[2];
            if (0.0f < z) {
                if ((int32_t)x[v] < left)
                    left = (int32_t)x[v];
                if (right < (int32_t)x[v])
                    right = (int32_t)x[v];
                if ((int32_t)y[v] < top)
                    top = (int32_t)y[v];
                if (bottom < (int32_t)y[v])
                    bottom = (int32_t)y[v];
                if (z < nearest)
                    nearest = z;
            }
        }
        if (Inside(point[0], point[1], left, top, right, bottom) != 0) {
            hit = 1;
            *depth = (int32_t)nearest;
        }
    }
    delete[] x;
    delete[] y;
    return hit;
}

/*
 * FUNCTION: HGSHELL 0x100c0cb2: a click picks the part under the pointer: with a model, the camera made ready
 * (0x100c4588) and, of every part node's scene nodes, the nearest whose model holds the pointer (0x100c0efb) gives
 * the picked part (picked with the pointer: +0x9a set); the same part as before is only drawn picked again, else the
 * view is drawn. A drag coming in (0xf) marks the view dragged over and drops the pick; one going out (0x11) clears
 * the mark and a pick a dragged part made.
 */
int ShellView3D::Event(ShellEvent *event)
{
    int handled = 0;

    if (event->type == 8) {
        int32_t point[2];
        int32_t nearest = 0x10000000;
        ShellPartNode *before = m_picked;

        handled = 1;
        point[0] = (int32_t)((uint32_t)event->data & 0xffff) - m_rect.left;
        point[1] = (int32_t)((uint32_t)event->data >> 16) - m_rect.top;
        m_picked = nullptr;
        m_pickedNode = nullptr;
        if (m_root != nullptr) {
            PrepareCamera();
            m_parts->First();
            do {
                ShellPartNode *part = static_cast<ShellPartNode *>(m_parts->Get());
                int count;

                if (part == nullptr)
                    break;
                count = part->model->NodeCount();
                for (int i = 0; i < count; i++) {
                    HgNode *node = part->model->NodeAt(i);
                    int32_t depth;

                    if (node == nullptr || node->object == nullptr)   /* the port's: see the top */
                        continue;
                    if (HitModel(node->object, point, &depth) != 0 && depth < nearest) {
                        nearest = depth;
                        m_picked = part;
                    }
                }
            } while (m_parts->Next() != 0);
            m_picked9a = m_picked != nullptr ? 1 : 0;
            if (m_picked == before)
                DrawPickedPart();
            else
                Draw();
        }
    } else if (event->type == 0xf) {
        m_dragging = 1;
        if (m_picked != nullptr) {
            m_picked = nullptr;
            m_pickedNode = nullptr;
            m_picked9a = 0;
            Draw();
        }
    } else if (event->type == 0x11) {
        m_dragging = 0;
        if (m_picked != nullptr && m_picked9a == 0) {
            m_picked = nullptr;
            m_pickedNode = nullptr;
            m_picked9a = 0;
        }
    }
    return handled;
}

/* FUNCTION: HGSHELL 0x100c5013: the background, the model (0x100c4a40), the picked part (0x100c1205) */
void ShellView3D::Draw()
{
    m_display->DrawResource(m_background, &m_rect);
    DrawModel();
    DrawPickedPart();
}

/* FUNCTION: HGSHELL 0x100c55fd: the tree node (from node on: itself, its children, the siblings after it) whose data
 * is the part node, null when none is */
static ShellNode *PartTreeNode(ShellNode *node, const ShellPartNode *part)
{
    ShellNode *found = nullptr;

    if (node != nullptr) {
        if (node->data == part) {
            found = node;
        } else {
            found = PartTreeNode(node->first, part);
            if (found == nullptr)
                found = PartTreeNode(node->next, part);
        }
    }
    return found;
}

/*
 * FUNCTION: HGSHELL 0x100c5659: how far (in pixels, truncated) the point x, y is from an attach point on the screen:
 * the scene node's world place plus the attach point's x, y, z, projected (View_TransformPoint)
 */
static int32_t AttachDistance(HgNode *node, int32_t x, int32_t y, float ax, float ay, float az)
{
    uint32_t px, py, pz;
    float fx, fy, fz;
    int32_t dx, dy;
    uint32_t sum;

    Lib3d::Node_GetPosition(node, &px, &py, &pz);
    memcpy(&fx, &px, 4);
    memcpy(&fy, &py, 4);
    memcpy(&fz, &pz, 4);
    fx = fx + ax;
    fy = fy + ay;
    fz = fz + az;
    View_TransformPoint(&fx, &fy, &fz);
    dx = x - (int32_t)fx;
    dy = y - (int32_t)fy;
    sum = (uint32_t)dx * (uint32_t)dx + (uint32_t)dy * (uint32_t)dy;     /* 1.2's int sum, wrapping as it did */
    return (int32_t)std::sqrt((double)(int32_t)sum);
}

/* the attach point's distance from the pointer for Slot2c (0x1011cf37 then 0x100c5659); 0x7fffffff when the attach
 * point hangs from no node (the port's: see the top) */
static int32_t AttachPointDistance(ShellGearModel *model, int8_t attach, int32_t x, int32_t y)
{
    float ax = 0.0f, ay = 0.0f, az = 0.0f;
    HgNode *node = model->AttachPlace(attach, &ax, &ay, &az);

    if (node == nullptr)
        return 0x7fffffff;
    return AttachDistance(node, x, y, ax, ay, az);
}

/*
 * FUNCTION: HGSHELL 0x100c515d (slot 0x2c): where a dragged part (kind 0x10000) would hang. A chassis goes anywhere
 * (it replaces the whole model: no parent). Else, with the camera made ready (0x100c4588), every part of the model is
 * tried: a single part where it fits on the part (0x1011d0d2: its attach points into the query); a twin pair where
 * one of its two fits (0x1011d2c7): the first one's attach point when it is free, else the second one's when that is
 * free, else the one whose part there is of another type (the first when both are). The attach point nearest the
 * pointer on the screen (0x100c5659; the pointer's x as given, its y less twice the view's top, as in 1.2) wins: its
 * part becomes the picked one (not picked with the pointer: +0x9a clear), its scene node the picked node (drawn
 * picked when the part changed), the answer its tree node and whether a twin's first one fits there. Nothing found:
 * no pick, and the last part's fit returned.
 */
int ShellView3D::Slot2c(int kind, void *queryArg, void *answerArg)
{
    ShellPartQuery *query = static_cast<ShellPartQuery *>(queryArg);
    ShellPartAnswer *answer = static_cast<ShellPartAnswer *>(answerArg);
    ShellGearModel *model;
    ShellPartNode *best = nullptr;
    int8_t bestAttach = 0;
    int first = 0;
    int result = 0;

    if (kind != 0x10000)
        return 0;
    model = query->model;
    if (model->IsChassis() != 0) {
        answer->parent = nullptr;
        return 1;
    }
    PrepareCamera();
    if (m_parts->First() != 0) {
        int32_t nearest = 0x7fffffff;
        int32_t x = query->x;
        int32_t y = query->y - m_rect.top * 2;

        do {
            ShellPartNode *part = static_cast<ShellPartNode *>(m_parts->Get());

            if (model->IsTwin() == 0) {
                int8_t attach[4] = {0, 0, 0, 0};

                result = part->model->FitsOn(model, attach);
                if (result != 0) {
                    int32_t distance = AttachPointDistance(part->model, attach[0], x, y);

                    if (distance < nearest) {
                        memcpy(query->attach, attach, 4);
                        nearest = distance;
                        best = part;
                        bestAttach = attach[0];
                    }
                }
            } else {
                int a;
                int b;
                int8_t attachA[4] = {0, 0, 0, 0};
                int8_t attachB[4] = {0, 0, 0, 0};

                part->model->FitsTwinOn(model, &a, &b, attachA, attachB);
                if (a != 0 && b != 0) {
                    ShellNode *node = PartTreeNode(m_root, part);
                    ShellPartNode *onA = nullptr;
                    ShellPartNode *onB = nullptr;

                    for (ShellNode *child = node->first; onA == nullptr && child != nullptr; child = child->next)
                        if (PartOf(child)->attach == attachA[0])
                            onA = PartOf(child);
                    for (ShellNode *child = node->first; onB == nullptr && child != nullptr; child = child->next)
                        if (PartOf(child)->attach == attachB[0])
                            onB = PartOf(child);
                    if (onA == nullptr) {
                        b = 0;          /* both free, or the first one's: the first one */
                    } else if (onB == nullptr) {
                        a = 0;
                    } else {
                        /* 1.2 also asked the pair for its two (0x1011de26 / 0x1011de37) and used neither */
                        if (onA->type == query->type)
                            a = 0;
                        if (onB->type == query->type)
                            b = 0;
                        if (a != 0 && b != 0)
                            b = 0;
                    }
                }
                if (a != 0) {
                    int32_t distance = AttachPointDistance(part->model, attachA[0], x, y);

                    if (distance < nearest) {
                        memcpy(query->attach, attachA, 4);
                        nearest = distance;
                        best = part;
                        bestAttach = attachA[0];
                        first = 1;
                    }
                } else if (b != 0) {
                    int32_t distance = AttachPointDistance(part->model, attachB[0], x, y);

                    if (distance < nearest) {
                        memcpy(query->attach, attachB, 4);
                        nearest = distance;
                        best = part;
                        bestAttach = attachB[0];
                        first = 0;
                    }
                }
                result = (a != 0 || b != 0) ? 1 : 0;
            }
        } while (m_parts->Next() != 0);
    }
    if (best == nullptr) {
        m_picked = nullptr;
        m_pickedNode = nullptr;
        m_picked9a = 0;
    } else {
        ShellPartNode *before = m_picked;

        answer->parent = PartTreeNode(m_root, best);
        answer->first = first;
        m_picked = best;
        m_pickedNode = best->model->AttachNode(bestAttach);
        m_picked9a = 0;
        result = 1;
        if (m_picked != before)
            DrawPickedPart();
    }
    return result;
}

/* FUNCTION: HGSHELL 0x100c5c14 (slot 0x30): nothing */
void ShellView3D::Slot30(int a, int b, int c)
{
    (void)a;
    (void)b;
    (void)c;
}

/* FUNCTION: HGSHELL 0x100c5c21 (slot 0x34): a dragged thing dropped: no pick, not dragged over; a gear part (kind
 * 0x10000) hung on the model as the spec says (0x100bec8a) and the view drawn */
void ShellView3D::Slot34(void *point, int kind, void *spec)
{
    (void)point;
    m_picked = nullptr;
    m_pickedNode = nullptr;
    m_picked9a = 0;
    m_dragging = 0;
    if (kind == 0x10000) {
        AddPart(static_cast<ShellPartSpec *>(spec));
        Draw();
    }
}

/* FUNCTION: HGSHELL 0x100bf2c0 (slot 0x44): a part picked with the pointer dropped from the model: the chassis the
 * whole model, else each of its nodes from its parent's attach point (0x100bf1dd); nothing picked after */
void ShellView3D::DropPicked()
{
    if (m_picked != nullptr && m_picked9a != 0) {
        ShellPartNode *part = m_picked;

        if (part->parent == nullptr) {
            DropAt(nullptr, -1);
        } else {
            ShellPartNode *next;

            do {
                next = part->ring;
                DropAt(part->parent, part->attach);
                part = next;
            } while (next != m_picked);     /* compared only: the picked node is freed by now, as in 1.2 */
        }
        m_picked = nullptr;
        m_pickedNode = nullptr;
        m_picked9a = 0;
    }
}

/* FUNCTION: HGSHELL 0x100c0471: the model data made (two bytes, then 0x12 bytes per part record: 0x100c025b); *size
 * its bytes */
uint8_t *ShellView3D::ModelData(int32_t *size)
{
    uint8_t *data;

    *size = m_records.Count() * 0x12 + 2;
    data = new uint8_t[(size_t)*size];
    WriteModelData(data);
    return data;
}

/*
 * FUNCTION: HGSHELL 0x100c04e5 (slot 0x48): with parts on the model, the model saved as a gear file at path: the
 * template's items cleared, the parts (one per part node, made from the model tree with the items: 0x100bf681; a
 * Mammoth's or Naga's six more: engine, arms, legs and head, each arm or leg pair with one word, their amounts the
 * part types' amount words), the tail (version 2, name as the gear's name, the part count, 1, the chosen pilot's
 * side: 0 for side 1 else 1; its skill fields left as they were), then the file: head, items, tail, parts and the
 * model data (0x100c0471)
 */
void ShellView3D::WriteModel(const HgString *name, const HgString *path)
{
    int own = m_parts->Count();
    int total = 0;
    int count = 0;
    uint8_t *parts = nullptr;
    uint8_t *items;
    uint8_t *data;
    int32_t dataSize = 0;
    uint32_t word;
    char bytes[0x100];
    int a = m_dataHead[1];
    int b = m_dataHead[0];

    if (own == 0 || m_vdf == nullptr)       /* the port's: a model without a template, see the top */
        return;
    items = m_vdf->items;
    Gdf_ClearItem(items, items);
    switch (m_app->GearKind(m_vdf)) {
    case 1:
        total = own;
        parts = new uint8_t[(size_t)total * 0x6c];
        memset(parts, 0, (size_t)total * 0x6c);    /* 1.2 left them as allocated; each is cleared when made */
        break;
    case 2:
        total = own + 6;
        parts = new uint8_t[(size_t)total * 0x6c];
        memset(parts, 0, (size_t)total * 0x6c);
        word = Part_NewWord(0x17);
        Part_MakeEngine(parts + own * 0x6c, 0x17, word, g_shellPartRatingBase[0x17], a, b);
        word = Part_NewWord(0x37);
        Part_MakeLeftArm(parts + (own + 1) * 0x6c, 0x37, word, g_shellPartRatingBase[0x37], a, b);
        Part_MakeRightArm(parts + (own + 2) * 0x6c, 0x37, word, g_shellPartRatingBase[0x37], a, b);
        word = Part_NewWord(0x47);
        Part_MakeLeftLeg(parts + (own + 3) * 0x6c, 0x47, word, g_shellPartRatingBase[0x47], a, b);
        Part_MakeRightLeg(parts + (own + 4) * 0x6c, 0x47, word, g_shellPartRatingBase[0x47], a, b);
        word = Part_NewWord(0x27);
        Part_MakeKind2(parts + (own + 5) * 0x6c, 0x27, word, g_shellPartRatingBase[0x27], a, b);
        break;
    case 3:
        total = own + 6;
        parts = new uint8_t[(size_t)total * 0x6c];
        memset(parts, 0, (size_t)total * 0x6c);
        word = Part_NewWord(0x1f);
        Part_MakeEngine(parts + own * 0x6c, 0x1f, word, g_shellPartRatingBase[0x1f], a, b);
        word = Part_NewWord(0x3f);
        Part_MakeLeftArm(parts + (own + 1) * 0x6c, 0x3f, word, g_shellPartRatingBase[0x3f], a, b);
        Part_MakeRightArm(parts + (own + 2) * 0x6c, 0x3f, word, g_shellPartRatingBase[0x3f], a, b);
        word = Part_NewWord(0x4f);
        Part_MakeLeftLeg(parts + (own + 3) * 0x6c, 0x4f, word, g_shellPartRatingBase[0x4f], a, b);
        Part_MakeRightLeg(parts + (own + 4) * 0x6c, 0x4f, word, g_shellPartRatingBase[0x4f], a, b);
        word = Part_NewWord(0x2f);
        Part_MakeKind2(parts + (own + 5) * 0x6c, 0x2f, word, g_shellPartRatingBase[0x2f], a, b);
        break;
    default:
        return;     /* the port's: 1.2 went on with no parts and an unset count */
    }
    MakeParts(m_root, items, items, parts, &count);
    Put32(m_tail, 2);
    memset(bytes, 0, sizeof(bytes));
    name->ToBytes(bytes);
    memcpy(m_tail + 4, bytes, 0x20);     /* 1.2 wrote the whole string there */
    Put32(m_tail + 0x24, total);
    Put32(m_tail + 0x2c, m_app->Pilot()->Faction() != 1 ? 1 : 0);
    Put32(m_tail + 0x28, 1);
    data = ModelData(&dataSize);
    Gdf_Write(path->ToBytes(), m_vdf->head, items, m_tail, parts, dataSize, data);
    delete[] data;
    delete[] parts;
}

/* FUNCTION: HGSHELL 0x100c0bf3: the gear file of the name (cut at its '.') loaded, its model built (0x100c0a61) and
 * the file freed */
void ShellView3D::Load(const HgString *file)
{
    char name[0x20];
    char *dot;
    ShellGdf *gdf;

    memset(name, 0, sizeof(name));
    strncpy(name, file->ToBytes(), sizeof(name) - 1);   /* 1.2: the whole string into 32 bytes */
    dot = strchr(name, '.');
    if (dot != nullptr)
        *dot = '\0';
    gdf = Gdf_Load(name);
    if (gdf != nullptr) {
        Unload();
        BuildModel(gdf);
        Gdf_Free(gdf);
    }
}

/* FUNCTION: HGSHELL 0x100c0c6a: the whole model dropped (0x100bf1dd), no template, nothing picked */
void ShellView3D::Unload()
{
    DropAt(nullptr, -1);
    m_vdf = nullptr;
    m_picked = nullptr;
    m_pickedNode = nullptr;
    m_picked9a = 0;
}

/* FUNCTION: HGSHELL 0x100bf3e0: the model turned (its chassis' model, 0x1011d6eb) unless a part is dragged; the
 * three words as the action keeps them */
void ShellView3D::Turn(int a, float b, int c)
{
    if (m_root != nullptr && m_dragging == 0)
        PartOf(m_root)->model->Turn((uint32_t)a, Bits(b), (uint32_t)c);
}

/*
 * FUNCTION: HGSHELL 0x100bec8a: a part hung on the model: its record (the type << 1 with bit 0 for a twin's first,
 * the parent, a new part's word, the type's amount word, the attach points) and, for each item type its model is for
 * (one per attach point it takes), what was on that attach point dropped (the whole model for the chassis), a tree
 * node: its model a copy of spec's (the chassis placed at the type's place, its depth 1.5 times, its gear template
 * kept; a part of more than one item type one group of it), in the part list and under the parent; the nodes made a
 * ring. The first node returned.
 */
ShellPartNode *ShellView3D::AddPart(ShellPartSpec *spec)
{
    ShellPartRec *rec = new ShellPartRec();
    ShellPartNode *first = nullptr;
    ShellPartNode *previous = nullptr;
    ShellGearModel *model;
    int count;
    int16_t value;

    memset(rec->bytes, 0, sizeof(rec->bytes));
    value = (int16_t)(spec->type << 1);          /* 1.2 kept bit 0 of the new record's unset memory */
    Put16(rec->bytes, value);
    rec->parent = spec->parent;
    Put32(rec->bytes + 0xe, (int32_t)Part_NewWord(Get16(rec->bytes) >> 1));
    Put16(rec->bytes + 0xc, (int16_t)g_shellPartRatingBase[spec->type]);
    memcpy(rec->bytes + 8, spec->attach, 4);
    model = m_app->PartModel(Get16(rec->bytes) >> 1);
    if (model->IsTwin())
        Put16(rec->bytes, (int16_t)((Get16(rec->bytes) & 0xfffe) | (model->A() == spec->model ? 1 : 0)));
    count = spec->model->TypeCount();
    for (int i = 0; i < count; i++) {
        ShellPartNode *part;
        ShellNode *node;

        if (spec->parent == nullptr)
            Unload();
        else
            DropAt(spec->parent, spec->attach[i]);
        part = new ShellPartNode();
        part->attach = spec->attach[i];
        part->parent = spec->parent;
        part->type = spec->type;
        part->itemType = spec->model->Type(i);
        part->amount = Get16(rec->bytes + 0xc);
        part->word = (uint32_t)Get32(rec->bytes + 0xe);
        part->rec = rec;
        part->written = 0;
        part->ring = nullptr;
        if (i == 0)
            first = part;
        else
            part->ring = previous;
        if (part->parent == nullptr) {
            const ShellPartModel *place = &g_shellPartModels[spec->type];

            m_place[0] = Bits(place->x);
            m_place[1] = Bits(place->y);
            m_place[2] = Bits((float)((double)place->z * 1.5));   /* x87: z * 1.5 rounded to float */
            part->model = new ShellGearModel(spec->model, nullptr, -1);
            part->model->SetPlace(m_place[0], m_place[1], m_place[2]);
            m_vdf = part->model->Vdf();
        } else {
            ShellGearModel *parentModel = PartOf(part->parent)->model;

            if (count == 1)
                part->model = new ShellGearModel(spec->model, parentModel, part->attach);
            else
                part->model = new ShellGearModel(spec->model, i, parentModel, part->attach);
        }
        m_parts->InsertAfter(part);
        node = Node_New(part);
        if (part->parent == nullptr)
            m_root = node;
        else
            Node_AddChildren(part->parent, node);
        previous = part;
    }
    m_records.InsertAfter(rec);
    if (first != nullptr)
        first->ring = previous;
    return first;
}

/*
 * FUNCTION: HGSHELL 0x100bf0a6: the parts of the tree from node on (its children and the siblings after it) freed:
 * each node's data taken out of the part list (its record out of the record list and freed, its model freed) and
 * freed; the node's data cleared
 */
void ShellView3D::FreeParts(ShellNode *node)
{
    ShellPartNode *part;
    int found;

    if (node == nullptr)
        return;
    FreeParts(node->next);
    FreeParts(node->first);
    part = PartOf(node);
    found = m_parts->First();
    while (found != 0 && m_parts->Get() != part)
        found = m_parts->Next();
    if (found != 0) {
        ShellPartRec *rec = part->rec;

        found = m_records.First();
        while (found != 0 && m_records.Get() != rec)
            found = m_records.Next();
        if (found != 0)
            delete static_cast<ShellPartRec *>(m_records.Remove());
        m_parts->Remove();
        delete part->model;
        delete part;
    }
    node->data = nullptr;
}

/*
 * FUNCTION: HGSHELL 0x100bf1dd: with parts on the model: without a parent the whole model dropped (the template's
 * items cleared, the tree freed, no template, the record list emptied); else the parent's child on the attach point
 * taken out of the tree and freed
 */
void ShellView3D::DropAt(ShellNode *parent, int attach)
{
    if (m_records.Count() == 0)
        return;
    if (parent == nullptr) {
        if (m_vdf != nullptr)     /* the port's: see the top */
            Gdf_ClearItem(m_vdf->items, m_vdf->items);
        FreeParts(m_root);
        Node_Delete(m_root);
        m_root = nullptr;
        m_vdf = nullptr;
        m_records.Clear();
    } else {
        for (ShellNode *child = parent->first; child != nullptr; child = child->next) {
            if (PartOf(child)->attach == attach) {
                Node_Unlink(child);
                FreeParts(child);
                Node_Delete(child);
                break;
            }
        }
    }
}

/* FUNCTION: HGSHELL 0x100c09f3: the node at number index of the tree walked from node (itself, its children, then
 * the siblings after it), *at counting */
static ShellNode *NodeAt(ShellNode *node, int index, int *at)
{
    ShellNode *found;

    if (node == nullptr)
        return nullptr;
    if (index == *at)
        return node;
    (*at)++;
    found = NodeAt(node->first, index, at);
    if (found == nullptr)
        found = NodeAt(node->next, index, at);
    return found;
}

/* FUNCTION: HGSHELL 0x100c09b6: the node of number index (null for a negative one) */
static ShellNode *NodeAtIndex(ShellNode *root, int index)
{
    int at = 0;

    if (index < 0)
        return nullptr;
    return NodeAt(root, index, &at);
}

/* FUNCTION: HGSHELL 0x100c0349: 1 when target is in the tree walked from node, *at its number */
static int FindNode(const ShellNode *node, const ShellNode *target, int *at)
{
    int found;

    if (node == nullptr)
        return 0;
    if (node == target)
        return 1;
    (*at)++;
    found = FindNode(node->first, target, at);
    if (found == 0)
        found = FindNode(node->next, target, at);
    return found;
}

/* FUNCTION: HGSHELL 0x100c0312: the number of node in the tree, -1 when it is null or not in it */
static int NodeIndex(const ShellNode *root, const ShellNode *node)
{
    int at = 0;

    if (node != nullptr && FindNode(root, node, &at) != 0)
        return at;
    return -1;
}

/*
 * FUNCTION: HGSHELL 0x100c0a61: the model built from the gear file's model data: its first two bytes kept, then each
 * 0x12-byte record (the type << 1 with the twin bit, the parent's number, the attach points, the amount and word)
 * made a part (0x100bec8a) of the type's model (a twin's first or second by the bit), on the parent of that number;
 * the part's nodes and record get the record's amount and word; the template's head becomes the file's
 */
void ShellView3D::BuildModel(const ShellGdf *gdf)
{
    const uint8_t *data = gdf->extra;
    int count;

    if (data == nullptr || gdf->extraSize < 2)   /* the port's: 1.2 read whatever was there */
        return;
    count = (int)((gdf->extraSize - 2) / 0x12);
    memcpy(m_dataHead, data, 2);
    data += 2;
    for (int i = 0; i < count; i++) {
        uint8_t rec[0x12];
        ShellPartSpec spec;
        ShellPartNode *first;
        ShellPartNode *part;

        memcpy(rec, data, 0x12);
        data += 0x12;
        spec.model = m_app->PartModel(Get16(rec) >> 1);
        if (spec.model == nullptr)       /* the port's: a type without a model is left out */
            continue;
        if (spec.model->IsTwin())
            spec.model = (Get16(rec) & 1) == 0 ? spec.model->B() : spec.model->A();
        spec.parent = NodeAtIndex(m_root, Get16(rec + 2));
        memcpy(spec.attach, rec + 8, 4);
        spec.type = Get16(rec) >> 1;
        first = AddPart(&spec);
        part = first;
        do {
            part->word = (uint32_t)Get32(rec + 0xe);
            part->amount = Get16(rec + 0xc);
            part = part->ring;
        } while (part != first);
        memcpy(first->rec->bytes + 0xe, rec + 0xe, 4);
        memcpy(first->rec->bytes + 0xc, rec + 0xc, 2);
    }
    if (m_vdf != nullptr)
        memcpy(m_vdf->head, gdf->head, 0x88);
}

/*
 * FUNCTION: HGSHELL 0x100c4588: with a model, the camera made ready for picking as for a draw (the drawing surface
 * record and the camera's clip rectangle the view's rectangle, its viewport, the screen's sizes, its matrix made and
 * made current, as 0x100c4a40 does), then every part node's scene nodes' world matrices made again (Node_Update) and
 * their models' world places with them (Node_TransformMesh)
 */
void ShellView3D::PrepareCamera()
{
    if (m_root == nullptr)
        return;
    {
        int32_t left = m_display->Left();
        int32_t top = m_display->Top();
        ShellSurface *image = m_display->Surface();    /* the menu surface (0x10032deb) */
        ShellView *screen = static_cast<ShellView *>(m_screenRect);
        uint8_t *camera = static_cast<uint8_t *>(m_camera);
        uint8_t *sizes = static_cast<uint8_t *>(m_screenSizes);
        const ShellSurface *record = image;

        screen->surface = image;
        screen->x0 = left + m_rect.left;
        screen->y0 = top + m_rect.top;
        screen->x1 = left + m_rect.right;
        screen->y1 = top + m_rect.bottom;
        Put32(camera + 0x2c, left);
        Put32(camera + 0x34, top);
        Put32(camera + 0x30, left + m_rect.right - m_rect.left);
        Put32(camera + 0x38, top + m_rect.bottom - m_rect.top);
        Put32(camera + 0x4c, 0);
        Put32(camera + 0x50, 0);
        Camera_Viewport(camera);
        Put32(sizes + 4, record->maxX + 1);
        Put32(sizes + 8, record->maxY + 1);
        Put32(sizes + 0xc, (int32_t)(uintptr_t)record->bits);   /* the port's renderer does not read it */
        Put32(sizes + 0x10, m_rect.left);
        Put32(sizes + 0x14, m_rect.top);
        Put32(sizes + 0x18, m_rect.right);
        Put32(sizes + 0x1c, m_rect.bottom);
        Camera_BuildMatrix(camera);
        Camera_MakeCurrent(camera);
    }
    m_parts->First();
    do {
        ShellPartNode *part = static_cast<ShellPartNode *>(m_parts->Get());
        int count;

        if (part == nullptr)
            break;
        count = part->model->NodeCount();
        for (int i = 0; i < count; i++) {
            HgNode *node = part->model->NodeAt(i);

            if (node == nullptr)        /* the port's: see the top */
                continue;
            node->flags |= 1;
            Lib3d::Node_Update(node);
            if (node->object != nullptr)
                Lib3d::Node_TransformMesh(node->object);
        }
    } while (m_parts->Next() != 0);
}

/* the port's: a logged draw's set-up (diag3d.h): the view, the camera after Camera_MakeCurrent, the gear's place, the
   chassis' scene node and its model's bounds in the world */
void ShellView3D::LogDraw(HgNode *root)
{
    const Lib3d::Camera *camera = static_cast<const Lib3d::Camera *>(m_camera);
    const ShellSurface *surface = m_display->Surface();
    float place[3];
    int32_t count = 0;

    memcpy(place, m_place, sizeof(place));
    if (m_parts->First() != 0)
        do
            count++;
        while (m_parts->Next() != 0);
    Diag3d_Log("draw: view rect %d,%d..%d,%d, display offset %d,%d, picture %dx%d, parts %d", m_rect.left, m_rect.top,
               m_rect.right, m_rect.bottom, m_display->Left(), m_display->Top(),
               surface != nullptr ? surface->maxX + 1 : -1, surface != nullptr ? surface->maxY + 1 : -1, count);
    Diag3d_Log("draw: camera at %g,%g,%g angles %g,%g,%g fov %g, near %g far %g, clip x %d..%d y %d..%d, centre "
               "%d,%d, scale %g,%g",
               camera->x, camera->y, camera->z, camera->rot[0], camera->rot[1], camera->rot[2], camera->fov,
               camera->nearRange, camera->farPlane, camera->clipLeft, camera->clipRight, camera->clipTop,
               camera->clipBottom, camera->centreX, camera->centreY, camera->projScaleX, camera->projScaleY);
    Diag3d_Log("draw: gear place %g,%g,%g; chassis node at %g,%g,%g", place[0], place[1], place[2], root->world[9],
               root->world[10], root->world[11]);
    if (root->object != nullptr)
        Diag3d_Log("draw: chassis model centre %g,%g,%g radius %g, flags %x / %x", root->object->centre[0],
                   root->object->centre[1], root->object->centre[2], root->object->radius,
                   (unsigned)root->object->flags, (unsigned)root->object->flags2);
    else
        Diag3d_Log("draw: the chassis node carries no model");
}

/*
 * FUNCTION: HGSHELL 0x100c4a40: with a model and the display ready: the library's drawing surface record set to the
 * view's rectangle (in the screen), the camera's clip rectangle to the same, its viewport made (Camera_Viewport), the
 * screen's sizes recorded, the camera's matrix made and made current, then the chassis' scene tree updated and drawn
 * (0x10047189 with the 3D-card flag clear: drawn at once) and the 3D driver's frame end (see the top)
 */
void ShellView3D::DrawModel()
{
    int logged = Diag3d_BeginDraw();     /* the port's: diag3d.h */

    if (logged != 0 && (m_root == nullptr || m_display->Ready() == 0))
        Diag3d_Log("draw: skipped (model %s, display %s)", m_root == nullptr ? "none" : "set",
                   m_display->Ready() == 0 ? "not ready" : "ready");
    if (m_root == nullptr || m_display->Ready() == 0)
        return;
    {
        int32_t left = m_display->Left();
        int32_t top = m_display->Top();
        ShellSurface *image = m_display->Surface();    /* the menu surface (0x10032deb) */
        ShellView *screen = static_cast<ShellView *>(m_screenRect);
        uint8_t *camera = static_cast<uint8_t *>(m_camera);
        uint8_t *sizes = static_cast<uint8_t *>(m_screenSizes);
        const ShellSurface *record = image;
        HgNode *root;

        screen->surface = image;
        screen->x0 = left + m_rect.left;
        screen->y0 = top + m_rect.top;
        screen->x1 = left + m_rect.right;
        screen->y1 = top + m_rect.bottom;
        Put32(camera + 0x2c, left);
        Put32(camera + 0x34, top);
        Put32(camera + 0x30, left + m_rect.right - m_rect.left);
        Put32(camera + 0x38, top + m_rect.bottom - m_rect.top);
        Put32(camera + 0x4c, 0);
        Put32(camera + 0x50, 0);
        Camera_Viewport(camera);
        Put32(sizes + 4, record->maxX + 1);
        Put32(sizes + 8, record->maxY + 1);
        Put32(sizes + 0xc, (int32_t)(uintptr_t)record->bits);   /* the port's renderer does not read it */
        Put32(sizes + 0x10, m_rect.left);
        Put32(sizes + 0x14, m_rect.top);
        Put32(sizes + 0x18, m_rect.right);
        Put32(sizes + 0x1c, m_rect.bottom);
        Camera_BuildMatrix(camera);
        Camera_MakeCurrent(camera);
        root = PartOf(m_root)->model->Root();
        if (root == nullptr) {   /* the port's: a chassis without nodes */
            if (logged != 0)
                Diag3d_Log("draw: skipped (the chassis has no scene node)");
            return;
        }
        root->flags |= 1;
        Lib3d::Node_Update(root);
        if (logged != 0)
            LogDraw(root);
        ShellEngine_SetPalette(m_display->Surface()->colours);
        {
            uint32_t before = Diag3d_Sum(m_display->Surface(), &m_rect);

            Lib3d::Scene_DeferTreeAt(root);
            ShellEngine_RenderRefresh(m_display->Surface(), &m_rect);
            Diag3d_EndDraw(m_display->Surface(), &m_rect, before);
        }
    }
}

/*
 * FUNCTION: HGSHELL 0x100c1205: with the display ready, the picked part drawn as lines (render options draw mode 4,
 * view mode 2 meanwhile): a picked attach point's model alone, else each of the picked part's nodes' models; then (the
 * port's) into the picture as the model (see the top)
 */
void ShellView3D::DrawPickedPart()
{
    Lib3d::RenderOptions *options = static_cast<Lib3d::RenderOptions *>(m_options);
    uint32_t drawMode;
    uint32_t viewMode;

    if (m_display->Ready() == 0)
        return;
    if (m_pickedNode == nullptr) {
        ShellPartNode *part = m_picked;

        if (part == nullptr)
            return;
        drawMode = options->drawMode;
        viewMode = options->viewMode;
        options->viewMode = 2;
        options->drawMode = 4;
        do {
            part->model->DrawPicked();
            part = part->ring;
        } while (part != m_picked);
        options->drawMode = drawMode;
        options->viewMode = viewMode;
    } else {
        ModelObject list;
        ModelObject *model = static_cast<HgNode *>(m_pickedNode)->object;

        drawMode = options->drawMode;
        viewMode = options->viewMode;
        options->viewMode = 2;
        options->drawMode = 4;
        memset(&list, 0, sizeof(list));   /* a list record (1.2: 0x24 bytes): +8 and +0x20 the model */
        list.cellNext = model;
        list.list2Next = model;
        Lib3d::Model_SetOwner(model, nullptr);
        Lib3d::Scene_DeferList(&list);
        Lib3d::Model_SetOwner(model, static_cast<HgNode *>(m_pickedNode));
        options->drawMode = drawMode;
        options->viewMode = viewMode;
    }
    ShellEngine_RenderRefresh(m_display->Surface(), &m_rect);
}

/* FUNCTION: HGSHELL 0x100c0121: the item of the ODF tree's attach point attach (its number among the empty nodes and
 * groups, counted in *at), walking the tree from node and the items from item side by side */
static uint8_t *AttachItem(ShellNode *node, uint8_t *items, uint8_t *item, int *at, int attach)
{
    uint8_t *found;

    if (node == nullptr)
        return nullptr;
    if (node->data == nullptr) {
        (*at)++;
        if (*at == attach + 1)
            return item;
        return AttachItem(node->next, items, ItemLink(items, item, 0x54), at, attach);
    }
    found = AttachItem(node->first, items, ItemLink(items, item, 0x78), at, attach);
    if (found == nullptr)
        found = AttachItem(node->next, items, ItemLink(items, item, 0x54), at, attach);
    return found;
}

/* an item filled from a part object (its model kind +0x11, name, six names, 0x2c bytes and attach points) */
static void FillItem(uint8_t *item, const ShellOdf *odf)
{
    int32_t count = odf->AttachCount();

    memcpy(item + 0x10, odf->rec + 0x11, 4);
    strcpy(reinterpret_cast<char *>(item + 0x14), reinterpret_cast<const char *>(odf->rec));
    memcpy(item + 0x7c, odf->rec + 0x15, 0xc0);
    memcpy(item + 0x13c, odf->rec + 0xd5, 0x2c);
    memset(item + 0x168, 0, 0x2d0);
    if (count > 10)
        count = 10;     /* the port's: see the top */
    if (count > 0 && odf->attach != nullptr)
        memcpy(item + 0x168, odf->attach, (size_t)count * 0x48);
}

/*
 * FUNCTION: HGSHELL 0x100bfa60: the items of the part's ODF tree from odf on, walking the template's items from item
 * side by side: an empty node's item gets no name; an object's item its item type (+8) and model kind (+0x10) by
 * the object's item type, a weapon mount's (by the part's item type there) its first child filled from the weapon
 * mount object (in use, +4 = 1), then the object's name, names, bytes and attach points; a part of types 0x79 ..
 * 0x7b (the engine weapons) takes the engine weapon mount POF_EWEN (item type 0x37, in use) instead.
 */
void ShellView3D::MakeItems(const ShellPartNode *part, ShellNode *odfNode, uint8_t *items, uint8_t *item)
{
    const ShellOdf *odf;

    if (odfNode == nullptr || odfNode->data == nullptr) {
        if (odfNode != nullptr) {
            if (item != nullptr)
                memset(item + 0x14, 0, 0x20);
            MakeItems(part, odfNode->first, items, ItemLink(items, item, 0x78));
            MakeItems(part, odfNode->next, items, ItemLink(items, item, 0x54));
        }
        return;
    }
    odf = static_cast<const ShellOdf *>(odfNode->data);
    if (item != nullptr) {
        if (part->type == 0x79 || part->type == 0x7a || part->type == 0x7b) {
            const ShellOdf *mount = m_app->Pof(3);

            if (mount != nullptr) {
                FillItem(item, mount);
                Put32(item + 8, 0x37);
                Put32(item + 4, 1);
            }
        } else {
            int32_t type = odf->ItemType();
            const ShellOdf *mount = nullptr;
            int32_t mountType = 0;

            switch (type) {
            case 1: case 2:
                Put32(item + 8, type);
                Put32(item + 0x10, 2);
                break;
            case 3:
                Put32(item + 8, type);
                Put32(item + 0x10, 1);
                break;
            case 5: case 6: case 7: case 8: case 9: case 10: case 0xb: case 0xc:
                Put32(item + 8, type);
                Put32(item + 0x10, 4);
                break;
            case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x13: case 0x14:
                Put32(item + 8, type);
                Put32(item + 0x10, 3);
                break;
            case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1a: case 0x4a: case 0x4c: case 0x4d:
            case 0x50: case 0x51: case 0x54: case 0x56: case 0x57: case 0x5a: case 0x5b:
                Put32(item + 8, type);
                Put32(item + 0x10, 6);
                break;
            case 0x1b: case 0x1c: case 0x1d: case 0x1e: case 0x1f: case 0x4b: case 0x4e: case 0x4f: case 0x52:
            case 0x53: case 0x55: case 0x58: case 0x59: case 0x5c: case 0x5d:
                Put32(item + 8, type);
                Put32(item + 0x10, 5);
                break;
            case 0x20:
                Put32(item + 8, type);
                Put32(item + 0x10, 7);
                break;
            case 0x21: case 0x22: case 0x23: case 0x24: case 0x25: case 0x48:
                if (part->itemType == 0x21 || part->itemType == 0x48) {
                    Put32(item + 8, 0x21);
                    Put32(item + 0x10, 0xe);
                    mount = m_app->Pof(6);
                    mountType = 0x38;
                } else if (part->itemType == 0x22) {
                    Put32(item + 8, 0x22);
                    Put32(item + 0x10, 0x10);
                    mount = m_app->Pof(5);
                    mountType = 0x39;
                } else if (part->itemType == 0x23) {
                    Put32(item + 8, 0x23);
                    Put32(item + 0x10, 0xd);
                    mount = m_app->Pof(8);
                    mountType = 0x3a;
                } else if (part->itemType == 0x24) {
                    Put32(item + 8, 0x24);
                    Put32(item + 0x10, 0xf);
                    mount = m_app->Pof(7);
                    mountType = 0x3b;
                }
                break;
            case 0x26:
                Put32(item + 8, 0x26);
                Put32(item + 0x10, 0xb);
                mount = m_app->Pof(0);
                mountType = 0x35;
                break;
            case 0x27:
                Put32(item + 8, 0x27);
                Put32(item + 0x10, 9);
                mount = m_app->Pof(1);
                mountType = 0x34;
                break;
            case 0x29:
                Put32(item + 8, 0x29);
                Put32(item + 0x10, 0xc);
                mount = m_app->Pof(4);
                mountType = 0x37;
                break;
            case 0x2a: case 0x2b:
                Put32(item + 8, 0x2a);
                Put32(item + 0x10, 10);
                mount = m_app->Pof(4);
                mountType = 0x36;
                break;
            case 0x2c:
                Put32(item + 8, 0x2c);
                Put32(item + 0x10, 8);
                mount = m_app->Pof(2);
                mountType = 0x33;
                break;
            default:
                break;
            }
            if (mount != nullptr) {
                uint8_t *child = ItemLink(items, item, 0x78);

                if (child != nullptr) {
                    FillItem(child, mount);
                    Put32(child + 8, mountType);
                    Put32(child + 4, 1);
                }
            }
            /* the object's own (the model kind set above stays: FillItem's +0x10 is the mount's) */
            {
                int32_t kind = Get32(item + 0x10);

                FillItem(item, odf);
                Put32(item + 0x10, kind);
            }
        }
    }
    MakeItems(part, odfNode->first, items, ItemLink(items, item, 0x78));
    MakeItems(part, odfNode->next, items, ItemLink(items, item, 0x54));
}

/*
 * FUNCTION: HGSHELL 0x100bf681: the parts of the model tree from node on written (each the next record of parts,
 * cleared, made by the part type's class: chassis, engine, left / right arm by the object's item type 6, left / right
 * leg by 0x17, head, or a weapon with its code from the object's item type; with the model data's two bytes), the
 * template's items from item filled from the part's ODF tree (0x100bfa60), then each child part on the item of its
 * attach point
 */
void ShellView3D::MakeParts(ShellNode *node, uint8_t *items, uint8_t *item, uint8_t *parts, int *count)
{
    const ShellPartNode *part = PartOf(node);
    ShellNode *tree = part->model->Tree();
    const ShellOdf *odf = static_cast<const ShellOdf *>(tree->data);
    int32_t odfType = odf != nullptr ? odf->ItemType() : 0;
    uint8_t *rec = parts + *count * 0x6c;
    int a = m_dataHead[1];
    int b = m_dataHead[0];

    memset(rec, 0, 0x6c);
    switch (Gdf_PartClass(part->type)) {
    case 0:
        Part_MakeChassis(rec, part->type, part->word, part->amount, a, b);
        break;
    case 1:
        Part_MakeEngine(rec, part->type, part->word, part->amount, a, b);
        break;
    case 2:
        if (odfType == 6)
            Part_MakeLeftArm(rec, part->type, part->word, part->amount, a, b);
        else
            Part_MakeRightArm(rec, part->type, part->word, part->amount, a, b);
        break;
    case 3:
        if (odfType == 0x17)
            Part_MakeLeftLeg(rec, part->type, part->word, part->amount, a, b);
        else
            Part_MakeRightLeg(rec, part->type, part->word, part->amount, a, b);
        break;
    case 4:
        Part_MakeKind2(rec, part->type, part->word, part->amount, a, b);
        break;
    case 5: {
        int code = 0;   /* 1.2 left it unset for other item types */

        if (part->type == 0x79 || part->type == 0x7a || part->type == 0x7b) {
            code = 0xc;
        } else {
            switch (odfType) {
            case 0x21: case 0x48: code = 0xe; break;
            case 0x22: code = 0x10; break;
            case 0x23: code = 0xd; break;
            case 0x24: code = 0xf; break;
            case 0x26: code = 0xb; break;
            case 0x27: code = 9; break;
            case 0x29: code = 0xc; break;
            case 0x2a: case 0x2b: code = 10; break;
            case 0x2c: code = 8; break;
            default: break;
            }
        }
        Part_MakeWeapon(rec, part->type, part->word, part->amount, code, a, b);
        break;
    }
    default:
        break;
    }
    MakeItems(part, tree, items, item);
    (*count)++;
    for (ShellNode *child = node->first; child != nullptr; child = child->next) {
        int at = 0;

        MakeParts(child, items, AttachItem(tree, items, item, &at, PartOf(child)->attach), parts, count);
    }
}

/* FUNCTION: HGSHELL 0x100c03b9: the records of the parts of the tree from node on written to *out (each part once,
 * with its node's amount and word; its other nodes marked written), then its children, then its siblings */
static void WriteRecords(ShellNode *node, uint8_t **out)
{
    ShellPartNode *part;

    if (node == nullptr)
        return;
    part = PartOf(node);
    if (part->written == 0) {
        ShellPartNode *at = part;

        Put16(part->rec->bytes + 0xc, part->amount);
        Put32(part->rec->bytes + 0xe, (int32_t)part->word);
        memcpy(*out, part->rec->bytes, 0x12);
        Put32(*out + 4, 0);         /* 1.2: the parent node's pointer (see the top) */
        *out += 0x12;
        do {
            at->written = 1;
            at = at->ring;
        } while (at != part);
    }
    WriteRecords(node->first, out);
    WriteRecords(node->next, out);
}

/* FUNCTION: HGSHELL 0x100c025b: the model data written to out: each record's parent number set, the two bytes, then
 * the parts' records in the tree's order (0x100c03b9) */
void ShellView3D::WriteModelData(uint8_t *out)
{
    int more = m_records.First();

    while (more != 0) {
        ShellPartRec *rec = static_cast<ShellPartRec *>(m_records.Get());

        Put16(rec->bytes + 2, (int16_t)NodeIndex(m_root, rec->parent));
        more = m_records.Next();
    }
    memcpy(out, m_dataHead, 2);
    out += 2;
    more = m_parts->First();
    while (more != 0) {
        static_cast<ShellPartNode *>(m_parts->Get())->written = 0;
        more = m_parts->Next();
    }
    WriteRecords(m_root, &out);
}

/* ---------------------------------------------------------------- the gear model item */

/* FUNCTION: HGSHELL 0x100c6faf: no rectangle, a part list, nothing else */
ShellGearModelItem::ShellGearModelItem(HGApp *app)
{
    m_app = app;
    m_display = app->Display();
    m_vdf = nullptr;
    m_rect.left = 0;
    m_rect.top = 0;
    m_rect.right = 0;
    m_rect.bottom = 0;
    m_parts = new ShellList();
}

/* FUNCTION: HGSHELL 0x100c7135 */
int ShellGearModelItem::HitTest(int x, int y)
{
    (void)x;
    (void)y;
    return 0;
}

/*
 * FUNCTION: HGSHELL 0x100c7161: the model built from a session's gear record's model data (Launch: each player's
 * "H1" record): the model unloaded (slot 0x50), the first two bytes kept, then each 0x12-byte record made a part on
 * the parent of its number as BuildModel's (0x100c0a61), its nodes given the record's amount and word; unlike
 * BuildModel the part's record and the template's head are left as made. A type without a model is left out and
 * data shorter than two bytes builds nothing, as in BuildModel (1.2 read through null / counted with an unsigned
 * size).
 */
void ShellGearModelItem::LoadData(int32_t size, const uint8_t *data)
{
    int count;

    Unload();
    if (data == nullptr || size < 2)
        return;
    count = (int)((uint32_t)(size - 2) / 0x12);
    memcpy(m_dataHead, data, 2);
    data += 2;
    for (int i = 0; i < count; i++) {
        uint8_t rec[0x12];
        ShellPartSpec spec;
        ShellPartNode *first;
        ShellPartNode *part;

        memcpy(rec, data, 0x12);
        data += 0x12;
        spec.model = m_app->PartModel(Get16(rec) >> 1);
        if (spec.model == nullptr)
            continue;
        if (spec.model->IsTwin())
            spec.model = (Get16(rec) & 1) == 0 ? spec.model->B() : spec.model->A();
        spec.parent = NodeAtIndex(m_root, Get16(rec + 2));
        memcpy(spec.attach, rec + 8, 4);
        spec.type = Get16(rec) >> 1;
        first = AddPart(&spec);
        part = first;
        do {
            part->word = (uint32_t)Get32(rec + 0xe);
            part->amount = Get16(rec + 0xc);
            part = part->ring;
        } while (part != first);
    }
}

/*
 * FUNCTION: HGSHELL 0x100c72ba: with a model, the gear written as the gear file path: the template's items cleared,
 * the parts (a GEAR.VDF gear's own; a Mammoth's or Naga's six more: engine, both arms, both legs and head of types
 * 0x17 / 0x37 / 0x47 / 0x27, Naga 0x1f / 0x3f / 0x4f / 0x2f) and the items made from the model tree (0x100bf681),
 * the tail (version 2, the path as the gear's name, the part count, 1, the side: 0 for side 1, the skill bits' three
 * fields), then the file (head, items, tail, parts; no model data)
 */
void ShellGearModelItem::WriteGear(const HgString *path, uint32_t skills, int side)
{
    int own = m_parts->Count();     /* 1.2: the part list's (+0x1c): one part per part node, as 0x100bf681 makes */
    int total;
    int count = 0;
    uint8_t *parts;
    uint8_t *items;
    char name[0x100];

    if (own == 0 || m_vdf == nullptr)      /* the port's: see the top */
        return;
    items = m_vdf->items;
    Gdf_ClearItem(items, items);
    switch (m_app->GearKind(m_vdf)) {
    case 2:
        total = own + 6;
        parts = new uint8_t[(size_t)total * 0x6c];
        memset(parts, 0, (size_t)total * 0x6c);
        Part_MakeEngine(parts + own * 0x6c, 0x17, Part_NewWord(0x17), 200, m_dataHead[1], m_dataHead[0]);
        Part_MakeLeftArm(parts + (own + 1) * 0x6c, 0x37, Part_NewWord(0x37), 0xaf, m_dataHead[1], m_dataHead[0]);
        Part_MakeRightArm(parts + (own + 2) * 0x6c, 0x37, Part_NewWord(0x37), 0xaf, m_dataHead[1], m_dataHead[0]);
        Part_MakeLeftLeg(parts + (own + 3) * 0x6c, 0x47, Part_NewWord(0x47), 0xaa, m_dataHead[1], m_dataHead[0]);
        Part_MakeRightLeg(parts + (own + 4) * 0x6c, 0x47, Part_NewWord(0x47), 0xaa, m_dataHead[1], m_dataHead[0]);
        Part_MakeKind2(parts + (own + 5) * 0x6c, 0x27, Part_NewWord(0x27), 0x19, m_dataHead[1], m_dataHead[0]);
        break;
    case 3:
        total = own + 6;
        parts = new uint8_t[(size_t)total * 0x6c];
        memset(parts, 0, (size_t)total * 0x6c);
        Part_MakeEngine(parts + own * 0x6c, 0x1f, Part_NewWord(0x1f), 0x10e, m_dataHead[1], m_dataHead[0]);
        Part_MakeLeftArm(parts + (own + 1) * 0x6c, 0x3f, Part_NewWord(0x3f), 0xaf, m_dataHead[1], m_dataHead[0]);
        Part_MakeRightArm(parts + (own + 2) * 0x6c, 0x3f, Part_NewWord(0x3f), 0xaf, m_dataHead[1], m_dataHead[0]);
        Part_MakeLeftLeg(parts + (own + 3) * 0x6c, 0x4f, Part_NewWord(0x4f), 0xaa, m_dataHead[1], m_dataHead[0]);
        Part_MakeRightLeg(parts + (own + 4) * 0x6c, 0x4f, Part_NewWord(0x4f), 0xaa, m_dataHead[1], m_dataHead[0]);
        Part_MakeKind2(parts + (own + 5) * 0x6c, 0x2f, Part_NewWord(0x2f), 0x19, m_dataHead[1], m_dataHead[0]);
        break;
    default:    /* 1 (GEAR.VDF); 1.2 left an unknown template's count and parts unset */
        total = own;
        parts = new uint8_t[(size_t)total * 0x6c];
        break;
    }
    MakeParts(m_root, items, items, parts, &count);
    Put32(m_tail, 2);
    memset(name, 0, sizeof(name));
    path->ToBytes(name);
    memcpy(m_tail + 4, name, 0x20);     /* 1.2 wrote the whole string there */
    Put32(m_tail + 0x24, total);
    Put32(m_tail + 0x2c, side != 1 ? 1 : 0);
    Put32(m_tail + 0x28, 1);
    Put32(m_tail + 0x30, (int32_t)(skills & 0xf));
    Put32(m_tail + 0x34, (int32_t)((int32_t)skills >> 4 & 0xff));
    Put32(m_tail + 0x38, (int32_t)skills >> 0xc);
    Gdf_Write(path->ToBytes(), m_vdf->head, items, m_tail, parts, 0, nullptr);
    delete[] parts;
}
