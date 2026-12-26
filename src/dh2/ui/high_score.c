#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh2/anim.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/movie.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/cd_audio.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/game_46C30.h"
#include "dh2/game_5E250.h"
#include "dh2/gfx/anim.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/transform.h"
#include "dh2/ui/high_score.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

extern Unk8003BA6C_Task *createTask(void (*fn)(), s16 flags, s16 size);

extern s16 gSpotX;
extern s16 gSpotZ;

s16 getSpotBrightness(SVECTOR *pos) {
    s16 dx = pos->vx - gSpotX;
    s16 dz = pos->vz - gSpotZ;
    s16 dist = SquareRoot0(dx * dx + dz * dz);

    if (dist > 3000) {
        dist = 3000;
    }
    return 0x1000 - dist;
}

typedef struct {
    u8 pad0[0x2C];
    SVECTOR pos;
    SVECTOR rot;
    s16 speed;
    s16 letter;
    s16 height;
    u8 pad42[4];
    s16 delay;
} Unk80067298;

typedef struct {
    u8 pad0[0x266];
    u8 taken[1];
} Unk80067298_Owner;

extern s16 gStageCenterDepth;

extern void drawHeldLetter();

void letterFallTask(void) {
    Unk80067298 *p = (Unk80067298 *)gCurTask->vals;
    s16 r = getSpotBrightness(&p->pos);
    Unk80067298_Owner *o;
    SVECTOR v;

    if (gTaskPtrs[19] != NULL) {
        o = (Unk80067298_Owner *)gTaskPtrs[19]->vals;
        if (p->delay-- > 0) {
            return;
        }
        v.vx = p->pos.vx;
        v.vy = p->pos.vy;
        v.vz = p->pos.vz;
        v.vy += p->height;
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gViewMatrix);
        drawCharacter(&v, &p->rot, r, 0, p);
        drawHeldLetter(&v, p->letter + 0x41, -0x200, gStageCenterDepth, 0);
        p->height += p->speed;
        p->speed -= 8;
        if (p->height >= 0) {
            return;
        }
        playSoundCentered(0x4A);
        o->taken[p->letter] = 0;
    }
    removeCurrentTask();
}

extern SVECTOR gStageCenter;

void createFallingLetter(s32 a, s16 b) {
    struct Task *t = createPlainTask(letterFallTask, 0x48);
    s16 n;

    n = a;
    if (t != NULL) {
        Unk80067298 *d = (Unk80067298 *)t->vals;

        initAnim(d);
        setAnim(d, 0x19, 0, 0x52, 8);
        setLookByIndex(d, (s16)a);
        d->delay = b;
        d->speed = -0x30;
        d->letter = n;
        d->height = gCameraPos.vy + 0x80;
        gTempPos.vz = 0x500;
        gTempPos.vy = 0;
        gTempPos.vx = 0;
        d->rot.vx = 0;
        d->rot.vz = 0;
        d->rot.vy = -(s16)a * 157;
        transformPoint(&d->rot, &gTempPos, &gStageCenter, &d->pos);
    }
}

extern SVECTOR gStageCenter;

typedef struct {
    u8 pad0[0x3E];
    s16 letter;
    u8 pad40[2];
    s16 dist;
    s16 angle;
} Unk800674E8;

void letterLeaveTask(void) {
    Unk800674E8 *p = (Unk800674E8 *)gCurTask->vals;
    SVECTOR v;

    p->dist -= 0x20;
    if (p->dist < -0x1068) {
        removeCurrentTask();
        return;
    }
    gTempPos.vz = p->dist;
    gTempPos.vy = 0;
    gTempPos.vx = 0;
    gTempPos2.vx = 0;
    gTempPos2.vz = 0;
    gTempPos2.vy = p->angle;
    transformPoint(&gTempPos2, &gTempPos, &gStageCenter, &v);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    gTempPos2.vy += 0x800;
    setLookByIndex(p, p->letter);
    drawCharacter(&v, &gTempPos2, 0xFFF, 0, p);
    drawHeldLetter(&v, p->letter + 0x41, 0x400, gStageCenterDepth, -1);
    advanceAnim(p);
}

typedef struct {
    u8 pad0[0x3E];
    s16 letter;
    u8 pad40[2];
    s16 dist;
    s16 angle;
} Unk8006762C;

void letterLeaveTask(void);

void createLeavingLetter(s16 a, s16 b, s16 c) {
    struct Task *t = createPlainTask(letterLeaveTask, 0x48);
    Unk8006762C *d;

    if (t != NULL) {
        d = (Unk8006762C *)t->vals;
        initAnim(d);
        setAnim(d, 7, 0, 0x52, 8);
        d->dist = b;
        d->angle = c;
        d->letter = a - 0x41;
    }
}

typedef struct {
    SVECTOR *v[4];
    u8 pad10[2];
    u16 tri;
} Unk800676BC_Face;

typedef struct {
    u8 pad0[0xC];
    u16 count;
    u8 padE[6];
    Unk800676BC_Face faces[1];
} Unk800676BC_Mesh;

extern SVECTOR gLetterVerts[];
extern u8 D_800B6718[];
extern u8 D_800B671C[];
extern u8 D_800B6720[];
extern u8 D_800B6724[];
extern s32 gFont[];

