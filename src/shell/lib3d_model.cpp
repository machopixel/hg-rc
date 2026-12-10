/*
 * The shell's 3D library copy (lib3d.h): the look lists (materials .MLT, textures .TLT), the texture name groups and
 * slots, ported from 1.2 hgshell.dll. The look lists and the .XEL texture
 * images are read through the shell's resource cache (0x101884a3, rescache.h), as 1.2's copy read them; its records
 * come from the C heap. The .TEX mode and the network game's word (both never set in the shell) only ever take
 * their zero branches here.
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "lib3d_internal.h"
#include "rescache.h"

namespace Lib3d {

/* ---------------------------------------------------------------- the look lists */

/* FUNCTION: HGSHELL 0x100581cd: the default material and texture look ("DEFAULT MLUT" / "DEFAULT TLUT"), zeroed,
 * the look's material the default one */
static void Look_AllocLists()
{
    g_l3d.listBlockA = static_cast<MltRecord *>(malloc(sizeof(MltRecord)));
    g_l3d.listBlockB = static_cast<TltRecord *>(malloc(sizeof(TltRecord)));
    memset(g_l3d.listBlockA, 0, sizeof(MltRecord));
    memset(g_l3d.listBlockB, 0, sizeof(TltRecord));
    g_l3d.listBlockB->mlt = g_l3d.listBlockA;
    g_l3d.listBlockA->kind = 0;
    strcat(g_l3d.listBlockB->name, "DEFAULT TLUT");
    strcat(g_l3d.listBlockA->name, "DEFAULT MLUT");
}

/* the bucket of a name: its first letter A..Z, else 26 */
static int Bucket(const char *name)
{
    int idx = (int)(int8_t)name[0] - 0x41;

    return idx < 0 || idx > 0x19 ? 0x1a : idx;
}

/*
 * FUNCTION: HGSHELL 0x1005825c: the look node filed in table (by its key, then its name); 0 when a node of the same
 * key and name is there
 */
static int Look_Insert(LookNode *node, LookNode **table)
{
    int32_t key = node->key;
    int idx = Bucket(node->name);
    const char *name = node->name;
    LookNode *cur = table[idx];
    int done = 0;
    int cmp;

    if (cur == nullptr) {
        table[idx] = node;
        return 1;
    }
    if (key < cur->key) {
        while (cur != nullptr) {
            int32_t ck = cur->key;

            if (key > ck) {
                node->lower = cur;
                node->higher = cur->higher;
                node->higher->lower = node;
                cur->higher = node;
                done = 1;
                break;
            }
            if (key == ck)
                break;
            if (cur->lower == nullptr) {
                node->higher = cur;
                cur->lower = node;
                done = 1;
                break;
            }
            cur = cur->lower;
        }
    } else if (key > cur->key) {
        while (cur != nullptr) {
            int32_t ck = cur->key;

            if (key < ck) {
                node->higher = cur;
                node->lower = cur->lower;
                node->lower->higher = node;
                cur->lower = node;
                done = 1;
                break;
            }
            if (key == ck)
                break;
            if (cur->higher == nullptr) {
                node->lower = cur;
                cur->higher = node;
                done = 1;
                break;
            }
            cur = cur->higher;
        }
    }
    if (done)
        return 1;
    cmp = strcmp(name, cur->name);
    if (cmp < 0) {
        while (cur != nullptr) {
            cmp = strcmp(name, cur->name);
            if (cmp > 0) {
                node->nameHigher = cur;
                node->nameLower = cur->nameLower;
                node->nameLower->nameHigher = node;
                cur->nameLower = node;
                break;
            }
            if (cmp == 0)
                return 0;
            if (cur->nameHigher == nullptr) {
                node->nameLower = cur;
                cur->nameHigher = node;
                break;
            }
            cur = cur->nameHigher;
        }
    } else if (cmp > 0) {
        while (cur != nullptr) {
            cmp = strcmp(name, cur->name);
            if (cmp < 0) {
                node->nameLower = cur;
                node->nameHigher = cur->nameHigher;
                node->nameHigher->nameLower = node;
                cur->nameHigher = node;
                break;
            }
            if (cmp == 0)
                return 0;
            if (cur->nameLower == nullptr) {
                node->nameHigher = cur;
                cur->nameLower = node;
                break;
            }
            cur = cur->nameLower;
        }
    } else {
        return 0;
    }
    return 1;
}

