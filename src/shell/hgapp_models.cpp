/*
 * HGApp's gear models (hgapp.h; 1.2 hgshell.dll 0x1012b93c, 0x1013281e .. 0x101367f8, 0x1013804f, 0x10139030,
 * 0x10139067): the 3D library's look lists, the gear templates and the part types' model templates, each a tree of
 * ODF part objects (named by the type's model base name and a piece suffix) made into a gear model (model3d.h).
 * Deviations: a missing object is not read through (1.2 crashed on the weapon
 * types' and the Mammoth's / Naga's attach records).
 */
#include <cstdio>
#include <cstring>

#include "gear.h"
#include "gearmodel.h"
#include "hgapp.h"
#include "lib3d.h"
#include "model3d.h"
#include "shellnet.h"

extern "C" {
#include "../platform/plat.h"
}

/* 0x1012b93c's names: the texture look lists (.TLT, read first), then the material look lists (.MLT) */
static const char *const kTextureLooks[164] = {
    "antelope", "areslshp", "areslwrk", "aresship", "areswrck", "artillry", "behemoth", "bigheads", "bmamba_1",
    "boulders", "cheetah1", "cheetak1", "dustystr", "dwnstill", "fiveton1", "fueltank", "generics", "gila_001",
    "gmamba_1", "grizzly1", "hunter_1", "hunterx1", "iguana01", "jager_01", "jaguar_1", "kingcbr1", "klemm001",
    "kodiak_1", "landbrdg", "m01_grnd", "m01table", "m02table", "m15_grnd", "m17table", "m18table", "m19_grnd",
    "mammoth1", "mundepot", "murdock1", "ninfant1", "o6genbld", "o6hosta1", "oalwreck", "oaquadam", "obacchus",
    "obagosnd", "obaracks", "obarrel_", "obhanger", "obrdg19a", "obrdg19b", "obridge2", "obstacle", "obunkers",
    "ocactus_", "ocargopl", "ocato9ta", "ocitysgn", "ocommhub", "ocontowr", "ocorvett", "ocoverme", "ocraneng",
    "ocuplink", "odacrtlz", "odafence", "odebris_", "odracov1", "odwnorca", "oflagpol", "odraptor", "ofueltnk",
    "ofukallr", "ofuklemm", "ogearbay", "ogtower1", "ohangarc", "ohangaro", "oheadqtr", "ohelipad", "ohostage",
    "ojeepa__", "olnbrm20", "olndmine", "olsrsnsr", "om01wall", "oms6town", "omundump", "ooaktree", "oobstc19",
    "opeacerv", "opinetre", "oprheadq", "oradioan", "orcatrn1", "orunway_", "orunways", "osandbag", "osandcty",
    "osatante", "oshrub__", "osmltown", "ospire_a", "ospire_b", "osptlght", "oswngst1", "otentbob", "otimfart",
    "otnnum19", "otrain19", "otunnm19", "ouplnkbb", "owtowera", "quetzal1", "radioant", "rectrail", "redjackt",
    "refugee1", "rmiss1o1", "rmiss1o2", "rmiss1o3", "rmiss1o4", "rmiss1o5", "rmiss1o6", "rmiss1o7", "rmiss1o8",
    "rmiss1o9", "rmiss1ox", "rmiss2o1", "rmiss2o2", "rmiss2o3", "rmiss2o4", "rmiss2o5", "rmiss2o6", "rmiss2o7",
    "rmiss2o8", "rmiss2o9", "rmiss2ox", "rmiss3o1", "rmiss3o2", "rmiss3o4", "rmiss3o5", "rmiss4o1", "rmiss4o2",
    "rmiss4o3", "rmiss4o4", "rmiss4o5", "scorpion", "sinfant1", "skinnear", "snnaga01", "spitcobr", "tankerm1",
    "titan001", "v76artms", "v79hun01", "v80rptor", "v811full", "vigilenc", "visigoth", "walfish1", "weapons1",
    "gearxpl1", "ormg_geo",
};
static const char *const kMaterialLooks[163] = {
    "antelope", "areslshp", "areslwrk", "aresship", "areswrck", "artillry", "behemoth", "bigheads", "bmamba_1",
    "boulders", "cheetah1", "cheetak1", "dustystr", "dwnstill", "fiveton1", "fueltank", "generics", "gila_001",
    "gmamba_1", "grizzly1", "hunter_1", "hunterx1", "iguana01", "jager_01", "jaguar_1", "kingcbr1", "klemm001",
    "kodiak_1", "landbrdg", "m01_grnd", "m01table", "m02table", "m15_grnd", "m17table", "m18table", "m19_grnd",
    "mammoth1", "mundepot", "murdock1", "ninfant1", "o6genbld", "o6hosta1", "oalwreck", "oaquadam", "obacchus",
    "obagosnd", "obaracks", "obarrel_", "obhanger", "obrdg19a", "obrdg19b", "obridge2", "obstacle", "obunkers",
    "ocactus_", "ocargopl", "ocato9ta", "ocitysgn", "ocommhub", "ocontowr", "ocorvett", "ocoverme", "ocraneng",
    "ocuplink", "odacrtlz", "odafence", "odebris_", "odracov1", "odwnorca", "oflagpol", "odraptor", "ofueltnk",
    "ofukallr", "ofuklemm", "ogearbay", "ogtower1", "ohangarc", "ohangaro", "oheadqtr", "ohelipad", "ohostage",
    "ojeepa__", "olnbrm20", "olndmine", "olsrsnsr", "om01wall", "oms6town", "omundump", "ooaktree", "oobstc19",
    "opeacerv", "opinetre", "oprheadq", "oradioan", "orcatrn1", "orunway_", "orunways", "osandbag", "osandcty",
    "osatante", "oshrub__", "osmltown", "ospire_a", "ospire_b", "osptlght", "oswngst1", "otentbob", "otimfart",
    "otnnum19", "otrain19", "otunnm19", "ouplnkbb", "owtowera", "quetzal1", "radioant", "rectrail", "redjackt",
    "refugee1", "rmiss1o1", "rmiss1o2", "rmiss1o3", "rmiss1o4", "rmiss1o5", "rmiss1o6", "rmiss1o7", "rmiss1o8",
    "rmiss1o9", "rmiss2o1", "rmiss2o2", "rmiss2o3", "rmiss2o4", "rmiss2o5", "rmiss2o6", "rmiss2o7", "rmiss2o8",
    "rmiss2o9", "rmiss2ox", "rmiss3o1", "rmiss3o2", "rmiss3o4", "rmiss3o5", "rmiss4o1", "rmiss4o2", "rmiss4o3",
    "rmiss4o4", "rmiss4o5", "scorpion", "sinfant1", "skinnear", "snnaga01", "spitcobr", "tankerm1", "titan001",
    "v76artms", "v79hun01", "v80rptor", "v811full", "vigilenc", "visigoth", "walfish1", "weapons1", "gearxpl1",
    "ormg_geo",
};

