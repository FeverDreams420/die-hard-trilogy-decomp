#ifndef DH2_GAME_3DE84_H
#define DH2_GAME_3DE84_H

/* Shared by src/dh2/game_3DE84.c. */

#include "common.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"

typedef struct {
    u8 ft4[0x960][0x28];
    u8 pad17700[0x1024];
} PcFileEntry;

typedef struct {
    u16 r[32];
    u16 g[32];
    u16 b[32];
} RouteCopy;

extern CameraKind gCameraKinds[];
extern MoveKind gMoveKinds[];
extern PathSpeed gPathSpeeds[];
extern SpinKind gSpinKinds[];
extern s32 gBonusScores[];
extern AnimKind gAnimKinds[];
extern AnimKind gJumpAnim;
extern RouteOpParam gRouteOps[];
extern s16 gEditStep;
extern s16 gEditPath;
extern s16 gEditMenuRow;
extern u16 gEditLevel;
extern SVECTOR *gEditPathPoints;
extern u8 *gLevelFileBuf;
extern PcFileEntry gFileScratch[];
extern s32 gEditTime;
extern s16 gDebugValue2[];
extern s16 gDebugValue;
extern char gLevelNames[][16];
extern OpPage gOpPages[];
extern s16 gOpMenuLength;
extern VehicleKind gVehicleKinds[];
extern char gAttackNames[][16];
extern char gRouteOpNames[][16];
extern char gModelNames[][16];
extern char gGunNames[][12];
extern char gBulletNames[][16];
extern char gCheatNames[][16];
extern char gEffectNames[][16];
extern PickupKind gPickupKinds[];
extern Look gLooks[];
extern char *gBonusNames[];
extern s16 gRouteOpCount;
extern s16 gUnusedRouteRows;
extern RouteCopy gClipRoute;
extern RouteCopy gUndoRoute;
extern s16 gUnusedCopyFlag;
extern u8 gNameChars[];

void getFaceCenter();
void projectPoint(SVECTOR *pos, s16 *sxy);
CollisionFace *findFloorFace(SVECTOR *);
void startPlayTask(void);
s16 isAnyPressed(void);
void explodeModelTask(void);
void loadPcLevel(s32 n);

#endif /* DH2_GAME_3DE84_H */