/* FUNCTION: HGSHELL 0x10058e17: the look node of the name in table, null when there is none */
LookNode *Look_Find(const char *name, LookNode *const *table)
{
    int32_t key;
    LookNode *cur;
    int missing = 0;
    int cmp;

    memcpy(&key, name, 4);
    cur = table[Bucket(name)];
    if (cur == nullptr)
        return nullptr;
    if (key < cur->key) {
        for (cur = cur->lower; cur != nullptr; cur = cur->lower) {
            if (key == cur->key)
                break;
            if (key > cur->key) {
                missing = 1;
                break;
            }
        }
    } else if (key > cur->key) {
        for (cur = cur->higher; cur != nullptr; cur = cur->higher) {
            if (key == cur->key)
                break;
            if (key < cur->key) {
                missing = 1;
                break;
            }
        }
    }
    if (!missing && cur != nullptr) {
        cmp = strcmp(name, cur->name);
        if (cmp < 0) {
            for (cur = cur->nameHigher; cur != nullptr; cur = cur->nameHigher) {
                cmp = strcmp(name, cur->name);
                if (cmp == 0)
                    break;
                if (cmp > 0) {
                    missing = 1;
                    break;
                }
            }
        } else if (cmp > 0) {
            for (cur = cur->nameLower; cur != nullptr; cur = cur->nameLower) {
                cmp = strcmp(name, cur->name);
                if (cmp == 0)
                    break;
                if (cmp < 0) {
                    missing = 1;
                    break;
                }
            }
        }
    }
    if (cur == nullptr)
        missing = 1;
    return missing ? nullptr : cur;
}

/*
 * The body 0x1005856a and 0x10058755 share: name.ext through the resource cache; with its tag (0 for .MLT, 1 for
 * .TLT) its count at +0x28 and its records (size bytes each) from +0x2c, each copied into a new look node filed by
 * the name at at (a node of the same name is dropped and the counter goes back by one); the file given back and
 * dropped from the cache. 1 when it was read; *counter on by the count. The port's: a record is size bytes in the
 * file, its copy has room bytes and takes the first keep bytes (a .TLT record ends in a 4-byte word that is the
 * material pointer in memory: with 8-byte pointers the copy is larger and that word starts null).
 */
static int LoadLooks(const char *name, const char *extension, uint32_t tag, size_t size, size_t room, size_t keep,
                     size_t at, LookNode **table,
                     uint32_t *counter)
{
    char own[0x20];
    char ext[4];
    uint32_t bytes = 0;
    int32_t count = 0;
    int loaded = 0;
    const uint8_t *data;

    memset(own, 0, sizeof(own));
    strncpy(own, name, sizeof(own) - 1);    /* the port's: the cache upper-cases the name in place */
    if (g_l3d.listBlockA == nullptr || g_l3d.listBlockB == nullptr)
        Look_AllocLists();
    strcpy(ext, extension);
    data = static_cast<const uint8_t *>(ShellRes_Load(own, ext, &bytes));
    if (data != nullptr) {
        uint32_t first;

        memcpy(&first, data, 4);
        if (first != tag) {
            strcpy(ext, extension);
            ShellRes_Release(own, ext);
            strcpy(ext, extension);
            ShellRes_Drop(own, ext);
            return 0;
        }
        memcpy(&count, data + 0x28, 4);
        data += 0x2c;
        for (int i = 0; i < count; i++) {
            LookNode *node = static_cast<LookNode *>(malloc(sizeof(LookNode)));
            uint8_t *copy = static_cast<uint8_t *>(calloc(1, room));

            memset(node, 0, sizeof(LookNode));
            memcpy(copy, data, keep);
            node->data = copy;
            memcpy(&node->key, copy + at, 4);
            strcpy(node->name, reinterpret_cast<const char *>(copy + at));
            if (Look_Insert(node, table) == 0) {
                free(node);
                free(copy);
                *counter -= 1;
            }
            data += size;
        }
        loaded = 1;
        strcpy(ext, extension);
        ShellRes_Release(own, ext);
        strcpy(ext, extension);
        ShellRes_Drop(own, ext);
    }
    *counter += (uint32_t)count;
    return loaded;
}

/* FUNCTION: HGSHELL 0x1005856a: the materials of name.MLT (tag 0, 0x60-byte records filed by their name at +0) put
 * in the material list; 1 when the file was read */