/* a model's ODF name as 1.2 made it: the base copied into a 4-byte buffer and the suffix into the one after it, so
   the suffix follows the base's first four characters */
static void ModelName(char *out, const char *base, const char *suffix)
{
    char name[0x20];

    memset(name, 0, sizeof(name));
    strncpy(name, base, 0x10);
    strcpy(name + 4, suffix);
    strcpy(out, name);
}

/* an object's attach point's first item type (+0x34) set (1.2 wrote through the object's attach records) */
static void SetAttachType(ShellOdf *odf, int point, int32_t type)
{
    if (odf != nullptr && odf->attach != nullptr)    /* the port's: 1.2 read through a missing object */
        memcpy(odf->attach + point * 0x48 + 0x34, &type, 4);
}

/* FUNCTION: HGSHELL 0x1012b93c: the 3D library's look lists: 164 texture lists, then 163 material lists (one less:
 * 1.2 has no RMISS1OX material list), a pump of the network before each. (1.2 then set the library's luma table's
 * name [0x1027b6a0] to "FOG": removed with the luma table.) */
void HGApp::LoadLooks()
{
    for (const char *name : kTextureLooks) {
        m_net->Pump();          /* 0x1012d2e2 */
        Lib3d::Look_LoadTlt(name);
    }
    for (const char *name : kMaterialLooks) {
        m_net->Pump();          /* 0x1012d2fe */
        Lib3d::Look_LoadMlt(name);
    }
}

