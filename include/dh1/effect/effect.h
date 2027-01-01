#ifndef DH1_EFFECT_EFFECT_H
#define DH1_EFFECT_EFFECT_H

/* Explosions, smoke, glass, sparks and screen fades (src/dh1/effect/effect.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/world.h"

typedef struct {
    SVECTOR pos;
    u8 pad8[0x20];
    s16 unk28[16]; /* only set to random angles */
    s16 angle[16];
    s16 spin[16];
    s16 phase[16];
    s16 growth;
    s16 unkAA; /* only set to 30 */
    s16 fade[16];
    s16 padCC[32];
    s16 orbit[16];
    s16 unk12C; /* only cleared */
    s16 unk12E; /* only set to 32, the radius swirlTask turns the puffs at */
    s16 spacing;
    s16 height;
    s16 unk134; /* only set to 30 */
    s16 screenDist;
} Swirl;

/* A piece of a broken face; each face breaks into four. */
typedef struct {
    SVECTOR pos;
    SVECTOR v[4];
    u8 uv[4][2];
    u16 tpage;
    u16 clut;
    SVECTOR rot;
    s16 spinX, spinY, spinZ;
    s16 pad42;
    s16 vx, vy, vz;
    s16 pad4A;
    s16 bounces;
    s16 floor;
} Shard;

typedef struct {
    Shard piece[4];
} ShardSet;

extern s16 gProjDist;
extern FrameLimit gPrimLimits[];
extern VECTOR gTempVec;
extern VECTOR gTempVec2;
extern u8 gShardQuads[4][4];
extern u16 gTitleTpage2;
extern u16 gTitleTpage3;
extern s32 gTitleTex4Uv0;
extern u16 gTitleTex4Uv2;
extern u16 gTitleTex4Uv3;
extern s32 gTitleTex4Uv4;
extern s32 gTitleTex7Uv0;
extern u16 gTitleTex7Uv2;
extern u16 gTitleTex7Uv3;
extern s32 gTitleTex7Uv5;
extern struct Task *gShardsTask;
extern struct Task *gGasCloudsTask;
extern ShardSet gShards[];

void createGasBurst(SVECTOR *pos);
void createGasCloud(SVECTOR *pos);
void createGasCloudList(void);
void gassedTask(void);
void drawScreenTint(s32 level);
void createSwirl(s16 *);
void createSparks(SVECTOR *pos, SVECTOR *dir, s16 endless);
void shatterModel(ModelInst *obj, s16 vy);
void createShardList(void);
s32 isInGas(SVECTOR *pos);
void createExplosion(SVECTOR *pos);
s32 placeSwirlPuff(SVECTOR *pos, Swirl *d, s16 phase);
void shatterFace(ModelFace *q, s32 y, s32 vy);

#endif /* DH1_EFFECT_EFFECT_H */