int Look_LoadMlt(const char *name)
{
    return LoadLooks(name, "MLT", 0, sizeof(MltRecord), sizeof(MltRecord), sizeof(MltRecord), 0, g_l3d.lookItems, &g_l3d.lookListLoaded);
}

/* FUNCTION: HGSHELL 0x10058755: the texture looks of name.TLT (tag 1, 0x48-byte records filed by their name at
 * +0x20) put in the texture list, as 0x1005856a */
int Look_LoadTlt(const char *name)
{
    return LoadLooks(name, "TLT", 1, 0x48, sizeof(TltRecord), offsetof(TltRecord, mlt) + (sizeof(void *) == 4 ? 4 : 0), 0x20, g_l3d.lookList, &g_l3d.lookListLoadedB);
}

/* ---------------------------------------------------------------- texture slots and name groups */

/* FUNCTION: HGSHELL 0x10036eb7: every group's frames emptied, every slot free, the counters cleared */
void Texture_ResetAll()
{
    for (int group = 0; group < LIB3D_GROUPS; group++) {
        for (int i = 0; i < LIB3D_FRAMES; i++) {
            TexFrame *rec = Frame(group, i);

            rec->name[0] = '\0';
            rec->name[0x10] = '\0';
            rec->name[0x11] = '\0';
            rec->image = nullptr;
            rec->kind = 0;
        }
    }
    for (int i = 0; i < 0x200; i++) {
        TextureSlot *rec = &g_l3d.textureSlots[i];

        rec->group = -1;
        rec->frame = 0;
        rec->period = 0;
        rec->mode = 0;
        rec->flags = -2;
        rec->started = 0xffffffffu;
    }
    g_l3d.textureTableState = 0;
    g_l3d.debugGroup = 0;
    g_l3d.debugGroupRestart = 0;
    g_l3d.groupKnown = 0;
}

/* FUNCTION: HGSHELL 0x10036a72: slot a shows group b (-1: the group being filled, the next one starts then) */
static int Texture_SetGroup(int a, int b)
{
    TextureSlot *e;

    if (b == -1) {
        b = g_l3d.debugGroup;
        g_l3d.debugGroupRestart = 1;
    }
    if (b < 0 || b >= 0x200 || a < 0 || a >= 0x200)
        return 0;
    e = &g_l3d.textureSlots[a];
    e->group = (int16_t)b;
    e->flags = 1;
    e->mode = 1;
    e->frame = 0;
    if (g_l3d.groupKnown != 0)
        e->period = 0x2d;
    return 1;
}

/* FUNCTION: HGSHELL 0x10036fbe */
static void Texture_SetMode(int16_t index, uint16_t value)
{
    TextureSlot *rec = &g_l3d.textureSlots[index];

    if (rec->flags != -2)
        rec->mode = value;
    if (rec->period == 0)
        rec->period = 0x2d;
}

/* FUNCTION: HGSHELL 0x1003707c */
static void Texture_SetPeriod(int index, int value)
{
    g_l3d.textureSlots[(int16_t)index].period = (uint16_t)value;
}

/*
 * FUNCTION: HGSHELL 0x1003685d: the texture name added as the next frame of group (-1: the group being filled), with
 * its value; its .XEL image loaded through the shell's resource cache (0x101884a3; not for the network game, the
 * 3D-card or .TEX modes, none of which the shell has). With light levels on, a WX name is made WG. 0, or -1 when
 * there is no room.
 */
static int Texture_Register(const char *name, int group, int value)
{
    char local[0x20];
    int slot = 0;
    int found = 0;
    uint8_t *image = nullptr;

    if (name == nullptr)        /* the port's: 1.2 copied it before its own test */
        return -1;
    strncpy(local, name, sizeof(local) - 1);
    local[sizeof(local) - 1] = '\0';
    if (g_l3d.options.lightLevel != 0 && (local[0] == 'W' || local[0] == 'w') && (local[1] == 'X' || local[1] == 'x'))
        local[1] = 'G';
    if (g_l3d.textureTableState == -2)
        Texture_ResetAll();
    if (group == -1) {
        if (g_l3d.debugGroupRestart != 0) {
            g_l3d.debugGroup = g_l3d.debugGroup + 1;
            g_l3d.debugGroupRestart = 0;
        }
        group = g_l3d.debugGroup;
    }
    if (group < 0 || group >= 0x200)
        return -1;
    if (g_l3d.netActive == 0 && g_l3d.threeD == 0 && g_l3d.texMode == 0) {
        char key[0x20];
        char ext[4] = {'X', 'E', 'L', 0};

        strcpy(key, local);     /* the port's: the cache upper-cases the name in place, 1.2 its local copy */
        image = static_cast<uint8_t *>(ShellRes_Load(key, ext, nullptr));
    }
    if (Frame(group, 0)->name[0] != '\0') {
        g_l3d.groupKnown = 1;
        while (!found) {
            slot++;
            if (slot >= 0x20)
                return -1;
            if (Frame(group, slot)->name[0] == '\0')
                found = 1;
        }
    } else {
        g_l3d.groupKnown = 0;
    }
    Frame(group, slot)->image = image;
    Frame(group, slot)->value = (int16_t)value;
    Frame(group, slot)->kind = 0;
    strcpy(Frame(group, slot)->name, local);
    return 0;
}