void drawHeldLetter(pos, arg1, arg2, arg3, arg4)
    SVECTOR *pos;
    s16 arg1;
    s32 arg2;
    u16 arg3;
    s16 arg4;
{
    SVECTOR unused[5];
    SVECTOR ang;
    VECTOR a;
    VECTOR b;
    VECTOR c;
    u8 grad[8][4];
    Unk800676BC_Mesh *mesh;
    Unk800676BC_Face *f;
    PackedG3 *g3;
    PackedG4 *p;
    s32 z;
    s16 id;
    s16 k;
    s32 t;

    rotMatrixXYZ(&gModelRot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, &gJoints->handPos, &a);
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
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    if (RotNclip3(&gLetterVerts[0], &gLetterVerts[1], &gLetterVerts[2], (s32 *)&gTempPos, (s32 *)&gTempPos,
                  (s32 *)&gTempPos, &gGteP, &gGteP, &gGteFlag) > 0) {
        return;
    }
    k = 7;
    do {
        if (arg4 != 0) {
            grad[k][0] = lerp12(D_800B6720[0], D_800B6724[0], k * 0x249);
            grad[k][1] = lerp12(D_800B6720[1], D_800B6724[1], k * 0x249);
            grad[k][2] = lerp12(D_800B6720[2], D_800B6724[2], k * 0x249);
        } else {
            grad[k][0] = lerp12(D_800B6718[0], D_800B671C[0], k * 0x249);
            grad[k][1] = lerp12(D_800B6718[1], D_800B671C[1], k * 0x249);
            grad[k][2] = lerp12(D_800B6718[2], D_800B671C[2], k * 0x249);
        }
    } while (k-- != 0);
    z = RotTransPers((SVECTOR *)&gZeroVec, (s32 *)&gTempPos, &gGteP, &gGteFlag);
    gOtz = z;
    if (z < (s16)arg3) {
        gOtz = z - 0x60;
    } else {
        gOtz = z + 0x80;
    }
    gOtz >>= 3;
    if ((u32)gOtz <= 0x400 && (u16)(id = arg1 - 0x37) < 0x24) {
        mesh = getPackEntry(gFont, id);
        arg1 = mesh->count;
        f = mesh->faces;
        while (arg1-- != 0) {
            if (f->tri != 0) {
                g3 = gNextPrim;
                RotTransPers3(f->v[2], f->v[1], f->v[0], &g3->xy0, &g3->xy1, &g3->xy2, &gGteP, &gGteFlag);
                if (!(gGteFlag & 0xFFFE0000)) {
                    *(u32 *)&g3->r0 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&g3->r1 = *(u32 *)grad[f->v[1]->pad];
                    *(u32 *)&g3->r2 = *(u32 *)grad[f->v[0]->pad];
                    SetPolyG3(g3);
                    AddPrim(gCurOt + gOtz, g3++);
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
                    AddPrim(gCurOt + gOtz, p++);
                    gNextPrim = p;
                }
            }
            f++;
        }
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B6718);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B671C);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B6720);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B6724);

void getFloorColor(u8 *col, s16 x, s16 y) {
    s32 dx = (x - gSpotX) / 6;
    s32 dy = (y - gSpotZ) / 6;
    s32 d = SquareRoot0(dx * dx + dy * dy);
    s32 v;

    if (d > 250) {
        d = 250;
    }
    v = ((255 - d) * 3800) >> 12;
    col[0] = v;
    col[1] = v;
    col[2] = 255 - d;
}

typedef struct {
    s32 uv0;
    s32 uv1;
    u16 uv2;
    u16 unkA;
    u16 uv3;
    u16 unkE;
    u8 pad10[0x14];
    s32 uv5;
    u8 pad28[0x14];
} TexWords;

void drawSpotlitFloor(void) {
    SVECTOR v[4];
    POLY_GT4 *p;
    POLY_GT4 *q;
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
    p = (POLY_GT4 *)gNextPrim;
    cx = (gSpotX / 426) * 426;
    cz = (gSpotZ / 426) * 426;
    for (i = -6; i < 5; i++) {
        x0 = cx + i * 426;
        v[0].vx = x0;
        x1 = cx + (i + 1) * 426;
        v[1].vx = x1;
        v[2].vx = x0;
        v[3].vx = x1;
        q = p;
        for (j = -6; j < 5; j++) {
            z0 = cz + j * 426;
            v[0].vz = z0;
            v[1].vz = z0;
            z1 = cz + (j + 1) * 426;
            v[2].vz = z1;
            v[3].vz = z1;
            RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3, &gGteP, &gGteFlag);
            SetPolyGT4(p);
            SetShadeTex(p, 0);
            getFloorColor(&p->r0, v[0].vx, v[0].vz);
            getFloorColor(&p->r1, v[1].vx, v[1].vz);
            getFloorColor(&p->r2, v[2].vx, v[2].vz);
            getFloorColor(&p->r3, v[3].vx, v[3].vz);
            *(s32 *)&q->u0 = ((TexWords *)gTexInfo)[52].uv0;
            *(s32 *)&q->u1 = ((TexWords *)gTexInfo)[52].uv5;
            *(u16 *)&q->u2 = ((TexWords *)gTexInfo)[52].uv2;
            *(u16 *)&q->u3 = ((TexWords *)gTexInfo)[52].uv3;
            p++;
            AddPrim(gCurOt + 0x3FE, q++);
        }
    }
    gNextPrim = (void *)p;
}

