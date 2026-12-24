#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh1/menu.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/name_entry.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/results.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern char gHardestScoresText[];
extern VECTOR gLetterScale;
extern SVECTOR gFacingTri[];
extern RECT D_800A2BBC;
extern s16 D_800A30E4;
void createScoreWalker();
extern void *gTexInfo;

#ifdef NON_MATCHING
s16 drawCharacter(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
#endif

extern s16 drawCharacter(void *obj, void *model, s16 fade, s32 shadow, Anim *anim);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/high_score", gHardestScoresText);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/high_score", gLetterScale);

s16 insertScore(ScoreTable *t, u32 score, char *name) {
    ScoreEntry *e;
    s16 ret = 0;
    s16 prev = -1;
    s16 n = 9;
    s16 cur = t->head;
    s16 i;

    do {
        e = &t->e[cur];
        if (e->score < score) {
            if (name == NULL) {
                return -1;
            }
            strcpy(t->e[t->free].name, name);
            t->e[t->free].score = score;
            t->last = t->free;
            if (prev == -1) {
                t->head = t->free;
                t->e[t->free].next = cur;
            } else {
                t->e[prev].next = t->free;
                t->e[t->free].next = cur;
            }
            ret = -1;
            break;
        }
        prev = cur;
        cur = e->next;
    } while (n--);
    cur = t->head;
    for (i = 0; i < 9; i++) {
        cur = t->e[cur].next;
    }
    t->free = cur;
    return ret;
}

void drawScores(ScoreTable *t, s16 time) {
    s16 *tbl;
    u8 top[3];
    u8 bottom[3];
    s16 n;
    s16 i;
    s16 y0;
    s16 rank;
    s32 h;
    s32 sy;
    ScoreEntry *e;
    s32 score;
    s32 sy2;
    s16 cur;
    s16 a, b;
    s16 y;

    tbl = gSinTable;
    i = 0;
    rank = 1;
    y0 = lerp12(0x38, 0x10E, time);
    h = (s16)lerp12(0x400, 0x1FA0, time);
    sy = (h * 0x800) >> 12;
    // FAKE: runs once; the extra loop level only sets the register order (y, cur, t)
    while (1) {
        cur = t->head;
        n = 0;
        sy2 = sy;
    loop:
        a = i * 17 + gFrameCount;
        b = (i + 1) * 17 + gFrameCount;
        top[0] = ((tbl[(a * 16) & 0xFF0] * 127) >> 12) + 127;
        top[1] = ((tbl[(a * 19) & 0xFFF] * 127) >> 12) + 127;
        top[2] = ((tbl[(a * 6) & 0xFFE] * 127) >> 12) + 127;
        bottom[0] = ((tbl[(b * 16) & 0xFF0] * 127) >> 12) + 127;
        bottom[1] = ((tbl[(b * 19) & 0xFFF] * 127) >> 12) + 127;
        bottom[2] = ((tbl[(b * 6) & 0xFFE] * 127) >> 12) + 127;
        y = y0 + ((h * i << 6) >> 12);
        drawDigitNumber(0x23, y + 8, rank, 0x753, sy, (int)top, (int)bottom);
        e = &t->e[cur];
        score = e->score;
        drawPaddedDigits(0x5C, y + 8, score, 0x3F7, sy, (int)top, (int)bottom, 8);
        rank++;
        if (cur == t->last && (gFrameCount & 8)) {
            drawText(0xDA, y + 10, e->name, 0x800, sy, gColorWhite, gColorWhite);
        } else {
            drawText(0xDA, y + 10, t->e[cur].name, 0x800, sy2, top, bottom);
        }
        i++;
        cur = t->e[cur].next;
        if (++n < 10)
            goto loop;
        break;
    }
}

/* Task data of the high-score screen. */
typedef struct {
    s16 camAngle;
    s16 camHeight;
    s16 slide;
    s16 targetHeight;
    s16 pad8;
    s16 targetTimer;
    s16 camSpeed;
    s16 settled;
    s16 walkersLeft;
    s16 walkerTimer;
    s16 timeout;
} HighScoreScreen;

