#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_3B178.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/gfx/anim.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_setup.h"

s16 randRange(s32);
void initAnim();
void setAnim();
extern void setAnimLook(void *anim, s16 idx);

INCLUDE_RODATA("asm/dh3/nonmatchings/gfx/anim", D_80086D00);

u8 gHeadFrames[8] = {0, 1, 2, 3, 4, 3, 2, 1};

u8 gHeadMirror[8] = {1, 1, 1, 1, 0, 0, 0, 0};

/* never read */
s16 gUnusedFaceScale[2] = {4096, 4096};

typedef struct {
    u8 pad0[0xA0];
    s16 unkA0;
} Radar;

void radarInitTask(void) {
    ((Radar *)gCurTask->vals)->unkA0 = 0;
    gCurTask->func = drawRadar;
}

typedef struct {
    u32 tag;
    u32 code;
    s32 xy0;
    s32 uv0;
    s32 xy1;
    s32 uv1;
    s32 xy2;
    s32 uv2;
    s32 xy3;
    s32 uv3;
} QuadVerts;

void rotateQuadXY(s16 rot, QuadVerts *p) {
    s32 xy[4];

    xy[0] = p->xy0;
    xy[1] = p->xy1;
    xy[3] = p->xy2;
    xy[2] = p->xy3;
    p->xy0 = xy[rot & 3];
    p->xy1 = xy[(rot + 1) & 3];
    p->xy3 = xy[(rot + 2) & 3];
    p->xy2 = xy[(rot + 3) & 3];
}

typedef struct {
    SVECTOR v[27];
} WalkAnimFrame;

typedef struct {
    s32 unk0;
    s32 count;
    u8 pad8[0x10];
    WalkAnimFrame frames[1];
} WalkAnim;

extern SVECTOR gSlopeVec;

void straightenAnim(s16 idx) {
    WalkAnim *anim = (WalkAnim *)gAnims[idx].p;
    WalkAnimFrame *f;
    s32 dz;
    s32 dx;
    s16 n;
    s16 j;

    dx = 0;
    dz = 0;
    n = anim->count;
    while (n--) {
        f = &anim->frames[n];
        dx += f->v[20].vx - f->v[14].vx;
        dz += f->v[20].vz - f->v[14].vz;
    }
    gTempPos2.vx = dx / anim->count;
    gTempPos2.vz = dz / anim->count;
    gSlopeVec.vx = 0;
    gSlopeVec.vz = 0;
    gTempPos.vy = 0x400 - angleXZ(&gTempPos2, &gSlopeVec);
    gTempPos.vx = 0;
    gTempPos.vz = 0;
    rotMatrixXYZ(&gTempPos, &gTempMatrix);
    n = anim->count;
    while (n--) {
        f = &anim->frames[n];
        anim->frames[n].v[26].vx = 0;
        j = 25;
        do {
            ApplyMatrix(&gTempMatrix, &f->v[j], &gTempVec2);
            f->v[j].vx = gTempVec2.vx;
            f->v[j].vy = gTempVec2.vy;
            f->v[j].vz = gTempVec2.vz;
        } while (j--);
        anim->frames[n].v[26].vy = angleXZ(&f->v[4], &f->v[8]) + 0x400;
    }
}

void addVec(SVECTOR *a, SVECTOR *b, SVECTOR *out) {
    out->vx = a->vx + b->vx;
    out->vy = a->vy + b->vy;
    out->vz = a->vz + b->vz;
}

typedef struct {
    u8 pad[0x20];
    SVECTOR pt[8];
    u8 pad60[0x78];
} JointFix;

typedef struct {
    u8 pad[4];
    u16 count;
    u8 pad6[0x12];
    JointFix ent[1];
} JointFixList;

void adjustAnimJoints(s16 id) {
    JointFixList *obj = (JointFixList *)gAnims[id].p;
    SVECTOR d;
    s16 n = obj->count;

    while (n--) {
        SVECTOR *pt = obj->ent[n].pt;

        lerpVec3((s16 *)&pt[0], (s16 *)&pt[1], 0x800, (s16 *)&d);
        lerpVec3((s16 *)&pt[0], (s16 *)&d, 0x200, (s16 *)&pt[0]);
        lerpVec3((s16 *)&pt[1], (s16 *)&d, 0x200, (s16 *)&pt[1]);
        lerpVec3((s16 *)&pt[2], (s16 *)&pt[3], 0x800, (s16 *)&d);
        lerpVec3((s16 *)&pt[2], (s16 *)&d, 0x200, (s16 *)&pt[2]);
        lerpVec3((s16 *)&pt[4], (s16 *)&pt[5], 0x800, (s16 *)&d);
        lerpVec3((s16 *)&pt[4], (s16 *)&d, 0x200, (s16 *)&pt[4]);
        lerpVec3((s16 *)&pt[5], (s16 *)&d, 0x200, (s16 *)&pt[5]);
        lerpVec3((s16 *)&pt[6], (s16 *)&pt[7], 0x800, (s16 *)&d);
        lerpVec3((s16 *)&pt[6], (s16 *)&d, 0x200, (s16 *)&pt[6]);
        lerpVec3((s16 *)&pt[0], (s16 *)&pt[4], 0x400, (s16 *)&d);
        d.vx = pt[0].vx - d.vx;
        d.vy = pt[0].vy - d.vy;
        d.vz = pt[0].vz - d.vz;
        addVec(&d, &pt[0], &pt[0]);
        addVec(&d, &pt[1], &pt[1]);
        addVec(&d, &pt[2], &pt[2]);
        addVec(&d, &pt[3], &pt[3]);
        d.vx = -d.vx;
        d.vy = -d.vy;
        d.vz = -d.vz;
        addVec(&d, &pt[4], &pt[4]);
        addVec(&d, &pt[5], &pt[5]);
        addVec(&d, &pt[6], &pt[6]);
        addVec(&d, &pt[7], &pt[7]);
        lerpVec3((s16 *)&pt[2], (s16 *)&pt[3], 0x800, (s16 *)&d);
        lerpVec3((s16 *)&pt[2], (s16 *)&d, 0x400, (s16 *)&pt[2]);
        lerpVec3((s16 *)&pt[3], (s16 *)&d, 0x400, (s16 *)&pt[3]);
        lerpVec3((s16 *)&pt[6], (s16 *)&pt[7], 0x800, (s16 *)&d);
        lerpVec3((s16 *)&pt[6], (s16 *)&d, 0x400, (s16 *)&pt[6]);
        lerpVec3((s16 *)&pt[7], (s16 *)&d, 0x400, (s16 *)&pt[7]);
    }
}

