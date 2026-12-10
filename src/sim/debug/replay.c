/*
 * The replay test (replay.h). Not part of the original game.
 *
 * The recording is a text file, one record per line, in the order the simulation reads them:
 *   HGREPLAY 1 <command line>      header
 *   F <frame>                      a simulation frame begins (Replay_Frame)
 *   S <steps>                      the clock steps of the frame (Clock_RunSteps)
 *   K <down> <repeat> <scancode> <extended> <vk>   a key event; k ends one pump's keys
 *   A / B / X / Y / V <value>      window active, mouse buttons, modifier key state, key character, voice status
 *   M <dx bits> <dy bits>          mouse movement (float bits)
 *   W <message> <wParam>           a window message (informational, skipped on replay)
 * On replay every read takes the next record; a record of another kind than the read expects is a desync: it is
 * written to debug.log and the digest, and the rest of the run uses the live values.
 *
 * The digest (digest=<file>) has one block per frame: "frame <n> time <g_simTime> step <g_frameTime> ..." then one
 * line per unit and per active shot / debris piece, every field by name and every float as its bits, so that two
 * runs (or two builds with different record layouts) can be compared with a plain text diff. Pointers are left out:
 * heap addresses differ between runs.
 */
#include "replay.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../hooks/hook.h"
#include "../../launcher/debug.h"
#include "../../platform/plat.h"
#include "../util/access.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../data/shots.h"
#include "../data/debris.h"
#include "../data/effects.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/sim9.h"

enum { REPLAY_OFF, REPLAY_RECORD, REPLAY_PLAY };

static int s_mode = REPLAY_OFF;
static FILE *s_rec;         /* the recording being written or read */
static FILE *s_digest;      /* the digest being written */
static uint32_t s_frame;    /* simulation frames since the sim started */
static uint32_t s_line;     /* records read on replay (for the desync report) */

static void Desync(char want, const char *got)
{
    char text[200];

    snprintf(text, sizeof(text), "replay: desync at record %u (frame %u): expected '%c', found \"%.80s\"; live input from here\n",
             (unsigned)s_line, (unsigned)s_frame, want, got != NULL ? got : "(end of file)");
    DebugPrintf("%s", text);
    if (s_digest != NULL)
        fputs(text, s_digest);
    fclose(s_rec);
    s_rec = NULL;
    s_mode = REPLAY_OFF;
}

/* The next record of kind `tag` on replay, its text after the tag in buf; 0 (and live from then on) when the next
   record is of another kind. Window message records are skipped. */
static int ReadRecord(char tag, char *buf, size_t size)
{
    char line[256];

    for (;;) {
        if (fgets(line, sizeof(line), s_rec) == NULL) {
            Desync(tag, NULL);
            return 0;
        }
        s_line++;
        if (line[0] == 'W')
            continue;
        if (line[0] != tag || (line[1] != ' ' && line[1] != '\n' && line[1] != '\r')) {
            line[strcspn(line, "\r\n")] = 0;
            Desync(tag, line);
            return 0;
        }
        snprintf(buf, size, "%s", line + 1);
        return 1;
    }
}

/* text copied into buf (NULL stays NULL) */
static const char *Copy(const char *text, char *buf, size_t size)
{
    if (text == NULL)
        return NULL;
    snprintf(buf, size, "%s", text);
    return buf;
}

