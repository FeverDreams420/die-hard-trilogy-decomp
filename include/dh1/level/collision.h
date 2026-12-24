#ifndef DH1_LEVEL_COLLISION_H
#define DH1_LEVEL_COLLISION_H

/* Collision (src/dh1/level/collision.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/vec.h"
#include "dh1/world.h"

extern short D_800A2F3C;
extern Collider *D_800A300C;
extern s32 *D_800A32B4;
extern Collider *D_800A5E90[];
extern struct {
    char pad0[0x1C];
    ColliderList *list;
} *D_801F7D28;

void func_80041104();
void func_800411E4(void);
void func_800418DC(void *file);
void func_80041C48(Collider *probe);
void func_80042570(Collider *probe);
s16 func_80042DD0(SVECTOR *from, SVECTOR *to, s32 strict);
void func_800430AC(Collider *o, s16);
void func_80043308(SVECTOR *pos);
void func_800433F4(void);
void func_80043498(s16 n, s16 side);
int func_800436E4(SVECTOR *pos, s16 arg1);
void func_80042538(Collider *o);

#endif /* DH1_LEVEL_COLLISION_H */