extern s32 gJoints;

void initBones(BoneDef *f) {
    s16 i = 0;

    while (f[i].v0 != -1) {
        f[i].v0 = f[i].v0 * 8 + gJoints;
        f[i].v1 = f[i].v1 * 8 + gJoints;
        f[i].v2 = f[i].v2 * 8 + gJoints;
        f[i].texA = f[i].texA * 40;
        f[i].texB = f[i].texB * 40;
        f[i].ofsX = f[i].ofsX * 775 >> 10;
        f[i].ofsY = f[i].ofsY * 775 >> 10;
        f[i].ofsZ = f[i].ofsZ * 775 >> 10;
        f[i].texC = f[i].texC;
        f[i].texD = f[i].texD;
        f[i].texE = f[i].texE;
        i++;
    }
}

extern u8 gJointMem[];
extern BoneDef gBones4[];
extern BoneDef gBones2[];
extern BoneDef gBones5[];
extern BoneDef gBones3[];
extern BoneDef gBones7[];
extern BoneDef gBones6[];
extern BoneDef gBones1[];

void initAnimsTask();

void initAnims(void) {
    s32 n;
    Entry16 *e;
    s32 *base;

    if (gJointsReady == 0) {
        gJointsReady = -1;
        gJoints = align4((s32)gJointMem);
        initBones(gBones4);
        initBones(gBones2);
        initBones(gBones5);
        initBones(gBones3);
        initBones(gBones7);
        initBones(gBones6);
        initBones(gBones1);
        n = gAnimFile[0];
        gAnims = (Entry16 *)&gAnimFile[1];
        base = gAnimFile;
        while (n--) {
            e = gAnims++;
            e->p = (int *)((s32)base + (s32)e->p);
        }
        gAnims = (Entry16 *)&gAnimFile[1];
        gCopyPos = 0;
        gCopyDest = (s32 *)gAnimFile[0];
        gCurTask->func = initAnimsTask;
    }
}

typedef struct {
    s16 unk0;
} AnimLoader;

void initAnimsTask(void) {
    AnimLoader *p = (AnimLoader *)gCurTask->vals;
    s16 i = 4;

    do {
        straightenAnim(gCopyPos);
        adjustAnimJoints(gCopyPos);
        gCopyPos++;
        if (gCopyPos == (s32)gCopyDest) {
            p->unk0 = 0;
            startFileLoad(gLevelPack, gLoadedLevel + 0x13);
            gLoadDoneFunc = unpackLevelTask;
            gCurTask->func = loadFileTask;
            break;
        }
    } while (i--);
}

void moveVecs(SVECTOR *pos, SVECTOR *vel, s32 count, s32 scale) {
    s32 unused;
    s32 i;

    for (i = 0; i < count; i++) {
        pos[i].vx += (vel[i].vx * scale) >> 12;
        pos[i].vy += (vel[i].vy * scale) >> 12;
        pos[i].vz += (vel[i].vz * scale) >> 12;
    }
}

void copyAnim(CharAnim *src, CharAnim *dst) {
    dst->prevId = src->prevId;
    dst->id = src->id;
    dst->unk4 = src->unk4;
    dst->speed = src->speed;
    dst->prevTime = src->prevTime;
    dst->time = src->time;
    dst->blend = src->blend;
    dst->flags = src->flags;
    dst->blendState = src->blendState;
    dst->nextFrame = src->nextFrame;
    dst->blendStep = src->blendStep;
    dst->headTex = src->headTex;
    dst->shirtTex = src->shirtTex;
    dst->legsTex = src->legsTex;
    dst->shoesTex = src->shoesTex;
    dst->limbWidth = src->limbWidth;
}

void resetLook(CharAnim *p) {
    p->body = 0;
    p->headTex = 0x4920;
    p->shirtTex = 0x4A60;
    p->legsTex = 0x4948;
    p->shoesTex = 0x4948;
    p->overlayTex = 0;
}

void setAnimLook(void *anim, s16 idx) {
    CharAnim *p = anim;

    idx %= 16;
    if (gOptions->secretLevel != 0) {
        resetLook(p);
        return;
    }
    p->body = gLooks[idx].bodyType;
    p->headTex = gLooks[idx].headTex * 40;
    p->shirtTex = gLooks[idx].shirtTex * 40;
    p->legsTex = gLooks[idx].legsTex * 40;
    p->shoesTex = gLooks[idx].shoesTex * 40;
    p->overlayTex = gLooks[idx].overlayTex * 40;
}

void setRandomLook(void *obj) {
    CharAnim *o = obj;
    s32 r;

    if (gOptions->secretLevel != 0) {
        resetLook(obj);
        return;
    }
    r = (s16)randRange(16);
    o->body = gLooks[r].bodyType;
    if (o->body == 2) {
        o->legsTex = gLooks[r].legsTex * 40;
        o->headTex = gLooks[r].headTex * 40;
    } else {
        o->headTex = gLooks[(s16)randRange(16)].headTex * 40;
        o->legsTex = gLooks[(s16)randRange(16)].legsTex * 40;
    }
    o->shirtTex = gLooks[(s16)randRange(16)].shirtTex * 40;
    o->overlayTex = gLooks[(s16)randRange(16)].overlayTex * 40;
    o->shoesTex = gLooks[(s16)randRange(16)].shoesTex * 40;
}

void initAnim(CharAnim *obj) {
    obj->prevTime = 0;
    obj->blend = 0;
    obj->unk4 = 0;
    obj->flags = 0;
    obj->blendState = 0;
    obj->time = 0;
    obj->noBlend = 0xFFFF;
    obj->size = 3500;
    obj->blendStep = 0x1000;
    obj->prevId = obj->id = 0;
    obj->limbWidth = 0x40;
    setRandomLook(obj);
}

int randomAnimTime(int i) {
    return (s16)randRange(*gAnims[(s16)i].p);
}

void setAnim(anim, id, time, arg3, blend)
Anim *anim;
s16 id;
s16 time;
s16 arg3;
s16 blend;
{
    if (anim->noBlend != 0) {
        blend = 0;
        anim->noBlend = 0;
    }
    anim->prevId = anim->id;
    anim->prevTime = anim->time;
    if (time != -1) {
        anim->time = time;
    }
    anim->time = anim->time / gAnims[id].p[2] * gAnims[id].p[2];
    anim->id = id;
    anim->speed = arg3;
    if (blend != 0) {
        anim->blendState = 1;
        anim->blendStep = 0x1000 / blend;
    } else {
        anim->blendState = 0;
    }
}

