#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/gfx/anim.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/transform.h"
#include "dh3/ui/high_score.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

s16 randRange(s32);
extern char *getText(char *);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void removeTasksByFlags(s16 mask);
void initAnim();
void setAnim();
s16 drawCharacter(VECTOR *v, SVECTOR *rot, int a, int b, void *obj);
void playLevelMusic(void);

INCLUDE_RODATA("asm/dh3/nonmatchings/ui/high_score", D_80086EDC);

INCLUDE_RODATA("asm/dh3/nonmatchings/ui/high_score", D_80086EEC);

int getAnimEnd(short i) {
    return *gAnims[i].p - 1;
}

extern VECTOR gSpotPos;

s16 getSpotBrightness(VECTOR *pos) {
    s16 dx = pos->vx - gSpotPos.vx;
    s16 dz = pos->vz - gSpotPos.vz;
    s16 dist = SquareRoot0(dx * dx + dz * dz);

    if (dist > 3000) {
        dist = 3000;
    }
    return 0x1000 - dist;
}

typedef struct {
    u8 pad0[0x30];
    VECTOR pos;
    SVECTOR rot;
    s16 speed;
    s16 letter;
    s16 height;
    u8 pad4E[4];
    s16 delay;
} Unk80060AB8;

typedef struct {
    u8 pad0[0x292];
    u8 taken[1];
} Unk80060AB8_Owner;

extern s16 gStageCenterDepth;

void drawHeldLetter(VECTOR *v, int a, int b, int c, int d);

void letterFallTask(void) {
    Unk80060AB8 *d = (Unk80060AB8 *)gCurTask->vals;
    s16 vol = getSpotBrightness(&d->pos);
    Unk80060AB8_Owner *o;
    VECTOR v;

    if (gTaskPtrs1[18] != NULL) {
        o = (Unk80060AB8_Owner *)gTaskPtrs1[18]->vals;
        if (d->delay-- > 0) {
            return;
        }
        v.vx = d->pos.vx;
        v.vy = d->pos.vy;
        v.vz = d->pos.vz;
        v.vy += d->height;
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gViewMatrix);
        drawCharacter(&v, &d->rot, vol, 0, d);
        drawHeldLetter(&v, d->letter + 0x41, -0x200, gStageCenterDepth, 0);
        d->height += d->speed;
        d->speed -= 8;
        if (d->height >= 0) {
            return;
        }
        gSoundReq.pan = 0x800;
        gSoundReq.pitchExtra = 0;
        gSoundReq.volume = 0x1000;
        gSoundReq.pitch = 0x807;
        gSoundReq.sound = 0xF;
        playSound(&gSoundReq, 0);
        o->taken[d->letter] = 0;
    }
    removeCurrentTask();
}

extern VECTOR gStageCenter;
void setAnimLook(void *anim, s16 idx);

void createFallingLetter(s32 a, s16 b) {
    s16 n;
    struct Task *t = createPlainTask(letterFallTask, 0x54);

    n = a;
    if (t != NULL) {
        Unk80060AB8 *d = (Unk80060AB8 *)t->vals;

        initAnim(d);
        setAnim(d, 6, 0, 0x52, 8);
        setAnimLook(d, (s16)a);
        d->delay = b;
        d->speed = -0x30;
        d->letter = n;
        d->height = gCameraPos.vy + 0x80;
        gTempPos.vz = 800;
        gTempPos.vy = 0;
        gTempPos.vx = 0;
        d->rot.vx = 0;
        d->rot.vz = 0;
        d->rot.vy = -(s16)a * 157;
        transformPoint32(&d->rot, &gTempPos, &gStageCenter, &d->pos);
    }
}

typedef struct {
    u8 pad0[0x4A];
    s16 letter;
    u8 pad4C[2];
    s16 dist;
    s16 angle;
} Unk80060D44;

extern VECTOR gStageCenter;

void letterLeaveTask(void) {
    Unk80060D44 *d = (Unk80060D44 *)gCurTask->vals;
    VECTOR v;

    d->dist -= 0x20;
    if (d->dist < -0x834) {
        removeCurrentTask();
        return;
    }
    gTempPos.vz = d->dist;
    gTempPos.vy = 0;
    gTempPos.vx = 0;
    gTempPos2.vx = 0;
    gTempPos2.vz = 0;
    gTempPos2.vy = d->angle;
    transformPoint32(&gTempPos2, &gTempPos, &gStageCenter, &v);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    setAnimLook(d, d->letter);
    drawCharacter(&v, &gTempPos2, 0xFFF, 0, d);
    drawHeldLetter(&v, d->letter + 0x41, 0x400, gStageCenterDepth, -1);
    advanceAnim(d);
}

