#include "common.h"
#include "psyq/libgte.h"
#include "dh2/anim.h"
#include "dh2/dh2.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/system.h"
#include "dh2/gfx/anim.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/transform.h"
#include "dh2/level/level_setup.h"

extern u8 gJointMem[];

INCLUDE_RODATA("asm/dh2/nonmatchings/gfx/anim", D_80088100);

// NON_MATCHING: registers only: the original keeps prev (anim + offset after the join in loop 3) in a0, ours in v0; same as DH1 orientAnim, 4 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/gfx/anim", orientAnim);
#else
typedef struct {
    SVECTOR v[27];
} AnimFrameJoints;

typedef struct {
    s32 unk0;
    s32 count;
    u8 pad8[0x10];
    AnimFrameJoints frames[1];
} AnimFrames;

extern AnimKind gAnimKinds[];
extern SVECTOR gTempPos2;

void orientAnim(s16 id) {
    AnimFrames *anim = (AnimFrames *)gAnims[id].p;
    AnimFrameJoints *f;
    AnimFrameJoints *prev;
    s32 dz;
    s32 dx;
    s16 acc;
    s16 n;
    s16 j;
    s32 d;

    dx = 0;
    dz = 0;
    acc = 0;
    if (gAnimKinds[id].turned == 0) {
        n = anim->count;
        while (n--) {
            f = &anim->frames[n];
            dx += f->v[20].vx - f->v[14].vx;
            dz += f->v[20].vz - f->v[14].vz;
        }
        gTempPos2.vx = dx / anim->count;
        gTempPos2.vz = dz / anim->count;
        gTempPos3.vx = 0;
        gTempPos3.vz = 0;
    } else {
        gTempPos2.vx = anim->frames[0].v[20].vx - anim->frames[0].v[14].vx;
        gTempPos2.vz = anim->frames[0].v[20].vz - anim->frames[0].v[14].vz;
        gTempPos3.vx = 0;
        gTempPos3.vz = 0;
    }
    gTempPos.vy = 0x400 - angleXZ((Point3 *)&gTempPos2, (Point3 *)&gTempPos3);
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
        anim->frames[n].v[26].vy = angleXZ((Point3 *)&f->v[4], (Point3 *)&f->v[8]) + 0x400;
    }
    for (n = 0; n < anim->count; n++) {
        f = &anim->frames[n];
        if (n != 0) {
            prev = &anim->frames[n - 1];
        } else {
            prev = &anim->frames[anim->count - 1];
        }
        d = prev->v[19].vz - f->v[19].vz;
        dx = prev->v[25].vz - f->v[25].vz;
        if (dx < d) {
            d = dx;
        }
        acc += d;
        anim->frames[n].v[26].vz = acc;
    }
}
#endif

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

void initBones(BoneDef *f) {
    s16 i = 0;

    while (f[i].v0 != -1) {
        f[i].v0 = f[i].v0 * 8 + (s32)gJoints;
        f[i].v1 = f[i].v1 * 8 + (s32)gJoints;
        f[i].v2 = f[i].v2 * 8 + (s32)gJoints;
        f[i].texA = f[i].texA * 60;
        f[i].texB = f[i].texB * 60;
        f[i].ofsX = f[i].ofsX * 375 >> 8;
        f[i].ofsY = f[i].ofsY * 375 >> 8;
        f[i].ofsZ = f[i].ofsZ * 375 >> 8;
        f[i].texC = f[i].texC;
        f[i].texD = f[i].texD;
        f[i].texE = f[i].texE;
        i++;
    }
}

extern BoneDef gBones1[];
extern BoneDef gBones2[];
extern BoneDef gBones5[];
extern BoneDef gBones3[];
extern BoneDef gBones4[];
extern BoneDef gBones7[];
extern BoneDef gBones6[];
extern BoneDef gShadowBones[];
extern BoneDef gBones8[];

void initAnimsTask(void);

void initAnims(void) {
    s32 base;
    s32 n;
    Entry16 *e;

    if (gJointsReady == 0) {
        gJointsReady = -1;
        gJoints = (Joints *)align4((s32)gJointMem);
        initBones(gBones1);
        initBones(gBones2);
        initBones(gBones5);
        initBones(gBones3);
        initBones(gBones4);
        initBones(gBones7);
        initBones(gBones6);
        initBones(gShadowBones);
        initBones(gBones8);
        n = gAnimFile[0];
        gAnims = (Entry16 *)&gAnimFile[1];
        base = (s32)gAnimFile;
        while (n--) {
            e = gAnims++;
            e->p = (int *)(base + (s32)e->p);
        }
        gAnims = (Entry16 *)&gAnimFile[1];
        gCopyPos = 0;
        gCopyDest = (s32 *)gAnimFile[0];
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = initAnimsTask;
        }
    }
}

void orientAnim(s16 id);
void adjustAnimJoints(s16 id);

typedef struct {
    s16 unk0;
} AnimLoader;