/*
 * FUNCTION: HGSHELL 0x1013614e: the gear templates GEAR.VDF, NAGA.VDF and MAMMOTH.VDF, the Mammoth's and the Naga's
 * models (types 7 and 0xf), then the chassis models of GEAR.VDF's types 8, 9, 0xd, 0xe, 0xa, 0xb, 0xc, 0, 1, 5,
 * 6, 2, 3, 4, a pump of the network after each
 */
void HGApp::LoadTemplates()
{
    static const int kChassis[14] = {8, 9, 0xd, 0xe, 10, 0xb, 0xc, 0, 1, 5, 6, 2, 3, 4};

    m_vdfGear = Vdf_Load("gear.vdf");
    m_vdfNaga = Vdf_Load("naga.vdf");
    m_vdfMammoth = Vdf_Load("mammoth.vdf");
    LoadMammothModel(m_vdfMammoth);
    m_net->Pump();
    LoadNagaModel(m_vdfNaga);
    m_net->Pump();
    for (int type : kChassis) {
        LoadChassisModel(m_vdfGear, type);
        m_net->Pump();
    }
}

/* a template's model made from its tree (0x1011c6c3), its scene nodes made, placed and kept for the type */
static void HGApp_KeepModel(HGApp *app, int type, ShellGearModel *model, uint32_t x, uint32_t y, uint32_t z)
{
    model->MakeNodes();
    model->SetPlace(x, y, z);
    app->SetPartModel(type, model);
}

static uint32_t Bits(float value)
{
    uint32_t bits;

    memcpy(&bits, &value, 4);
    return bits;
}

/*
 * FUNCTION: HGSHELL 0x1013281e: a chassis' model (with the template vdf): its hips (TRHP) holding the four side
 * pieces (TRLP, TRRP, TRLR, TRRR) and two attach points, and its torso (TRSO) with eight; placed at the type's place
 */
void HGApp::LoadChassisModel(ShellVdf *vdf, int type)
{
    const ShellPartModel *part = &g_shellPartModels[type];
    char name[0x20];
    ShellNode *root;
    ShellNode *at;

    m_net->Pump();
    if (part->name[0] == '\0')
        return;
    ModelName(name, part->name, "TRHP");
    root = Node_New(LoadOdf(name));
    at = root;
    ModelName(name, part->name, "TRLP");
    Node_AddChildren(at, Node_New(LoadOdf(name)));
    ModelName(name, part->name, "TRRP");
    Node_AddChildren(at, Node_New(LoadOdf(name)));
    ModelName(name, part->name, "TRLR");
    Node_AddChildren(at, Node_New(LoadOdf(name)));
    ModelName(name, part->name, "TRRR");
    Node_AddChildren(at, Node_New(LoadOdf(name)));
    Node_AddChildren(root, Node_New(nullptr));
    Node_AddChildren(root, Node_New(nullptr));
    ModelName(name, part->name, "TRSO");
    at = Node_AddChildren(at, Node_New(LoadOdf(name)));
    for (int i = 0; i < 8; i++)
        Node_AddChildren(at, Node_New(nullptr));
    HGApp_KeepModel(this, type, new ShellGearModel(root, vdf, g_shellPartTypes[type].kind), Bits(part->x),
                    Bits(part->y), Bits(part->z));
}

/* FUNCTION: HGSHELL 0x10132da5: a head's model (kind 2): HDHD holding its eye EYE_HDHD */
void HGApp::LoadHeadModel(int type)
{
    const ShellPartModel *part = &g_shellPartModels[type];
    char name[0x20];
    ShellNode *root;

    m_net->Pump();
    if (part->name[0] == '\0')
        return;
    ModelName(name, part->name, "HDHD");
    root = Node_New(LoadOdf(name));
    Node_AddChildren(root, Node_New(LoadOdf("EYE_HDHD")));
    HGApp_KeepModel(this, type, new ShellGearModel(root, nullptr, g_shellPartTypes[type].kind), Bits(part->x),
                    Bits(part->y), Bits(part->z));
}