void Replay_Start(void)
{
    /* each value copied out at once: Hooks_ConfigString hands back one shared buffer */
    char recName[260], playName[260], digestName[260];
    const char *rec = Copy(Hooks_ConfigString("record"), recName, sizeof(recName));
    const char *play = Copy(Hooks_ConfigString("replay"), playName, sizeof(playName));
    const char *digest = Copy(Hooks_ConfigString("digest"), digestName, sizeof(digestName));
    const char *cmd = Plat_CommandLine();

    s_frame = 0;
    s_line = 0;
    if (play != NULL) {
        char header[512];

        s_rec = fopen(play, "r");
        if (s_rec == NULL) {
            DebugPrintf("replay: cannot open %s; live run\n", play);
        } else {
            s_mode = REPLAY_PLAY;
            if (fgets(header, sizeof(header), s_rec) == NULL || strncmp(header, "HGREPLAY 1 ", 11) != 0) {
                DebugPrintf("replay: %s is not a recording; live run\n", play);
                fclose(s_rec);
                s_rec = NULL;
                s_mode = REPLAY_OFF;
            } else {
                header[strcspn(header, "\r\n")] = 0;
                DebugPrintf("replay: playing %s (recorded with: %s)\n", play, header + 11);
                if (cmd != NULL && strcmp(header + 11, cmd) != 0)
                    DebugPrintf("replay: this run's command line differs: %s\n", cmd);
            }
        }
    } else if (rec != NULL) {
        s_rec = fopen(rec, "w");
        if (s_rec == NULL) {
            DebugPrintf("replay: cannot write %s; not recording\n", rec);
        } else {
            s_mode = REPLAY_RECORD;
            fprintf(s_rec, "HGREPLAY 1 %s\n", cmd != NULL ? cmd : "");
            DebugPrintf("replay: recording to %s\n", rec);
        }
    }
    if (digest != NULL) {
        s_digest = fopen(digest, "w");
        if (s_digest == NULL)
            DebugPrintf("replay: cannot write the digest %s\n", digest);
        else
            DebugPrintf("replay: digest to %s\n", digest);
    }
}

void Replay_End(void)
{
    if (s_rec != NULL)
        fclose(s_rec);
    if (s_digest != NULL)
        fclose(s_digest);
    s_rec = NULL;
    s_digest = NULL;
    s_mode = REPLAY_OFF;
}

static uint32_t Bits(float f)
{
    uint32_t u;

    memcpy(&u, &f, sizeof(u));
    return u;
}

static void Digest(void)
{
    int i;

    fprintf(s_digest, "frame %u time %u step %u real %u rand %d %d noise %d fx %u units %d\n", (unsigned)s_frame,
            (unsigned)g_simTime, (unsigned)g_frameTime, (unsigned)g_realTime, (int)g_copyBlock.ringRandomAt,
            (int)g_copyBlock.ringRandomAtB, (int)g_copyBlock.ringNoiseAt, (unsigned)g_fxCount, (int)g_unitCount);
    for (i = 0; i < 32; i++) {
        const Unit *u;
        const GearBlock *g;

        if (PTRTAB(i) == 0)
            continue;
        u = UNIT(i);
        fprintf(s_digest,
                " unit %d kind %u number %u group %u owner %u slot %u driver %u flags %04x pos %08x %08x %08x heading %08x"
                " orderState %04x orderKey %04x partnerKey %04x orderFlags %08x orderStep %08x coverEntry %08x",
                i, (unsigned)u->kind.u32, (unsigned)u->number.u32, (unsigned)u->group.u32, (unsigned)u->owner.u32,
                (unsigned)u->slot.u32, (unsigned)u->driver.u32, (unsigned)u->flags.u16, (unsigned)u->posX.u32,
                (unsigned)u->posY.u32, (unsigned)u->posZ.u32, (unsigned)u->heading.u32, (unsigned)u->orderState.u16,
                (unsigned)u->orderKey.u16, (unsigned)u->partnerKey.u16, (unsigned)u->orderFlags.u32,
                (unsigned)u->orderStep.u32, (unsigned)u->coverEntry.u32);
        if (u->gearRec != 0) {
            g = u->gearRec;
            fprintf(s_digest, " | gear heat %08x throttle %08x mode %u slots %u selected %d speedLimit %08x state %04x"
                              " flags %04x damageFlash %u",
                    (unsigned)g->heat.u32, (unsigned)g->throttle.u32, (unsigned)g->mode.u32, (unsigned)g->slotCount.u32,
                    (int)g->selectedSlot.s32, (unsigned)g->speedLimit.u32, (unsigned)g->stateFlags, (unsigned)g->flags,
                    (unsigned)g->damageFlash);
        }
        fputc('\n', s_digest);
    }
    for (i = 0; i < SHOTS; i++) {
        const ShotRecord *s = &g_shots[i];

        if (s->active.u == 0)
            continue;
        fprintf(s_digest, " shot %d kind %u pos %08x %08x %08x vel %08x %08x %08x\n", i, (unsigned)s->kind.u,
                (unsigned)s->pos[0].u, (unsigned)s->pos[1].u, (unsigned)s->pos[2].u, (unsigned)s->vel[0].u,
                (unsigned)s->vel[1].u, (unsigned)s->vel[2].u);
    }
    for (i = 0; i < DEBRIS; i++) {
        const DebrisRecord *d = &g_debris[i];

        if (d->object == 0)
            continue;
        fprintf(s_digest, " debris %d pos %08x %08x %08x vel %08x %08x %08x\n", i, (unsigned)d->pos[0].u,
                (unsigned)d->pos[1].u, (unsigned)d->pos[2].u, (unsigned)d->vel[0].u, (unsigned)d->vel[1].u,
                (unsigned)d->vel[2].u);
    }
}

