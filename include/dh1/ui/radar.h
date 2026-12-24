#ifndef DH1_UI_RADAR_H
#define DH1_UI_RADAR_H

/* Radar and aiming markers (src/dh1/ui/radar.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/vec.h"

extern s16 D_800A2FE4;
extern s16 D_800A2FF4;
extern s16 D_800A327C;
extern SVECTOR D_800A349C;
extern MATRIX D_801C0B64;

void func_8002A194(void);
void func_8002A270(SVECTOR *pos, s16 color);
s32 distanceXZ(SVECTOR *a, SVECTOR *b);
s32 func_8002A3C4(SVECTOR *a, SVECTOR *b);
void func_8002A40C(void);

#endif /* DH1_UI_RADAR_H */
