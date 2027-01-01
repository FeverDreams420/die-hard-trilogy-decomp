#ifndef DH1_GFX_CAMERA_H
#define DH1_GFX_CAMERA_H

/* The camera (src/dh1/gfx/camera.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/state.h"

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR targetPos;
    SVECTOR targetRot;
    s16 phase; /* runs on and wraps at 0x800; never used */
    s16 blend; /* 0x1000 jumps straight to the target */
} CameraState;

/* The camera's task data. It starts like an Actor, because it copies the
 * position, rotation and speed of the character it follows. */
typedef struct {
    SVECTOR pos;
    u8 pad8[8];
    SVECTOR rot;
    u8 pad18[0x34];
    SVECTOR localVel;
    u8 pad54[0xC0];
    CameraState cam;
} CameraObj;

extern s16 gCameraPitch;
extern s16 gCameraFollows;
extern s32 gNearFadeZ;
extern s16 gCameraTarget;
extern struct Task *gLevelTasks[];
extern s16 gCameraTargetRoll;
extern SVECTOR gCameraOffset;

void updateViewMatrix(void);
void createCamera(void);

#endif /* DH1_GFX_CAMERA_H */