/* FUNCTION: HGSHELL 0x1013319a: an engine's model (kind 1): ENBP with one attach point */
void HGApp::LoadEngineModel(int type)
{
    const ShellPartModel *part = &g_shellPartModels[type];
    char name[0x20];
    ShellNode *root;

    m_net->Pump();
    if (part->name[0] == '\0')
        return;
    ModelName(name, part->name, "ENBP");
    root = Node_New(LoadOdf(name));
    Node_AddChildren(root, Node_New(nullptr));
    HGApp_KeepModel(this, type, new ShellGearModel(root, nullptr, g_shellPartTypes[type].kind), Bits(part->x),
                    Bits(part->y), Bits(part->z));
}

/*
 * FUNCTION: HGSHELL 0x10133416: the arms' model (kind 3): a group of the two arms, each shoulder (LASH / RASH),
 * upper arm, lower arm (an attach point), hand (an attach point), thumb and the two knuckles in a chain; a shoulder
 * with more than one attach point gets 1.2's debug message
 */
void HGApp::LoadArmsModel(int type)
{
    const ShellPartModel *part = &g_shellPartModels[type];
    static const char *const kLeft[7] = {"LASH", "LAUP", "LALW", "LAHN", "LATH", "LALK", "LAUK"};
    static const char *const kRight[7] = {"RASH", "RAUP", "RALW", "RAHN", "RATH", "RALK", "RAUK"};
    char name[0x20];
    ShellNode *root;

    m_net->Pump();
    if (part->name[0] == '\0')
        return;
    root = Node_New(nullptr);
    for (int side = 0; side < 2; side++) {
        const char *const *pieces = side == 0 ? kLeft : kRight;
        ShellNode *at = root;
        ShellOdf *odf;

        for (int i = 0; i < 7; i++) {
            ModelName(name, part->name, pieces[i]);
            odf = LoadOdf(name);
            if (side == 0 && i == 0 && odf != nullptr && odf->AttachCount() > 1) {
                char text[200];

                snprintf(text, sizeof(text), "%s.odf is probably a psycho-jj odf.", name);
                Plat_MessageBox(nullptr, text, "Debug Message", 0x12040);
            }
            at = Node_AddChildren(at, Node_New(odf));
            if (i == 2 || i == 3)       /* the lower arm and the hand: an attach point each */
                Node_AddChildren(at, Node_New(nullptr));
        }
    }
    HGApp_KeepModel(this, type, new ShellGearModel(root, nullptr, g_shellPartTypes[type].kind), Bits(part->x),
                    Bits(part->y), Bits(part->z));
}

/*
 * FUNCTION: HGSHELL 0x10133d1d: the legs' model (kind 4): a group of the two legs, each upper leg (LLUL / RLUL), lower
 * leg holding its rear toe (LLRT) and its front toe (LLFT), which holds the sole (SOL_LLFT)
 */
void HGApp::LoadLegsModel(int type)
{
    const ShellPartModel *part = &g_shellPartModels[type];
    static const char *const kLeft[5] = {"LLUL", "LLLL", "LLRT", "LLFT", "SOL_LLFT"};
    static const char *const kRight[5] = {"RLUL", "RLLL", "RLRT", "RLFT", "SOL_RLFT"};
    char name[0x20];
    ShellNode *root;

    m_net->Pump();
    if (part->name[0] == '\0')
        return;
    root = Node_New(nullptr);
    for (int side = 0; side < 2; side++) {
        const char *const *pieces = side == 0 ? kLeft : kRight;
        ShellNode *at = root;

        ModelName(name, part->name, pieces[0]);
        at = Node_AddChildren(at, Node_New(LoadOdf(name)));
        ModelName(name, part->name, pieces[1]);
        at = Node_AddChildren(at, Node_New(LoadOdf(name)));
        ModelName(name, part->name, pieces[2]);
        Node_AddChildren(at, Node_New(LoadOdf(name)));
        ModelName(name, part->name, pieces[3]);
        at = Node_AddChildren(at, Node_New(LoadOdf(name)));
        Node_AddChildren(at, Node_New(LoadOdf(pieces[4])));    /* the sole: its own name */
    }
    HGApp_KeepModel(this, type, new ShellGearModel(root, nullptr, g_shellPartTypes[type].kind), Bits(part->x),
                    Bits(part->y), Bits(part->z));
}