typedef struct {
    u8 pad0[0x4A];
    s16 letter;
    u8 pad4C[2];
    s16 dist;
    s16 angle;
} Unk80060E70;

void letterLeaveTask(void);

void createLeavingLetter(s16 a, s16 b, s16 c) {
    struct Task *t = createPlainTask(letterLeaveTask, 0x54);
    Unk80060E70 *d;

    if (t != NULL) {
        d = (Unk80060E70 *)t->vals;
        initAnim(d);
        setAnim(d, 1, 0, 0x52, 8);
        d->dist = b;
        d->angle = c;
        d->letter = a - 0x41;
    }
}

typedef struct {
    u8 c[4];
} Unk80060F00_Color;

typedef struct {
    SVECTOR v[3];
} Unk80060F00_Tri;

typedef struct {
    SVECTOR *v[4];
    u8 pad10[2];
    u16 tri;
} Unk80060F00_Face;

typedef struct {
    u8 pad0[0xC];
    u16 count;
    u8 padE[6];
    Unk80060F00_Face faces[1];
} Unk80060F00_Mesh;

extern u8 *gJoints;
extern SVECTOR gModelRot;
extern VECTOR D_80093960;
extern u8 D_800B5918[];
extern u8 D_800B591C[];
extern Unk80060F00_Color D_800B5908;
extern Unk80060F00_Color D_800B590C;
extern Unk80060F00_Color D_800B5910;
extern Unk80060F00_Color D_800B5914;
extern VECTOR D_80086EDC;
extern Unk80060F00_Tri D_80086EEC;
extern s32 gFont[];

void drawHeldLetter(pos, arg1, arg2, arg3, arg4)
    VECTOR *pos;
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
    VECTOR scale = D_80086EDC;
    u8 grad[8][4];
    Unk80060F00_Color c1 = D_800B5908;
    Unk80060F00_Color c2 = D_800B590C;
    Unk80060F00_Color c3 = D_800B5910;
    Unk80060F00_Color c4 = D_800B5914;
    Unk80060F00_Tri tri = D_80086EEC;
    Unk80060F00_Mesh *mesh;
    Unk80060F00_Face *f;
    PackedG3 *g3;
    PackedG4 *p;
    s32 z;
    s16 k;

    rotMatrixXYZ(&gModelRot, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &scale);
    ApplyMatrix(&gTempMatrix, (SVECTOR *)(gJoints + 0x38), &a);
    ApplyMatrix(&gTempMatrix, (SVECTOR *)(gJoints + 0x58), &b);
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
    ScaleMatrix(&gTempMatrix, &D_80093960);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    if (RotNclip3(&tri.v[0], &tri.v[1], &tri.v[2], (s32 *)&gTempPos, (s32 *)&gTempPos,
                  (s32 *)&gTempPos, &gGteP, &gGteP, &gGteFlag) <= 0) {
        k = 7;
        do {
            if (arg4 != 0) {
                grad[k][0] = lerp12(D_800B5918[0], D_800B591C[0], k * 0x249);
                grad[k][1] = lerp12(D_800B5918[1], D_800B591C[1], k * 0x249);
                grad[k][2] = lerp12(D_800B5918[2], D_800B591C[2], k * 0x249);
            } else {
                grad[k][0] = lerp12(c1.c[0], c2.c[0], k * 0x249);
                grad[k][1] = lerp12(c1.c[1], c2.c[1], k * 0x249);
                grad[k][2] = lerp12(c1.c[2], c2.c[2], k * 0x249);
            }
        } while (k-- != 0);
    } else {
        k = 7;
        do {
            grad[k][0] = lerp12(c3.c[0], c4.c[0], k * 0x249);
            grad[k][1] = lerp12(c3.c[1], c4.c[1], k * 0x249);
            grad[k][2] = lerp12(c3.c[2], c4.c[2], k * 0x249);
        } while (k-- != 0);
    }
    z = RotTransPers(&gZeroVec, (s32 *)&gTempPos, &gGteP, &gGteFlag);
    gOtz = z;
    if (z < (s16)arg3) {
        gOtz = z - 0x80;
    } else {
        gOtz = z + 0x80;
    }
    gOtz >>= 3;
    if ((u16)(arg1 = arg1 - 0x37) < 0x24 && (u32)gOtz <= 0x400) {
        mesh = getPackEntry(gFont, arg1);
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

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B5908);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B590C);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B5910);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B5914);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B5918);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B591C);