void highScoreTask(void) {
    HighScoreScreen *d = (HighScoreScreen *)gCurTask->vals;
    RECT unused = D_800A2BBC;
    u8 *p = gSaveData->players[gSaveData->currentPlayer].scores;
    s16 y;
    s32 dy;
    s32 x;

    if (d->walkerTimer-- < 0 && d->walkersLeft != 0) {
        createScoreWalker();
        d->walkerTimer = 2;
        d->walkersLeft--;
    }
    drawText(0xA0, 0x22, gHardestScoresText, 0x753, 0x578, gColorPeach, gColorRed);
    drawScores(p, d->slide);
    d->slide = stepTowards(d->slide, 0, 0x40);
    setOrbitCamera(d->camAngle, d->camHeight);
    y = d->camHeight;
    d->camHeight = y + d->camSpeed;
    x = (u16)d->camAngle + 1;
    dy = y - d->camHeight;
    dy >>= 1;
    x += ABS(dy);
    d->camAngle = x;
    if (d->camHeight < 0xC8) {
        d->camHeight = 0xC8;
    }
    if (d->camHeight > d->targetHeight && d->camSpeed >= -0x3F) {
        d->camSpeed--;
    }
    if (d->camHeight < d->targetHeight && d->camSpeed < 0x40) {
        d->camSpeed++;
    }
    if (d->camSpeed == 0 && d->settled == 0) {
        d->settled = -1;
        d->targetHeight = d->camHeight;
    }
    if (d->targetTimer-- < 0) {
        d->targetTimer = randRange(60) + 30;
        d->targetHeight = randRange(3048) + 200;
        d->settled = 0;
    }
    drawSpotlitFloor();
    drawSkipHelp();
    if (gScoreScreenOn != 0 && ((gPadPressed[0] & 0x800) || d->timeout-- < 0)) {
        gScoreScreenOn = 0;
        gLoadState = 6;
        if (gDemoMode != 0) {
            if (gPadPressed[0] & 0x800) {
                gSaveData->attractMode = 0;
            }
            if (gSaveData->attractMode != 0) {
                startTransition(9);
            } else {
                startTransition(7);
            }
        } else if (gGameComplete != 0 && gSaveData->players[gSaveData->currentPlayer].percent2 == 100
                   && gSaveData->players[gSaveData->currentPlayer].percent3 == gSaveData->players[gSaveData->currentPlayer].percent2) {
            startTransition(11);
        } else {
            startTransition(7);
        }
        freeSounds(gLevelSoundMem);
        D_800A30E4 = -1;
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/high_score", D_800A2BBC);

typedef struct {
    SVECTOR rot;
    u8 pad8[0x16C];
} ScoreWalkerModel;

typedef struct {
    SVECTOR pos;
    u8 pad8[0x24];
    ScoreWalkerModel model;
    Anim anim;
    SVECTOR spin;
    SVECTOR pad1D8;
    SVECTOR carryOffset;
    SVECTOR step;
    u8 pad1F0[0xC];
    struct Task *carrier;
    s32 carrierId;
} ScoreWalker;

void resetWalkerStep(ScoreWalker *obj, s32 unused) {
    obj->step.vx = 0;
    obj->step.vy = 0;
    obj->step.vz = 0x20;
    obj->spin.vx = 0;
    obj->spin.vy = 0;
    obj->spin.vz = 0;
}

void nextWalkerAnim(ScoreWalker *obj) {
    s16 id = randRange(0x2E);

    changeAnim(&obj->anim, id, 0, 0xF6, 0x10);
    resetWalkerStep(obj, 0);
    obj->spin.vx = 0;
    obj->spin.vz = 0;
}

void initScoreWalker(ScoreWalker *obj) {
    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = randRange(0x1000);
    gTempPos2.vx = 0;
    gTempPos2.vz = 0xAF0;
    gTempPos2.vy = 0;
    transformPoint(&gTempPos, &gTempPos2, &gStageCenter, (SVECTOR *)obj);
    obj->model.rot.vx = 0;
    obj->model.rot.vz = 0;
    obj->model.rot.vy = gTempPos.vy + 0x800;
    obj->carrier = 0;
    initAnim(&obj->anim);
    setAnim(&obj->anim, 0, 0, 0xF6, 0x10);
    setAnim(&obj->anim, 0, 0, 0xF6, 0x10);
    setAnimLook(&obj->anim, (s16)randRange(gLookCount));
    nextWalkerAnim(obj);
}

void moveScoreWalker(ScoreWalker *obj) {
    VECTOR tmp;
    s16 saved;
    ScoreWalker *src;

    obj->model.rot.vx += obj->spin.vx;
    obj->model.rot.vy += obj->spin.vy;
    obj->model.rot.vz += obj->spin.vz;
    saved = obj->step.vz;
    if (saved > 0) {
        if (obj->anim.blendState == 0) {
            obj->step.vz = animStepDistance(&obj->anim);
        }
        transformPoint(&obj->model.rot, &obj->step, (SVECTOR *)obj, (SVECTOR *)obj);
    } else {
        rotMatrixXYZ(&obj->model.rot, &gTempMatrix);
        ApplyMatrix(&gTempMatrix, &obj->step, &tmp);
        obj->pos.vx += tmp.vx * 3;
        obj->pos.vy += tmp.vy * 3;
        obj->pos.vz += tmp.vz * 3;
    }
    obj->step.vz = saved;
    if (obj->carrier != NULL) {
        if (obj->carrierId == obj->carrier->id) {
            src = (ScoreWalker *)obj->carrier->vals;
            obj->pos.vx = src->pos.vx;
            obj->pos.vy = src->pos.vy;
            obj->pos.vz = src->pos.vz;
            obj->model.rot.vx = src->model.rot.vx;
            obj->model.rot.vy = src->model.rot.vy;
            obj->model.rot.vz = src->model.rot.vz;
            transformPoint(&obj->model.rot, &obj->carryOffset, (SVECTOR *)obj, (SVECTOR *)obj);
        } else {
            obj->carrier = NULL;
            obj->carrierId = -1;
        }
    }
}

extern void nextWalkerAnim(ScoreWalker *obj);
extern void initScoreWalker(ScoreWalker *obj);
extern void moveScoreWalker(ScoreWalker *obj);

void scoreWalkerTask(void) {
    ScoreWalker *obj = (ScoreWalker *)gCurTask->vals;
    s16 fade = 0xFFF;
    s16 dist = distanceXZ(&obj->pos, &gStageCenter);
    s16 n;
    u32 *ot;

    if (dist > 0x9F0) {
        fade = 0x1000 - (dist - 0x9F0) * 16;
        if (fade < 0) {
            fade = 0;
        }
    }
    n = drawCharacter(obj, &obj->model, fade, 0, &obj->anim);
    if (gOtz > 8 && n >= 8) {
        ot = gCurOt + gOtz;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrims(ot, gBodyOt + 0x14, gBodyOt);
        }
    }
    moveScoreWalker(obj);
    if (advanceAnim(&obj->anim) != 0) {
        nextWalkerAnim(obj);
    }
    if (dist > 0xAF1) {
        initScoreWalker(obj);
    }
}

void createScoreWalker(void) {
    struct Task *task;

    task = createTask(scoreWalkerTask, 3, 0x298);
    if (task != NULL) {
        initScoreWalker((ScoreWalker *)task->vals);
    }
}

void highScoreInitTask(void) {
    HighScoreScreen *d = (HighScoreScreen *)gCurTask->vals;

    d->slide = 0x1000;
    d->targetTimer = 30;
    d->targetHeight = 1488;
    d->camSpeed = 0;
    d->timeout = 300;
    d->walkersLeft = 20;
    d->walkerTimer = 30;
    highScoreTask();
    gCurTask->func = highScoreTask;
}

int getAnimEnd(short i) {
    return *gAnims[i].p - 1;
}

s16 getSpotBrightness(SVECTOR *pos) {
    s16 dx = pos->vx - gSpotX;
    s16 dz = pos->vz - gSpotZ;
    s16 dist = SquareRoot0(dx * dx + dz * dz);

    if (dist > 3000) {
        dist = 3000;
    }
    return 0x1000 - dist;
}

/* A character under one letter of the name entry, dropping in or walking off. */
typedef struct {
    Anim anim;
    SVECTOR pos;
    SVECTOR rot;
    s16 speed;
    s16 letter;
    s16 height;
    s16 dist;
    s16 angle;
    s16 delay;
} LetterMan;

/* volatile here but not in name_entry.c: each form is needed to match
 * (docs/tu-map.md). */
extern struct Task *volatile gNameEntryTask;

void letterFallTask(void) {
    LetterMan *p = (LetterMan *)gCurTask->vals;
    s16 fade = getSpotBrightness(&p->pos);
    NameEntry *owner;
    SVECTOR pos;
    s16 n;
    u32 *ot;

    if (gNameEntryTask != NULL) {
        owner = (NameEntry *)gNameEntryTask->vals;
        if (p->delay != 0) {
            p->delay--;
            return;
        }
        pos.vx = p->pos.vx;
        pos.vy = p->pos.vy;
        pos.vz = p->pos.vz;
        pos.vy += p->height;
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gViewMatrix);
        n = drawCharacter(&pos, &p->rot, fade, 0, &p->anim);
        if (gOtz > 8 && n >= 8) {
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrims(ot, gBodyOt + 0x14, gBodyOt);
            }
        }
        drawHeldLetter(&pos, p->letter + 0x41, -0x200, gStageCenterDepth, 0);
        p->height += p->speed;
        p->speed -= 8;
        if (p->height >= 0) {
            return;
        }
        owner->taken[p->letter] = 0;
    }
    removeCurrentTask();
}

