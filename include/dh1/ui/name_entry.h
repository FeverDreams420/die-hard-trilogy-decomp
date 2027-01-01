#ifndef DH1_UI_NAME_ENTRY_H
#define DH1_UI_NAME_ENTRY_H

/* High-score name entry (src/dh1/ui/name_entry.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"

/* Task data of the high-score name entry: a wheel of 26 letters with the
 * player in the middle and the letters picked so far lined up behind. */
typedef struct {
    s16 camAngle;
    s16 camHeight;
    s32 score;
    Anim letterAnim;
    Anim playerAnim;
    Anim anim2;
    Anim pickedAnims[8];
    struct {
        s16 dist;
        s16 angle;
        s32 pad4;
    } picked[8];
    s16 playerAngle;
    s16 playerTurn;
    s16 turnSpeed;
    s16 letterScale[26];
    u8 taken[26];
    u8 nodding[26];
    char name[8];
    s16 pickedFacing[8];
    s16 length;
    s16 state;
    s16 wheelRadius;
    s16 letterCount; /* only written */
    s16 introTimer;
    s16 pickedRadius;
    s16 letterTime[26];
    s16 camHeightTarget; /* only written: nameEntryTask uses 0x800. DH3 moves camHeight towards it. */
    s16 timer;
} NameEntry;

extern SVECTOR gStageCenter;
extern s16 gStageCenterDepth;
extern SVECTOR gTempPos2;
extern s16 gSpotX;
extern s16 gSpotZ;

void setOrbitCamera(s16 a, s16 b);
void spotlightInitTask(void);
void resetSpotlight(void);
void nameEntryInitTask(void);

extern struct Task *volatile gNameEntryTask;
extern s16 gSpotY;

#endif /* DH1_UI_NAME_ENTRY_H */