typedef struct {
    u8 pad0[0x2C];
} Unk80068104_Anim;

typedef struct {
    s16 a;
    s16 b;
    u8 pad4[4];
} Unk80068104_Seg;

typedef struct {
    u8 pad0[0x34];
    Unk80068104_Anim anim0;
    u8 pad60[0x2C];
    Unk80068104_Anim anim[8];
    Unk80068104_Seg seg[8];
    s16 playerAngle;
    s16 playerTurn;
    u8 pad230[0x6A];
    u8 name[8];
    s16 pickedFacing[8];
    u16 count;
    s16 mode;
    s16 wheelRadius;
    u8 pad2B8[4];
    s16 pickedRadius;
} Unk80068104;

void drawPickedLetters(void) {
    Unk80068104 *v = (Unk80068104 *)gCurTask->vals;
    SVECTOR rot;
    SVECTOR p1;
    SVECTOR off = {0, 0, -0x708, 0};
    SVECTOR unused = {0, 0, 0x28, 0};
    SVECTOR p2;
    s16 fade;
    s16 dist;
    s16 i;
    Unk80068104_Anim *a;

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = v->playerAngle;
    off.vz = -0x834;
    transformPoint(&rot, &off, &gStageCenter, &gTempPos);
    gTempPos2.vx = 0;
    gTempPos2.vz = 0;
    gTempPos2.vy = v->playerTurn + rot.vy;
    dist = getSpotBrightness(&gTempPos);
    if (dist < 0xC00) {
        dist = 0xC00;
    }
    drawCharacter(&gTempPos, &gTempPos2, dist, 0, &v->anim0);
    off.vz = -0x708;
    if (v->pickedRadius > 0x10C0) {
        fade = 0x1000 - (v->wheelRadius - 0x10C0) * 8;
        if (fade > 0x1000) {
            fade = 0x1000;
        }
    } else {
        fade = 0x1000;
    }
    i = v->count;
    while (i--) {
        rot.vy += 100;
        transformPoint(&rot, &off, &gStageCenter, &p1);
        gTempPos.vx = 0;
        gTempPos.vy = 0;
        gTempPos.vz = v->seg[i].a;
        gTempPos2.vx = 0;
        gTempPos2.vz = 0;
        gTempPos2.vy = v->seg[i].b;
        transformPoint(&gTempPos2, &gTempPos, &gStageCenter, &p2);
        v->seg[i].a = stepTowards(v->seg[i].a, v->pickedRadius, 0x28);
        v->seg[i].b = stepAngleTowards(v->seg[i].b, rot.vy, 0x20);
        if (v->mode == 2) {
            gTempPos2.vy = rot.vy + 0x800;
        } else {
            gTempPos2.vy = angleXZ((Unk8002A35C *)&p1, (Unk8002A35C *)&p2);
        }
        if (distanceXZ((Unk8002A35C *)&p1, (Unk8002A35C *)&p2) > 10) {
            changeAnim((Anim *)&v->anim[i], 14, randomAnimTime(14), (s16)randRange(0x14) + 0x52, 8);
        } else {
            gTempPos2.vy = rot.vy + 0x800;
            setAnim(&v->anim[i], 0x19, 0, 0, 8);
        }
        a = &v->anim[i];
        advanceAnim((Anim *)a);
        gTempPos2.vy = v->pickedFacing[i] = stepAngleTowards(v->pickedFacing[i], gTempPos2.vy, 0xA0);
        dist = fade;
        setLookByIndex(a, v->name[i] - 0x41);
        drawCharacter(&p2, &gTempPos2, dist, 0, a);
        drawHeldLetter(&p2, v->name[i], 0x400, gStageCenterDepth, -1);
    }
}

s32 D_800B6738 = -0x1204;

s32 D_800B673C = 0x508;

s32 D_800B6740 = -0x38;

s32 D_800B6744 = -0xDC4;

s32 D_800B6748 = 0x688;

s32 D_800B674C = -0x28;

extern s32 D_800B6738;
extern s32 D_800B673C;
extern s32 D_800B6740;
extern s32 D_800B6744;
extern s32 D_800B6748;
extern s32 D_800B674C;

void setOrbitCamera(s16 y, s16 unused) {
    s16 vy = D_800B673C;
    s16 vz = D_800B6738;

    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = y;
    gTempPos2.vx = 0;
    gTempPos2.vz = vz;
    gTempPos2.vy = vy;
    transformPoint(&gTempPos, &gTempPos2, &gStageCenter, &gCameraPos);
    lookAtAngles((Unk8002A35C *)&gStageCenter, (Unk8002A35C *)&gCameraPos, (Unk8002A35C *)&gCameraRot);
    gCameraRot.vx -= D_800B6740;
    SetGeomOffset(gScreenWidth / 2, gScreenHeight / 2);
    SetFogNear(0x7D00, 0x100);
    SetGeomScreen(0x100);
    gProjDist = 0x100;
    updateViewMatrix();
}