void createFallingLetter(s16 letter, s16 delay) {
    LetterMan *p;
    s16 n;
    struct Task *task = createTask(letterFallTask, 1, 0x4C);

    if (task != NULL) {
        p = (LetterMan *)task->vals;
        n = letter;
        if (letter <= 0 || letter >= gLookCount) {
            n = randRange(gLookCount - 1) + 1;
        }
        initAnim(&p->anim);
        setAnim(&p->anim, 0x16, 0, 0xF6, 8);
        setAnim(&p->anim, 0x16, 0, 0xF6, 8);
        setAnimLook(&p->anim, n);
        p->delay = delay;
        p->speed = -0x30;
        p->letter = letter;
        p->height = gCameraPos.vy + 0x80;
        gTempPos.vz = 0x780;
        gTempPos.vy = 0;
        gTempPos.vx = 0;
        p->rot.vx = 0;
        p->rot.vz = 0;
        p->rot.vy = -letter * 0x9D;
        transformPoint(&p->rot, &gTempPos, &gStageCenter, &p->pos);
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gViewMatrix);
    }
}

void letterLeaveTask(void) {
    LetterMan *obj = (LetterMan *)gCurTask->vals;
    SVECTOR pos;
    u32 *ot;
    s16 vis;

    obj->dist -= 0x20;
    if (obj->dist < -0x1068) {
        removeCurrentTask();
        return;
    }
    gTempPos.vz = obj->dist;
    gTempPos.vy = 0;
    gTempPos.vx = 0;
    gTempPos2.vx = 0;
    gTempPos2.vz = 0;
    gTempPos2.vy = obj->angle;
    transformPoint(&gTempPos2, &gTempPos, &gStageCenter, &pos);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    gTempPos2.vy += 0x800;
    setAnimLook((Anim *)obj, obj->letter % gLookCount);
    vis = drawCharacter(&pos, &gTempPos2, 0xFFF, 0, &obj->anim);
    if (gOtz > 8 && vis >= 8) {
        ot = gCurOt + gOtz;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrims(ot, gBodyOt + 0x14, gBodyOt);
        }
    }
    drawHeldLetter(&pos, obj->letter + 0x41, 0x400, gStageCenterDepth, 0);
    advanceAnim(&obj->anim);
}