void getFloorColor(u8 *rgb, s16 x, s16 z) {
    s32 dx = (x - gSpotPos.vx) / 4;
    s32 dz = (z - gSpotPos.vz) / 4;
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
    s32 uv0;
    s32 uv1;
    u16 uv2;
    u16 uv3;
    u8 padC[0x1C];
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
    cx = (s16)(gSpotPos.vx / 266) * 266;
    cz = (s16)(gSpotPos.vz / 266) * 266;
    for (i = -6; i < 5; i++) {
        x0 = cx + i * 266;
        v[0].vx = x0;
        x1 = cx + (i + 1) * 266;
        v[1].vx = x1;
        v[2].vx = x0;
        v[3].vx = x1;
        q = p;
        for (j = -6; j < 5; j++) {
            z0 = cz + j * 266;
            v[0].vz = z0;
            v[1].vz = z0;
            z1 = cz + (j + 1) * 266;
            v[2].vz = z1;
            v[3].vz = z1;
            RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3, &gGteP, &gGteFlag);
            SetPolyGT4(p);
            SetShadeTex(p, 0);
            getFloorColor(&p->r0, v[0].vx, v[0].vz);
            getFloorColor(&p->r1, v[1].vx, v[1].vz);
            getFloorColor(&p->r2, v[2].vx, v[2].vz);
            getFloorColor(&p->r3, v[3].vx, v[3].vz);
            *(s32 *)&q->u0 = ((TexWords *)gTexInfo)[532].uv0;
            *(s32 *)&q->u1 = ((TexWords *)gTexInfo)[532].uv1;
            *(u16 *)&q->u2 = ((TexWords *)gTexInfo)[532].uv2;
            *(u16 *)&q->u3 = ((TexWords *)gTexInfo)[532].uv3;
            p++;
            AddPrim(gCurOt + 0x3FE, q++);
        }
    }
    gNextPrim = (void *)p;
}

typedef struct {
    u8 pad0[0x30];
} Unk80061A64_Anim;

typedef struct {
    s16 a;
    s16 b;
    u8 pad4[4];
} Unk80061A64_Seg;

typedef struct {
    u8 pad0[0x38];
    Unk80061A64_Anim anim0;
    u8 pad68[0x30];
    Unk80061A64_Anim anim[8];
    Unk80061A64_Seg seg[8];
    s16 playerAngle;
    s16 playerTurn;
    u8 pad25C[0x6A];
    u8 name[8];
    s16 pickedFacing[8];
    u16 count;
    s16 mode;
    s16 wheelRadius;
    u8 pad2E4[4];
    s16 pickedRadius;
} Unk80061A64;

extern void setAnimLook(void *anim, s16 idx);

void drawPickedLetters(void) {
    Unk80061A64 *v = (Unk80061A64 *)gCurTask->vals;
    SVECTOR rot;
    VECTOR p1;
    SVECTOR off = {0, 0, -0x47E, 0};
    VECTOR p2;
    s16 fade;
    s16 dist;
    s16 i;
    Unk80061A64_Anim *a;

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = v->playerAngle;
    off.vz = -0x514;
    transformPoint32(&rot, &off, &gStageCenter, &gTempVec2);
    gTempPos2.vx = 0;
    gTempPos2.vz = 0;
    gTempPos2.vy = v->playerTurn + rot.vy + 0x800;
    dist = getSpotBrightness(&gTempVec2);
    if (dist < 0xC00) {
        dist = 0xC00;
    }
    drawCharacter(&gTempVec2, &gTempPos2, dist, 0, &v->anim0);
    off.vz = -0x47E;
    if (v->pickedRadius > 0x760) {
        fade = 0x1000 - (v->wheelRadius - 0x760) * 8;
        if (fade > 0x1000) {
            fade = 0x1000;
        }
    } else {
        fade = 0x1000;
    }
    i = v->count;
    while (i--) {
        rot.vy += 100;
        transformPoint32(&rot, &off, &gStageCenter, &p1);
        gTempPos.vx = 0;
        gTempPos.vy = 0;
        gTempPos.vz = v->seg[i].a;
        gTempPos2.vx = 0;
        gTempPos2.vz = 0;
        gTempPos2.vy = v->seg[i].b;
        transformPoint32(&gTempPos2, &gTempPos, &gStageCenter, &p2);
        v->seg[i].a = stepTowards(v->seg[i].a, v->pickedRadius, 0x28);
        v->seg[i].b = stepAngleTowards(v->seg[i].b, rot.vy, 0x20);
        if (v->mode == 2) {
            gTempPos2.vy = rot.vy + 0x800;
        } else {
            gTempPos2.vy = angleXZ32(&p1, &p2);
        }
        if (distanceXZ32(&p1, &p2) > 10) {
            changeAnim((Anim *)&v->anim[i], 0, randomAnimTime(0), (s16)randRange(0x14) + 0x52, 8);
        } else {
            gTempPos2.vy = rot.vy + 0x800;
            setAnim(&v->anim[i], 0x12, 0, 0, 8);
        }
        a = &v->anim[i];
        advanceAnim(a);
        gTempPos2.vy = v->pickedFacing[i] = stepAngleTowards(v->pickedFacing[i], gTempPos2.vy, 0xA0);
        dist = fade;
        setAnimLook(a, v->name[i] - 0x41);
        gTempPos2.vy += 0x800;
        drawCharacter(&p2, &gTempPos2, dist, 0, a);
        drawHeldLetter(&p2, v->name[i], 0x400, gStageCenterDepth, -1);
    }
}