void changeAnim(Anim *anim, s16 id, s16 time, s16 arg3, s16 blend) {
    if ((s16)anim->id != id) {
        setAnim(anim, id, time, arg3, blend);
    }
}

typedef struct {
    s32 len;
    s32 pad4;
    s32 step;
} AnimSeq;

s32 advanceAnim(void *obj) {
    CharAnim *a = obj;
    AnimSeq *seq = (AnimSeq *)gAnims[(u16)a->id].p;
    s16 ret = 0;
    s32 t;

    if ((u16)a->blendState == 2) {
        a->blend += (u16)a->blendStep * gFrameStep;
        if ((u32)a->blend >= 0x1000) {
            a->blendState = 0;
            a->blend = 0x1000;
        }
    }
    t = (u16)a->speed * gFrameStep + a->time;
    if ((u16)a->flags & 1) {
        if ((u16)a->speed == 0) {
            ret = -1;
        } else if (t + seq->step * 2 >= seq->len) {
            a->speed = 0;
            ret = -1;
        }
    }
    if (t >= seq->len) {
        ret = -1;
        t -= seq->len;
    }
    if (t < 0) {
        t += seq->len;
    }
    a->time = t;
    return ret;
}

s32 averageDepth(s16 a, s16 b) {
    return (a + b - 0x100) >> 6;
}

// NON_MATCHING: case 15 loads the texture's first word 3 instructions later than the original, into a2 instead of a1
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/gfx/anim", drawCharacter);

INCLUDE_RODATA("asm/dh3/nonmatchings/gfx/anim", jtbl_80086D10);
#else
typedef struct {
    SVECTOR v[26];
    s16 heading;
    u8 padD2[6];
} AnimPose;

typedef struct {
    u32 period;
    s32 count;
    u32 frameTime;
    u32 scale;
    u8 pad10[8];
    AnimPose frames[1];
} AnimData;

#define TEX_AT(base, off) ((TexInfo *)((u8 *)(base) + (off)))

extern SVECTOR gZeroVec;
extern SVECTOR gBodyCentre;
extern u32 *gBodyOt;
extern SVECTOR gModelRot;
extern s16 gDrawOtz;
extern s16 gDrawStep;
extern s16 gPigeonTexs[];
extern Bone *gBodyBones[];
extern SVECTOR gBlendJoints[];

