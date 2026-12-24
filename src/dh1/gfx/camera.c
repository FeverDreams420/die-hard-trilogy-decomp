#include "common.h"
#include "psyq/libgte.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/spawn.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/player/player.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/title.h"

extern s16 gCameraTargetRoll;
extern SVECTOR gCameraOffset;

void updateViewMatrix(void) {
    if (gCameraShake != 0) {
        gCameraShake--;
        gCameraPos.vx = randRange(0x50) + (s16)(gCameraPos.vx - 0x28);
        gCameraPos.vy = randRange(0x50) + (s16)(gCameraPos.vy - 0x28);
        gCameraPos.vz = randRange(0x50) + (s16)(gCameraPos.vz - 0x28);
    }
    gRelPos.vx = -gCameraPos.vx;
    gRelPos.vy = -gCameraPos.vy;
    gRelPos.vz = -gCameraPos.vz;
    setViewRotation(&gCameraRot, &gViewMatrix);
    scaleMatrixDepth(&gViewMatrix, gViewScale);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
}

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR targetPos;
    SVECTOR targetRot;
    s16 unk20;
    s16 blend; /* 0x1000 jumps straight to the target */
} CameraState;

/* The camera's task data. It starts like a character's object, because it
 * copies the position, rotation and speed of the character it follows. */
typedef struct {
    SVECTOR pos;
    u8 pad8[8];
    SVECTOR rot;
    u8 pad18[0x34];
    s16 sideSpeed;
    s16 unk4E; /* only written */
    s16 forwardSpeed;
    u8 pad52[0xC2];
    CameraState cam;
} CameraObj;

void cameraTask(void) {
    CameraObj *target = (CameraObj *)gActors[gCameraTarget];
    CameraObj *obj = (CameraObj *)gCurTask->vals;
    CameraState *cam = &obj->cam;
    s16 rx;
    s16 *p3120;
    s16 *p2f64;
    SVECTOR sv;
    SVECTOR sv2;

    if (gCameraFollows == 0) {
        target = obj;
        target->cam.unk20 = 0;
    }
    while (target == NULL) {
        if (++gCameraTarget >= 0x80) {
            gCameraTarget = 0;
        }
        target = (CameraObj *)gActors[gCameraTarget];
    }
    obj->pos.vx = target->pos.vx;
    obj->pos.vy = target->pos.vy;
    obj->pos.vz = target->pos.vz;
    obj->rot.vx = target->rot.vx;
    obj->rot.vy = target->rot.vy;
    obj->rot.vz = target->rot.vz;
    obj->sideSpeed = target->sideSpeed;
    obj->unk4E = target->unk4E;
    obj->forwardSpeed = target->forwardSpeed;

    p3120 = &gCameraTargetRoll;
    *p3120 = -target->rot.vz;
    cam->targetRot.vx = gCameraTargetPitch;
    cam->targetRot.vy = target->rot.vy & 0xFFF;
    if (cam->targetRot.vy - cam->rot.vy >= 0x800) {
        cam->rot.vy += 0x1000;
    }
    if (cam->targetRot.vy - cam->rot.vy < -0x7FF) {
        cam->rot.vy -= 0x1000;
    }
    cam->rot.vx = lerp12(cam->rot.vx, cam->targetRot.vx, cam->blend);
    cam->rot.vy = lerp12(cam->rot.vy, cam->targetRot.vy, cam->blend);
    cam->rot.vz = lerp12(cam->rot.vz, cam->targetRot.vz, cam->blend);
    p2f64 = &gCameraPitch;
    *p2f64 = lerp12((*p2f64), gCameraTargetPitch, 0x80);
    gCameraRot.vz = lerp12(gCameraRot.vz, (*p3120), 0x200);
    gCameraRot.vy = cam->rot.vy;
    gCameraRot.vy %= 0x1000;
    cam->unk20 += 8;
    if (cam->unk20 >= 0x800) {
        cam->unk20 -= 0x1000;
    }

    rotMatrixYZX(&gCameraRot, &gViewMatrix);
    ApplyMatrix(&gViewMatrix, &gCameraOffset, &gTempVec);
    cam->targetPos.vx = target->pos.vx + gTempVec.vx;
    cam->targetPos.vy = target->pos.vy + gTempVec.vy + gCameraHeight + (0x200 - (*p2f64) * 8);
    cam->targetPos.vz = target->pos.vz + gTempVec.vz;
    gCameraPos.vx = lerp12(gCameraPos.vx, cam->targetPos.vx, cam->blend);
    gCameraPos.vy = lerp12(gCameraPos.vy, cam->targetPos.vy, cam->blend);
    gCameraPos.vz = lerp12(gCameraPos.vz, cam->targetPos.vz, cam->blend);

    rx = gCameraRot.vx;
    gCameraRot.vx = -rx;
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vx += (*p2f64) * 2;
    updateViewMatrix();
    gNearFadeZ = 499;
    gCameraRot.vx = -gCameraRot.vx;
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vx = rx;

    if (gDrawPathNodes != 0) {
        drawPathNode(getActorNode(target), 0);
    }
}


