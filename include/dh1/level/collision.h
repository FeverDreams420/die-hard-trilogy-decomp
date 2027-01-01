#ifndef DH1_LEVEL_COLLISION_H
#define DH1_LEVEL_COLLISION_H

/* Collision (src/dh1/level/collision.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/vec.h"
#include "dh1/world.h"

extern short gDynamicColliderCount;
extern Collider *gStaticColliders;
extern s32 *gColliderGrid;
extern Collider *gDynamicColliders[];
extern s16 gSightSteps[];
extern s16 gStaticColliderCount;

extern struct {
    char pad0[0x1C];
    ColliderList *list;
} *gCollisionTask;

void addActorCollider();
void createCollisionTask(void);
void loadStaticColliders(void *file);
void collideStatic(Collider *probe);
void collideDynamic(Collider *probe);
s16 hasLineOfSight(SVECTOR *from, SVECTOR *to, s32 strict);
void drawColliderBox(Collider *o, s16);
void drawStaticColliders(SVECTOR *pos);
void drawDynamicColliders(void);
void drawPathNode(s16 n, s16 side);
int isBlocked(SVECTOR *pos, s16 size);
void addDynamicCollider(Collider *o);

#endif /* DH1_LEVEL_COLLISION_H */