void setNameEntryCamera(s16 y, s16 unused) {
    s16 vy = D_800B6748;
    s16 vz = D_800B6744;

    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = y;
    gTempPos2.vx = 0;
    gTempPos2.vz = vz;
    gTempPos2.vy = vy;
    transformPoint(&gTempPos, &gTempPos2, &gStageCenter, &gCameraPos);
    lookAtAngles((Unk8002A35C *)&gStageCenter, (Unk8002A35C *)&gCameraPos, (Unk8002A35C *)&gCameraRot);
    gCameraRot.vx -= D_800B674C;
    SetGeomOffset(gScreenWidth / 2, gScreenHeight / 2);
    SetFogNear(0x7D00, 0x100);
    SetGeomScreen(0x100);
    gProjDist = 0x100;
    updateViewMatrix();
}

typedef struct {
    s16 next;
    u32 score;
    char name[12];
} ScoreEntry;

typedef struct {
    ScoreEntry e[10];
    s16 free;
    s16 head;
    s16 last;
} ScoreTable;

typedef struct {
    Anim anim;
    u8 pad20[0xC];
} NameAnim;

typedef struct {
    s16 camAngle;
    s16 camHeight;
    u32 score;
    NameAnim letterAnim;
    NameAnim playerAnim;
    NameAnim anim2;
    u8 pad8C[0x160];
    struct {
        s16 dist;
        s16 angle;
        u8 pad4[4];
    } picked[8];
    s16 playerAngle;
    s16 playerTurn;
    s16 turnSpeed;
    s16 letterScale[26];
    u8 taken[26];
    u8 nodding[26];
    char name[8];
    s16 pickedFacing[8];
    s16 length;
    s16 state;
    s16 wheelRadius;
    s16 letterCount;
    s16 introTimer;
    s16 pickedRadius;
    s16 letterTime[26];
    s16 camHeightTarget;
    s16 timer;
    s16 unk2F6;
} Unk8006871C;

extern SVECTOR D_800B6750;
extern char D_800B6758[];
extern char gTextUseSecondControllerToEnter[];
extern char gTextYippieKiYay[];
extern char gTextChooseYourVillains[];
extern struct Task *volatile gNameEntryTask;
extern s16 gMenuPad;
extern s16 gLastDeathSound;
extern s16 gLevelEndSpeech[];
void highScoreInitTask(void);
void createFallingLetter(s32 a, s16 b);
s16 readMenuPad(void);
s16 insertScore(ScoreTable *t, u32 score, char *name);

