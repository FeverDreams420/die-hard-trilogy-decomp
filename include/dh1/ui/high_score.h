#ifndef DH1_UI_HIGH_SCORE_H
#define DH1_UI_HIGH_SCORE_H

/* High-score table and the title scene's characters (src/dh1/ui/high_score.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/menu.h"
#include "dh1/object.h"

extern Unk80085388 D_80085388[];
extern s16 D_800854C0[];
extern s16 D_800874C0[];

s16 func_80060C3C(Unk80060C3C_Table *t, u32 score, char *name);
void func_800619C8(void);
int func_80061A30(short i);
s16 func_80061A58(SVECTOR *pos);
void func_80061C90(s16 arg0, s16 arg1);
void func_80061FF4(s32 arg0, s16 arg1, s16 arg2);
void func_800620A8(SVECTOR *pos, s32 size, s32 scale, u16 arg3, s16 arg4);
void func_800627B8(void);

#endif /* DH1_UI_HIGH_SCORE_H */
