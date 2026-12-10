#include "wtb_read.h"
#include "../data/settings.h"
#include "../data/mesh.h"
#include "../data/wtbfile.h"
#include "../data/looknode.h"
#include "../data/modelobject.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../hud/render_submit.h"
#include "../debug/model_add.h"
#include "../world/model_level.h"
#include "model_new.h"
#include "../ai/cache_clear.h"
#include "../weapon/weapon_check.h"
#include "look_find.h"
#include "../world/str_compare.h"
#include "../crt/crt_c.h"
#include "../crt/crt_f.h"
#include "../crt/crt_get_2.h"
#include "../files/crt_f.h"
#include "../files/crt_str.h"
#include "../world/keyboard_flush.h"
#include "../data/wtb.h"
#include "../data/worldconst.h"
#include "../data/world.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "../debug/error_system.h"
#include "model_add.h"
#include "model_level.h"
#include "model_update.h"
#include "../mission/namegroup_ensure.h"
#include "../world/look_find.h"
static const char g_textBadChecksum[32] = "ReadWTB: Bad Geometry Checksum.";  /* "ReadWTB: Bad Geometry Checksum." (was 0x1015273c) */
static const char g_textSolidSand[12] = "Solid Sand";  /* "Solid Sand" (was 0x10152730) */
static const char g_textSolidRock[12] = "Solid Rock";  /* "Solid Rock" (was 0x10152724) */
static const char g_formatMissingMaterial[28] = "Object: %s: Material: %s\n\n";  /* "Object: %s: Material: %s\n\n" (was 0x10152708) */
static const char g_textMissingMaterial[36] = "Missing Material Look-Up Entry:\n";  /* "Missing Material Look-Up Entry:\n" (was 0x101526e4) */
static const char g_formatMissingTexture[28] = "Object: %s: Material: %s\n\n";  /* "Object: %s: Material: %s\n\n" (was 0x101526c8) */
static const char g_textMissingTexture[32] = "Missing Texture Look-Up Entry:\n";  /* "Missing Texture Look-Up Entry:\n" (was 0x101526a8) */
static const char g_modeLogAppend[4] = "a+";  /* "a+" (was 0x101526a4) */
static const char g_modeLogNew[4] = "w+";  /* "w+" (was 0x101526a0) */
static const char g_tagDummy[8] = "DUM_";  /* "DUM_" (was 0x10152698) */
static const char g_tagEye[8] = "EYE_";  /* "EYE_" (was 0x10152690) */
static const char g_tagPof[8] = "POF_";  /* "POF_" (was 0x10152688) */
static const char g_tagSolid[8] = "SOL_";  /* "SOL_" (was 0x10152680) */
static const uint32_t g_wtbMagic = 0x4f425457u;  /* "WTBO", a WTB file's first word (was 0x1012bdc0) */
static const float g_worldHalf = 0.5f;  /* (was 0x1012bdcc) */
static const float g_world255 = 255.0f;  /* (was 0x1012bdc8) */

/* The C library fopen / fclose and the error report of the DLL. */

typedef union {
    float f;
    uint32_t u;
} W12wBits;

static uint32_t W12W_U(float f)
{
    W12wBits b;

    b.f = f;
    return b.u;
}

/* the checksum keeps its sign and the low 20 bits of its size */
static int32_t W12W_Fold(int32_t v)
{
    uint32_t a = v < 0 ? 0u - (uint32_t)v : (uint32_t)v;

    a &= 0xfffff;
    return v < 0 ? (int32_t)(0u - a) : (int32_t)a;
}