void nameEntryTask(void) {
    SVECTOR rot;
    SVECTOR pos = D_800B6750;
    SVECTOR v;
    SVECTOR selPos;
    s16 selAngle;
    ScoreTable *table;
    Unk8006871C *d;
    s16 sel;
    s16 i;
    s16 scale;
    s16 z;
    s16 n;
    s16 delta;
    s16 step;
    struct Task **tp;

    d = (Unk8006871C *)gCurTask->vals;
    table = (ScoreTable *)&gSaveData->maps[gSaveData->currentPlayer][0xF0];
    gMenuPad = readMenuPad();
    selAngle = 0;
    sel = -1;
    if (d->unk2F6 == 0 && (gPadTypes == 4 || gPadTypes == 2)) {
        drawText(0x100, 0xD2, getText(gTextUseSecondControllerToEnter), 0x400, 0x200, gColorRed, gColorWhite);
    }
    if (((volatile s32 *)&gPadHeld)[gMenuPad] != 0) {
        d->unk2F6 = -1;
    }
    d->timer -= gFrameStep;
    if (d->timer < 0) {
        gNameEntryTask = NULL;
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = highScoreInitTask;
        }
        return;
    }
    tp = (struct Task **)&gNameEntryTask;
    *tp = gCurTask;
    if ((s16)isFirePressed()) {
        if (d->state == 1) {
            d->state = 0;
            i = 25;
            do {
                d->taken[i] = 0;
            } while (i--);
            gNameEntryTask = NULL;
        } else if (d->state == 2) {
            *tp = NULL;
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = highScoreInitTask;
            }
            return;
        } else if (d->state == 0) {
            d->pickedRadius = -0x12C0;
            d->state = 2;
            setAnim(&d->letterAnim.anim, 7, randomAnimTime(7), 0x52, 8);
            playSpeech(1);
            if (d->length != 0) {
                d->name[d->length] = '\0';
                insertScore(table, d->score, d->name);
            } else {
                insertScore(table, d->score, D_800B6758);
            }
        }
    }
    if (d->state == 1) {
        drawText(0x100, 0x78, getText(gTextYippieKiYay), 0xBB8, 0x708, gColorWhite, gColorRed);
        if (d->introTimer-- < 0) {
            d->state = 0;
            setAnim(&d->letterAnim.anim, 0x19, 0, 0, 8);
            setAnim(&d->letterAnim.anim, 0x43, 0, 0, 8);
        }
    } else if (d->state == 2) {
        d->wheelRadius += 0x20;
        if (d->wheelRadius > 0x12C0) {
            gNameEntryTask = NULL;
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = highScoreInitTask;
            }
        }
    } else {
        drawText(0x100, 0x1E, getText(gTextChooseYourVillains), 0xBB8, 0x400, gColorWhite, gColorRed);
        drawNumber(0x100, 0x3C, d->timer / 90, 0x800, 0x400, gColorRed, gColorDarkRed);
    }
    advanceAnim(&d->letterAnim.anim);
    rot.vx = 0;
    rot.vz = 0;
    gFrameStep = 2;
    if (gMaskLeft[0] & ((volatile s32 *)&gPadHeld)[gMenuPad]) {
        if (d->turnSpeed < 6) {
            d->turnSpeed = 6;
        } else {
            d->turnSpeed = stepTowards(d->turnSpeed, 0x20, 4);
        }
        advanceAnim(&d->playerAnim.anim);
        advanceAnim(&d->anim2.anim);
        d->playerAngle += d->turnSpeed;
        d->playerTurn = stepAngleTowards(d->playerTurn, 0xD90, 0x80);
        changeAnim(&d->playerAnim.anim, 0xE, 0, 0x52, 8);
    } else if (gMaskRight & ((volatile s32 *)&gPadHeld)[gMenuPad]) {
        if (d->turnSpeed > -6) {
            d->turnSpeed = -6;
        } else {
            d->turnSpeed = stepTowards(d->turnSpeed, -0x20, 4);
        }
        d->playerAngle += d->turnSpeed;
        advanceAnim(&d->playerAnim.anim);
        advanceAnim(&d->anim2.anim);
        d->playerTurn = stepAngleTowards(d->playerTurn, 0x270, 0x80);
        changeAnim(&d->playerAnim.anim, 0xE, 0, 0x52, 8);
    } else {
        d->turnSpeed = stepTowards(d->turnSpeed, 0, 8);
        d->playerAngle += d->turnSpeed;
        d->playerTurn = stepAngleTowards(d->playerTurn, -0x80, 0x80);
        changeAnim(&d->playerAnim.anim, 0xC, 0, 0, 8);
        advanceAnim(&d->playerAnim.anim);
    }
    d->camHeight = stepTowards(d->camHeight, d->camHeightTarget + (s16)(abs(d->turnSpeed) * 50), 0x40);
    if (gMaskUp & ((volatile s32 *)&gPadHeld)[gMenuPad]) {
        d->camHeightTarget = stepTowards(d->camHeightTarget, 0x2000, 0x40);
    } else if (gMaskDown & ((volatile s32 *)&gPadHeld)[gMenuPad]) {
        d->camHeightTarget = stepTowards(d->camHeightTarget, 0x80, 0x40);
    }
    delta = (s32)(((u16)d->camAngle - (u16)d->playerAngle - d->length * 50) << 20) >> 20;
    if (delta != 0) {
        step = delta >> 3;
        if (step == 0) {
            step = delta < 0 ? -1 : 0;
            if (delta >= 2) {
                step = 1;
            }
        }
        d->camAngle -= step;
    }
    setNameEntryCamera(d->camAngle, d->camHeight);
    gStageCenterDepth = RotTransPers(&gStageCenter, (s32 *)&v, &gGteP, &gGteFlag);
    drawSpotlitFloor();
    drawPickedLetters();
    pos.vz = d->wheelRadius;
    pos.vy = 0;
    if (d->wheelRadius > 0x10C0) {
        scale = 0x1000 - (d->wheelRadius - 0x10C0) * 8;
        if (scale > 0x1000) {
            scale = 0x1000;
        }
    } else {
        scale = 0x1000;
    }
    i = 25;
    do {
        if (d->taken[i] == 0) {
            rot.vy = -i * 157;
            transformPoint(&rot, &pos, &gStageCenter, &v);
            z = getSpotBrightness(&v);
            if (z < 0xC00) {
                z = 0xC00;
            }
            z = (z * scale) >> 12;
            if (d->state == 0) {
                d->letterAnim.anim.time = d->letterTime[i];
            }
            setLookByIndex(&d->letterAnim.anim, i);
            drawCharacter(&v, &rot, z, 0, &d->letterAnim.anim);
            if (abs((s32)(((u16)rot.vy - (u16)d->playerAngle + 0x800) << 20) >> 20) < 0x4E) {
                sel = i;
                d->nodding[sel] = 0xFF;
                selAngle = rot.vy;
                selPos.vx = v.vx;
                selPos.vy = v.vy;
                selPos.vz = v.vz;
            }
            drawHeldLetter(&v, i + 0x41, d->letterScale[i], gStageCenterDepth, sel == i);
            if (d->nodding[i] != 0) {
                if ((s16)(d->letterTime[i] = stepTowards(d->letterTime[i], (u32)getAnimEnd(d->letterAnim.anim.id) / 2, 0x300)) == (u32)getAnimEnd(d->letterAnim.anim.id) / 2) {
                    d->nodding[i] = 0;
                }
            } else {
                d->letterTime[i] = stepTowards(d->letterTime[i], 0, 0x200);
            }
        }
    } while (i--);
    if ((gMaskCross & gPadPressed[gMenuPad]) && d->state == 0 && sel != -1 && d->length != 8) {
        rot.vy = -sel * 157;
        transformPoint(&rot, &pos, &gStageCenter, &v);
        gLastDeathSound = (gLastDeathSound + (s16)randRange(2) + 1) % 7;
        playSoundAtPos(gLastDeathSound + 0x43, &v);
        d->name[d->length] = sel + 'A';
        d->pickedFacing[d->length] = selAngle;
        d->taken[sel] = 0xFF;
        d->nodding[sel] = 0;
        d->letterTime[sel] = 0;
        d->picked[d->length].angle = selAngle + 0x800;
        d->picked[d->length].dist = -0x500;
        createFallingLetter(sel, 0);
        d->length++;
    }
    if ((gMaskCircle & gPadPressed[gMenuPad]) || (gMaskTriangle & gPadPressed[gMenuPad]) || (gMaskSquare & gPadPressed[gMenuPad])) {
        if (d->length != 0) {
            playSpeech(gLevelEndSpeech[gLoadedLevel]);
            n = --d->length;
            createLeavingLetter(d->name[n], d->picked[n].dist, d->picked[n].angle);
        }
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B6750);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B6758);