s32 D_800B5928 = -0x6E4;

s32 D_800B592C = 0x128;

s32 D_800B5930 = -0x38;

s32 D_800B5934 = -0x806;

s32 D_800B5938 = 0x328;

s32 D_800B593C = -0x18;

extern s32 D_800B5928;
extern s32 D_800B592C;
extern s32 D_800B5930;
extern s32 D_800B5934;
extern s32 D_800B5938;
extern s32 D_800B593C;

void setOrbitCamera(s16 y, s16 unused) {
    s16 vy = D_800B592C;
    s16 vz = D_800B5928;

    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = y;
    gTempPos2.vx = 0;
    gTempPos2.vz = vz;
    gTempPos2.vy = vy;
    transformPoint32(&gTempPos, &gTempPos2, &gStageCenter, &gCameraPos);
    lookAtAngles32(&gStageCenter, &gCameraPos, &gCameraRot);
    gCameraRot.vx -= D_800B5930;
    SetGeomOffset(gScreenWidth / 2, gScreenHeight / 2);
    SetFogNear(0x7D00, 0x100);
    SetGeomScreen(0x100);
    gProjDist = 0x100;
    updateViewMatrix();
}

void setStageCamera(s16 y, s16 unused) {
    s16 vy = D_800B5938;
    s16 vz = D_800B5934;

    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = y;
    gTempPos2.vx = 0;
    gTempPos2.vz = vz;
    gTempPos2.vy = vy;
    transformPoint32(&gTempPos, &gTempPos2, &gStageCenter, &gCameraPos);
    lookAtAngles32(&gStageCenter, &gCameraPos, &gCameraRot);
    gCameraRot.vx -= D_800B593C;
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
    s16 camAngle;
    s16 camHeight;
    u32 score;
    Anim letterAnim;
    u8 pad28[0x10];
    Anim playerAnim;
    u8 pad58[0x1C0];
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
} Unk80062048;

extern SVECTOR D_800B5940;
extern char D_800B5948[];
extern char gTextYippieKiYay[];
extern char gTextChooseYourVillains[];
extern s16 gPadTypes;
extern s16 gAimPos;
extern u16 gMaskDown;
void updatePedals(void);
void highScoreInitTask(void);
void createFallingLetter();
void setAnimLook();
s16 insertScore(ScoreTable *t, u32 score, char *name);

