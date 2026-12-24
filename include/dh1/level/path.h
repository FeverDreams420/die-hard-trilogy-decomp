#ifndef DH1_LEVEL_PATH_H
#define DH1_LEVEL_PATH_H

/* Path table between nodes, and steps along it (src/dh1/level/path.c). */

#include "common.h"
#include "dh1/object.h"
#include "dh1/world.h"

extern PathNode *D_800A3084;
extern u8 *D_800A340C;
extern s16 D_800A3464;
extern s16 D_800A7F98[];

void func_800390B8(void);
s16 func_80039458(Unk80045164 *obj);
void func_80039518(Unk80045EF4 *obj);
void func_80039584(Unk80045164 *obj);
s16 func_800395C0(s16 a, s16 b);
void func_8003961C(void);

#endif /* DH1_LEVEL_PATH_H */