// FUNCTION: HGSIM 0x100e2aa3
int __cdecl Wtb_ReadObject(uint8_t *base, uint32_t *offset, MdlPtr *out)
{
    char name[17];
    WtbHeader *hdr;
    WtbVertex *verts;
    WtbPoly *polys, *poly;
    uint32_t key;
    TltRecord *mat;
    LookNode *look;
    int32_t sum = 0, solid = 1, special = 0, i, k, kind, skip = 0;
    MltRecord *matCache = g_listBlockA;

    name[16] = 0; /* start value: a 16-character name ends there */
    g_wtb.defaultMaterial = g_listBlockB;
    g_wtb.kind2 = 0;
    g_wtb.kind1 = 0;
    hdr = (WtbHeader *)(void *)(base + *offset);   /* the file's bytes, read as its records from here */
    if (hdr->magic != g_wtbMagic) {
        g_wtb.status = 0xfffffffeu;
        return -1;
    }
    kind = (int32_t)hdr->kind & ~0x3000;
    if (kind == 1) {
        g_wtb.kind2 = 0;
        g_wtb.kind1 = 1;
    } else if (kind == 2) {
        g_wtb.kind1 = 0;
        g_wtb.kind2 = 1;
    } else {
        g_wtb.kind1 = 0;
        g_wtb.kind2 = 0;
    }
    if (hdr->name[0] > 0x80) {
        for (i = 0; i < 0x10; i++)
            hdr->name[i] = (uint8_t)(0x100 - (int32_t)(int8_t)hdr->name[i]);
    }
    Str_CopyN(name, (const char *)hdr->name, 0x10);
    Crt_StrUpper(name);
    if (SETREC->textures == 0) {
        if (name[0] == 'T' || name[0] == 'G' || name[0] == 'D' || name[0] == 'V' || name[0] == 'O' || name[0] == 'S')
            solid = 0;
        if (name[0] == 'W' && name[1] != 'X')
            solid = 0;
    }
    if (name[3] == '_' &&
        (Str_CompareN(name, g_tagSolid, 4) == 0 ||
         Str_CompareN(name, g_tagPof, 4) == 0 ||
         Str_CompareN(name, g_tagEye, 4) == 0 ||
         Str_CompareN(name, g_tagDummy, 4) == 0))
        special = 1;
    key = g_wtbKey;
    verts = (WtbVertex *)(void *)&hdr[1];
    polys = (WtbPoly *)(void *)&verts[hdr->vertexCount];
    if (*out == 0) {
        *out = Model_NewBlockRecord(hdr->vertexCount, hdr->polyCount);
        if (*out == 0) {
            g_wtb.status = 0xfffffffeu;
            return -1;
        }
        Str_CopyN((*out)->name, name, sizeof((*out)->name));
        Model_SetBlockWord(*out, key);
    } else if (Model_NewBlock(*out, key, hdr->vertexCount, hdr->polyCount) == 0) {
        g_wtb.status = 0xfffffffeu;
        return -1;
    }
    for (i = 0; i < hdr->vertexCount; i++) {
        const WtbVertex *v = &verts[i];

        Model_AddPoint(*out,
                     W12W_U((float)((double)v->pos[0] * (double)g_wtb.scale[0].f + (double)g_wtb.offsetX)),
                     W12W_U((float)((double)v->pos[1] * (double)g_wtb.scale[1].f + (double)g_wtb.offsetY)),
                     W12W_U((float)((double)v->pos[2] * (double)g_wtb.scale[2].f + (double)g_wtb.offsetZ)),
                     v->word24.u32, v->word28.u32, W12W_U((float)v->word24.b[1]), W12W_U((float)v->word24.b[2]),
                     W12W_U((float)v->word24.b[3]), W12W_U((float)-v->normal[0]),
                     W12W_U((float)-v->normal[1]),
                     W12W_U((float)-v->normal[2]));
        sum = W12W_Fold((int32_t)((uint32_t)sum + (uint32_t)Render_Ftol(
            (((((double)v->pos[0] + (double)v->pos[1]) + (double)v->pos[2]) + (double)v->word24.f32) + (double)v->word28.f32))));
    }
    poly = polys;
    if (g_imageSizeCount != 0) {
        if (g_wtb.firstLog != 0) {
            g_wtbLog = (void *)Crt_FOpen(g_wtbLogPath, g_modeLogNew);
            g_wtb.firstLog = 0;
        } else {
            g_wtbLog = (void *)Crt_FOpen(g_wtbLogPath, g_modeLogAppend);
        }
    }
    for (i = 0; i < hdr->polyCount; i++) {
        uint32_t n = poly->count, step = n <= 4 ? 0x38u : 0x3eu, flags = 0;
        ModelPoly *made;
        ModelPoly *rec;
        const char *lookName;
        int found;

        if ((int8_t)poly->material[0] != 0)
            Crt_StrUpper((char *)poly);
        if (g_lookListLoadedB == 0 || g_lookListLoaded == 0)
            Error_System(3, (const char *)(0));
        mat = 0;
        if (special != 0) {
            lookName = g_listBlockB->name;
            found = 1;
            mat = g_listBlockB;
        } else {
            lookName = (const char *)poly;   /* the polygon's material name (+0) */
            found = 0;
            for (k = 0; k < 3; k++) {
                mat = g_wtb.recent[k];
                if (mat == 0)
                    break;
                if (U32(lookName, 0) == *(const u32a *)(const void *)mat->name &&
                    Str_Compare(lookName, mat->name) == 0) {
                    g_wtb.recent[k] = g_wtb.recent[0];
                    g_wtb.recent[0] = mat;
                    found = 1;
                    break;
                }
            }
        }
        if (found == 0) {
            look = Look_Find(lookName, g_lookList);
            if (look == 0) {
                mat = g_listBlockB;
            } else {
                mat = (TltRecord *)look->data;
                g_wtb.recent[2] = g_wtb.recent[1];
                g_wtb.recent[1] = g_wtb.recent[0];
                g_wtb.recent[0] = mat;
            }
            if (mat == g_listBlockB && g_imageSizeCount != 0) {
                Crt_FPrintf((void *)g_wtbLog, g_textMissingTexture);
                Crt_FPrintf((void *)g_wtbLog, g_formatMissingTexture, name,
                            (const char *)poly);
            }
        }
        if (mat->mlt == 0) {
            look = Look_Find(mat->material, g_lookItems);
            if (look != 0)
                matCache = (MltRecord *)look->data;
            if (matCache == g_listBlockA && g_imageSizeCount != 0) {
                Crt_FPrintf((void *)g_wtbLog, g_textMissingMaterial);
                Crt_FPrintf((void *)g_wtbLog, g_formatMissingMaterial, name,
                            mat->material);
            }
            mat->mlt = matCache;
        } else {
            matCache = mat->mlt;
        }
        if (mat->slot == 0xffffffffu) {
            if (solid != 0)
                NameGroup_Ensure(matCache, mat);
            else
                mat->slot = 0x100;
            if (g_testTextureRock == 0x1ff &&
                Str_CompareNoCase((const char *)poly, g_textSolidRock) == 0)
                g_testTextureRock = mat->slot - 0x100;
            if (g_testTextureSand == 0x1ff &&
                Str_CompareNoCase((const char *)poly, g_textSolidSand) == 0)
                g_testTextureSand = mat->slot - 0x100;
        }
        switch (matCache->kind.u32) {
        case 0:
        case 1:
        case 4:
            flags |= matCache->kind.u32 << 12 | matCache->word44 << 8 | matCache->word48 << 4;
            break;
        case 3:
            flags |= matCache->kind.u32 << 12 | mat->slot << 4;
            break;
        case 2:
        case 5:
        case 6:
        case 7:
            flags |= matCache->kind.u32 << 12 | matCache->word44 << 8 | (mat->slot - 0x100);
            break;
        case 8:
            flags |= 0xb000u | matCache->word44 << 8 | (mat->slot - 0x100);
            break;
        case 9:
            flags |= 0xc000u | matCache->word44 << 8 | (mat->slot - 0x100);
            break;
        case 10:
            flags |= 0xd000u | matCache->word44 << 8 | (mat->slot - 0x100);
            break;
        case 11:
            flags |= 0xe000u | matCache->word44 << 8 | (mat->slot - 0x100);
            break;
        }
        made = Model_AddFace(*out, (unsigned short)flags);
        if (made == 0) {
            g_wtb.status = 0xfffffff7u;
            return -1;
        }
        made->worldNormal[0].u32 = W12W_U((float)-poly->normal[0]);
        made->normal[0].u32 = made->worldNormal[0].u32;
        made->worldNormal[1].u32 = W12W_U((float)-poly->normal[1]);
        made->normal[1].u32 = made->worldNormal[1].u32;
        made->worldNormal[2].u32 = W12W_U((float)-poly->normal[2]);
        made->normal[2].u32 = made->worldNormal[2].u32;
        for (k = 0; k < (int32_t)n; k++) {
            Model_AddByte(*out, made, (unsigned char)WTB_CORNER(poly, k));
            sum = (int32_t)((uint32_t)sum + WTB_CORNER(poly, k));
        }
        for (k = (int32_t)n; k < 4; k++)
            sum = (int32_t)((uint32_t)sum + WTB_CORNER(poly, k));
        sum = (int32_t)((uint32_t)sum + poly->sum10);
        sum = (int32_t)((uint32_t)sum + n);
        sum = W12W_Fold(sum);
        rec = MESH_POLYS((*out)->block) + i;
        if (matCache->kind.u32 == 4) {
            SceneVertex *meshVerts = MESH_VERTS((*out)->block);

            for (k = 0; k < (int32_t)rec->count; k++) {
                SceneVertex *vx = &meshVerts[POLY_CORNERS(rec)[k]];

                vx->colour[0].f32 = (float)((double)matCache->rgb[0] / (double)g_world255);
                poly->rgb[0] = (uint8_t)Render_Ftol((double)vx->colour[0].f32);
                vx->colour[1].f32 = (float)((double)matCache->rgb[1] / (double)g_world255);
                poly->rgb[1] = (uint8_t)Render_Ftol((double)vx->colour[1].f32);
                vx->colour[2].f32 = (float)((double)matCache->rgb[2] / (double)g_world255);
                poly->rgb[2] = (uint8_t)Render_Ftol((double)vx->colour[2].f32);
            }
        } else {
            uint32_t hi = flags & 0xf000;

            if ((hi == 0xb000 || hi == 0xc000 || hi == 0xd000 || hi == 0xe000) && rec->count == 3) {
                SceneVertex *meshVerts = MESH_VERTS((*out)->block), *tri[3];
                int32_t lo = 0x7fffffff, up = (int32_t)0x80000001, atLo = 0, atUp = 0;

                for (k = 0; k < 3; k++)
                    tri[k] = &meshVerts[POLY_CORNERS(rec)[k]];
                for (k = 0; k < 3; k++) {
                    if ((double)lo > (double)tri[k]->local[2].f32)
                        lo = Render_Ftol((double)tri[k]->local[2].f32 + (double)g_worldHalf);
                    if (!((double)up >= (double)tri[k]->local[2].f32))
                        up = Render_Ftol((double)tri[k]->local[2].f32 + (double)g_worldHalf);
                }
                for (k = 0; k < 3; k++) {
                    int32_t t = Render_Ftol((double)tri[k]->local[2].f32 + (double)g_worldHalf);

                    if (t == lo)
                        atLo++;
                    else if (t == up)
                        atUp++;
                }
                if (atLo != atUp && atLo < atUp)
                    rec->flags |= 1;
            }
        }
        skip += (int32_t)step;
        poly = (WtbPoly *)(void *)((uint8_t *)poly + step);   /* a polygon is 0x38 or 0x3e file bytes */
    }
    if (g_imageSizeCount != 0) {
        Crt_FClose((void *)g_wtbLog);
        g_wtbLog = 0;
    }
    *offset += (uint32_t)sizeof(WtbHeader);
    *offset += (uint32_t)(int32_t)hdr->vertexCount * (uint32_t)sizeof(WtbVertex);
    *offset += (uint32_t)skip;
    if (sum != hdr->checksum) {
        g_wtb.status = 0xfffffffeu;
        Error_System(0x58, g_textBadChecksum, 0);
        return -1;
    }
    Model_UpdateCentre(*out);
    g_wtb.status = 0;
    return 0;
}