/*
 * FUNCTION: HGSHELL 0x10134291: a weapon's model: its object alone (the model name whole); a weapon object for item
 * type 0x48 or 0x49 (and the part record's type, +0x135) is made the mount's item type by the part type's range
 * (0x48: 0x59 .. 0x67 0x21, 0x68 .. 0x76 0x23, 0xa7 .. 0xbd 0x22, 0xe2 .. 0xf8 0x24; 0x49: 0x59 .. 0x67 0x22,
 * 0x68 .. 0x76 0x24, 0xa7 .. 0xbd 0x22, 0xe2 .. 0xf8 0x24), one for 0x28 by 0xbe .. 0xe1 and 0x167 .. 0x18b 0x26,
 * 0xf9 .. 0x11c and 0x18c .. 0x1b0 0x27
 */
void HGApp::LoadWeaponModel(int type)
{
    const ShellPartModel *part = &g_shellPartModels[type];
    ShellOdf *odf;
    ShellNode *root;
    int32_t was;
    int32_t now = 0;

    m_net->Pump();
    if (part->name[0] == '\0')
        return;
    odf = LoadOdf(part->name);
    root = Node_New(odf);
    if (odf != nullptr) {    /* the port's: 1.2 read through a missing object */
        memcpy(&was, odf->rec + 0x135, 4);
        if (was == 0x48) {
            if (type >= 0x59 && type <= 0x67)
                now = 0x21;
            else if (type >= 0x68 && type <= 0x76)
                now = 0x23;
            else if (type >= 0xa7 && type <= 0xbd)
                now = 0x22;
            else if (type > 0xe1 && type < 0xf9)
                now = 0x24;
        } else if (was == 0x49) {
            if (type >= 0x59 && type <= 0x67)
                now = 0x22;
            else if (type >= 0x68 && type <= 0x76)
                now = 0x24;
            else if (type >= 0xa7 && type <= 0xbd)
                now = 0x22;
            else if (type > 0xe1 && type < 0xf9)
                now = 0x24;
        } else if (was == 0x28) {
            if ((type >= 0xbe && type <= 0xe1) || (type >= 0x167 && type <= 0x18b))
                now = 0x26;
            else if ((type > 0xf8 && type < 0x11d) || (type > 0x18b && type < 0x1b1))
                now = 0x27;
        }
        if (now != 0) {
            memcpy(odf->rec + 0xd, &now, 4);
            memcpy(odf->rec + 0x135, &now, 4);
        }
    }
    HGApp_KeepModel(this, type, new ShellGearModel(root, nullptr, g_shellPartTypes[type].kind), Bits(part->x),
                    Bits(part->y), Bits(part->z));
}

/* FUNCTION: HGSHELL 0x101348aa: a twin weapon's model: the models of types a and b (made when first asked) as its two */
void HGApp::LoadTwinModel(int type, int a, int b)
{
    ShellGearModel *model;

    PartModel(a);
    PartModel(b);
    model = new ShellGearModel(PartModel(a), PartModel(b));
    m_net->Pump();
    SetPartModel(type, model);
}

/*
 * FUNCTION: HGSHELL 0x101349fe: the Mammoth's model (type 7, SA11, with the template vdf): its hips (TRHP) holding
 * the left and right bodies (TRLB / TRRB: front and rear legs, each with its toes and sole), the torso (TRSO: its
 * attach point 3 made for item type 0x48, the eye, three attach points, both shoulders and upper arms, the upper arms'
 * attach point 0 made for item types 0x26 and 0x27); placed at (0, 0, 700)
 */