void createLeavingLetter(s32 letter, s16 dist, s16 angle) {
    struct Task *task;
    LetterMan *obj;

    task = createTask(letterLeaveTask, 1, 0x4C);
    if (task != NULL) {
        obj = (LetterMan *)task->vals;
        initAnim(&obj->anim);
        setAnim(&obj->anim, 4, 0, 0xF6, 8);
        setAnim(&obj->anim, 4, 0, 0xF6, 8);
        obj->dist = dist;
        obj->angle = angle;
        obj->letter = letter - 0x41;
    }
}

typedef struct {
    SVECTOR *v[4];
    u8 pad10[2];
    s16 tri;
} GlyphFace;

typedef struct {
    u8 pad0[0xC];
    u16 count;
    u8 padE[6];
    GlyphFace faces[1];
} GlyphMesh;

void drawHeldLetter(pos, letter, size, depth, selected)
SVECTOR *pos;
s16 letter;
s32 size;
u16 depth;
s16 selected;

{
    SVECTOR unused[5];
    SVECTOR ang;
    VECTOR a;
    VECTOR b;
    VECTOR c;
    u8 grad[8][4];
    VECTOR scale = gLetterScale;
    GlyphMesh *mesh;
    GlyphFace *f;
    PackedG3 *g3;
    PackedG4 *p;
    u8 *from;
    u8 *to;
    u32 *ot;
    s32 t;
    s32 z;
    s16 id;
    s16 k;

    rotMatrixXYZ(&gModelRot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, (SVECTOR *)((u8 *)gJoints + 0x38), &a);
    ApplyMatrix(&gTempMatrix, (SVECTOR *)((u8 *)gJoints + 0x58), &b);
    c.vx = pos->vx + ((a.vx + b.vx) >> 1);
    c.vy = pos->vy + ((a.vy + b.vy) >> 1);
    c.vz = pos->vz + ((a.vz + b.vz) >> 1);
    gRelPos.vx = c.vx - gCameraPos.vx;
    gRelPos.vy = c.vy - gCameraPos.vy;
    gRelPos.vz = c.vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    lookAtAngles32(&a, &b, &ang);
    ang.vy = 0xC00 - ang.vy;
    rotMatrixYZX(&ang, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &scale);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    if (RotNclip3(&gFacingTri[0], &gFacingTri[1], &gFacingTri[2], (s32 *)&gTempPos, (s32 *)&gTempPos,
                  (s32 *)&gTempPos, (s32 *)&gGteP, (s32 *)&gGteP, &gGteFlag) <= 0) {
        to = gColorWhite;
        from = gColorOrange;
    } else {
        to = gColorDarkRed;
        from = gColorBrown;
    }
    if (selected != 0) {
        to = gColorBlue;
        from = gColorWhite;
    }
    k = 7;
    do {
        t = k * 0x249;
        grad[k][0] = lerp12(from[0], to[0], t);
        grad[k][1] = lerp12(from[1], to[1], t);
        grad[k][2] = lerp12(from[2], to[2], t);
    } while (k-- != 0);
    z = RotTransPers(&gZeroVec, (s32 *)&gTempPos, &gGteP, &gGteFlag);
    gOtz = z;
    if (z < (s16)depth) {
        gOtz = z - 0x60;
    } else {
        gOtz = z + 0x80;
    }
    gOtz >>= 1;
    if (gOtz >= 8 && (u16)(id = letter - 0x37) < 0x24) {
        mesh = getPackEntry(gFont, id);
        letter = mesh->count;
        f = mesh->faces;
        while (letter-- != 0) {
            if (f->tri != 0) {
                g3 = gNextPrim;
                RotTransPers3(f->v[2], f->v[1], f->v[0], &g3->xy0, &g3->xy1, &g3->xy2, (s32 *)&gGteP, &gGteFlag);
                if (!(gGteFlag & 0xFFFE0000)) {
                    *(u32 *)&g3->r0 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&g3->r1 = *(u32 *)grad[f->v[1]->pad];
                    *(u32 *)&g3->r2 = *(u32 *)grad[f->v[0]->pad];
                    SetPolyG3(g3);
                    ot = &gCurOt[gOtz];
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        AddPrim(ot, g3++);
                    }
                    gNextPrim = g3;
                }
            } else {
                p = gNextPrim;
                RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &gGteP, &gGteFlag);
                if (!(gGteFlag & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[3]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    *(u32 *)&p->r3 = *(u32 *)grad[f->v[1]->pad];
                    SetPolyG4(p);
                    ot = &gCurOt[gOtz];
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        AddPrim(ot, p++);
                    }
                    gNextPrim = p;
                }
            }
            f++;
        }
    }
}

