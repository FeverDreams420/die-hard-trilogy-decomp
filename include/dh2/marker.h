#ifndef DH2_MARKER_H
#define DH2_MARKER_H

#include "psyq/libgte.h"

/* Data of the task gTaskPtrs[22], which draws markers over targets. Each frame
 * addThreat adds up to 16 targets (points, dists, ids: position, distance and
 * task id); drawThreatArrow points to lockPos from the edge of the screen after
 * it has been off screen for 15 calls. */
typedef struct {
    s16 posX;
    s16 posY;
    s16 posZ;
    u8 pad6[2];
    SVECTOR points[16];
    s16 count;
    s16 dists[16];
    s16 zoom;
    s16 hold;
    s32 lockedId;
    s32 ids[16];
    SVECTOR lockPos;
    s16 unkFC;
} Threats;

#endif /* DH2_MARKER_H */
