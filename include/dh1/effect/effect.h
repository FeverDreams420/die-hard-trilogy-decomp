#ifndef DH1_EFFECT_EFFECT_H
#define DH1_EFFECT_EFFECT_H

/* Explosions, smoke, glass, sparks and screen fades (src/dh1/effect/effect.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/world.h"

extern s16 gProjDist;
extern FrameLimit gPrimLimits[];
extern VECTOR gTempVec;
extern VECTOR gTempVec2;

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

#endif /* DH1_EFFECT_EFFECT_H */
