#ifndef DH2_ENGINE_TASK_COUNT_H
#define DH2_ENGINE_TASK_COUNT_H

/* Tasks run in this frame, as engine/system.c counts them: a word. The debug view
 * in game_46C30.c reads and clears only the low half (game_46C30.h). */

#include "common.h"

extern s32 gTaskCount;

#endif /* DH2_ENGINE_TASK_COUNT_H */