typedef struct {
    s16 dist;
    s16 angle;
    s16 distSpeed;
    s16 angleSpeed;
    s16 targetDist;
    s16 targetAngleSpeed;
    s16 timer;
} Unk80069368;

void spotlightTask(void) {
    Unk80069368 *p = (Unk80069368 *)gCurTask->vals;
    SVECTOR v;
    SVECTOR rot;

    v.vz = p->dist;
    v.vy = 0;
    v.vx = 0;
    rot.vy = p->angle;
    rot.vx = 0;
    rot.vz = 0;
    transformPoint(&rot, &v, &gStageCenter, (SVECTOR *)&gSpotX);
    p->dist += p->distSpeed;
    p->angle += p->angleSpeed;
    if (p->timer-- < 0) {
        p->timer = randRange(0x20);
        p->targetAngleSpeed = randRange(0x80) - 0x40;
        p->targetDist = randRange(0x834);
    }
    p->angleSpeed = stepTowards(p->angleSpeed, p->targetAngleSpeed, 1);
    if (p->dist < p->targetDist) {
        p->distSpeed = stepTowards(p->distSpeed, 0x40, 2);
    } else {
        p->distSpeed = stepTowards(p->distSpeed, -0x40, 2);
    }
}

void spotlightTask(void);

typedef struct {
    s16 dist;
    s16 angle;
    s16 distSpeed;
    s16 angleSpeed;
    s16 targetDist;
    s16 targetAngleSpeed;
    s16 timer;
} Unk80069474;

void spotlightInitTask(void) {
    Unk80069474 *p = (Unk80069474 *)gCurTask->vals;

    p->dist = 0;
    p->targetDist = 0x500;
    p->distSpeed = 0;
    p->angleSpeed = 0x20;
    p->timer = randRange(0x20);
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = spotlightTask;
    }
}

extern s16 gSpotY;

void resetSpotlight(void) {
    gSpotX = 0;
    gSpotY = 0;
    gSpotZ = 0;
}

typedef struct {
    s16 camAngle;
    u8 pad2[0x2];
    s32 score;
    Unk80035384 letterAnim;
    Unk80035384 playerAnim;
    Unk80035384 anim2;
    Unk80035384 pickedAnims[8];
    u8 pad1EC[0x40];
    s16 playerAngle;
    s16 playerTurn;
    s16 turnSpeed;
    u8 pad232[0x34];
    u8 taken[26];
    u8 nodding[26];
    u8 pad29A[0x18];
    s16 length;
    s16 state;
    s16 wheelRadius;
    s16 letterCount;
    s16 introTimer;
    s16 pickedRadius;
    s16 letterTime[26];
    s16 camHeightTarget;
    s16 timer;
    s16 unk2F6;
} Unk80069518;

s16 insertScore(ScoreTable *t, u32 score, char *name);
void createFallingLetter(s32 a, s16 b);
void nameEntryTask(void);
void highScoreInitTask(void);

void nameEntryInitTask(void) {
    s16 i;
    Unk80069518 *p = (Unk80069518 *)gCurTask->vals;
    u8 *t = &gSaveData->maps[gSaveData->currentPlayer][0xF0];

    blankDisplay(0xA);
    gDrawSteps = gDrawStepsNormal;
    initTexInfo();
    setScreenWidth(0x200);
    gScreenCenterX = gScreenWidth >> 1;
    gScreenCenterY = gScreenHeight >> 1;
    resetGeomOffset();
    playCdTrack(6);
    playSpeech(1);
    p->timer = 3600;
    p->unk2F6 = 0;
    gTaskPtrs[19] = gCurTask;
    createTask(spotlightInitTask, 3, 0xE);
    initAnim(&p->letterAnim);
    setLookByIndex(&p->letterAnim, 1);
    setAnim((Anim *)&p->letterAnim, 0x19, 0, 0, 8);
    setAnim((Anim *)&p->letterAnim, 0x43, 0, 0, 8);
    i = 7;
    do {
        initAnim(&p->pickedAnims[i]);
        setLookByIndex(&p->pickedAnims[i], 1);
        setAnim((Anim *)&p->pickedAnims[i], 0x19, 0, 0x52, 8);
        setAnim((Anim *)&p->letterAnim, 0x43, 0, 0, 8);
    } while (i--);
    initAnim(&p->playerAnim);
    setLookByIndex(&p->playerAnim, 0);
    setAnim((Anim *)&p->playerAnim, 7, randomAnimTime(7), 0x52, 8);
    p->playerTurn = -0x80;
    p->pickedRadius = -0x708;
    p->camHeightTarget = 0x5D0;
    p->wheelRadius = 0x500;
    p->state = 1;
    p->letterCount = 0x1A;
    p->introTimer = 0x3C;
    p->length = 0;
    p->turnSpeed = 0;
    p->score = gScore;
    p->playerAngle = p->camAngle;
    if (insertScore((ScoreTable *)t, p->score, NULL)) {
        i = 25;
        do {
            p->taken[i] = 0xFF;
            p->letterTime[i] = 0;
            p->nodding[i] = 0;
            createFallingLetter(i, i * 3);
        } while (i--);
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = nameEntryTask;
        }
        nameEntryTask();
    } else {
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = highScoreInitTask;
        }
        highScoreInitTask();
    }
}

