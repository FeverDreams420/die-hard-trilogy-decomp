#ifndef DH1_GFX_CAMERA_H
#define DH1_GFX_CAMERA_H

/* The camera (src/dh1/gfx/camera.c). */

#include "common.h"
#include "dh1/state.h"

extern s16 gCameraPitch;
extern s16 gCameraFollows;
extern s32 gNearFadeZ;
extern s16 gCameraTarget;
extern struct Task *gLevelTasks[];

void updateViewMatrix(void);
void createCamera(void);

#endif /* DH1_GFX_CAMERA_H */