void getFloorColor(u8 *rgb, s16 x, s16 z) {
    s32 dx = (x - gSpotX) >> 3;
    s32 dz = (z - gSpotZ) >> 3;
    s32 dist = SquareRoot0(dx * dx + dz * dz);
    s32 c;

    if (dist > 250) {
        dist = 250;
    }
    c = ((255 - dist) * 3800) >> 12;
    rgb[0] = c;
    rgb[1] = c;
    rgb[2] = 255 - dist;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 uv0;
    u8 r1, g1, b1, p1;
    s32 xy1;
    s32 uv1;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s32 xy3;
    u16 uv3;
    u16 pad3;
} FloorPrim;

typedef struct {
    u8 pad0[0x2C];
    s32 uv0;
    u8 pad30[4];
    u16 uv2;
    u8 pad36[2];
    u16 uv3;
    u8 pad3A[6];
    s32 uv1;
} FloorTex;

void drawSpotlitFloor(void) {
    SVECTOR v[4];
    FloorPrim *p;
    FloorPrim *q;
    FloorPrim *t;
    u32 *ot;
    s32 cx;
    s32 cz;
    s16 i;
    s16 j;
    s16 x0;
    s16 x1;
    s16 z0;
    s16 z1;

    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    p = gNextPrim;
    cx = (gSpotX / 640) * 640;
    cz = (gSpotZ / 640) * 640;
    for (i = -6; i < 5; i++) {
        x0 = cx + i * 640;
        v[0].vx = x0;
        x1 = cx + (i + 1) * 640;
        v[1].vx = x1;
        v[2].vx = x0;
        v[3].vx = x1;
        q = p;
        for (j = -6; j < 5; j++) {
            z0 = cz + j * 640;
            v[0].vz = z0;
            v[1].vz = z0;
            z1 = cz + (j + 1) * 640;
            v[2].vz = z1;
            v[3].vz = z1;
            RotTransPers4(&v[0], &v[1], &v[2], &v[3], &p->xy0, &p->xy1, &p->xy2, &p->xy3, &gGteP, &gGteFlag);
            SetPolyGT4((POLY_GT4 *)p);
            SetShadeTex(p, 0);
            getFloorColor(&p->r0, v[0].vx, v[0].vz);
            getFloorColor(&p->r1, v[1].vx, v[1].vz);
            getFloorColor(&p->r2, v[2].vx, v[2].vz);
            getFloorColor(&p->r3, v[3].vx, v[3].vz);
            q->uv0 = ((FloorTex *)gTexInfo)->uv0;
            q->uv1 = ((FloorTex *)gTexInfo)->uv1;
            q->uv2 = ((FloorTex *)gTexInfo)->uv2;
            *(s16 *)&q->uv3 = ((FloorTex *)gTexInfo)->uv3;
            ot = gCurOt + 0x9FD;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                t = q;
                q++;
                p++;
                AddPrim(ot, t);
            }
        }
    }
    gNextPrim = p;
}

INCLUDE_DATA("asm/dh1/nonmatchings/ui/high_score", gFacingTri);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/high_score", gCheatCodes);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/high_score", D_80085398);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/high_score", D_8008539C);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/high_score", gSinTable);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/high_score", gAsinTable);