void Replay_Frame(void)
{
    char buf[64];

    s_frame++;
    if (s_mode == REPLAY_RECORD)
        fprintf(s_rec, "F %u\n", (unsigned)s_frame);
    else if (s_mode == REPLAY_PLAY && ReadRecord('F', buf, sizeof(buf)) && strtoul(buf, NULL, 10) != s_frame)
        Desync('F', buf);
    if (s_digest != NULL)
        Digest();
}

uint64_t Replay_Steps(uint64_t live)
{
    char buf[64];

    if (s_mode == REPLAY_RECORD)
        fprintf(s_rec, "S %llu\n", (unsigned long long)live);
    else if (s_mode == REPLAY_PLAY && ReadRecord('S', buf, sizeof(buf)))
        return (uint64_t)strtoull(buf, NULL, 10);
    return live;
}

int Replay_NextKey(InputKey *key)
{
    char buf[128];
    int r;

    if (s_mode == REPLAY_RECORD) {
        r = Input_NextKey(key);
        if (r)
            fprintf(s_rec, "K %d %d %d %d %d\n", key->down, key->repeat, key->scancode, key->extended, key->vk);
        else
            fputs("k\n", s_rec);
        return r;
    }
    if (s_mode == REPLAY_PLAY) {
        InputKey live;
        char line[256];

        while (Input_NextKey(&live))
            ;   /* the live keys are dropped */
        /* a 'k' ends this pump's keys; anything else must be a 'K' */
        do {
            if (fgets(line, sizeof(line), s_rec) == NULL) {
                Desync('K', NULL);
                return Input_NextKey(key);
            }
            s_line++;
        } while (line[0] == 'W');
        if (line[0] == 'k')
            return 0;
        if (line[0] != 'K' || sscanf(line + 1, "%d %d %d %d %d", &key->down, &key->repeat, &key->scancode,
                                     &key->extended, &key->vk) != 5) {
            line[strcspn(line, "\r\n")] = 0;
            snprintf(buf, sizeof(buf), "%s", line);
            Desync('K', buf);
            return Input_NextKey(key);
        }
        return 1;
    }
    return Input_NextKey(key);
}

uint32_t Replay_Value(char tag, uint32_t live)
{
    char buf[64];

    if (s_mode == REPLAY_RECORD)
        fprintf(s_rec, "%c %u\n", tag, (unsigned)live);
    else if (s_mode == REPLAY_PLAY && ReadRecord(tag, buf, sizeof(buf)))
        return (uint32_t)strtoul(buf, NULL, 10);
    return live;
}

void Replay_MouseMove(float *dx, float *dy)
{
    char buf[64];
    unsigned x, y;

    if (s_mode == REPLAY_RECORD) {
        fprintf(s_rec, "M %08x %08x\n", (unsigned)Bits(*dx), (unsigned)Bits(*dy));
    } else if (s_mode == REPLAY_PLAY && ReadRecord('M', buf, sizeof(buf))) {
        if (sscanf(buf, "%x %x", &x, &y) == 2) {
            uint32_t ux = x, uy = y;

            memcpy(dx, &ux, sizeof(*dx));
            memcpy(dy, &uy, sizeof(*dy));
        }
    }
}

void Replay_NoteMessage(uint32_t message, uint32_t wParam)
{
    if (s_mode == REPLAY_RECORD)
        fprintf(s_rec, "W %x %x\n", (unsigned)message, (unsigned)wParam);
}