static int CompareNoCaseN(const char *a, const char *b, size_t n)
{
    for (size_t i = 0; i < n; i++) {
        int ca = (unsigned char)a[i], cb = (unsigned char)b[i];

        if (ca >= 'A' && ca <= 'Z')
            ca += 'a' - 'A';
        if (cb >= 'A' && cb <= 'Z')
            cb += 'a' - 'A';
        if (ca != cb || ca == 0)
            return ca - cb;
    }
    return 0;
}

/*
 * FUNCTION: HGSHELL 0x10057c08: the texture slot of a look from its material's texture group: an animated group
 * (kind 3) among slots 0..0xff (its frames first..last registered as texture + two-digit number, the period 0xb5 /
 * period fields, looping), any other among 0x100..0x1ff (one frame); an existing slot of the same group name is
 * shared. The look's slot set. 0 when the material has no texture.
 */
void NameGroup_Ensure(MltRecord *material, TltRecord *look)
{
    const char *name;
    int found = 0;

    if (material == nullptr || material->texture[0] == '\0')
        return;
    if (g_l3d.textureTableState == -2)
        Texture_ResetAll();
    name = material->texture;
    if (material->kind == 3) {
        for (int i = 0; i < g_l3d.nameCount; i++) {
            int32_t group = g_l3d.textureSlots[i].group;

            if (group == -1)
                continue;
            if (CompareNoCaseN(name, Frame(group, 0)->name, strlen(Frame(group, 0)->name)) == 0) {
                found = 1;
                look->slot = (uint32_t)i;
                break;
            }
        }
        if (found == 0) {
            if (g_l3d.nameCount > 0xff) {
                g_l3d.nameCount = 0xff;
            } else {
                for (int k = material->firstFrame; k < material->lastFrame + 1; k++) {
                    char texture[0x20];
                    char number[16];

                    memset(texture, 0, sizeof(texture));
                    strncat(texture, name, sizeof(texture) - 4);
                    if (k < 10)
                        strcat(texture, "0");
                    snprintf(number, sizeof(number), "%d", k);
                    strncat(texture, number, sizeof(texture) - 1 - strlen(texture));
                    Texture_Register(texture, -1, 1);
                }
                Texture_SetGroup(g_l3d.nameCount, -1);
                /* as 1.2: 0xb5 / the material's period, no test for 0 */
                Texture_SetPeriod((int16_t)g_l3d.nameCount, (int16_t)(0xb5 / material->period));
                Texture_SetMode((int16_t)g_l3d.nameCount, 1);
                look->slot = (uint32_t)g_l3d.nameCount;
                g_l3d.nameCount += 1;
            }
        }
    } else {
        for (int i = 0x100; i < g_l3d.nameLimit; i++) {
            int32_t group = g_l3d.textureSlots[i].group;

            if (group == -1)
                continue;
            if (strncmp(name, Frame(group, 0)->name, strlen(Frame(group, 0)->name)) == 0) {
                found = 1;
                look->slot = (uint32_t)i;
                break;
            }
        }
        if (found == 0) {
            if (g_l3d.nameLimit > 0x1ff) {
                g_l3d.nameLimit = 0x1ff;
            } else {
                Texture_Register(name, -1, material->kind == 2 ? 1 : 0);
                Texture_SetGroup(g_l3d.nameLimit, -1);
                look->slot = (uint32_t)g_l3d.nameLimit;
                g_l3d.nameLimit += 1;
            }
        }
    }
}

} // namespace Lib3d