s16 drawCharacter(VECTOR *pos, SVECTOR *rot, int fade, int unused, CharAnim *anim) {
    u32 scale;
    VECTOR a;
    VECTOR b;
    VECTOR c;
    VECTOR e;
    VECTOR f;
    u8 col[4];
    VECTOR unused1;
    VECTOR scl = {0x1000, 0x1000, 0x1000};
    s16 ys[16];
    SVECTOR unused2;
    DVECTOR center;
    VECTOR unused3;
    VECTOR unused4;
    SVECTOR unused5;
    s16 ret;
    s16 wy;
    s16 relyaw;
    Bone *bone;
    POLY_FT4 *p;
    s16 n;
    u32 headZ2;
    u32 headZ;
    s16 headTex;
    s16 mirror;
    AnimData *data;
    AnimData *prev;
    SVECTOR *pose;
    POLY_FT4 *q;
    s32 *z;
    TexInfo *tex;
    u32 t;
    s16 shift;
    s32 w, w2;
    s32 len;
    s32 kx;
    s16 t0, t1;
    s16 lo;
    s16 i;
    s16 frame, next;
    s16 dx, dy;
    s16 dx2, dy2;
    s16 ex, ey;
    s16 fx, fy;
    s16 ax, ay, bx, by;
    s16 k, m;
    s16 h;
    s16 ox0, ox1, ox2, ox3;
    s32 d;
    s16 page;
    s32 dist;

    n = 0;
    headZ2 = 0;
    headZ = 0;
    if ((u16)anim->noBlend != 0) {
        return 6;
    }
    col[0] = (u32)fade >> 5;
    col[1] = (u32)fade >> 5;
    col[2] = (u32)fade >> 5;
    d = pos->vx - gCameraPos.vx;
    if (((d < 0) ? -d : d) > 0x4000) {
        return 2;
    }
    gRelPos.vx = d;
    d = pos->vz - gCameraPos.vz;
    if (((d < 0) ? -d : d) > 0x4000) {
        return 2;
    }
    gRelPos.vz = d;
    gRelPos.vy = pos->vy - gCameraPos.vy;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    gModelRot.vx = rot->vx;
    gModelRot.vz = rot->vz;
    gModelRot.vy = rot->vy;
    rotMatrixYZX(rot, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &scl);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    RotTrans(&gZeroVec, &a, &gGteFlag);
    gDrawOtz = a.vz >> 2;
    gOtz = (a.vz >> 5) - 0x10;
    if (gOtz >= 0x3FF) {
        return 3;
    }
    if (gOtz < 2) {
        return 1;
    }
    RotTransPers(&gZeroVec, (s32 *)&gTempPos, &gGteP, &gGteFlag);
    if (gTempPos.vy > 400) {
        return 2;
    }
    if (gTempPos.vy < -0x20) {
        return 2;
    }
    if (gGteFlag & 0xFFFFE000) {
        return 1;
    }
    if (gTempPos.vx < 0 || gTempPos.vx > gScreenWidth) {
        ret = 4;
    } else if (gTempPos.vx < 0x20 || gTempPos.vx > gScreenWidth - 0x20) {
        ret = 5;
    } else {
        ret = 6;
    }
    if ((u32)((u8 *)gNextPrim - gPrimStart) > 0xD39F) {
        return ret;
    }
    gNextPrim = (void *)align4((s32)gNextPrim);
    gBodyOt = gNextPrim;
    gNextPrim = gBodyOt + 7;
    ClearOTagR(gBodyOt, 6);
    AddPrims(gCurOt + gOtz, gBodyOt + 5, gBodyOt);
    p = gNextPrim;
    if (a.vz > 0x1000 && anim->body != 4) {
        gOtz = RotTransPers(&gBodyCentre, (s32 *)&gTempPos, &gGteP, &gGteFlag);
        if (gOtz > 8 && gOtz < 0x1770 && !(gGteFlag & 0xFFFFE000)) {
            s32 hw = 0xE00 / gOtz;
            s32 hh = 0x1000 / gOtz;

            p->x2 = p->x0 = gTempPos.vx - hw;
            p->y1 = p->y0 = gTempPos.vy - hh;
            p->x3 = p->x1 = gTempPos.vx + hw;
            p->y2 = p->y3 = gTempPos.vy + hh;
            tex = TEX_AT(gTexInfo, (u16)anim->shirtTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(gBodyOt + 2, p++);
            gTempPos.vy += hh * 2;
            p->x2 = p->x0 = gTempPos.vx - hw;
            p->y1 = p->y0 = gTempPos.vy - hh;
            p->x3 = p->x1 = gTempPos.vx + hw;
            p->y2 = p->y3 = gTempPos.vy + hh;
            tex = TEX_AT(gTexInfo + 2, (u16)anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(gBodyOt + 2, p++);
        }
    } else {
        z = (s32 *)gJoints;
        i = 12;
        do {
            z[0] = 0;
            z[1] = 0;
            z[2] = 0;
            z[3] = 0;
            z += 4;
        } while (i--);
        data = (AnimData *)gAnims[(u16)anim->id].p;
        t = (u32)anim->time % data->period;
        frame = t / data->frameTime;
        next = (frame + 1) % data->count;
        gGteP = ((t % data->frameTime) * data->scale) >> 12;
        pose = data->frames[frame].v;
        if ((u16)anim->blendState == 1) {
            anim->blendState = 2;
            anim->nextFrame = next;
            anim->blend = 0;
        }
        if ((u16)anim->blendState == 2) {
            prev = (AnimData *)gAnims[(u16)anim->prevId].p;
            t = (u32)anim->prevTime % prev->period;
            frame = t / prev->frameTime;
            next = (frame + 1) % prev->count;
            gGteP = ((t % prev->frameTime) * prev->scale) >> 12;
            z = (s32 *)gBlendJoints;
            i = 12;
            do {
                *z++ = 0;
                *z++ = 0;
                *z++ = 0;
                *z++ = 0;
            } while (i--);
            gteMIMefunc(gBlendJoints, prev->frames[frame].v, 0x1A, 0x1000 - gGteP);
            gteMIMefunc(gBlendJoints, prev->frames[next].v, 0x1A, gGteP);
            data = (AnimData *)gAnims[(u16)anim->id].p;
            t = (u32)anim->time % data->period;
            next = t / data->frameTime;
            gGteP = anim->blend;
            pose = gBlendJoints;
        }
        gteMIMefunc((SVECTOR *)gJoints, pose, 0x1A, 0x1000 - gGteP);
        gteMIMefunc((SVECTOR *)gJoints, data->frames[next].v, 0x1A, gGteP);
        relyaw = -rot->vy - gCameraRotY;
        wy = (relyaw + 0x400) & 0x7FF;
        i = ((-relyaw - data->frames[frame].heading + 0x100) >> 9) & 7;
        headTex = gHeadFrames[i] * 40;
        mirror = gHeadMirror[i];
        dist = a.vz;
        page = gDrawStep + 1;
        if (gDrawSteps[page].dispBuffer == -1) {
            page = 0;
        }
        scale = ((dist >> 1) + 0x1000000) / dist;
        scale = (scale * gProjDist + 0x80) >> 8;
        center.vx = gScreenWidth >> 1;
        center.vy = (gScreenHeight >> 1) + gScreenOffsetY;
        shift = 16;
        if (dist > 0xBE8) {
            bone = (Bone *)gBones2;
            if (anim->body != 4) {
                bone = (Bone *)gBones3;
            }
        } else {
            bone = gBodyBones[anim->body];
        }
        gOtz = 3;
        if (gOptions->secretLevel != 0) {
            bone = (Bone *)gBones1;
        }
        for (; bone->v[0] != (SVECTOR *)-1; bone++) {
            switch (bone->type) {
            case 2: {
                RotTrans(&((SVECTOR *)gJoints)[4], &c, &gGteFlag);
                RotTrans(&((SVECTOR *)gJoints)[8], &a, &gGteFlag);
                dx2 = c.vx - a.vx;
                dy2 = c.vy - a.vy;
                RotTrans((SVECTOR *)gJoints, &a, &gGteFlag);
                RotTrans(&((SVECTOR *)gJoints)[1], &b, &gGteFlag);
                lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, 0x1130, &gTempPos.vx);
                q = p++;
                RotTrans(&gTempPos, &b, &gGteFlag);
                a.vx = (scale * b.vx >> shift) + center.vx;
                a.vy = (scale * b.vy >> shift) + center.vy;
                lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, 0x658, &gTempPos.vx);
                RotTrans(&gTempPos, &b, &gGteFlag);
                b.vx = (scale * b.vx >> shift) + center.vx;
                b.vy = (scale * b.vy >> shift) + center.vy;
                lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, 0, &gTempPos.vx);
                RotTrans(&gTempPos, &c, &gGteFlag);
                dx = b.vx - a.vx;
                dy = b.vy - a.vy;
                c.vx = (scale * c.vx >> shift) + center.vx;
                c.vy = (scale * c.vy >> shift) + center.vy;
                len = SquareRoot0(dx * dx + dy * dy);
                if (len == 0) {
                    break;
                }
                w = (scale * 30 + 0x8000) >> shift;
                if (w < 3) {
                    w = 3;
                }
                ex = dx * w / len;
                ey = dy * w / len;
                w2 = SquareRoot0(dx2 * dx2 + dy2 * dy2);
                if (w2 < 30) {
                    w2 = 30;
                }
                if (w2 > 60) {
                    w2 = 60;
                }
                w = (w2 * scale + 0x8000) >> shift;
                if (w < 3) {
                    w = 3;
                }
                fx = dx * w / len;
                fy = dy * w / len;
                q->x0 = a.vx - fy;
                q->y0 = fx + a.vy;
                q->x1 = a.vx + fy;
                q->y1 = a.vy - fx;
                p->x0 = (q->x2 = b.vx - ey);
                p->y0 = (q->y2 = b.vy + ex);
                p->x1 = (q->x3 = b.vx + ey);
                p->y1 = (q->y3 = b.vy - ex);
                fy = (fy * 0xE74) >> 12;
                p->x2 = c.vx - fy;
                fx = (fx * 0xE74) >> 12;
                p->y2 = fx + c.vy;
                p->x3 = c.vx + fy;
                p->y3 = c.vy - fx;
                tex = TEX_AT(gTexInfo, (u16)anim->shirtTex);
                *(u32 *)&q->u0 = *(u32 *)&tex->u0;
                *(u32 *)&q->u1 = *(u32 *)&tex->u1;
                *(u16 *)&q->u2 = *(u16 *)&tex->u2;
                *(u16 *)&q->u3 = *(u16 *)&tex->u3;
                tex = TEX_AT(gTexInfo + 2, (u16)anim->legsTex);
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                *(u32 *)&q->r0 = *(u32 *)col;
                SetPolyFT4(q);
                *(u32 *)&p->r0 = *(u32 *)col;
                SetPolyFT4(p);
                AddPrim(gBodyOt + 2, p++);
                relyaw = (relyaw + 0x800) & 0xFFF;
                if (relyaw > 0x1A8 && relyaw < 0xE58) {
                    if (anim->overlayTex != 0) {
                        lo = relyaw - 0x258;
                        if (lo < 0x400) {
                            lo = 0x400;
                        }
                        t0 = (((gSinTable[-lo & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                        lo = relyaw + 0x258;
                        if (lo > 0xC00) {
                            lo = 0xC00;
                        }
                        t1 = (((gSinTable[-lo & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                        p->x0 = lerp12(q->x0, q->x1, t0);
                        p->y0 = lerp12(q->y0, q->y1, t0);
                        p->x1 = lerp12(q->x0, q->x1, t1);
                        p->y1 = lerp12(q->y0, q->y1, t1);
                        p->x2 = lerp12(q->x2, q->x3, t0);
                        p->y2 = lerp12(q->y2, q->y3, t0);
                        p->x3 = lerp12(q->x2, q->x3, t1);
                        p->y3 = lerp12(q->y2, q->y3, t1);
                        tex = TEX_AT(gTexInfo, anim->overlayTex);
                        *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                        *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                        *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                        *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                        *(u32 *)&p->r0 = *(u32 *)col;
                        SetPolyFT4(p);
                        AddPrim(gBodyOt + 2, p++);
                    }
                }
                AddPrim(gBodyOt + 2, q);
                break;
            }
            case 5: {
                RotTrans(bone->v[0], &a, &gGteFlag);
                RotTrans(bone->v[1], &b, &gGteFlag);
                dx = b.vx - a.vx;
                dy = b.vy - a.vy;
                len = SquareRoot0(dx * dx + dy * dy);
                if (len == 0) {
                    break;
                }
                w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
                if (w < 3) {
                    w = 3;
                }
                ax = (scale * a.vx >> shift) + center.vx;
                ay = (scale * a.vy >> shift) + center.vy;
                bx = (scale * b.vx >> shift) + center.vx;
                by = (scale * b.vy >> shift) + center.vy;
                ex = dx * w / len;
                ey = dy * w / len;
                p->y0 = ay + ex;
                p->y1 = ay - ex;
                p->y3 = by - ex;
                p->y2 = by + ex;
                p->x0 = ax - ey;
                p->x1 = ax + ey;
                p->x3 = bx + ey;
                p->x2 = bx - ey;
                tex = TEX_AT(TEX_AT(gTexInfo, bone->tex), (u16)anim->legsTex);
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                *(u32 *)&p->r0 = *(u32 *)col;
                SetPolyFT4(p);
                AddPrim(gBodyOt + gOtz, p++);
                break;
            }
            case 6: {
                RotTrans(bone->v[0], &a, &gGteFlag);
                RotTrans(bone->v[1], &b, &gGteFlag);
                dx = b.vx - a.vx;
                dy = b.vy - a.vy;
                len = SquareRoot0(dx * dx + dy * dy);
                if (len == 0) {
                    gOtz = 3;
                    break;
                }
                w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
                if (w < 3) {
                    w = 3;
                }
                ax = (scale * a.vx >> shift) + center.vx;
                ay = (scale * a.vy >> shift) + center.vy;
                bx = (scale * b.vx >> shift) + center.vx;
                by = (scale * b.vy >> shift) + center.vy;
                ex = dx * w / len;
                ey = dy * w / len;
                p->y0 = ay + ex;
                p->y1 = ay - ex;
                k = (ex * 0x1CB) >> 9;
                p->y3 = by - k;
                p->y2 = by + k;
                p->x0 = ax - ey;
                p->x1 = ax + ey;
                m = (ey * 0x1CB) >> 9;
                p->x3 = bx + m;
                p->x2 = bx - m;
                tex = TEX_AT(TEX_AT(gTexInfo, bone->tex), (u16)anim->legsTex);
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                *(u32 *)&p->r0 = *(u32 *)col;
                SetPolyFT4(p);
                if ((u32)gOtz < headZ) {
                    gOtz = 3;
                } else {
                    gOtz = 4;
                }
                AddPrim(gBodyOt + gOtz, p++);
                break;
            }
            case 0: {
                RotTrans(bone->v[0], &e, &gGteFlag);
                RotTrans(bone->v[1], &f, &gGteFlag);
                dx = f.vx - e.vx;
                dy = f.vy - e.vy;
                len = SquareRoot0(dx * dx + dy * dy);
                if (len == 0) {
                    break;
                }
                w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
                if (w < 2) {
                    w = 2;
                }
                ax = (scale * e.vx >> shift) + center.vx;
                ay = (scale * e.vy >> shift) + center.vy;
                bx = (scale * f.vx >> shift) + center.vx;
                by = (scale * f.vy >> shift) + center.vy;
                ex = dx * w / len;
                ey = dy * w / len;
                ox0 = ey - ex;
                p->x0 = ax + ox0;
                p->y0 = (ay - ex) - ey;
                ox1 = -ey - ex;
                p->x1 = ax + ox1;
                p->y1 = (ay + ex) - ey;
                ox2 = ey + ex;
                p->x2 = bx + ox2;
                p->y2 = ey + (by - ex);
                ox3 = -ey + ex;
                p->x3 = bx + ox3;
                p->y3 = ey + (by + ex);
                tex = TEX_AT(TEX_AT(gTexInfo, bone->tex), (u16)anim->shirtTex);
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                *(u32 *)&p->r0 = *(u32 *)col;
                SetPolyFT4(p);
                if (e.vz < f.vz) {
                    gOtz = f.vz;
                } else {
                    gOtz = e.vz;
                }
                if ((u32)gOtz < headZ2) {
                    gOtz = 0;
                } else {
                    gOtz = 5;
                }
                AddPrim(gBodyOt + gOtz, p++);
                break;
            }
            case 3: {
                RotTrans(bone->v[0], &a, &gGteFlag);
                RotTrans(bone->v[1], &b, &gGteFlag);
                dx = b.vx - a.vx;
                dy = b.vy - a.vy;
                len = SquareRoot0(dx * dx + dy * dy);
                if (len == 0) {
                    break;
                }
                w = (bone->width * scale + 0x8000) >> shift;
                if (w < 2) {
                    w = 2;
                }
                ax = (scale * a.vx >> shift) + center.vx;
                ay = (scale * a.vy >> shift) + center.vy;
                bx = (scale * b.vx >> shift) + center.vx;
                by = (scale * b.vy >> shift) + center.vy;
                ex = dx * w / len;
                ey = dy * w / len;
                k = (ex * 3) >> 2;
                bx += k;
                p->x0 = (ax - ey) - ex;
                p->y0 = (ay + ex) - ey;
                p->x1 = ey + (ax - ex);
                p->y1 = (ay - ey) - ex;
                m = (ey * 3) >> 2;
                p->x3 = m + bx;
                by += m;
                p->y3 = by - k;
                p->x2 = bx - m;
                p->y2 = k + by;
                tex = TEX_AT(gTexInfo, (u16)anim->shoesTex);
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                *(u32 *)&p->r0 = *(u32 *)col;
                SetPolyFT4(p);
                AddPrim(gBodyOt + gOtz, p++);
                break;
            }
            case 1: {
                RotTrans(bone->v[0], &a, &gGteFlag);
                RotTrans(bone->v[1], &b, &gGteFlag);
                a.vz = a.vy;
                b.vz = b.vy;
                h = (angleXZ32(&a, &b) & 0xFFF) + 0x200;
                lerpVec3(&((SVECTOR *)gJoints)[14].vx, &((SVECTOR *)gJoints)[20].vx, 0x800, &gTempPos.vx);
                RotTrans(&gTempPos, &b, &gGteFlag);
                headZ = b.vz;
                lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, 0x1068, &gTempPos.vx);
                RotTrans(&gTempPos, &b, &gGteFlag);
                headZ2 = b.vz + 0x20;
                bx = (scale * b.vx >> shift) + center.vx;
                by = (scale * b.vy >> shift) + center.vy;
                w = (bone->width * scale + 0x8000) >> shift;
                if (w < 2) {
                    w = 2;
                }
                {
                    s16 s = gSinTable[h & 0xFFF];
                    s16 cc = gSinTable[(h + 0x400) & 0xFFF];
                    s16 r = (scale * 0x2D) >> shift;
    
                    bx -= ((s - cc) * r) >> 13;
                    by += ((s + cc) * r) >> 13;
                    k = (s * r) >> 12;
                    p->x1 = bx - k;
                    p->x2 = bx + k;
                    p->y3 = by - k;
                    p->y0 = by + k;
                    m = (cc * r) >> 12;
                    p->y1 = by + m;
                    p->y2 = by - m;
                    p->x3 = bx - m;
                    p->x0 = bx + m;
                }
                if (gOptions->secretLevel != 0) {
                    tex = &gTexInfo[468];
                    *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                    *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                    *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                    *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                } else if (gOptions->altSprites != 0) {
                    tex = &gTexInfo[626];
                    *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                    *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                    *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                    *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                } else {
                    tex = TEX_AT(TEX_AT(gTexInfo, headTex), (u16)anim->headTex);
                    *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                    *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                    *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                    *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                }
                *(u32 *)&p->r0 = *(u32 *)col;
                SetPolyFT4(p);
                if (mirror != 0) {
                    p->u0 ^= 0x1F;
                    p->u1 ^= 0x1F;
                    p->u2 ^= 0x1F;
                    p->u3 ^= 0x1F;
                }
                AddPrim(gBodyOt + 1, p++);
                break;
            }
            case 7: {
                RotTrans(bone->v[0], &a, &gGteFlag);
                RotTrans(bone->v[1], &b, &gGteFlag);
                dx = b.vx - a.vx;
                dy = b.vy - a.vy;
                len = SquareRoot0(dx * dx + dy * dy);
                if (len == 0) {
                    gOtz = 0;
                    break;
                }
                w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
                if (w < 2) {
                    w = 2;
                }
                ax = (scale * a.vx >> shift) + center.vx;
                ay = (scale * a.vy >> shift) + center.vy;
                bx = (scale * b.vx >> shift) + center.vx;
                by = (scale * b.vy >> shift) + center.vy;
                ex = dx * w / len;
                ey = dy * w / len;
                ox2 = ey + ex;
                p->x2 = bx + ox2;
                p->y2 = ey + (by - ex);
                ox3 = ex - ey;
                p->x3 = bx + ox3;
                p->y3 = ey + (by + ex);
                k = (ex * 0x271) >> 9;
                m = (ey * 0x271) >> 9;
                ox0 = m - k;
                p->x0 = ax + ox0;
                p->y0 = (ay - k) - m;
                ox1 = -m - k;
                p->x1 = ax + ox1;
                p->y1 = (ay + k) - m;
                if (p->y0 < p->y1) {
                    ys[n++] = p->y0;
                } else {
                    ys[n++] = p->y1;
                }
                tex = TEX_AT(TEX_AT(gTexInfo, bone->tex), (u16)anim->shirtTex);
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                *(u32 *)&p->r0 = *(u32 *)col;
                SetPolyFT4(p);
                gOtz = (s16)averageDepth(a.vz, b.vz);
                if ((u32)gOtz < headZ2) {
                    gOtz = 0;
                } else {
                    gOtz = 5;
                }
                AddPrim(gBodyOt + gOtz, p++);
                break;
            }
            case 10: {
                RotTrans(bone->v[0], &a, &gGteFlag);
                RotTrans(bone->v[1], &b, &gGteFlag);
                dx = b.vx - a.vx;
                dy = b.vy - a.vy;
                len = SquareRoot0(dx * dx + dy * dy);
                if (len == 0) {
                    gOtz = 4;
                    break;
                }
                w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
                if (w < 3) {
                    w = 3;
                }
                ax = (scale * a.vx >> shift) + center.vx;
                ay = (scale * a.vy >> shift) + center.vy;
                bx = (scale * b.vx >> shift) + center.vx;
                by = (scale * b.vy >> shift) + center.vy;
                ex = dx * w / len;
                ey = dy * w / len;
                p->y0 = ay + ex;
                p->y1 = ay - ex;
                k = (ex * 0x2AF80) >> 18;
                p->y3 = by - k;
                p->y2 = by + k;
                p->x0 = ax - ey;
                p->x1 = ax + ey;
                m = (ey * 0x2AF8) >> 12;
                p->x3 = bx + m;
                p->x2 = bx - m;
                tex = TEX_AT(TEX_AT(gTexInfo, bone->tex), (u16)anim->legsTex);
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                *(u32 *)&p->r0 = *(u32 *)col;
                SetPolyFT4(p);
                if ((u32)gOtz < headZ) {
                    gOtz = 3;
                } else {
                    gOtz = 4;
                }
                AddPrim(gBodyOt + gOtz, p++);
                break;
            }
            case 13: {
                RotTrans(bone->v[0], &a, &gGteFlag);
                RotTrans(bone->v[1], &b, &gGteFlag);
                dx = b.vx - a.vx;
                dy = b.vy - a.vy;
                len = SquareRoot0(dx * dx + dy * dy);
                if (len == 0) {
                    break;
                }
                w = (scale * 48 + 0x80) >> shift;
                if (w < 2) {
                    w = 2;
                }
                ax = (scale * a.vx >> shift) + center.vx;
                ay = (scale * a.vy >> shift) + center.vy;
                bx = (scale * b.vx >> shift) + center.vx;
                by = (scale * b.vy >> shift) + center.vy;
                ex = dx * w / len;
                ey = dy * w / len;
                p->y0 = ay + ex;
                p->y1 = ay - ex;
                p->y3 = by - ex;
                p->y2 = by + ex;
                p->x0 = ax - ey;
                p->x1 = ax + ey;
                p->x3 = bx + ey;
                p->x2 = bx - ey;
                tex = TEX_AT(gTexInfo, (u16)anim->shirtTex);
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                *(u32 *)&p->r0 = *(u32 *)col;
                SetPolyFT4(p);
                AddPrim(gBodyOt + 2, p++);
                break;
            }
            case 14: {
                RotTrans(bone->v[0], &a, &gGteFlag);
                RotTrans(bone->v[1], &b, &gGteFlag);
                dx = b.vx - a.vx;
                dy = b.vy - a.vy;
                len = SquareRoot0(dx * dx + dy * dy);
                if (len == 0) {
                    break;
                }
                w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x80) >> shift;
                if (w < 3) {
                    w = 3;
                }
                ax = (scale * a.vx >> shift) + center.vx;
                ay = (scale * a.vy >> shift) + center.vy;
                bx = (scale * b.vx >> shift) + center.vx;
                by = (scale * b.vy >> shift) + center.vy;
                ex = dx * w / len;
                ey = dy * w / len;
                p->y0 = ay + ex;
                p->y1 = ay - ex;
                p->y3 = by - ex;
                p->y2 = by + ex;
                p->x0 = ax - ey;
                p->x1 = ax + ey;
                p->x3 = bx + ey;
                p->x2 = bx - ey;
                tex = TEX_AT(gTexInfo + 2, (u16)anim->legsTex);
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                *(u32 *)&p->r0 = *(u32 *)col;
                SetPolyFT4(p);
                gOtz = 3;
                AddPrim(gBodyOt + gOtz, p++);
                break;
            }
            case 15: {
                u32 uv;
                RotTrans(bone->v[0], &a, &gGteFlag);
                RotTrans(bone->v[1], &b, &gGteFlag);
                dx = b.vx - a.vx;
                dy = b.vy - a.vy;
                len = SquareRoot0(dx * dx + dy * dy);
                if (len == 0) {
                    break;
                }
                w = (bone->width * scale + 0x8000) >> shift;
                if (w < 2) {
                    w = 2;
                }
                ax = (scale * a.vx >> shift) + center.vx;
                ay = (scale * a.vy >> shift) + center.vy;
                bx = (scale * b.vx >> shift) + center.vx;
                by = (scale * b.vy >> shift) + center.vy;
                ex = dx * w / len;
                ey = dy * w / len;
                gTempPos.vx = ex;
                gTempPos.vy = ey;
                p->x0 = (ax - ey) - ex;
                uv = *(u32 *)&gTexInfo[533].u0;
                p->y0 = (ay + ex) - ey;
                p->x1 = ey + (ax - ex);
                p->y1 = (ay - ey) - ex;
                p->x3 = ey + (bx + ex);
                p->y3 = (by + ey) - ex;
                p->x2 = (bx + ex) - ey;
                p->y2 = ex + (by + ey);
                *(u32 *)&p->u0 = uv;
                *(u32 *)&p->u1 = *(u32 *)&gTexInfo[533].u1;
                *(u16 *)&p->u2 = *(u16 *)&gTexInfo[533].u2;
                *(u16 *)&p->u3 = *(u16 *)&gTexInfo[533].u3;
                SetPolyFT4(p);
                SetShadeTex(p, 1);
                AddPrim(gBodyOt + 3, p++);
                t0 = randRange(0x1000) + 0x23E8;
                gTempPos2.vz = t0;
                k = (ex * t0) >> 12;
                gTempPos2.vx = k;
                m = (ey * t0) >> 12;
                gTempPos2.vy = m;
                p->x0 = (ax - m) - k;
                p->y0 = (ay + k) - m;
                p->x1 = m + (ax - k);
                p->y1 = (ay - m) - k;
                p->x3 = m + (bx + k);
                p->y3 = (by + m) - k;
                p->x2 = (bx + k) - m;
                p->y2 = k + (by + m);
                tex = &gTexInfo[gPigeonTexs[randRange(5)]];
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                lo = randRange(0x30) + 0x30;
                p->r0 = lo;
                p->g0 = lo;
                p->b0 = lo;
                SetPolyFT4(p);
                SetSemiTrans(p, 1);
                AddPrim(gBodyOt + 2, p++);
                break;
            }
            case 16: {
                RotTrans(bone->v[0], &a, &gGteFlag);
                RotTrans(bone->v[1], &b, &gGteFlag);
                dx = b.vx - a.vx;
                dy = b.vy - a.vy;
                len = SquareRoot0(dx * dx + dy * dy);
                if (len == 0) {
                    break;
                }
                w = (bone->width * scale + 0x8000) >> shift;
                if (w < 2) {
                    w = 2;
                }
                ax = (scale * a.vx >> shift) + center.vx;
                ay = (scale * a.vy >> shift) + center.vy;
                bx = (scale * b.vx >> shift) + center.vx;
                by = (scale * b.vy >> shift) + center.vy;
                ex = dx * w / len;
                ey = dy * w / len;
                k = (ex * 3) >> 2;
                bx += k;
                p->x0 = (ax - ey) - ex;
                p->y0 = (ay + ex) - ey;
                p->x1 = ey + (ax - ex);
                p->y1 = (ay - ey) - ex;
                m = (ey * 3) >> 2;
                p->x3 = m + bx;
                by += m;
                p->y3 = by - k;
                p->x2 = bx - m;
                p->y2 = k + by;
                tex = &gTexInfo[bone->unk18];
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                *(u32 *)&p->r0 = *(u32 *)col;
                SetPolyFT4(p);
                AddPrim(gBodyOt + 2, p++);
                break;
            }
            case 17: {
                u32 uv;
                s32 size;
                s32 half;

                RotTrans(bone->v[0], &a, &gGteFlag);
                ax = (scale * a.vx >> shift) + center.vx;
                ay = (scale * a.vy >> shift) + center.vy;
                if (a.vz < 0x80) {
                    break;
                }
                size = 0x1A00 / a.vz;
                uv = *(u32 *)&gTexInfo[533].u0;
                gTempPos.vy = gTempPos.vx = size;
                p->x0 = (ax - size) - size;
                p->y0 = (ay + size) - size;
                p->x1 = size + (ax - size);
                p->y1 = (ay - size) - size;
                p->x3 = size + (ax + size);
                p->y3 = (ay + size) - size;
                p->x2 = (ax + size) - size;
                p->y2 = size + (ay + size);
                *(u32 *)&p->u0 = uv;
                *(u32 *)&p->u1 = *(u32 *)&gTexInfo[533].u1;
                *(u16 *)&p->u2 = *(u16 *)&gTexInfo[533].u2;
                *(u16 *)&p->u3 = *(u16 *)&gTexInfo[533].u3;
                SetPolyFT4(p);
                SetShadeTex(p, 1);
                AddPrim(gBodyOt + 5, p++);
                t0 = randRange(0x1000) + 0x23E8;
                gTempPos2.vz = t0;
                half = (size * t0) >> 12;
                gTempPos2.vy = gTempPos2.vx = half;
                p->x0 = (ax - half) - half;
                p->y0 = (ay + half) - half;
                p->x1 = half + (ax - half);
                p->y1 = (ay - half) - half;
                p->x3 = half + (ax + half);
                p->y3 = (ay + half) - half;
                p->x2 = (ax + half) - half;
                p->y2 = half + (ay + half);
                tex = &gTexInfo[gPigeonTexs[randRange(5)]];
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                SetPolyFT4(p);
                SetSemiTrans(p, 1);
                lo = randRange(0x30) + 0x30;
                p->r0 = lo;
                p->g0 = lo;
                p->b0 = lo;
                AddPrim(gBodyOt + 0, p++);
                break;
            }
            }
        }
    }
    gNextPrim = p;
    return ret;
}
#endif

BoneDef gBones1[] = {
    {0, 1, 0, 60, 0, 0, 0, 0, 0, 471, 1},
    {14, 15, 0, 40, 0, -5, 1, 0, 3, 2, 6},
    {16, 17, 0, 30, 0, -5, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 40, 0, -7, 1, 0, 3, 2, 6},
    {22, 23, 0, 30, 0, -5, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {6, 7, 0, 22, 16, 0, 1, 0, 0, 4, 0},
    {4, 5, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {10, 11, 0, 22, 16, 0, 2, 0, 0, 4, 0},
    {8, 9, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 35, 0, -24, 0, 0, 1, 1, 2},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones2[] = {
    {12, 0, 0, 60, 0, 0, 0, 0, 0, 4, 17},
    {14, 15, 0, 55, 0, -5, 1, 0, 3, 2, 15},
    {16, 17, 0, 55, 0, -5, 0, 0, 3, 2, 15},
    {20, 21, 0, 55, 0, -5, 1, 0, 3, 2, 15},
    {22, 23, 0, 55, 0, -5, 0, 0, 3, 2, 15},
    {18, 19, 0, 30, 12, 12, 0, 0, 3, 2, 15},
    {24, 25, 9, 30, 12, 12, 0, 0, 2, 3, 15},
    {10, 11, 0, 30, 16, 0, 1, 0, 0, 4, 15},
    {8, 9, 0, 40, 16, 0, 3, 0, 0, 4, 15},
    {6, 7, 0, 30, 16, 0, 2, 0, 0, 4, 15},
    {4, 5, 0, 40, 16, 0, 3, 0, 0, 4, 15},
    {12, 13, 0, 35, 0, -24, 0, 0, 1, 1, 15},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones4[] = {
    {0, 1, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {14, 15, 0, 40, 0, -5, 1, 0, 3, 2, 10},
    {16, 17, 0, 40, 0, -5, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 40, 0, -7, 1, 0, 3, 2, 10},
    {22, 23, 0, 35, 0, -2, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {6, 7, 0, 22, 16, 0, 1, 0, 0, 4, 0},
    {4, 5, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {10, 11, 0, 22, 16, 0, 2, 0, 0, 4, 0},
    {8, 9, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 35, 0, -24, 0, 0, 1, 1, 2},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones5[] = {
    {0, 1, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {14, 15, 0, 40, 0, -5, 1, 0, 3, 2, 6},
    {16, 17, 0, 30, 0, -5, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 40, 0, -7, 1, 0, 3, 2, 6},
    {22, 23, 0, 30, 0, -5, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {6, 7, 0, 22, 16, 0, 1, 0, 0, 4, 0},
    {4, 5, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {10, 11, 0, 22, 16, 0, 2, 0, 0, 4, 0},
    {8, 9, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 35, 0, -24, 0, 0, 1, 1, 2},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones6[] = {
    {0, 1, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {6, 7, 0, 22, 16, 0, 1, 0, 0, 4, 0},
    {4, 5, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {10, 11, 0, 22, 16, 0, 2, 0, 0, 4, 0},
    {8, 9, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 35, 0, -24, 0, 0, 1, 1, 2},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones7[] = {
    {20, 23, 0, 40, 0, -7, 1, 0, 3, 2, 14},
    {12, 13, 0, 35, 0, -24, 0, 0, 1, 1, 13},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones3[] = {
    {0, 1, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {14, 17, 0, 30, 0, -10, 1, 0, 3, 2, 14},
    {20, 23, 0, 30, 0, -5, 1, 0, 3, 2, 14},
    {4, 7, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {8, 11, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 35, 0, -24, 0, 0, 1, 1, 13},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

/* never read */
SVECTOR gUnusedShadowVerts[] = {
    {-100, 0, 100},
    {100, 0, 100},
    {-100, 0, -100},
    {100, 0, -100},
};

Bone *gBodyBones[] = {gBones5, gBones5, gBones4, gBones5, gBones2, gBones6};