void nameEntryTask(void) {
    SVECTOR rot;
    SVECTOR rot2;
    SVECTOR pos = D_800B5940;
    VECTOR v;
    VECTOR selPos;
    s16 selAngle;
    Unk80062048 *d;
    s16 sel;
    s16 i;
    s16 scale;
    s16 z;
    s16 n;
    s16 delta;
    s16 step;
    struct Task **tp;
    s16 *stick;

    d = (Unk80062048 *)gCurTask->vals;
    d->timer -= 2;
    updatePedals();
    sel = -1;
    selAngle = 0;
    if (d->timer < 0) {
        gTaskPtrs1[18] = NULL;
        gCurTask->func = highScoreInitTask;
        return;
    }
    tp = &gTaskPtrs1[18];
    *tp = gCurTask;
    if (gMaskStart & gPadPressed[0]) {
        if (d->state == 1) {
            d->state = 0;
            i = 25;
            do {
                d->taken[i] = 0;
            } while (i--);
            gTaskPtrs1[18] = NULL;
        } else if (d->state == 2) {
            *tp = NULL;
            gCurTask->func = highScoreInitTask;
            return;
        } else if (d->state == 0) {
            d->pickedRadius = -0x960;
            d->state = 2;
            setAnim(&d->letterAnim, 1, randomAnimTime(1), 0x52, 8);
            if (d->length != 0) {
                d->name[d->length] = '\0';
                insertScore((ScoreTable *)&gSaveData->maps[gSaveData->currentPlayer][0x1C0], d->score, d->name);
            } else {
                insertScore((ScoreTable *)&gSaveData->maps[gSaveData->currentPlayer][0x1C0], d->score, D_800B5948);
            }
        }
    }
    if (d->state == 1) {
        drawText(0xA0, 0x78, getText(gTextYippieKiYay), 0x7D0, 0x708, gColorWhite, gColorRed);
        if (d->introTimer-- < 0) {
            d->state = 0;
            setAnim(&d->letterAnim, 0x11, 0, 0, 8);
        }
    } else if (d->state == 2) {
        d->wheelRadius += 0x20;
        if (d->wheelRadius > 0x960) {
            gTaskPtrs1[18] = NULL;
            gCurTask->func = highScoreInitTask;
        }
    } else {
        drawText(0xA0, 0x1E, getText(gTextChooseYourVillains), 0x600, 0x400, gColorWhite, gColorRed);
        drawNumber(0xA0, 0x3C, d->timer / 90, 0x800, 0x400, gColorRed, gColorDarkRed);
    }
    advanceAnim(&d->letterAnim);
    rot.vx = 0;
    rot.vz = 0;
    gFrameStep = 2;
    if (gPadTypes == 3) {
        stick = &gAimPos;
        if (*stick < 0x60) {
            *(volatile u32 *)gPadHeld |= gMaskLeft;
        }
        if (*stick > 0xA0) {
            *(volatile u32 *)gPadHeld |= gMaskRight;
        }
    }
    if (gMaskLeft & *(volatile u32 *)gPadHeld) {
        if (d->turnSpeed < 6) {
            d->turnSpeed = 6;
        } else {
            d->turnSpeed = stepTowards(d->turnSpeed, 0x20, 4);
        }
        advanceAnim(&d->playerAnim);
        d->playerAngle += d->turnSpeed;
        d->playerTurn = stepAngleTowards(d->playerTurn, 0xD90, 0x80);
        changeAnim(&d->playerAnim, 0, 0, 0x52, 8);
    } else if (gMaskRight & *(volatile u32 *)gPadHeld) {
        if (d->turnSpeed > -6) {
            d->turnSpeed = -6;
        } else {
            d->turnSpeed = stepTowards(d->turnSpeed, -0x20, 4);
        }
        d->playerAngle += d->turnSpeed;
        advanceAnim(&d->playerAnim);
        d->playerTurn = stepAngleTowards(d->playerTurn, 0x270, 0x80);
        changeAnim(&d->playerAnim, 0, 0, 0x52, 8);
    } else {
        d->turnSpeed = stepTowards(d->turnSpeed, 0, 8);
        d->playerAngle += d->turnSpeed;
        d->playerTurn = stepAngleTowards(d->playerTurn, -0x80, 0x80);
        changeAnim(&d->playerAnim, 0x12, 0, 0, 8);
        advanceAnim(&d->playerAnim);
    }
    d->camHeight = stepTowards(d->camHeight, d->camHeightTarget + (s16)(abs(d->turnSpeed) * 50), 0x40);
    if (gMaskUp[0] & *(volatile u32 *)gPadHeld) {
        d->camHeightTarget = stepTowards(d->camHeightTarget, 0x2000, 0x40);
    } else if (gMaskDown & *(volatile u32 *)gPadHeld) {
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
    setStageCamera(d->camAngle, d->camHeight);
    gRelPos.vx = gStageCenter.vx - gCameraPos.vx;
    gRelPos.vy = gStageCenter.vy - gCameraPos.vy;
    gRelPos.vz = gStageCenter.vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetTransMatrix(&gViewMatrix);
    gStageCenterDepth = RotTransPers(&gZeroVec, (s32 *)&v, &gGteP, &gGteFlag);
    drawSpotlitFloor();
    drawPickedLetters();
    pos.vz = d->wheelRadius;
    pos.vy = 0;
    if (d->wheelRadius > 0x760) {
        scale = 0x1000 - (d->wheelRadius - 0x760) * 8;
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
            transformPoint32(&rot, &pos, &gStageCenter, &v);
            z = getSpotBrightness(&v);
            if (z < 0xC00) {
                z = 0xC00;
            }
            z = (z * scale) >> 12;
            if (d->state == 0) {
                d->letterAnim.time = d->letterTime[i];
            }
            setAnimLook(&d->letterAnim, i);
            rot2.vx = 0;
            rot2.vz = 0;
            rot2.vy = rot.vy + 0x800;
            drawCharacter(&v, &rot2, z, 0, &d->letterAnim);
            if (abs((s32)(((u16)rot.vy - (u16)d->playerAngle + 0x800) << 20) >> 20) < 0x4E) {
                d->nodding[i] = 0xFF;
                selPos.vx = v.vx;
                selPos.vy = v.vy;
                selPos.vz = v.vz;
                sel = i;
                selAngle = rot.vy;
            }
            drawHeldLetter(&v, i + 0x41, d->letterScale[i], gStageCenterDepth, sel == i);
            if (d->nodding[i] != 0) {
                if ((s16)(d->letterTime[i] = stepTowards(d->letterTime[i], (u32)getAnimEnd(d->letterAnim.id) / 2, 0x300)) == (u32)getAnimEnd(d->letterAnim.id) / 2) {
                    d->nodding[i] = 0;
                }
            } else {
                d->letterTime[i] = stepTowards(d->letterTime[i], 0, 0x200);
            }
        }
    } while (i--);
    if ((gMaskCross & gPadPressed[0]) && d->state == 0 && sel != -1 && d->length != 8) {
        d->name[d->length] = sel + 'A';
        d->pickedFacing[d->length] = selAngle;
        d->taken[sel] = 0xFF;
        d->nodding[sel] = 0;
        d->letterTime[sel] = 0;
        d->picked[d->length].angle = selAngle + 0x800;
        d->picked[d->length].dist = -800;
        createFallingLetter(sel, 0);
        d->length++;
    }
    if ((gMaskCircle & gPadPressed[0]) || (gMaskTriangle & gPadPressed[0]) || (gMaskSquare & gPadPressed[0])) {
        if (d->length != 0) {
            n = --d->length;
            createLeavingLetter(d->name[n], d->picked[n].dist, d->picked[n].angle);
        }
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B5940);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B5948);