void HGApp::LoadMammothModel(ShellVdf *vdf)
{
    static const char *const kBody[2][14] = {
        {"TRLB", "LBFL", "LBFT", "LBRL", "LBRT", "LLUL", "LLLL", "LLFO", "SOL_LLFT", "LLFT", "LLLT", "LLRT", "LLBT",
         nullptr},
        {"TRRB", "RBFL", "RBFT", "RBRL", "RBRT", "RLUL", "RLLL", "RLFO", "SOL_RLFT", "RLFT", "RLLT", "RLRT", "RLBT",
         nullptr},
    };
    char name[0x20];
    ShellNode *root;
    ShellNode *torso;
    ShellNode *at;
    ShellOdf *odf;

    m_net->Pump();
    ModelName(name, "SA11", "TRHP");
    root = Node_New(LoadOdf(name));
    for (int side = 0; side < 2; side++) {
        const char *const *pieces = kBody[side];
        ShellNode *body;

        ModelName(name, "SA11", pieces[0]);
        body = Node_AddChildren(root, Node_New(LoadOdf(name)));
        ModelName(name, "SA11", pieces[1]);
        at = Node_AddChildren(body, Node_New(LoadOdf(name)));
        ModelName(name, "SA11", pieces[2]);
        Node_AddChildren(at, Node_New(LoadOdf(name)));
        ModelName(name, "SA11", pieces[3]);
        at = Node_AddChildren(body, Node_New(LoadOdf(name)));
        ModelName(name, "SA11", pieces[4]);
        Node_AddChildren(at, Node_New(LoadOdf(name)));
        ModelName(name, "SA11", pieces[5]);
        at = Node_AddChildren(body, Node_New(LoadOdf(name)));
        ModelName(name, "SA11", pieces[6]);
        at = Node_AddChildren(at, Node_New(LoadOdf(name)));
        ModelName(name, "SA11", pieces[7]);
        at = Node_AddChildren(at, Node_New(LoadOdf(name)));
        Node_AddChildren(at, Node_New(LoadOdf(pieces[8])));    /* the sole: its own name */
        for (int i = 9; i < 13; i++) {
            ModelName(name, "SA11", pieces[i]);
            Node_AddChildren(at, Node_New(LoadOdf(name)));
        }
    }
    ModelName(name, "SA11", "TRSO");
    odf = LoadOdf(name);
    torso = Node_AddChildren(root, Node_New(odf));
    SetAttachType(odf, 3, 0x48);
    Node_AddChildren(torso, Node_New(LoadOdf("EYE_HDHD")));
    for (int i = 0; i < 3; i++)
        Node_AddChildren(torso, Node_New(nullptr));
    ModelName(name, "SA11", "LASH");
    at = Node_AddChildren(torso, Node_New(LoadOdf(name)));
    ModelName(name, "SA11", "LAUP");
    odf = LoadOdf(name);
    at = Node_AddChildren(at, Node_New(odf));
    SetAttachType(odf, 0, 0x26);
    Node_AddChildren(at, Node_New(nullptr));
    ModelName(name, "SA11", "RASH");
    at = Node_AddChildren(torso, Node_New(LoadOdf(name)));
    ModelName(name, "SA11", "RAUP");
    odf = LoadOdf(name);
    at = Node_AddChildren(at, Node_New(odf));
    SetAttachType(odf, 0, 0x27);
    Node_AddChildren(at, Node_New(nullptr));
    HGApp_KeepModel(this, 7, new ShellGearModel(root, vdf, 0), 0, 0, 0x442f0000u);
}

/*
 * FUNCTION: HGSHELL 0x101358c4: the Naga's model (type 0xf, SN11, with the template vdf): its torso (TRSO: its attach
 * point 3 made for item type 0x48) holding the eye, three attach points, both legs (upper leg, lower leg holding the
 * rear wheel, front toe holding the sole and the front wheel) and both shoulders (their attach point 0 made for item
 * types 0x26 and 0x27, an attach point each); placed at (0, 0, 500)
 */
