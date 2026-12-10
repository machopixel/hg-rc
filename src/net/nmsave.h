/* NMSAVE.CFG, the network game's start file: the shell writes it before a network mission (ShellNet:WriteNmsave),
 * the sim reads it at the mission's start (NetSave_Read / NetSave_Load) and the shell reads it back afterwards to go
 * on with the session (ShellNet:ReadNmsave), then deletes it.
 *
 * A small versioned file with only the fields something reads,
 * fixed sizes, little-endian, no addresses; 1.2's 0x66-byte header and 0x1e-byte records (with the dp_t* / heap
 * pointer slots) are gone, and so is compatibility with 1.2's HGSHELL.DLL.
 *
 *   header, NMSAVE_HEADER_SIZE (0x5a) bytes          player record, NMSAVE_PLAYER_SIZE (0x1d) bytes
 *   +0x00  char[4]  magic "HGNM"                      +0x00  char[0x18] pilot name (shell)
 *   +0x04  uint32   version (NMSAVE_VERSION)          +0x18  uint16     player id (sim: the keys)
 *   +0x08  uint32   session token                     +0x1a  uint16     unit slot (sim: object; shell: name slot)
 *   +0x0c  uint32   player count                      +0x1c  uint8      side, 1 the CNCS group (sim)
 *   +0x10  uint32   this machine's record index
 *   +0x14  uint8    transport slot (sim: net kind)
 *   +0x15  uint8[2] the two sides' player counts
 *   +0x17  uint8    missions left (shell)
 *   +0x18  uint8    next mission type (shell)
 *   +0x19  uint8    region (shell)
 *   +0x1a  char[0x40] transport path (shell)
 *
 * Header-only and plain C, so the C++ shell and the C sim share it. */
#ifndef HG_NET_NMSAVE_H
#define HG_NET_NMSAVE_H

#include <stdint.h>
#include <string.h>

#define NMSAVE_VERSION 1u
#define NMSAVE_HEADER_SIZE 0x5a
#define NMSAVE_PLAYER_SIZE 0x1d
#define NMSAVE_PATH_SIZE 0x40
#define NMSAVE_NAME_SIZE 0x18

typedef struct NmSaveHeader {
    uint32_t token;
    uint32_t count;
    uint32_t own;
    uint8_t slot;
    uint8_t sides[2];
    uint8_t missionsLeft;
    uint8_t nextType;
    uint8_t region;
    char path[NMSAVE_PATH_SIZE];
} NmSaveHeader;

typedef struct NmSavePlayer {
    char name[NMSAVE_NAME_SIZE];
    uint16_t id;
    uint16_t slot;
    uint8_t side;
} NmSavePlayer;

static inline void NmSave_Put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static inline uint32_t NmSave_Get32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static inline void NmSave_EncodeHeader(uint8_t *out, const NmSaveHeader *h)
{
    memset(out, 0, NMSAVE_HEADER_SIZE);
    memcpy(out, "HGNM", 4);
    NmSave_Put32(out + 0x04, NMSAVE_VERSION);
    NmSave_Put32(out + 0x08, h->token);
    NmSave_Put32(out + 0x0c, h->count);
    NmSave_Put32(out + 0x10, h->own);
    out[0x14] = h->slot;
    out[0x15] = h->sides[0];
    out[0x16] = h->sides[1];
    out[0x17] = h->missionsLeft;
    out[0x18] = h->nextType;
    out[0x19] = h->region;
    memcpy(out + 0x1a, h->path, NMSAVE_PATH_SIZE);
}

/* 0 when the magic or the version is not this file's: the caller then takes its "no file" path */
static inline int NmSave_DecodeHeader(const uint8_t *in, NmSaveHeader *h)
{
    memset(h, 0, sizeof(*h));
    if (memcmp(in, "HGNM", 4) != 0 || NmSave_Get32(in + 0x04) != NMSAVE_VERSION)
        return 0;
    h->token = NmSave_Get32(in + 0x08);
    h->count = NmSave_Get32(in + 0x0c);
    h->own = NmSave_Get32(in + 0x10);
    h->slot = in[0x14];
    h->sides[0] = in[0x15];
    h->sides[1] = in[0x16];
    h->missionsLeft = in[0x17];
    h->nextType = in[0x18];
    h->region = in[0x19];
    memcpy(h->path, in + 0x1a, NMSAVE_PATH_SIZE);
    return 1;
}

static inline void NmSave_EncodePlayer(uint8_t *out, const NmSavePlayer *p)
{
    memcpy(out, p->name, NMSAVE_NAME_SIZE);
    out[0x18] = (uint8_t)p->id;
    out[0x19] = (uint8_t)(p->id >> 8);
    out[0x1a] = (uint8_t)p->slot;
    out[0x1b] = (uint8_t)(p->slot >> 8);
    out[0x1c] = p->side;
}

static inline void NmSave_DecodePlayer(const uint8_t *in, NmSavePlayer *p)
{
    memcpy(p->name, in, NMSAVE_NAME_SIZE);
    p->id = (uint16_t)(in[0x18] | in[0x19] << 8);
    p->slot = (uint16_t)(in[0x1a] | in[0x1b] << 8);
    p->side = in[0x1c];
}

#endif