typedef struct {
    s16 dist;
    s16 angle;
    s16 distSpeed;
    s16 angleSpeed;
    s16 targetDist;
    s16 targetAngleSpeed;
    s16 timer;
} Unk80062B88;

void spotlightTask(void) {
    Unk80062B88 *p = (Unk80062B88 *)gCurTask->vals;
    SVECTOR v;
    SVECTOR rot;

    v.vz = p->dist;
    v.vy = 0;
    v.vx = 0;
    rot.vy = p->angle;
    rot.vx = 0;
    rot.vz = 0;
    transformPoint32(&rot, &v, &gStageCenter, &gSpotPos);
    p->dist += p->distSpeed;
    p->angle += p->angleSpeed;
    if (p->timer-- < 0) {
        p->timer = randRange(0x20);
        p->targetAngleSpeed = randRange(0x80) - 0x40;
        p->targetDist = randRange(0x514);
    }
    p->angleSpeed = stepTowards(p->angleSpeed, p->targetAngleSpeed, 1);
    if (p->dist < p->targetDist) {
        p->distSpeed = stepTowards(p->distSpeed, 0x40, 2);
    } else {
        p->distSpeed = stepTowards(p->distSpeed, -0x40, 2);
    }
}

typedef struct {
    s16 dist;
    s16 angle;
    s16 distSpeed;
    s16 angleSpeed;
    s16 targetDist;
    s16 targetAngleSpeed;
    s16 timer;
} Unk80063C60;

extern void spotlightTask(void);

void spotlightInitTask(void) {
    Unk80063C60 *p = (Unk80063C60 *)gCurTask->vals;

    p->dist = 0;
    p->targetDist = 0x500;
    p->distSpeed = 0;
    p->angleSpeed = 0x20;
    p->timer = randRange(0x20);
    gCurTask->func = spotlightTask;
}

void resetSpotlight(void) {
    gSpotPos.vx = 0;
    gSpotPos.vy = 0;
    gSpotPos.vz = 0;
}

