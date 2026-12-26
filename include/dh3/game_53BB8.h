#ifndef DH3_GAME_53BB8_H
#define DH3_GAME_53BB8_H

/* Shared by src/dh3/game_53BB8.c. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"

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
void createTrain(Unk8005C1BC_Src *src, s16 id, s16 a2, s16 a3);
void createTrackBomb(s16 x, s16 z, u8 *obj, s16 d);

#endif /* DH3_GAME_53BB8_H */