void HGApp::LoadNagaModel(ShellVdf *vdf)
{
    static const char *const kLegs[2][6] = {
        {"LLUL", "LLLL", "LLRW", "LLFT", "SOL_LLFT", "LLFW"},
        {"RLUL", "RLLL", "RLRW", "RLFT", "SOL_RLFT", "RLFW"},
    };
    char name[0x20];
    ShellNode *root;
    ShellNode *at;
    ShellOdf *odf;

    m_net->Pump();
    ModelName(name, "SN11", "TRSO");
    odf = LoadOdf(name);
    root = Node_New(odf);
    SetAttachType(odf, 3, 0x48);
    Node_AddChildren(root, Node_New(LoadOdf("EYE_HDHD")));
    for (int i = 0; i < 3; i++)
        Node_AddChildren(root, Node_New(nullptr));
    for (int side = 0; side < 2; side++) {
        const char *const *pieces = kLegs[side];

        ModelName(name, "SN11", pieces[0]);
        at = Node_AddChildren(root, Node_New(LoadOdf(name)));
        ModelName(name, "SN11", pieces[1]);
        at = Node_AddChildren(at, Node_New(LoadOdf(name)));
        ModelName(name, "SN11", pieces[2]);
        Node_AddChildren(at, Node_New(LoadOdf(name)));
        ModelName(name, "SN11", pieces[3]);
        at = Node_AddChildren(at, Node_New(LoadOdf(name)));
        Node_AddChildren(at, Node_New(LoadOdf(pieces[4])));    /* the sole: its own name */
        ModelName(name, "SN11", pieces[5]);
        Node_AddChildren(at, Node_New(LoadOdf(name)));
    }
    ModelName(name, "SN11", "LASH");
    odf = LoadOdf(name);
    at = Node_AddChildren(root, Node_New(odf));
    SetAttachType(odf, 0, 0x26);
    Node_AddChildren(at, Node_New(nullptr));
    ModelName(name, "SN11", "RASH");
    odf = LoadOdf(name);
    at = Node_AddChildren(root, Node_New(odf));
    SetAttachType(odf, 0, 0x27);
    Node_AddChildren(at, Node_New(nullptr));
    HGApp_KeepModel(this, 0xf, new ShellGearModel(root, vdf, 0), 0, 0, 0x43fa0000u);
}

/* the twin weapons' two types (1.2's jump table 0x10138d23 by the byte table 0x10138ee3: three ranges) */
static int TwinParts(int type, int *a, int *b)
{
    if (type >= 0x89 && type <= 0x97) {
        *a = type - 0x30;
        *b = type - 0x21;
    } else if (type >= 0x11d && type <= 0x157) {
        *a = type - 0x76;
        *b = type - 0x3b;
    } else if (type >= 0x1b1 && type <= 0x1d5) {
        *a = type - 0x4a;
        *b = type - 0x25;
    } else {
        return 0;
    }
    return 1;
}

/*
 * FUNCTION: HGSHELL 0x1013804f: the part type's model, made when first asked by its kind (0 the chassis, made at
 * start; 1 the engine, 2 the head, 3 the arms, 4 the legs; 5 .. 10 a weapon, or a twin of two others), after a pump
 */
ShellGearModel *HGApp::PartModel(int type)
{
    int a;
    int b;

    m_net->Pump();
    if (m_partModels[type] != nullptr)
        return m_partModels[type];
    switch (g_shellPartTypes[type].kind) {
    case 1:
        LoadEngineModel(type);
        break;
    case 2:
        LoadHeadModel(type);
        break;
    case 3:
        LoadArmsModel(type);
        break;
    case 4:
        LoadLegsModel(type);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        if (TwinParts(type, &a, &b))
            LoadTwinModel(type, a, b);
        else
            LoadWeaponModel(type);
        break;
    default:
        break;
    }
    return m_partModels[type];
}

/* FUNCTION: HGSHELL 0x10139067 */
int HGApp::GearKind(const ShellVdf *vdf) const
{
    if (vdf == m_vdfGear)
        return 1;
    if (vdf == m_vdfMammoth)
        return 2;
    if (vdf == m_vdfNaga)
        return 3;
    return 0;
}
