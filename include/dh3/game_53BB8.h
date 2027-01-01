#ifndef DH3_GAME_53BB8_H
#define DH3_GAME_53BB8_H

/* Shared by src/dh3/game_53BB8.c. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"

extern s16 gSpawnEnabled[];
extern s16 gDirAngles[];
extern VECTOR gPushOut;
extern VECTOR gPushVel;
extern VECTOR gCarVelA;
extern VECTOR gCarVelB;
extern s32 gCarDist;
extern s16 gSpawnOffsetsX[];
extern s16 gSpawnOffsetsZ[];
extern s16 gHitAngle;
extern s16 gCarsTouchDist;
extern SVECTOR gTrafficAheadFar;
extern SVECTOR gTrafficAheadNear;
extern s16 gFlareSpread[];
extern s16 gFlareTexs[];
extern VECTOR gFallScales[];
extern s16 gChasePath;

void setEngineSound(s16 i);
void stopVoiceSafe(s16 i);
void removeSelfTask(void);
void resetCarList(void);
void trafficSpawnInitTask(void);
void shakePlayerCar(void);
s16 collideWithCars(s16 id, void *p);
s32 getMapCell(VECTOR *pos);
void playTrafficCrash();
struct Task *createTrafficCar(s16 x, s16 z, u8 *obj, s32 type, s16 slot);
void sunTask(void);
void drawBombMarker(void);
void createBomb();
void chaseInitTask(void);
void createTrain(TrainSrc *src, s16 id, s16 a2, s16 a3);
void createTrackBomb(s16 x, s16 z, u8 *obj, s16 d);
s32 addToCarList(s32 size, struct Task *t);
void drawLensFlare(s16 *sxy, s32 a);
void groundPuffTask(void);
s32 findPathPos(VECTOR *pos, s32 track);

#endif /* DH3_GAME_53BB8_H */