s16 insertScore(ScoreTable *t, u32 score, char *name) {
    ScoreEntry *e;
    s16 ret = 0;
    s16 prev = -1;
    s16 n = 9;
    s16 cur = t->head;
    s16 i;

    do {
        e = &t->e[cur];
        if (e->score <= score) {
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
    u32 prev;
    s16 rank;
    s32 h;
    s32 sy;
    ScoreEntry *e;
    s32 sy2;
    s16 cur;
    s16 a, b;
    s16 y;

    tbl = gSinTable;
    i = 0;
    prev = 0;
    rank = 1;
    y0 = lerp12(0x38, 0x10E, time);
    h = (s16)lerp12(0x400, 0x1FA0, time);
    cur = t->head;
    sy = (h * 0x800) >> 12;
    n = 0;
    sy2 = sy;
loop:
    // FAKE: one pass per row; the extra loop level only sets the register order (y, cur, t)
    while (1) {
        a = i * 17 + gFrameCount;
        top[0] = ((tbl[(a * 16) & 0xFF0] * 127) >> 12) + 127;
        top[1] = ((tbl[(a * 19) & 0xFFF] * 127) >> 12) + 127;
        b = (i + 1) * 17 + gFrameCount;
        top[2] = ((tbl[(a * 6) & 0xFFE] * 127) >> 12) + 127;
        bottom[0] = ((tbl[(b * 16) & 0xFF0] * 127) >> 12) + 127;
        bottom[1] = ((tbl[(b * 19) & 0xFFF] * 127) >> 12) + 127;
        bottom[2] = ((tbl[(b * 6) & 0xFFE] * 127) >> 12) + 127;
        y = y0 + ((h * i << 6) >> 12);
        e = &t->e[cur];
        if (prev != e->score) {
            drawNumber(0x32, y, rank, 0xBB8, sy, top, bottom);
            prev = e->score;
            drawPaddedNumber(0x94, y, prev, 0x658, sy, top, bottom, 10);
            rank++;
        }
        if (cur == t->last && (gFrameCount & 8)) {
            drawText(0x160, y, e->name, 0xC00, sy, gColorWhite, D_800B6394);
        } else {
            drawText(0x160, y, t->e[cur].name, 0xC00, sy2, top, bottom);
        }
        i++;
        cur = t->e[cur].next;
        if (++n < 10)
            goto loop;
        break;
    }
}

typedef struct {
    s16 camAngle;
    s16 camHeight;
    s16 slide;
    s16 targetHeight;
    u8 pad8[2];
    s16 targetTimer;
    s16 camSpeed;
    s16 settled;
    s16 walkersLeft;
    s16 walkerTimer;
    s16 timeout;
} Unk80069DC4;

extern RECT D_800B6760;
extern char gTextHardestScores[];
extern volatile s32 gPadMapped[];
extern s32 gPad2Mapped;

extern void createScoreWalker(void);

void highScoreTask(void) {
    Unk80069DC4 *d = (Unk80069DC4 *)gCurTask->vals;
    RECT unused = D_800B6760;
    ScoreTable *t = (ScoreTable *)&gSaveData->maps[gSaveData->currentPlayer][0xF0];
    s16 y;
    s32 dy;
    s32 x;

    gDebugStep = 8;
    if ((s16)isFirePressed() != 0 || d->timeout-- < 0) {
        if (gEndReason == 4) {
            if (gSaveData->maps[gSaveData->currentPlayer][2] == 100
                && gSaveData->maps[gSaveData->currentPlayer][0xC] == gSaveData->maps[gSaveData->currentPlayer][2]
                && gSaveData->maps[gSaveData->currentPlayer][0x16] == gSaveData->maps[gSaveData->currentPlayer][0xC]) {
                gGameMode = 9;
                return;
            }
            gEndReason = 1;
        }
        if (gPadMapped[0] != 0 || gPad2Mapped != 0) {
            gSaveData->attractMode = 0;
        }
        if (gSaveData->attractMode != 0) {
            gGameMode = 9;
        } else {
            gGameMode = 2;
        }
        gScoreScreenOn = 0;
        gLoadState = 6;
        removeTasksByFlags(2);
        t->last = -1;
        removeCurrentTask();
        return;
    }
    gDebugStep = 9;
    gFrameStep = 3;
    if (d->walkerTimer-- < 0 && d->walkersLeft != 0) {
        createScoreWalker();
        d->walkerTimer = 2;
        d->walkersLeft--;
    }
    drawText(0x100, 0x18, getText(gTextHardestScores), 0xBB8, 0x578, gColorPeach, gColorRed);
    drawScores(t, d->slide);
    d->slide = stepTowards(d->slide, 0, 0x40);
    setOrbitCamera(d->camAngle, d->camHeight);
    gDebugStep = 10;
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
    gDebugStep = 11;
    drawSpotlitFloor();
    gDebugStep = 12;
    drawSkipHelp();
    gDebugStep = 13;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B6760);

typedef struct {
    s16 anim;
    s16 animStep;
    u8 pad4[0xE];
} Unk80096104;

extern Unk80096104 gScriptAnims[];

typedef struct {
    u8 pad0[0x1A8];
    Anim anim;
    u8 pad1C8[0xC];
    s16 spinX;
    u8 pad1D6[2];
    s16 spinZ;
} Unk8006A1CC;

void nextWalkerAnim(Unk8006A1CC *p) {
    s16 r = randRange(0x57);

    changeAnim(&p->anim, gScriptAnims[r].anim, 0, 0x52, 0x10);
    setAnimStep((Unk8004FBEC *)p, gScriptAnims[r - 1].animStep);
    p->spinX = 0;
    p->spinZ = 0;
}

typedef struct {
    SVECTOR rot;
    u8 pad8[0x16C];
} Unk80061844_Model;

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0x26];
    Unk80061844_Model model;
    Anim anim;
    u8 pad1C0[0x10];
    SVECTOR vel;
    SVECTOR unk1D8;
    SVECTOR v1E0;
    SVECTOR v1E8;
    u8 pad1F0[0xC];
    struct Task *unk1FC;
    s32 unk200;
} Unk80061844;