typedef struct {
    s16 camAngle;
    s16 pad2;
    s32 score;
    u8 anim0[0x30];
    u8 anim1[0x60];
    u8 anims[8][0x30];
    u8 pad218[0x40];
    s16 playerAngle;
    s16 playerTurn;
    s16 turnSpeed;
    u8 pad25E[0x34];
    u8 taken[0x1A];
    u8 nodding[0x1A];
    u8 pad2C6[0x18];
    s16 length;
    s16 state;
    s16 wheelRadius;
    s16 letterCount;
    s16 introTimer;
    s16 pickedRadius;
    s16 letterTime[0x1A];
    s16 camHeightTarget;
    s16 timer;
} Unk80062D14;

void spotlightInitTask(void);
void createFallingLetter();
void nameEntryTask(void);
void highScoreInitTask(void);
s16 insertScore();
int randomAnimTime(int i);
extern struct Task *gTaskPtrs1[];
extern Unk800B5F34 *gDrawSteps;
extern s32 gScore;

void nameEntryInitTask(void) {
    struct Task *t = gCurTask;
    Unk80062D14 *p = (Unk80062D14 *)t->vals;
    s16 i;

    p->timer = 0xE10;
    gTaskPtrs1[18] = t;
    createTask(spotlightInitTask, 3, 0xE);
    initTexInfo();
    initAnim(p->anim0);
    setAnimLook(p->anim0, 1);
    setAnim(p->anim0, 0x11, 0, 0, 8);
    i = 7;
    do {
        initAnim(p->anims[i]);
        setAnim(p->anims[i], 1, 0, 0x52, 8);
        setAnimLook(p->anims[i], 1);
        setAnim(p->anim0, 0x11, 0, 0, 8);
    } while (i--);
    initAnim(p->anim1);
    setAnimLook(p->anim1, 0);
    setAnim(p->anim1, 1, randomAnimTime(1), 0x52, 8);
    p->playerAngle = p->camAngle;
    p->score = gScore;
    p->playerTurn = -0x80;
    p->pickedRadius = -0x47E;
    p->camHeightTarget = 0x5D0;
    gDrawSteps = gDrawStepsNormal;
    p->length = 0;
    p->wheelRadius = 0x320;
    p->turnSpeed = 0;
    p->state = 1;
    p->letterCount = 0x1A;
    p->introTimer = 0x3C;
    if ((s16)insertScore(&gSaveData->maps[gSaveData->currentPlayer][0x1C0], p->score, 0)) {
        i = 25;
        do {
            p->taken[i] = 0xFF;
            p->letterTime[i] = 0;
            p->nodding[i] = 0;
            createFallingLetter(i, i * 3);
        } while (i--);
        nameEntryTask();
        gCurTask->func = nameEntryTask;
    } else {
        highScoreInitTask();
        gCurTask->func = highScoreInitTask;
    }
}

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 pad6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 padE;
} Unk80091CA8;

typedef struct {
    u8 pad0[0x174];
    u16 unk174;
    u16 unk176;
    u16 unk178;
    u8 pad17A[0x12];
    u16 unk18C;
    u16 unk18E;
    u16 unk190;
} Unk80062F80;

extern Unk80091CA8 gAnimSteps[];