void createCamera(void) {
    CameraObj *p;
    s32 i;
    s32 tmp;

    gLevelTasks[2] = createTask(cameraTask, 1, 0x24);
    i = gDemoMode != 0;
    p = (CameraObj *)gLevelTasks[2]->vals;
    getPathNodePos(((SpawnTrigger *)gSpawnTriggers)[i].node, &p->pos);
    p->pos.vy = 0x800;
    p->pos.vy = getFloorHeight(p, &tmp, &tmp);
    p->rot.vx = 0;
    p->rot.vy = ((SpawnTrigger *)gSpawnTriggers)[i].dir;
    p->rot.vz = 0;
    p->sideSpeed = 0;
    p->unk4E = 0;
    p->forwardSpeed = 0;
    p->cam.pos.vx = p->pos.vx;
    p->cam.pos.vy = p->pos.vy;
    p->cam.pos.vz = p->pos.vz;
    p->cam.rot.vx = p->rot.vx;
    p->cam.rot.vy = p->rot.vy;
    p->cam.rot.vz = p->rot.vz;
    p->cam.targetPos.vx = 0;
    p->cam.targetPos.vy = 0;
    p->cam.targetPos.vz = 0;
    p->cam.targetRot.vx = 0;
    p->cam.targetRot.vy = 0;
    p->cam.targetRot.vz = 0;
    p->cam.unk20 = 0;
    p->cam.blend = 0x400;
    gCameraRot.vx = 0x140;
    gCameraRot.vy = 0;
    gCameraRot.vz = 0;
    ((SVECTOR *)&gCameraTargetPitch)->vx = 0;
    ((SVECTOR *)&gCameraTargetPitch)->vy = 0;
    ((SVECTOR *)&gCameraTargetPitch)->vz = 0;
    ((SVECTOR *)&gCameraPitch)->vx = 0;
    ((SVECTOR *)&gCameraPitch)->vy = 0;
    ((SVECTOR *)&gCameraPitch)->vz = 0;
    gCameraHeight = 800;
    gCameraOffset.vx = 0;
    gCameraOffset.vy = 0;
    gCameraOffset.vz = -0x900;
    gCameraFollows = 0;
    rotMatrixYZX(&gCameraRot, &gViewMatrix);
    ApplyMatrix(&gViewMatrix, &gCameraOffset, &gTempVec);
    gCameraPos.vx = p->pos.vx + gTempVec.vx;
    gCameraPos.vy = p->pos.vy + gTempVec.vy + 800;
    gCameraPos.vz = p->pos.vz + gTempVec.vz;
    gCameraRot.vx = -gCameraRot.vx;
    gCameraRot.vy = -gCameraRot.vy;
    updateViewMatrix();
    gNearFadeZ = 500;
    gViewScale = 0x1800;
    gFogStart = 0x480;
    gCameraRot.vx = -gCameraRot.vx;
    gCameraRot.vy = -gCameraRot.vy;
}
