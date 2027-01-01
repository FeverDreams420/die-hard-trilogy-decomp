#ifndef DH1_LEVEL_PATH_H
#define DH1_LEVEL_PATH_H

/* Path table between nodes, and steps along it (src/dh1/level/path.c). */

#include "common.h"
#include "dh1/object.h"
#include "dh1/world.h"

typedef struct {
    s16 node;
    s16 dist;
} PathStep;

extern PathNode *gPathNodes;
extern u8 *gPathTable;
extern s16 gSpecialNodeCount;
extern s16 gSpecialNodes[];
extern s16 gPathMark;
extern PathStep gPathQueue[];

void buildPathTable(void);
s16 getActorNode(Actor *obj);
void updateVelocity(Actor *obj);
void updateActor(Actor *obj);
s16 easeStep(s16 a, s16 b);
void deathTask(void);

#endif /* DH1_LEVEL_PATH_H */
