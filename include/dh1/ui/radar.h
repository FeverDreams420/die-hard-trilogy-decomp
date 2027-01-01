#ifndef DH1_UI_RADAR_H
#define DH1_UI_RADAR_H

/* Radar and aiming markers (src/dh1/ui/radar.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/vec.h"

extern s16 gScreenCenterX;
extern s16 gScreenCenterY;
extern s16 gRadarOn;
extern SVECTOR gRelPos;
extern MATRIX gViewMatrix;
extern struct Task *gRadarTask;

void createRadar(void);
void addRadarDot(SVECTOR *pos, s16 color);
s32 distanceXZ(SVECTOR *a, SVECTOR *b);
s32 manhattanXZ(SVECTOR *a, SVECTOR *b);
void aimMarkerOpenTask(void);

#endif /* DH1_UI_RADAR_H */