void initAnimsTask(void) {
    s16 i = 9;
    AnimLoader *p = (AnimLoader *)gCurTask->vals;

    do {
        orientAnim(gCopyPos);
        adjustAnimJoints(gCopyPos);
        if (++gCopyPos == (s32)gCopyDest) {
            p->unk0 = 0;
            startFileLoad(gLevelPack, gLoadedLevel + 0x2D);
            gLoadDoneFunc = unpackLevelTask;
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = loadFileTask;
            }
            return;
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
    dst->overlayTex = src->overlayTex;
    dst->limbWidth = src->limbWidth;
    dst->altSkin = src->altSkin;
}

extern Look gLooks[];
extern s16 gHeadTexs[];
extern s16 gNextLook;

void setAnimLook(void *anim, s16 arg) {
    CharAnim *p = anim;
    s16 i;
    int v;
    int j;

    if (gSaveData->gore < 0x400) {
        i = arg % 21;
    } else {
        i = arg % 24;
    }
    p->bodyType = gLooks[i].bodyType;
    if (gLooks[i].headTex != 0) {
        p->headTex = gLooks[i].headTex * 60;
    } else {
        j = (gNextLook + 1) % 6;
        v = gHeadTexs[j];
        gNextLook = j;
        p->headTex = v * 60;
    }
    p->shirtTex = gLooks[i].shirtTex * 60;
    p->legsTex = gLooks[i].legsTex * 60;
    p->shoesTex = gLooks[i].shoesTex * 60;
    p->overlayTex = gLooks[i].overlayTex * 60;
    p->altSkin = 0;
}

void setLookByIndex(void *anim, s16 arg) {
    CharAnim *p = anim;
    s16 i;
    int v;

    if (gSaveData->gore < 0x400) {
        i = arg % 21;
    } else {
        i = arg % 24;
    }
    p->bodyType = gLooks[i].bodyType;
    if (gLooks[i].headTex == 0) {
        p->headTex = gHeadTexs[i % 6] * 60;
    } else {
        p->headTex = gLooks[i].headTex * 60;
    }
    p->shirtTex = gLooks[i].shirtTex * 60;
    p->legsTex = gLooks[i].legsTex * 60;
    p->shoesTex = gLooks[i].shoesTex * 60;
    p->overlayTex = gLooks[i].overlayTex * 60;
    p->altSkin = 0;
}

void setRandomLook(CharAnim *obj) {
    s16 r = randRange(0x12);

    if (gLooks[r].headTex != 0) {
        obj->headTex = gLooks[r].headTex * 60;
    } else {
        gNextLook = (gNextLook + 1) % 6;
        obj->headTex = gHeadTexs[gNextLook] * 60;
    }
    obj->shirtTex = gLooks[(s16)randRange(0x15)].shirtTex * 60;
    r = randRange(0x12);
    obj->bodyType = gLooks[r].bodyType;
    obj->legsTex = gLooks[r].legsTex * 60;
    obj->overlayTex = gLooks[r].overlayTex * 60;
    obj->shoesTex = gLooks[(s16)randRange(0x15)].shoesTex * 60;
    obj->altSkin = 0;
}

void initAnim(CharAnim *obj) {
    obj->flags = 0;
    obj->blendState = 0;
    obj->time = 0;
    obj->prevTime = 0;
    obj->blend = 0;
    obj->blendStep = obj->height = 0x1000;
    obj->prevId = obj->id = 0;
    obj->unk4 = 0;
    obj->limbWidth = 0x40;
    obj->noBlend = 0xFFFF;
    setRandomLook(obj);
}

int randomAnimTime(int i) {
    return (s16)randRange(*gAnims[(s16)i].p);
}

int getAnimEnd(short i) {
    return *gAnims[i].p - 1;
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

void changeAnim(Anim *anim, u16 id, s16 time, s16 arg3, s16 blend) {
    if (anim->id != id) {
        setAnim(anim, id, time, arg3, blend);
    }
}

typedef struct {
    SVECTOR v[27];
} AnimFrame;

typedef struct {
    s32 len;
    s32 count;
    s32 step;
    s32 scale;
    s32 unk10;
    s32 unk14;
    AnimFrame frames[1];
} AnimInfo;

s16 animStepDistance(Anim *anim) {
    AnimInfo *info = (AnimInfo *)gAnims[anim->id].p;
    s16 t;
    s16 frame;
    s16 from;
    s16 to;
    s16 a;
    s16 wrap;

    t = anim->time % info->len;
    frame = t / info->step;
    gGteP = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    a = lerp12(from, to, gGteP);
    t = anim->time + anim->speed * gFrameStep;
    if (t > info->len) {
        wrap = info->frames[info->count - 1].v[26].vz;
        t = t - info->len;
    } else {
        wrap = 0;
    }
    frame = t / info->step;
    gGteP = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    return a - (wrap + lerp12(from, to, gGteP));
}

extern s16 gCurAnimId;

s16 advanceAnim(Anim *a) {
    AnimInfo *info;
    s16 ret = 0;
    u16 spd;
    s32 t;

    if (a->id >= 0x58) {
        gCurAnimId = ((Actor *)gCurTask->vals)->route;
        a->id = 0x55;
        return 0;
    }
    info = (AnimInfo *)gAnims[a->id].p;
    if (a->blendState == 2) {
        a->blend += a->blendStep * gFrameStep;
        if (a->blend >= 0x1000) {
            a->blendState = 0;
            a->blend = 0x1000;
        }
    }
    spd = a->speed;
    t = spd * gFrameStep + a->time;
    if (a->flags & 1) {
        if (spd == 0) {
            ret = -1;
        } else if (t + info->step * 2 >= info->len) {
            a->speed = 0;
            ret = -1;
        }
    }
    if (t >= info->len) {
        ret = -1;
        t -= info->len;
    }
    if (t < 0) {
        t += info->len;
    }
    a->time = t;
    return ret;
}

s32 getOtIndex(s16 a, s16 b) {
    s32 m;

    if (a <= b) {
        m = b - 0x100;
    } else {
        m = a - 0x100;
    }
    return m >> 6;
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

// NON_MATCHING: order of the setup code before the bone loop, and how shift is set
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/gfx/anim", drawCharacter);

INCLUDE_RODATA("asm/dh2/nonmatchings/gfx/anim", jtbl_80088110);
#else
#include "psyq/libgpu.h"
#include "dh2/texture.h"

typedef struct {
    SVECTOR v[26];
    s16 heading;
    u8 padD2[6];
} AnimPose;

typedef struct {
    u32 period;
    u32 count;
    u32 frameTime;
    u32 scale;
    u8 pad10[8];
    AnimPose frames[1];
} AnimData;

#define TEX_AT(base, off) ((TexInfo *)((u8 *)(base) + (off)))
#define WIDE(x) (((x) * 0x19A0) >> 12)

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 unkA;
    u16 uv3;
    u16 unkE;
    u8 pad10[0x14];
    u32 uv1c;
    u8 pad28[0x14];
} TexWords;

extern SVECTOR gZeroVec;
extern u32 *gBodyOt;
extern u8 gHeadFrames[];
extern u8 gHeadMirror[];
extern SVECTOR gBodyShadowVerts[4];
extern Bone *gBodyBones[];
extern SVECTOR gAnimFrameVerts[];
extern SVECTOR gBlendJoints[];
extern VECTOR gHandPos2;
extern VECTOR gHandPos1;
extern VECTOR gElbowPos;
extern MATRIX gModelMatrix;
extern void addTarget(void);

s32 drawCharacter(pos, rot, fade, shadow, anim)
SVECTOR *pos;
SVECTOR *rot;
s16 fade;
u16 shadow;
CharAnim *anim;
{
    VECTOR a;
    VECTOR b;
    VECTOR c;
    u8 col[4];
    VECTOR unused1;
    VECTOR scl = {0x1000, 0x1000, 0x1000};
    s16 ys[20];
    CVECTOR shadowCol = {64, 64, 64};
    DVECTOR center;
    CVECTOR unusedCol = {128, 128, 128};
    VECTOR unused3;
    VECTOR unused4;
    VECTOR unused5;
    s16 ret;
    s16 wy;
    s16 relyaw;
    u32 scale;
    Bone *bone;
    POLY_FT4 *p;
    s16 n;
    u32 headZ2;
    u32 headZ;
    s16 depth;
    s16 sn;
    s16 cs;
    s16 headTex;
    s16 mirror;
    AnimData *data;
    POLY_FT4 *q;
    POLY_FT4 *r;
    s32 *z;
    TexInfo *tex;
    u32 t;
    s16 shift;
    s32 w, w2;
    s32 len;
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

    n = 0;
    if ((u16)anim->noBlend != 0) {
        return 6;
    }
    z = (s32 *)gJoints;
    i = 13;
    do {
        *z++ = 0;
        *z++ = 0;
        *z++ = 0;
        *z++ = 0;
    } while (i--);
    if ((u16)anim->blendState == 1) {
        anim->blendState = 2;
        anim->blend = 0;
    }
    if ((u16)anim->blendState == 2) {
        data = (AnimData *)gAnims[(u16)anim->prevId].p;
        t = (u32)anim->prevTime % data->period;
        frame = (t / data->frameTime) % data->count;
        next = (frame + 1) % (s32)data->count;
        gGteP = ((t % data->frameTime) * data->scale) >> 12;
        z = (s32 *)gBlendJoints;
        i = 13;
        do {
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
        } while (i--);
        z = (s32 *)gAnimFrameVerts;
        i = 13;
        do {
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
        } while (i--);
        gteMIMefunc(gBlendJoints, data->frames[frame].v, 0x1C, 0x1000 - gGteP);
        gteMIMefunc(gBlendJoints, data->frames[next].v, 0x1C, gGteP);
        data = (AnimData *)gAnims[(u16)anim->id].p;
        if ((u32)anim->time >= data->period) {
            t = data->period - 1;
        } else {
            t = (u32)anim->time % data->period;
        }
        next = t / data->frameTime;
        frame = (t / data->frameTime) % data->count;
        gGteP = ((t % data->frameTime) * data->scale) >> 12;
        gteMIMefunc(gAnimFrameVerts, data->frames[frame].v, 0x1C, 0x1000 - gGteP);
        gteMIMefunc(gAnimFrameVerts, data->frames[next].v, 0x1C, gGteP);
        gGteP = anim->blend;
        gteMIMefunc((SVECTOR *)gJoints, gBlendJoints, 0x1C, 0x1000 - gGteP);
        gteMIMefunc((SVECTOR *)gJoints, gAnimFrameVerts, 0x1C, gGteP);
    } else {
        data = (AnimData *)gAnims[(u16)anim->id].p;
        t = (u32)anim->time % data->period;
        frame = (t / data->frameTime) % data->count;
        next = (frame + 1) % (s32)data->count;
        gGteP = ((t % data->frameTime) * data->scale) >> 12;
        gteMIMefunc((SVECTOR *)gJoints, data->frames[frame].v, 0x1C, 0x1000 - gGteP);
        gteMIMefunc((SVECTOR *)gJoints, data->frames[next].v, 0x1C, gGteP);
    }
    gRelPos.vx = pos->vx - gCameraPos.vx;
    gRelPos.vy = pos->vy - gCameraPos.vy;
    gRelPos.vz = pos->vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    gModelRot.vx = rot->vx;
    gModelRot.vz = rot->vz;
    gModelRot.vy = rot->vy + 0x800;
    scl.vy = anim->height;
    rotMatrixYZX(&gModelRot, &gModelMatrix);
    ScaleMatrix(&gModelMatrix, &scl);
    MulMatrix0(&gViewMatrix, &gModelMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    RotTrans(&gZeroVec, &a, &gGteFlag);
    depth = a.vz;
    gOtz = a.vz >> 5;
    RotTransPers(&gZeroVec, (s32 *)&gTempPos, &gGteP, &gGteFlag);
    if (gTempPos.vy < -0x80 || gTempPos.vy > 0x320) {
        addTarget();
        return 2;
    }
    if (gOtz <= 0 || (gGteFlag & 0xFFFFE000)) {
        addTarget();
        return 1;
    }
    if (gOtz > 6000) {
        addTarget();
        return 3;
    }
    gOtz -= 8;
    if (gOtz <= 0) {
        gOtz = 1;
    }
    if (gTempPos.vx < -0x80 || gTempPos.vx > gScreenWidth + 0x80) {
        addTarget();
        return 2;
    }
    if (gTempPos.vx < -0x20 || gTempPos.vx > gScreenWidth + 0x20) {
        ret = 4;
    } else if (gTempPos.vx < 0x20 || gTempPos.vx > gScreenWidth - 0x20) {
        ret = 5;
    } else {
        ret = 6;
    }
    if ((u8 *)gNextPrim - gPrimStart > 0xD1BF) {
        addTarget();
        goto end;
    }
    gNextPrim = (void *)align4((s32)gNextPrim);
    if (fade == -1) {
        gBodyOt = gNextPrim;
        gNextPrim = gBodyOt + 7;
        ClearOTagR(gBodyOt, 6);
        AddPrims(gCurOt, gBodyOt + 5, gBodyOt);
    } else {
        gBodyOt = gNextPrim;
        gNextPrim = gBodyOt + 7;
        ClearOTagR(gBodyOt, 6);
        AddPrims(gCurOt + gOtz, gBodyOt + 5, gBodyOt);
        addTarget();
    }
    p = gNextPrim;
    if (fade == -1) {
        fade = 0xFFF;
    }
    col[0] = fade >> 5;
    col[1] = fade >> 5;
    col[2] = fade >> 5;
    relyaw = -rot->vy - gCameraRotY;
    wy = (relyaw + 0x400) & 0x7FF;
    i = ((0x800 - data->frames[frame].heading - relyaw + 0x80) >> 8) & 0xF;
    headTex = gHeadFrames[i] * 60;
    mirror = gHeadMirror[i];
    scale = (gProjDist << 16) / a.vz;
    center.vx = gScreenWidth >> 1;
    center.vy = gScreenHeight >> 1;
    sn = gSinTable[(rot->vy + 0x400) & 0xFFF];
    cs = gSinTable[(rot->vy + 0x800) & 0xFFF];
    bone = gBodyBones[anim->bodyType];
    shift = 16;
    if (gOptions->altBodies != 0) {
        bone = (Bone *)gBones2;
    }
    if (bone != (Bone *)gBones3 && fade > 8000) {
        bone = (Bone *)gBones1;
    }
    for (; bone->v[0] != (SVECTOR *)-1; bone++) {
        switch ((s16)(bone->type - 1)) {
        case 1:
            q = p;
            RotTrans(&((SVECTOR *)gJoints)[4], &c, &gGteFlag);
            RotTrans(&((SVECTOR *)gJoints)[8], &a, &gGteFlag);
            dx2 = c.vx - a.vx;
            dy2 = c.vy - a.vy;
            RotTrans((SVECTOR *)gJoints, &a, &gGteFlag);
            RotTrans(&((SVECTOR *)gJoints)[1], &b, &gGteFlag);
            lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, 0x1130, &gTempPos.vx);
            p++;
            RotTrans(&gTempPos, &b, &gGteFlag);
            if (b.vz == 0) {
                break;
            }
            a.vx = gProjDist * b.vx / b.vz + center.vx;
            a.vy = gProjDist * b.vy / b.vz + center.vy;
            lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, 0x658, &gTempPos.vx);
            RotTrans(&gTempPos, &b, &gGteFlag);
            if (b.vz == 0) {
                break;
            }
            b.vx = gProjDist * b.vx / b.vz + center.vx;
            b.vy = gProjDist * b.vy / b.vz + center.vy;
            lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, 0, &gTempPos.vx);
            RotTrans(&gTempPos, &c, &gGteFlag);
            if (c.vz == 0) {
                break;
            }
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            c.vx = gProjDist * c.vx / c.vz + center.vx;
            c.vy = gProjDist * c.vy / c.vz + center.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (anim->limbWidth * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            w2 = SquareRoot0(dx2 * dx2 + dy2 * dy2);
            w2 = (w2 * 0x9C8) >> 12;
            if (w2 < 64) {
                w2 = 64;
            }
            if (w2 > 90) {
                w2 = 90;
            }
            w = (w2 * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            fx = dx * w / len;
            fy = dy * w / len;
            q->x0 = a.vx - WIDE(fy);
            q->y0 = fx + a.vy;
            q->x1 = a.vx + WIDE(fy);
            q->y1 = a.vy - fx;
            p->x0 = q->x2 = b.vx - WIDE(ey);
            p->y0 = q->y2 = b.vy + ex;
            p->x1 = q->x3 = b.vx + WIDE(ey);
            p->y1 = q->y3 = b.vy - ex;
            fy = (fy * 0xE74) >> 12;
            p->x2 = c.vx - WIDE(fy);
            fx = (fx * 0xE74) >> 12;
            p->y2 = fx + c.vy;
            p->x3 = c.vx + WIDE(fy);
            p->y3 = c.vy - fx;
            tex = TEX_AT(gTexInfo, (u16)anim->shirtTex);
            *(u32 *)&q->u0 = *(u32 *)&tex->u0;
            *(u32 *)&q->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&q->u2 = *(u16 *)&tex->u2;
            *(u16 *)&q->u3 = *(u16 *)&tex->u3;
            tex = TEX_AT(gTexInfo + 2, (u16)anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&q->r0 = *(u32 *)col;
            SetPolyFT4(q);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(gBodyOt + 2, p++);
            relyaw &= 0xFFF;
            if (relyaw > 0x1A8 && relyaw < 0xE58) {
                if ((u16)anim->overlayTex != 0) {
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
                    tex = TEX_AT(gTexInfo, (u16)anim->overlayTex);
                    *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                    *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
                    *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                    *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                    *(u32 *)&p->r0 = *(u32 *)col;
                    SetPolyFT4(p);
                    AddPrim(gBodyOt + 2, p++);
                }
            }
            AddPrim(gBodyOt + 2, q);
            break;
        case 4:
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
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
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
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(gBodyOt + gOtz, p++);
            break;
        case 5:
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
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            k = (ex * 0x1CB) >> 9;
            p->y3 = by - k;
            p->y2 = by + k;
            m = WIDE(ey);
            p->x0 = ax - m;
            p->x1 = ax + m;
            m = (ey * 0x1CB) >> 9;
            m = WIDE(m);
            p->x3 = bx + m;
            p->x2 = bx - m;
            tex = TEX_AT(TEX_AT(gTexInfo, bone->tex), (u16)anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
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
        case 13:
            RotTrans(bone->v[0], &gElbowPos, &gGteFlag);
            RotTrans(bone->v[1], &gHandPos1, &gGteFlag);
            dx = gHandPos1.vx - gElbowPos.vx;
            dy = gHandPos1.vy - gElbowPos.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                gOtz = 0;
                break;
            }
            w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (gElbowPos.vz == 0) {
                break;
            }
            ax = gProjDist * gElbowPos.vx / gElbowPos.vz + center.vx;
            ay = gProjDist * gElbowPos.vy / gElbowPos.vz + center.vy;
            if (gHandPos1.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            RotTransPers(bone->v[1], (s32 *)&gTempPos, &gGteFlag, &gGteP);
            p->x0 = ax + WIDE(ey - ex);
            p->y0 = (ay - ex) - ey;
            p->x1 = ax + WIDE(-ey - ex);
            p->y1 = (ay + ex) - ey;
            p->x2 = gTempPos.vx + WIDE(ey + ex);
            p->y2 = ey + (gTempPos.vy - ex);
            p->x3 = gTempPos.vx + WIDE(-ey + ex);
            p->y3 = ey + (ex + gTempPos.vy);
            tex = TEX_AT(TEX_AT(gTexInfo, bone->tex), (u16)anim->shirtTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            gOtz = gHandPos1.vz + 0x20;
            if ((u32)gOtz < headZ2) {
                gOtz = 0;
            } else {
                gOtz = 5;
            }
            AddPrim(gBodyOt + gOtz, p++);
            break;
        case 12:
            RotTrans(bone->v[0], &gElbowPos, &gGteFlag);
            RotTrans(bone->v[1], &gHandPos2, &gGteFlag);
            dx = gHandPos2.vx - gElbowPos.vx;
            dy = gHandPos2.vy - gElbowPos.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                gOtz = 0;
                break;
            }
            w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (gElbowPos.vz == 0) {
                break;
            }
            ax = gProjDist * gElbowPos.vx / gElbowPos.vz + center.vx;
            ay = gProjDist * gElbowPos.vy / gElbowPos.vz + center.vy;
            if (gHandPos2.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            RotTransPers(bone->v[1], (s32 *)&gTempPos, &gGteFlag, &gGteP);
            p->x0 = ax + WIDE(ey - ex);
            p->y0 = (ay - ex) - ey;
            p->x1 = ax + WIDE(-ey - ex);
            p->y1 = (ay + ex) - ey;
            p->x2 = gTempPos.vx + WIDE(ey + ex);
            p->y2 = ey + (gTempPos.vy - ex);
            p->x3 = gTempPos.vx + WIDE(-ey + ex);
            p->y3 = ey + (ex + gTempPos.vy);
            tex = TEX_AT(TEX_AT(gTexInfo, bone->tex), (u16)anim->shirtTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            gOtz = gHandPos2.vz + 0x20;
            if ((u32)gOtz < headZ2) {
                gOtz = 0;
            } else {
                gOtz = 5;
            }
            AddPrim(gBodyOt + gOtz, p++);
            break;
        case 2:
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
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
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
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(gBodyOt + gOtz, p++);
            break;
        case 0:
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
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            w = (bone->width * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            {
                s16 s = gSinTable[h & 0xFFF];
                s16 cc = gSinTable[(h + 0x400) & 0xFFF];
                s16 rx = (scale * 100) >> shift;
                s16 ry = (scale * 71) >> shift;

                bx -= ((s - cc) * rx) >> 13;
                by += ((s + cc) * ry) >> 13;
                k = (s * rx) >> 12;
                m = (cc * ry) >> 12;
                p->x1 = bx - k;
                p->x2 = bx + k;
                p->y1 = by + m;
                p->y2 = by - m;
                k = (cc * rx) >> 12;
                p->x3 = bx - k;
                p->x0 = bx + k;
                m = (s * ry) >> 12;
                p->y3 = by - m;
                p->y0 = by + m;
            }
            if (gOptions->altHeads != 0) {
                *(u32 *)&p->u0 = *(u32 *)&gTexInfo[47].u0;
                *(u32 *)&p->u1 = ((TexWords *)gTexInfo)[47].uv1c;
                *(u16 *)&p->u2 = ((TexWords *)gTexInfo)[47].uv2;
                *(u16 *)&p->u3 = ((TexWords *)gTexInfo)[47].uv3;
            } else {
                if (anim->altSkin != 0 && (u16)headTex < 180) {
                    tex = TEX_AT(gTexInfo + 9, (u16)anim->headTex);
                } else {
                    tex = TEX_AT(TEX_AT(gTexInfo, headTex), (u16)anim->headTex);
                }
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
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
        case 6:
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
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->x2 = bx + WIDE(ey + ex);
            p->y2 = ey + (by - ex);
            p->x3 = bx + WIDE(ex - ey);
            p->y3 = ey + (by + ex);
            k = (ex * 0x271) >> 9;
            m = (ey * 0x271) >> 9;
            p->x0 = ax + WIDE(m - k);
            p->y0 = (ay - k) - m;
            p->x1 = ax + WIDE(-m - k);
            p->y1 = (ay + k) - m;
            if (p->y0 < p->y1) {
                ys[n++] = p->y0;
            } else {
                ys[n++] = p->y1;
            }
            tex = TEX_AT(TEX_AT(gTexInfo, bone->tex), (u16)anim->shirtTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            gOtz = (s16)getOtIndex(a.vz, b.vz);
            if ((u32)gOtz < headZ2) {
                gOtz = 0;
            } else {
                gOtz = 5;
            }
            AddPrim(gBodyOt + gOtz, p++);
            break;
        case 8:
            q = p;
            RotTrans(&((SVECTOR *)gJoints)[4], &c, &gGteFlag);
            RotTrans(&((SVECTOR *)gJoints)[8], &a, &gGteFlag);
            dx2 = c.vx - a.vx;
            dy2 = c.vy - a.vy;
            RotTrans((SVECTOR *)gJoints, &a, &gGteFlag);
            RotTrans(&((SVECTOR *)gJoints)[1], &b, &gGteFlag);
            lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, 0x1130, &gTempPos.vx);
            p++;
            RotTrans(&gTempPos, &b, &gGteFlag);
            if (b.vz == 0) {
                break;
            }
            a.vx = gProjDist * b.vx / b.vz + center.vx;
            a.vy = gProjDist * b.vy / b.vz + center.vy;
            lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, 0x658, &gTempPos.vx);
            RotTrans(&gTempPos, &b, &gGteFlag);
            if (b.vz == 0) {
                break;
            }
            b.vx = gProjDist * b.vx / b.vz + center.vx;
            b.vy = gProjDist * b.vy / b.vz + center.vy;
            lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, -0x9F4, &gTempPos.vx);
            RotTrans(&gTempPos, &c, &gGteFlag);
            if (c.vz == 0) {
                break;
            }
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            c.vx = gProjDist * c.vx / c.vz + center.vx;
            c.vy = gProjDist * c.vy / c.vz + center.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (anim->limbWidth * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            w2 = SquareRoot0(dx2 * dx2 + dy2 * dy2);
            w2 = (w2 * 0x800) >> 12;
            if (w2 < 64) {
                w2 = 64;
            }
            if (w2 > 90) {
                w2 = 90;
            }
            w = (w2 * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            fx = dx * w / len;
            fy = dy * w / len;
            q->x0 = a.vx - WIDE(fy);
            q->y0 = fx + a.vy;
            q->x1 = a.vx + WIDE(fy);
            q->y1 = a.vy - fx;
            p->x0 = q->x2 = b.vx - WIDE(ey);
            p->y0 = q->y2 = b.vy + ex;
            p->x1 = q->x3 = b.vx + WIDE(ey);
            p->y1 = q->y3 = b.vy - ex;
            fy = (fy * 0x271) >> 9;
            p->x2 = c.vx - WIDE(fy);
            fx = (fx * 0x271) >> 9;
            p->y2 = fx + c.vy;
            p->x3 = c.vx + WIDE(fy);
            p->y3 = c.vy - fx;
            tex = TEX_AT(gTexInfo, (u16)anim->shirtTex);
            *(u32 *)&q->u0 = *(u32 *)&tex->u0;
            *(u32 *)&q->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&q->u2 = *(u16 *)&tex->u2;
            *(u16 *)&q->u3 = *(u16 *)&tex->u3;
            tex = TEX_AT(gTexInfo + 1, (u16)anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&q->r0 = *(u32 *)col;
            SetPolyFT4(q);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(gBodyOt + 2, p++);
            relyaw &= 0xFFF;
            if (relyaw > 0x1A8 && relyaw < 0xE58) {
                if ((u16)anim->overlayTex != 0) {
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
                    p->x2 = lerp12((p - 1)->x2, (p - 1)->x3, t0);
                    p->y2 = lerp12((p - 1)->y2, (p - 1)->y3, t0);
                    p->x3 = lerp12((p - 1)->x2, (p - 1)->x3, t1);
                    p->y3 = lerp12((p - 1)->y2, (p - 1)->y3, t1);
                    tex = TEX_AT(gTexInfo, (u16)anim->overlayTex);
                    *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                    *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
                    *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                    *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                    *(u32 *)&p->r0 = *(u32 *)col;
                    SetPolyFT4(p);
                    AddPrim(gBodyOt + 2, p++);
                }
            }
            AddPrim(gBodyOt + 2, q);
            break;
        case 9:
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
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            k = (ex * 0x2AF80) >> 18;
            p->y3 = by - k;
            p->y2 = by + k;
            m = WIDE(ey);
            p->x0 = ax - m;
            p->x1 = ax + m;
            m = (ey * 0x2AF8) >> 12;
            m = WIDE(m);
            p->x3 = bx + m;
            p->x2 = bx - m;
            tex = TEX_AT(TEX_AT(gTexInfo, bone->tex), (u16)anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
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
        case 10:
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
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            k = (ex * 0x177) >> 8;
            p->y3 = by - k;
            p->y2 = by + k;
            m = WIDE(ey);
            p->x0 = ax - m;
            p->x1 = ax + m;
            m = (ey * 0x177) >> 8;
            m = WIDE(m);
            p->x3 = bx + m;
            p->x2 = bx - m;
            tex = TEX_AT(gTexInfo + 1, (u16)anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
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
        case 11:
            q = p;
            RotTrans(&((SVECTOR *)gJoints)[4], &c, &gGteFlag);
            RotTrans(&((SVECTOR *)gJoints)[8], &a, &gGteFlag);
            dx2 = c.vx - a.vx;
            dy2 = c.vy - a.vy;
            RotTrans((SVECTOR *)gJoints, &a, &gGteFlag);
            RotTrans(&((SVECTOR *)gJoints)[1], &b, &gGteFlag);
            lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, 0x1130, &gTempPos.vx);
            p++;
            RotTrans(&gTempPos, &b, &gGteFlag);
            if (b.vz == 0) {
                break;
            }
            a.vx = gProjDist * b.vx / b.vz + center.vx;
            a.vy = gProjDist * b.vy / b.vz + center.vy;
            lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, 0x200, &gTempPos.vx);
            RotTrans(&gTempPos, &b, &gGteFlag);
            if (b.vz == 0) {
                break;
            }
            b.vx = gProjDist * b.vx / b.vz + center.vx;
            b.vy = gProjDist * b.vy / b.vz + center.vy;
            lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, 0, &gTempPos.vx);
            RotTrans(&gTempPos, &c, &gGteFlag);
            if (c.vz == 0) {
                break;
            }
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            c.vx = gProjDist * c.vx / c.vz + center.vx;
            c.vy = gProjDist * c.vy / c.vz + center.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (anim->limbWidth * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            w2 = SquareRoot0(dx2 * dx2 + dy2 * dy2);
            w2 = (w2 * 0x800) >> 12;
            if (w2 < 64) {
                w2 = 64;
            }
            if (w2 > 90) {
                w2 = 90;
            }
            w = (w2 * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            fx = dx * w / len;
            fy = dy * w / len;
            q->x0 = a.vx - WIDE(fy);
            q->y0 = fx + a.vy;
            q->x1 = a.vx + WIDE(fy);
            q->y1 = a.vy - fx;
            q->x2 = b.vx - WIDE(fy);
            k = ex >> 1;
            q->y2 = k + b.vy;
            q->x3 = b.vx + WIDE(fy);
            q->y3 = b.vy - k;
            lerpVec3(&((SVECTOR *)gJoints)[13].vx, &((SVECTOR *)gJoints)[12].vx, 0x658, &gTempPos.vx);
            RotTrans(&gTempPos, &b, &gGteFlag);
            if (b.vz == 0) {
                break;
            }
            b.vx = gProjDist * b.vx / b.vz + center.vx;
            b.vy = gProjDist * b.vy / b.vz + center.vy;
            p->x0 = b.vx - WIDE(ey);
            p->y0 = ex + b.vy;
            p->x1 = b.vx + WIDE(ey);
            p->y1 = b.vy - ex;
            p->x2 = c.vx - WIDE(fy);
            p->y2 = fx + c.vy;
            p->x3 = c.vx + WIDE(fy);
            p->y3 = c.vy - fx;
            tex = TEX_AT(gTexInfo, (u16)anim->shirtTex);
            *(u32 *)&q->u0 = *(u32 *)&tex->u0;
            *(u32 *)&q->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&q->u2 = *(u16 *)&tex->u2;
            *(u16 *)&q->u3 = *(u16 *)&tex->u3;
            tex = TEX_AT(gTexInfo + 2, (u16)anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&q->r0 = *(u32 *)col;
            SetPolyFT4(q);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            r = p++;
            relyaw &= 0xFFF;
            if (relyaw > 0x1A8 && relyaw < 0xE58) {
                if ((u16)anim->overlayTex != 0) {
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
                    tex = TEX_AT(gTexInfo, (u16)anim->overlayTex);
                    *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                    *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
                    *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                    *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                    *(u32 *)&p->r0 = *(u32 *)col;
                    SetPolyFT4(p);
                    AddPrim(gBodyOt + 2, p++);
                }
            }
            AddPrim(gBodyOt + 2, q);
            AddPrim(gBodyOt + 2, r);
            break;
        case 14:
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
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->x0 = (ax - ey) - ex;
            p->y0 = (ay + ex) - ey;
            p->x1 = ey + (ax - ex);
            p->y1 = (ay - ey) - ex;
            p->x3 = ey + (bx + ex);
            p->y3 = (by + ey) - ex;
            p->x2 = (bx + ex) - ey;
            p->y2 = ex + (by + ey);
            rotateQuadXY(randRange(4), (QuadVerts *)p);
            SetPolyFT4(p);
            tex = &gTexInfo[67];
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            lo = 0x80;
            p->r0 = lo;
            p->g0 = lo;
            p->b0 = lo;
            SetSemiTrans(p, 1);
            AddPrim(gBodyOt + 3, p++);
            ex = (ex * 0x177) >> 7;
            ey = (ey * 0x177) >> 7;
            bx = (ax + bx) >> 1;
            by = (ay + by) >> 1;
            p->x0 = (ax - ey) - ex;
            p->y0 = (ay + ex) - ey;
            p->x1 = ey + (ax - ex);
            p->y1 = (ay - ey) - ex;
            p->x3 = ey + (bx + ex);
            p->y3 = (by + ey) - ex;
            p->x2 = (bx + ex) - ey;
            p->y2 = ex + (by + ey);
            rotateQuadXY(randRange(4), (QuadVerts *)p);
            tex = tex - 60;
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            SetPolyFT4(p);
            lo = randRange(0x30) + 0x30;
            p->r0 = lo;
            p->g0 = lo;
            p->b0 = lo;
            SetSemiTrans(p, 1);
            AddPrim(gBodyOt + 2, p++);
            ex = (ex + ey) >> 1;
            lo = randRange(0xFD0) + 0x1000;
            p->x0 = ax - ex;
            p->x1 = ex + ax;
            p->x3 = ex + bx;
            p->x2 = bx - ex;
            p->y0 = ay + ((-ex * lo) >> 12);
            k = (ex * lo) >> 12;
            p->y1 = ay - k;
            p->y3 = by + k;
            p->y2 = by + k;
            tex = tex + 14;
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            SetPolyFT4(p);
            lo = randRange(0x30) + 0x30;
            p->r0 = lo;
            p->g0 = lo;
            p->b0 = lo;
            SetSemiTrans(p, 1);
            AddPrim(gBodyOt + 1, p++);
            break;
        case 15:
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
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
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
            *(u32 *)&p->u0 = *(u32 *)&gTexInfo[6].u0;
            *(u32 *)&p->u1 = ((TexWords *)gTexInfo)[6].uv1c;
            *(u16 *)&p->u2 = ((TexWords *)gTexInfo)[6].uv2;
            *(u16 *)&p->u3 = ((TexWords *)gTexInfo)[6].uv3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(gBodyOt + 2, p++);
            break;
        case 16:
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
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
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
            tex = TEX_AT(gTexInfo, bone->tex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if (bone->tex == 0xFB4) {
                SetSemiTrans(p, 1);
            }
            AddPrim(gBodyOt + 2, p++);
            break;
        }
    }
    if (anim->bodyType == 4) {
        if (shadow == 1) {
            RotTransPers4(&gBodyShadowVerts[0], &gBodyShadowVerts[1], &gBodyShadowVerts[2], &gBodyShadowVerts[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3, &gGteP, &gGteFlag);
            *(u32 *)&p->u0 = *(u32 *)&gTexInfo[66].u0;
            *(u32 *)&p->u1 = ((TexWords *)gTexInfo)[66].uv1c;
            *(u16 *)&p->u2 = ((TexWords *)gTexInfo)[66].uv2;
            *(u16 *)&p->u3 = ((TexWords *)gTexInfo)[66].uv3;
            SetPolyFT4(p);
            SetSemiTrans(p, 1);
            k = randRange(0x40) + 0x10;
            p->r0 = k * 2;
            p->g0 = k;
            p->b0 = k / 2;
            AddPrim(gBodyOt + 4, p++);
        }
    } else if (shadow != 0 && gLoadedLevel != 7 && depth < 0x2000) {
        for (bone = (Bone *)gShadowBones; bone->v[0] != (SVECTOR *)-1; bone++) {
            h = shadow + bone->v[0]->vy;
            gTempPos.vx = bone->v[0]->vx + ((h * sn) >> 12);
            gTempPos.vz = bone->v[0]->vz + ((h * cs) >> 12);
            gTempPos.vy = -shadow;
            RotTrans(&gTempPos, &a, &gGteFlag);
            h = shadow + bone->v[1]->vy;
            gTempPos.vx = bone->v[1]->vx + ((h * sn) >> 12);
            gTempPos.vz = bone->v[1]->vz + ((h * cs) >> 12);
            RotTrans(&gTempPos, &b, &gGteFlag);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (u32)(bone->width * scale + 0x80) >> 16;
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->x0 = ax + WIDE(ey - ex);
            p->y0 = (ay - ex) - ey;
            p->x1 = ax + WIDE(-ey - ex);
            p->y1 = (ay + ex) - ey;
            p->x2 = bx + WIDE(ey + ex);
            p->y2 = ey + (by - ex);
            p->x3 = bx + WIDE(-ey + ex);
            p->y3 = ey + (by + ex);
            *(u32 *)&p->u0 = *(u32 *)&gTexInfo[67].u0;
            *(u32 *)&p->u1 = ((TexWords *)gTexInfo)[67].uv1c;
            *(u16 *)&p->u2 = ((TexWords *)gTexInfo)[67].uv2;
            *(u16 *)&p->u3 = ((TexWords *)gTexInfo)[67].uv3;
            *(u32 *)&p->r0 = *(u32 *)&shadowCol;
            SetPolyFT4(p);
            SetSemiTrans(p, 1);
            gOtz = a.vz >> 5;
            if (gOtz > 8 && gOtz < 0x400) {
                AddPrim(gCurOt + gOtz, p++);
            }
        }
    }
    gNextPrim = p;
end:
    return ret;
}
#endif

INCLUDE_SDATA("asm/dh2/nonmatchings/gfx/anim", D_800B6444);

INCLUDE_SDATA("asm/dh2/nonmatchings/gfx/anim", D_800B6448);

BoneDef gBones1[] = {
    {0, 1, 0, 40, 0, 0, 67, 0, 0, 4, 17},
    {14, 15, 0, 40, 0, 0, 67, 0, 3, 2, 17},
    {16, 17, 0, 40, 0, 0, 67, 0, 3, 2, 17},
    {20, 21, 0, 40, 0, 0, 67, 0, 3, 2, 17},
    {22, 23, 0, 40, 0, 0, 67, 0, 3, 2, 17},
    {18, 19, 0, 40, 0, 0, 67, 0, 3, 2, 17},
    {24, 25, 9, 40, 0, 0, 67, 0, 2, 3, 17},
    {10, 11, 0, 40, 16, 0, 67, 0, 0, 4, 17},
    {8, 9, 0, 40, 16, 0, 67, 0, 0, 4, 17},
    {6, 7, 0, 40, 16, 0, 67, 0, 0, 4, 17},
    {4, 5, 0, 40, 16, 0, 67, 0, 0, 4, 17},
    {12, 13, 0, 60, 0, -24, 67, 0, 1, 1, 17},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones2[] = {
    {0, 1, 0, 40, 0, 0, 60, 0, 0, 4, 17},
    {14, 15, 0, 20, 0, 0, 156, 0, 3, 2, 17},
    {16, 17, 0, 20, 0, 0, 156, 0, 3, 2, 17},
    {20, 21, 0, 20, 0, 0, 156, 0, 3, 2, 17},
    {22, 23, 0, 20, 0, 0, 156, 0, 3, 2, 17},
    {18, 19, 0, 20, 0, 0, 61, 0, 3, 2, 17},
    {24, 25, 9, 20, 0, 0, 61, 0, 2, 3, 17},
    {10, 11, 0, 20, 16, 0, 156, 0, 0, 4, 17},
    {8, 9, 0, 20, 16, 0, 156, 0, 0, 4, 17},
    {6, 7, 0, 20, 16, 0, 156, 0, 0, 4, 17},
    {4, 5, 0, 20, 16, 0, 156, 0, 0, 4, 17},
    {12, 13, 0, 60, 0, -24, 61, 0, 1, 1, 17},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones3[] = {
    {0, 1, 0, 60, 0, 0, 0, 0, 0, 4, 15},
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
    {12, 13, 0, 60, 0, -24, 0, 0, 1, 1, 15},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones4[] = {
    {0, 1, 0, 60, 0, 0, 0, 0, 0, 4, 16},
    {14, 15, 0, 55, 0, -5, 1, 0, 3, 2, 16},
    {16, 17, 0, 55, 0, -5, 0, 0, 3, 2, 16},
    {20, 21, 0, 55, 0, -5, 1, 0, 3, 2, 16},
    {22, 23, 0, 55, 0, -5, 0, 0, 3, 2, 16},
    {18, 19, 0, 30, 12, 12, 0, 0, 3, 2, 16},
    {24, 25, 9, 30, 12, 12, 0, 0, 2, 3, 16},
    {10, 11, 0, 30, 16, 0, 1, 0, 0, 4, 16},
    {8, 9, 0, 40, 16, 0, 3, 0, 0, 4, 16},
    {6, 7, 0, 30, 16, 0, 2, 0, 0, 4, 16},
    {4, 5, 0, 40, 16, 0, 3, 0, 0, 4, 16},
    {12, 13, 0, 60, 0, -24, 0, 0, 1, 1, 16},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones5[] = {
    {12, 13, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {14, 15, 0, 42, 0, -2, 1, 0, 3, 2, 10},
    {16, 17, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 42, 0, -2, 1, 0, 3, 2, 10},
    {22, 23, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {10, 11, 0, 24, 16, 0, 1, 0, 0, 4, 13},
    {8, 9, 0, 24, 16, 0, 3, 0, 0, 4, 7},
    {6, 7, 0, 24, 16, 0, 2, 0, 0, 4, 14},
    {4, 5, 0, 24, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 48, 0, -24, 0, 0, 1, 1, 2},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gShadowBones[] = {
    {14, 15, 0, 24, 0, 0, 1, 0, 3, 2, 8},
    {16, 17, 0, 24, 0, 0, 0, 0, 3, 2, 8},
    {20, 21, 0, 24, 0, 0, 1, 0, 3, 2, 8},
    {22, 23, 0, 24, 0, 0, 0, 0, 3, 2, 8},
    {12, 13, 38, 38, 0, -24, 0, 0, 1, 1, 8},
    {0, 1, 0, 28, 0, 0, 0, 0, 0, 4, 8},
    {4, 5, 0, 24, 16, 0, 3, 0, 0, 4, 8},
    {6, 7, 0, 22, 16, 0, 1, 0, 0, 4, 8},
    {8, 9, 0, 24, 16, 0, 3, 0, 0, 4, 8},
    {10, 11, 0, 22, 16, 0, 2, 0, 0, 4, 8},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones6[] = {
    {12, 13, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {14, 15, 0, 42, 0, -2, 1, 0, 3, 2, 11},
    {16, 17, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 42, 0, -2, 1, 0, 3, 2, 11},
    {22, 23, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {10, 11, 0, 24, 16, 0, 1, 0, 0, 4, 13},
    {8, 9, 0, 24, 16, 0, 3, 0, 0, 4, 7},
    {6, 7, 0, 24, 16, 0, 2, 0, 0, 4, 14},
    {4, 5, 0, 24, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 48, 0, -24, 0, 0, 1, 1, 9},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones7[] = {
    {12, 13, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {14, 15, 0, 42, 0, -2, 1, 0, 3, 2, 6},
    {16, 17, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 42, 0, -2, 1, 0, 3, 2, 6},
    {22, 23, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {10, 11, 0, 22, 16, 0, 1, 0, 0, 4, 13},
    {8, 9, 0, 22, 16, 0, 3, 0, 0, 4, 7},
    {6, 7, 0, 22, 16, 0, 2, 0, 0, 4, 14},
    {4, 5, 0, 22, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 48, 0, -24, 0, 0, 1, 1, 2},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones8[] = {
    {12, 13, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {14, 15, 0, 42, 0, -2, 1, 0, 3, 2, 6},
    {16, 17, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 42, 0, -2, 1, 0, 3, 2, 6},
    {22, 23, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {10, 11, 0, 24, 16, 0, 1, 0, 0, 4, 13},
    {8, 9, 0, 24, 16, 0, 3, 0, 0, 4, 7},
    {6, 7, 0, 24, 16, 0, 2, 0, 0, 4, 14},
    {4, 5, 0, 24, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 48, 0, -24, 0, 0, 1, 1, 12},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

u8 gHeadFrames[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 7, 6, 5, 4, 3, 2, 1,
};

u8 gHeadMirror[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
};

SVECTOR gBodyShadowVerts[4] = {
    {-400, 0, 400},
    {400, 0, 400},
    {-400, 0, -400},
    {400, 0, -400},
};

extern BoneDef gBones3[];
extern BoneDef gBones4[];
extern BoneDef gBones5[];
extern BoneDef gBones6[];
extern BoneDef gBones7[];
extern BoneDef gBones8[];

Bone *gBodyBones[] = {gBones7, gBones6, gBones5, gBones8, gBones3, gBones4, gBones2};