typedef struct {
    u8 pad0[0x34];
    SVECTOR rot;
    u8 pad3C[0x16C];
    Anim anim;
    u8 pad1C8[0x38];
    s32 carrier;
} Unk8006A268;

void initScoreWalker(Unk80061844 *obj) {
    Unk8006A268 *p = (Unk8006A268 *)obj;

    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = randRange(0x1000);
    gTempPos2.vx = 0;
    gTempPos2.vz = 0xAF0;
    gTempPos2.vy = 0;
    transformPoint(&gTempPos, &gTempPos2, &gStageCenter, (SVECTOR *)p);
    p->rot.vx = 0;
    p->rot.vz = 0;
    p->rot.vy = gTempPos.vy + 0x800;
    p->carrier = 0;
    initAnim(&p->anim);
    setAnim(&p->anim, gScriptAnims[0].anim, 0, 0x52, 0x10);
    setAnimLook(&p->anim, (s16)randRange(20));
    nextWalkerAnim(p);
}

void scoreWalkerTask(void) {
    Unk80054100 *p = (Unk80054100 *)gCurTask->vals;
    s16 scale = 0x1000;
    s16 d = distanceXZ((Unk8002A35C *)p, (Unk8002A35C *)&gStageCenter);

    if (d > 0x9F0) {
        scale = 0x1000 - (d - 0x9F0) * 16;
        if (scale < 0) {
            scale = 0;
        }
    }
    drawCharacter(p, p->rot, scale, 0, p->anim);
    moveActor(p);
    if ((s16)advanceAnim(p->anim)) {
        nextWalkerAnim(p);
    }
    if (d > 0xAF1) {
        initScoreWalker(p);
    }
}

extern void initScoreWalker(Unk80061844 *obj);
extern void scoreWalkerTask(void);

void createScoreWalker(void) {
    Unk8003BA6C_Task *task;

    task = createTask(scoreWalkerTask, 3, 0x2a0);
    if (task != NULL) {
        initScoreWalker((Unk80061844 *)task->data);
    }
}

void highScoreTask(void);

typedef struct {
    s16 camAngle;
    s16 camHeight;
    s16 slide;
    s16 targetHeight;
    s16 unk8;
    s16 targetTimer;
    s16 camSpeed;
    s16 settled;
    s16 walkersLeft;
    s16 walkerTimer;
    s16 timeout;
} Unk8006A474;

void highScoreInitTask(void) {
    Unk8006A474 *p = (Unk8006A474 *)gCurTask->vals;

    gDebugStep = 7;
    gGameMode = 2;
    p->slide = 0x1000;
    p->targetTimer = 30;
    p->targetHeight = 0x5D0;
    p->camSpeed = 0;
    p->timeout = 300;
    p->walkersLeft = 6;
    p->walkerTimer = 30;
    if (gCdAudioState == 2) {
        playLevelMusic();
    }
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = highScoreTask;
    }
    highScoreTask();
}

INCLUDE_DATA("asm/dh2/nonmatchings/ui/high_score", gLevelEndSpeech);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/high_score", gLetterVerts);