void setAnimStep(Unk80062F80 *p, s16 i) {
    p->unk18C = gAnimSteps[i].unk0;
    p->unk18E = gAnimSteps[i].unk2;
    p->unk190 = gAnimSteps[i].unk4;
    p->unk174 = gAnimSteps[i].unk8;
    p->unk176 = gAnimSteps[i].unkA;
    p->unk178 = gAnimSteps[i].unkC;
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
    y0 = lerp12(0x4A, 0x10E, time) - 16;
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
        y = y0 + ((h * i * 61) >> 12);
        e = &t->e[cur];
        if (prev != e->score) {
            drawNumber(0x14, y, rank, 0x700, sy, top, bottom);
            prev = e->score;
            drawPaddedNumber(0x4E, y, prev, 0x400, sy, top, bottom, 10);
            rank++;
        }
        if (cur == t->last && (gFrameCount & 8)) {
            drawText(0xDC, y, e->name, 0x800, sy, gColorWhite, gColorWhite);
        } else {
            drawText(0xDC, y, t->e[cur].name, 0x800, sy2, top, bottom);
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
} Unk80063580;

extern char gTextHardestScores[];
extern u8 gColorPeach[];

void drawScores(ScoreTable *t, s16 time);
extern void createScoreWalker(void);

void highScoreTask(void) {
    Unk80063580 *d = (Unk80063580 *)gCurTask->vals;
    ScoreTable *t = (ScoreTable *)&gSaveData->maps[gSaveData->currentPlayer][0x1C0];
    s16 y;
    s32 dy;
    s32 x;

    gFrameStep = 3;
    if (d->walkerTimer-- < 0 && d->walkersLeft != 0) {
        createScoreWalker();
        d->walkerTimer = 2;
        d->walkersLeft--;
    }
    drawText(0xA0, 0x18, getText(gTextHardestScores), 0x753, 0x578, gColorPeach, gColorRed);
    drawScores(t, d->slide);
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
    if ((gMaskStart & ((volatile s32 *)gPadPressedMapped)[0]) || d->timeout-- < 0) {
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
    }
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
    u8 pad3C[0x108];
    Anim anim;
    u8 pad164[0x10];
    s16 spinX;
    u8 pad176[2];
    s16 spinZ;
    u8 pad17A[0x26];
    s32 carrier;
} Unk800639C0;

typedef struct {
    s16 anim;
    s16 unk2;
    u8 pad4[0x18];
} Unk80063924_Ent;

extern Unk80063924_Ent gWalkerAnims[];

void nextWalkerAnim(Unk800639C0 *p) {
    s16 r = randRange(5);

    changeAnim(&p->anim, gWalkerAnims[r].anim, 0, 0x52, 0x10);
    setAnimStep((Unk80062F80 *)p, gWalkerAnims[r - 1].unk2);
    p->spinX = 0;
    p->spinZ = 0;
}

void initScoreWalker(Unk80061844 *obj) {
    Unk800639C0 *p = (Unk800639C0 *)obj;

    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = randRange(0x1000);
    gTempPos2.vx = 0;
    gTempPos2.vz = -0xAF0;
    gTempPos2.vy = 0;
    transformPoint32(&gTempPos, &gTempPos2, &gStageCenter, (VECTOR *)p);
    p->rot.vx = 0;
    p->rot.vz = 0;
    p->rot.vy = gTempPos.vy + 0x800;
    p->carrier = 0;
    initAnim(&p->anim);
    setAnim(&p->anim, gWalkerAnims[0].anim, 0, 0x52, 0x10);
    setAnimLook(&p->anim, (s16)randRange(12));
    nextWalkerAnim(p);
}

typedef struct {
    u8 pad0[0x34];
    u8 rot[8];
    u8 pad3C[0x108];
    u8 anim[0x20];
} Unk80063AA8;

void scoreWalkerTask(void) {
    Unk80063AA8 *p = (Unk80063AA8 *)gCurTask->vals;
    s16 scale = 0x1000;
    s16 d = distanceXZ32((Unk8002A35C *)p, (Unk8002A35C *)&gStageCenter);
    s32 done;

    if (d > 0x9F0) {
        scale = 0x1000 - (d - 0x9F0) * 16;
        if (scale < 0) {
            scale = 0;
        }
    }
    drawCharacter(p, p->rot, scale, 0, p->anim);
    moveScoreWalker((void *)p);
    done = advanceAnim(p->anim) != 0;
    if (done) {
        nextWalkerAnim((Unk800639C0 *)p);
    }
    if (d > 0xAF1) {
        initScoreWalker((Unk80061844 *)p);
    }
}

extern void initScoreWalker(Unk80061844 *obj);
extern void scoreWalkerTask(void);

void createScoreWalker(void) {
    Unk8003BA6C_Task *task;

    task = createTask(scoreWalkerTask, 3, 0x22c);
    if (task != NULL) {
        initScoreWalker((Unk80061844 *)task->data);
    }
}

typedef struct {
    u8 pad0[4];
    s16 slide;
    s16 targetHeight;
    u8 pad8[2];
    s16 targetTimer;
    s16 camSpeed;
    u8 padE[2];
    s16 walkersLeft;
    s16 walkerTimer;
    s16 timeout;
} Unk80063BC8;

void highScoreTask(void);

void highScoreInitTask(void) {
    Unk80063BC8 *d = (Unk80063BC8 *)gCurTask->vals;

    d->slide = 0x1000;
    d->targetTimer = 30;
    d->targetHeight = 1488;
    d->camSpeed = 0;
    d->timeout = 300;
    d->walkersLeft = 10;
    d->walkerTimer = 30;
    if (gCdAudioState == 1) {
        playLevelMusic();
    }
    gCurTask->func = highScoreTask;
    highScoreTask();
}

INCLUDE_DATA("asm/dh3/nonmatchings/ui/high_score", D_80093960);
