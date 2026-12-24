#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/vec.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/spawn.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/name_entry.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/results.h"
#include "dh1/ui/text.h"

extern char D_8007B41C[];
extern char D_8007B42C[];
extern SVECTOR D_800A2B74;
extern char D_800A2B8C[];
extern char D_800A2B9C[];
extern char D_800A2BA8[];
extern void drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
struct Task *func_80021358(void (*fn)(), s16 flags, s16 size);
void removeCurrentTask(void);
extern void *D_800A3154;
extern int lerp12(s32 a, s32 b, s32 t);
s16 advanceAnim(Anim *anim);

#ifdef NON_MATCHING
s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
#endif

extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);
extern void func_80049820(u32);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/results", D_8007B41C);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/results", D_8007B42C);

typedef struct {
    SVECTOR pos[6];
    SVECTOR unk30[6];
    SVECTOR rot[6];
    SVECTOR out[6];
    Unk8005E91C_Anim anim[6];
    s16 unk1E0[6];
    s16 state[6];
    s16 unk1F8[6];
    s16 unk204;
    s16 unk206;
    u8 pad208[2];
    s16 unk20A;
    s16 unk20C[6];
} Unk8005E91C;

void func_8005E55C(void) {
    Unk8005E91C *obj = (Unk8005E91C *)gCurTask->vals;
    SVECTOR offset = { 0, 0, -3200, 0 };
    SVECTOR zero = { 0, 0, 0, 0 };
    SVECTOR pos;
    s16 alive;
    s16 i;
    s16 fade;
    s16 t;
    s16 id;
    s16 z;
    u32 *ot;

    fade = 0;
    t = 0;
    alive = 0;
    i = 5;
    do {
        if (obj->state[i] != 5) {
            alive = -1;
            switch (obj->state[i]) {
            case 0:
                t = obj->unk1E0[i] += 0x48;
                fade = lerp12(0, 0xFE5, (s16)t);
                if (obj->unk1E0[i] > 0x1000) {
                    obj->state[i] = 2;
                    id = 0x26;
                    if (obj->unk20C[i] == 2) {
                        id = 0x1D;
                    } else if (obj->unk20C[i] == 0) {
                        id = 0x28;
                    }
                    setAnim((Anim *)&obj->anim[i], id, 0, 0xF6, 8);
                }
                advanceAnim((Anim *)&obj->anim[i]);
                break;
            case 2:
                t = 0x1000;
                fade = 0x1000;
                advanceAnim((Anim *)&obj->anim[i]);
                break;
            case 3:
                obj->rot[i].vx = stepTowards(obj->rot[i].vx, -0x400, 0x10);
                obj->rot[i].vy = stepAngleTowards(obj->rot[i].vy, 0, 0x10);
                obj->rot[i].vz += 0x40;
                obj->unk1F8[i] += 0x20;
                t = 0x1000;
                obj->unk30[i].vy -= 6;
                if (obj->pos[i].vy < 0) {
                    obj->state[i] = 5;
                }
                fade = 0x1000;
                if (advanceAnim((Anim *)&obj->anim[i]) != 0) {
                    obj->state[i] = 5;
                }
                break;
            case 4:
                t = obj->unk1E0[i] += 0x48;
                fade = lerp12(0x1000, 0, (s16)t - 0x1000);
                if ((s16)fade == 0) {
                    obj->state[i] = 5;
                }
                advanceAnim((Anim *)&obj->anim[i]);
                break;
            }
            lerpVec3(&obj->out[i].vx, &obj->pos[i].vx, t, &pos.vx);
            z = func_8002501C(&pos, &obj->rot[i], fade, 0, (Anim *)&obj->anim[i]);
            if (D_800A326C > 8 && z > 7) {
                ot = gCurOt + D_800A326C;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        }
    } while (i-- != 0);
    if (alive == 0) {
        removeCurrentTask();
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B74);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B7C);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B80);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B84);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B88);

void func_8005E91C(Unk8005E91C *obj, s16 idx, s16 arg2) {
    SVECTOR v = D_800A2B74;

    obj->pos[idx].vx = idx * 600 - 2100;
    obj->pos[idx].vy = 0;
    obj->pos[idx].vz = obj->unk20A;
    obj->rot[idx].vx = 0;
    obj->rot[idx].vy = randRange(0x1000);
    obj->rot[idx].vz = 0;
    obj->state[idx] = 0;
    obj->unk1E0[idx] = randRange(0x800);
    obj->unk1F8[idx] = 0;
    func_80043E14(&obj->rot[idx], &v, &obj->pos[idx], &obj->out[idx]);
    func_80024D00((Obj80024D00 *)&obj->anim[idx]);
    func_80024B28((Obj80024D00 *)&obj->anim[idx], arg2);
    setAnim(&obj->anim[idx], 7, func_80024D64(7), 0xF6, 8);
    obj->anim[idx].unk1C = 0;
    obj->anim[idx].unk14 = 0;
    obj->unk20C[idx] = arg2;
}

typedef struct {
    u8 pad0[0x204];
    s16 unk204;
    s16 unk206;
    u8 pad208[2];
    s16 unk20A;
} Unk8005EA78;

typedef struct {
    u8 pad[0x1C];
    Unk8005EA78 *data;
} Unk8005EA78_Task;
extern void func_8005E91C();

s32 func_8005EA78(s16 a, s16 b) {
    Unk8005EA78_Task *task;
    Unk8005EA78 *obj;
    s16 i;
    s16 n;

    task = (Unk8005EA78_Task *)createTask(func_8005E55C, 9, 0x218);
    i = 5;
    if (task != NULL) {
        obj = task->data;
        obj->unk20A = a;
        while (1) {
            func_8005E91C(obj, i, b);
            n = i--;
            if (n == 0) break;
        }
        obj->unk206 = 0;
        obj->unk204 = 0;
        return (s32)obj;
    }
    return 0;
}

typedef struct {
    u8 pad0[0xC0];
    u8 unkC0[6][0x30];
    s16 unk1E0[6];
    s16 state[6];
} Unk8005EB14_Item;

typedef struct {
    s32 pad0;
    Unk8005EB14_Item *items[3];
} Unk8005EB14;

void func_8005EB14(void) {
    Unk8005EB14 *obj = (Unk8005EB14 *)gCurTask->vals;
    Unk8005EB14_Item *item;
    s16 i;
    s16 j;

    i = 2;
    do {
        item = obj->items[i];
        j = 5;
        do {
            if (item->state[j] == 2) {
                item->state[j] = 4;
                setAnim(item->unkC0[j], 7, func_80024D64(7), 0xF6, 8);
            }
        } while (j-- != 0);
    } while (i-- != 0);
}

void func_8005EBF4(s16 arg0) {
    s16 v = 600;
    s16 i = 2;
    Unk800A317CVals *vals = gCurTask->vals;

    do {
        vals->vals[i] = func_8005EA78(v, arg0);
        v -= 600;
    } while (i--);
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk8005EC74;

void func_8005EC74(void) {
    Unk8005EC74 *d = (Unk8005EC74 *)gCurTask->vals;

    d->unk2 = stepTowards(d->unk2, 0xC00, 0x40);
    func_80062F8C(d->unk0, d->unk2);
    d->unk0 += 8;
    func_800627B8();
    func_8004983C();
    func_800544F8(160, 34, D_801D2068.score, 0x600, 1200, D_800A2A48, D_800A2A30, 8);
    if (D_800A2F54 == 6) {
        if (D_800A346C == 1 || D_800A346C == 5) {
            removeTasksByFlags(8);
            D_800A3114 = 2;
            gCurTask->func = func_80063E0C;
        } else {
            D_800A3114 = 0;
            D_800A2F54 = 7;
            func_80052E18(3);
        }
    }
}

void func_8005ED94(void) {
}

typedef struct {
    u8 c[4];
} Color4;
extern Color4 D_800A2B7C;
extern Color4 D_800A2B80;
extern Color4 D_800A2B84;
extern Color4 D_800A2B88;

typedef struct {
    u8 pad0[0x22];
    s16 unk22;
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x18];
    s16 unk46;
    s16 unk48;
} Unk8005ED9C;

void func_8005ED9C(Unk8005ED9C *p) {
    Color4 top = D_800A2B7C;
    Color4 bottom = D_800A2B80;
    Color4 top2 = D_800A2B84;
    Color4 bottom2 = D_800A2B88;
    s16 w;
    s16 h;
    s32 n;

    n = p->unk46 / 100;
    if (n < 10) {
        D_800A2B8C[1] = n + '0';
        D_800A2B8C[4] = '\0';
    } else {
        D_800A2B8C[1] = p->unk46 / 1000 + '0';
        D_800A2B8C[2] = p->unk46 / 100 % 10 + '0';
        D_800A2B8C[4] = '0';
        D_800A2B8C[5] = '\0';
    }
    if (p->unk48 < 0x100) {
        p->unk48 += 20;
        if (p->unk48 >= 0x100) {
            top.c[0] = 0xFF;
            top.c[1] = 0xFF;
            top.c[2] = 0xFF;
            bottom.c[0] = 0xFF;
            bottom.c[1] = 0xFF;
            bottom.c[2] = 0xFF;
            p->unk48 = 0x100;
            drawText(160, 96, D_800A2B8C, 0xEA6, 600, top.c, bottom.c);
        }
    } else {
        p->unk48 = 0x100;
        drawText(160, 96, D_800A2B8C, 0xEA6, 600, top2.c, bottom2.c);
    }
    w = 0x75300 / p->unk48;
    h = 0x38400 / p->unk48;
    if (p->unk2C == 1) {
        drawText(160, 72, D_8007B41C, w, h, top.c, bottom.c);
        p->unk2A = 100 - p->unk22;
    }
}

char D_800A2B8C[8] = "X100";

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B94);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B98);

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    s16 pad4A;
    s16 unk4C;
} Unk8005F098;

void func_8005F098(Unk8005F098 *p) {
    Color4 top = D_800A2B7C;
    Color4 bottom = D_800A2B80;
    Color4 unused0 = D_800A2B84;
    Color4 unused1 = D_800A2B88;
    s16 w;
    s16 h;

    if (p->unk48 <= 0x300) {
        p->unk48 += 0x20;
        w = 0x75300 / p->unk48;
        h = 0x38400 / p->unk48;
        if (p->unk4C == 1) {
            drawText(160, 72, D_8007B41C, w, h, top.c, bottom.c);
        }
    }
}

typedef struct {
    u8 pad0[4];
    Unk8005E91C *subs[6];
    s16 unk1C;
    s16 unk1E;
    u8 pad20[2];
    s16 unk22;
    u8 pad24[0x10];
    s16 unk34;
    u8 pad36[0xA];
    s16 unk40;
    u8 pad42[2];
    s16 unk44;
} Unk8005F1F0;

void func_8005F1F0(Unk8005F1F0 *obj) {
    Unk8005E91C *sub;
    s32 params[6];
    s16 n;
    s16 idx;

    if (obj->unk1E < 0 && obj->unk22 != obj->unk44) {
        obj->unk1E = 1;
        n = obj->unk22 * 18 / 100;
        obj->unk1C = n;
        sub = obj->subs[n / 6];
        obj->unk34 = idx = n % 6;
        if (sub->state[idx] != 3) {
            params[0] = (s16)randRange(3) + 41;
            params[1] = 0x2000;
            params[2] = ((s16)randRange(5) << 10) - 0x800;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            params[0] = 0x11;
            params[1] = 0x17D0;
            params[2] = ((s16)randRange(5) << 10) - 0x800;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            sub->state[idx] = 3;
            sub->unk1F8[idx] = 0x800;
            sub->unk30[idx].vx = randRange(0x40) - 0x20;
            sub->unk30[idx].vz = randRange(0x40) - 0x20;
            sub->unk30[idx].vy = 0xC0;
            setAnim(&sub->anim[idx], 0x1C, 0, 0xF6, 8);
            sub->anim[idx].unk14 = 1;
            func_80060A80((Vec3s *)&sub->pos[idx], 0, 0);
        }
        obj->unk40 = 0;
        obj->unk22++;
    }
}

typedef struct {
    u8 pad0[0x2A];
    s16 value;
    u8 pad2C[0x1C];
    s16 unk48;
    s16 size;
} Unk8005F438;
extern Color4 D_800A2B94;
extern Color4 D_800A2B98;

void func_8005F438(Unk8005F438 *p) {
    Color4 top = D_800A2B94;
    Color4 bottom = D_800A2B98;
    s32 params[6];
    s32 w;
    s32 h;

    if (p->size < 0x150) {
        p->size += 0x10;
        if (p->size >= 0x100) {
            top.c[0] = 0xFF;
            top.c[1] = 0xFF;
            top.c[2] = 0xFF;
            bottom.c[0] = 0xFF;
            bottom.c[1] = 0xFF;
            bottom.c[2] = 0xFF;
        }
        if (p->size == 0x100) {
            params[0] = 0x1B;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
        }
    } else {
        p->unk48 = 0x100;
    }
    w = 0x271000 / p->size;
    h = 0xAF000 / p->size;
    drawNumber(0xA0, 0x8C, p->value, w, h, top.c, bottom.c);
    if (p->value == 100) {
        drawText(0x104, 0x8C, D_800A2B9C, w / 3, h / 2, top.c, bottom.c);
    } else {
        drawText(0xF0, 0x8C, D_800A2B9C, w / 3, h / 2, top.c, bottom.c);
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B9C);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2BA0);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2BA4);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2BA8);

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad2C[0x1E];
    s16 unk4A;
} Unk8005F688;

void func_8005F688(Unk8005F688 *p) {
    Color4 top = D_800A2B94;
    Color4 bottom = D_800A2B98;

    if (p->unk4A >= 0x30) {
        p->unk4A -= 0x10;
        if (p->unk4A >= 0x30) {
            drawNumber(160, 140, p->unk2A, 0x271000 / p->unk4A, 0xAF000 / p->unk4A, top.c, bottom.c);
        }
    }
}

typedef struct {
    u8 pad0[0x38];
    s32 value;
} Unk8005F790;
extern Color4 D_800A2BA0;
extern Color4 D_800A2BA4;

void func_8005F790(Unk8005F790 *p) {
    Color4 top1 = D_800A2BA0;
    Color4 bottom1 = D_800A2BA4;
    Color4 top2 = D_800A2B84;
    Color4 bottom2 = D_800A2B88;

    drawText(83, 198, D_800A2BA8, 0xC00, 1200, top1.c, bottom1.c);
    drawNumber(237, 198, p->value, 0xC00, 1200, top2.c, bottom2.c);
}

typedef struct {
    u8 pad0[0x38];
    u32 unk38;
    u32 unk3C;
} Unk8005F880;

void func_8005F880(Unk8005F880 *arg0) {
    if (arg0->unk38 != 0) {
        if (arg0->unk38 < arg0->unk3C) {
            func_80049820(arg0->unk38);
            arg0->unk38 = 0;
        } else {
            func_80049820(arg0->unk3C);
            arg0->unk38 -= arg0->unk3C;
        }
    }
}

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad2C[0xC];
    u32 unk38;
    u32 unk3C;
    u8 pad40[6];
    s16 unk46;
} Unk8005F8F0;

void func_8005F8F0(Unk8005F8F0 *obj) {
    obj->unk38 = obj->unk2A * obj->unk46;
    obj->unk3C = obj->unk38 >> 6;
    if (obj->unk3C == 0) {
        obj->unk3C = 1;
    }
}

void func_8005F92C(void) {
    if (D_800A30DC & 8) {
        drawText(160, 226, D_8007B42C, 0x320, 0x12C, D_800A2A3C, D_800A2A30);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x1A];
    u16 unk1E;
    u8 pad20[2];
    s16 unk22;
    u8 pad24[2];
    u16 unk26;
    s16 unk28;
    u8 pad2A[2];
    s16 unk2C;
    u8 pad2E[2];
    s16 unk30;
    u8 pad32[6];
    s32 unk38;
    u8 pad3C[6];
    s16 unk42;
    s16 unk44;
    u8 pad46[2];
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[2];
    s32 unk50;
} Unk8005F98C;
extern Color4 D_800A2BB0;
extern Color4 D_800A2BB4;
extern Color4 D_800A2BB8;

void func_8005F98C(void) {
    Unk8005F98C *self = (Unk8005F98C *)gCurTask->vals;
    Color4 c0 = D_800A2BB0;
    Color4 c1 = D_800A2BB4;
    Color4 c2 = D_800A2BB8;
    Color4 c3 = D_800A2B80;
    Color4 c4 = D_800A2B94;
    Color4 c5 = D_800A2B98;
    s32 params[6];
    s16 s;
    func_80062F8C(self->unk0, self->unk2);
    self->unk0 += 8;
    func_800627B8();
    func_8004983C();
    func_800544F8(0xA0, 0x22, D_801D2068.score, 0x600, 0x4B0, D_800A2A48, D_800A2A30, 8);
    if (D_800A2F54 == 6) {
        func_8005F92C();
        if (*gPadPressed & 0x800) {
            D_801D2068.score = self->unk50;
            D_801D2068.pendingScore = 0;
            func_8005EB14();
            gCurTask->func = func_8005EC74;
        }
    }
    switch (self->unk42) {
    case 4:
        self->unk48 = 0x10;
        s = D_800854C0[((self->unk30 << 5) + 0x400) & 0xFFF];
        s = abs(s);
        c4.c[0] = lerp12(0xC8, c4.c[0], s);
        c4.c[1] = lerp12(0, c4.c[1], s);
        c4.c[2] = lerp12(0, c4.c[2], s);
        s = D_800854C0[((self->unk30 << 5) + 0x800) & 0xFFF];
        s = abs(s);
        c5.c[0] = lerp12(0xC8, c5.c[0], s);
        c5.c[1] = lerp12(0, c5.c[1], s);
        c5.c[2] = lerp12(0, c5.c[2], s);
        switch (D_800A346C) {
        case 5:
            drawText(0xA0, 0x44, "GAME COMPLETION", 0x5DC, 0x3E8, c3.c, c2.c);
            goto draw;
        case 0:
        case 4:
            drawText(0xA0, 0x44, "LEVEL COMPLETION", 0x5DC, 0x3E8, c3.c, c2.c);
        draw:
            drawText(0xA0, 0x78, D_800A2BA8, 0x1388, 0x960, c4.c, c5.c);
            break;
        default:
            drawText(0xA0, 0x78, "GAME OVER", 0x753, 0x7D0, c0.c, c1.c);
            break;
        }
        self->unk2 = stepTowards(self->unk2, 0x400, 0x40);
        if (self->unk30-- < 0) {
            self->unk1E = 1;
            self->unk42 = 0;
            self->unk30 = 10;
            self->unk48 = 0x10;
        }
        break;
    case 0:
        func_8005ED9C((Unk8005ED9C *)self);
        self->unk2 = stepTowards(self->unk2, 0x400, 0x40);
        if (self->unk30-- < 0) {
            self->unk42 = 5;
            self->unk30 = 14;
            self->unk4A = 0x30;
        }
        break;
    case 5:
        func_8005ED9C((Unk8005ED9C *)self);
        func_8005F438((Unk8005F438 *)self);
        self->unk2 = stepTowards(self->unk2, 0x400, 0x40);
        if (self->unk30-- < 0) {
            self->unk1E = 1;
            self->unk42 = 1;
        }
        break;
    case 1:
        self->unk1E--;
        self->unk2 = stepTowards(self->unk2, 0x400, 0x40);
        func_8005F1F0((Unk8005F1F0 *)self);
        func_8005ED9C((Unk8005ED9C *)self);
        func_8005F438((Unk8005F438 *)self);
        func_8005F8F0((Unk8005F8F0 *)self);
        func_8005F790((Unk8005F790 *)self);
        if (self->unk22 == self->unk44) {
            self->unk42 = 2;
            self->unk30 = 10;
        }
        break;
    case 2:
        func_8005ED9C((Unk8005ED9C *)self);
        func_8005F438((Unk8005F438 *)self);
        func_8005F790((Unk8005F790 *)self);
        self->unk2 = stepTowards(self->unk2, 0x400, 0x40);
        if (self->unk30-- < 0) {
            func_8005EB14();
            self->unk1E = 1;
            self->unk42 = 3;
            self->unk30 = 10;
            self->unk22 = 0;
            self->unk4C = self->unk2C;
            switch (self->unk2C) {
            case 0:
                func_8005EBF4(2);
                self->unk2C = 1;
                self->unk44 = self->unk26;
                break;
            case 1:
                if (self->unk28 != 0) {
                    func_8005EBF4(0);
                    self->unk2C = 2;
                    self->unk44 = self->unk28;
                } else {
                    self->unk2C = 3;
                }
                break;
            case 2:
                self->unk2C = 3;
                break;
            }
        }
        break;
    case 3:
        func_8005F098((Unk8005F098 *)self);
        func_8005F688((Unk8005F688 *)self);
        if (self->unk2C == 3) {
            self->unk2 = stepTowards(self->unk2, 0xC00, 0x40);
        }
        if (self->unk38 != 0) {
            params[0] = 0x1F;
            params[1] = 0x1000;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_8005F880((Unk8005F880 *)self);
            func_8005F790((Unk8005F790 *)self);
            return;
        }
        if (self->unk30-- < 0) {
            if (self->unk2C != 3) {
                params[0] = 7;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                func_8004FB78(params);
                self->unk42 = 0;
                self->unk30 = 10;
                self->unk48 = 0x10;
                return;
            }
            gCurTask->func = func_8005EC74;
        }
        break;
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2BB0);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2BB4);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2BB8);

void func_80060064(u8 shade) {
    TILE *tile = gNextPrim;
    DR_MODE *mode;
    u32 *ot;

    tile->x0 = 0;
    tile->y0 = 0;
    tile->w = 0x1FF;
    tile->h = 0xFF;
    SetTile(tile);
    tile->r0 = shade;
    tile->g0 = shade;
    tile->b0 = shade;
    SetSemiTrans(tile, 1);
    ot = gCurOt + 1;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, tile++);
    }
    mode = (DR_MODE *)tile;
    SetDrawMode(mode, 1, 1, GetTPage(0, 2, 0, 0), NULL);
    ot = gCurOt + 1;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, mode++);
    }
    gNextPrim = mode;
}

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80060168;

void func_80060168(void) {
    Unk80060168 *obj = (Unk80060168 *)gCurTask->vals;

    func_80060064(obj->unk32);
    obj->unk32 -= 0x20;
    if (obj->unk32 < 0) {
        removeCurrentTask();
    }
}

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80060200;

void func_800601C4(void) {
    ((Unk80060200 *)gCurTask->vals)->unk32 = 0xFF;
    gCurTask->func = func_80060168;
    func_80060168();
}

void func_80060200(void) {
    Unk80060200 *data = (Unk80060200 *)gCurTask->vals;
    TILE *tile = gNextPrim;
    s16 w, h;
    u32 *ot;

    data->unk32 += 0x100;
    w = lerp12(0, D_800A3334 / 2, data->unk32);
    h = lerp12(0, D_800A33C4 / 2, data->unk32);
    tile->w = w * 2;
    tile->h = h * 2;
    tile->x0 = D_800A3334 / 2 - w;
    tile->y0 = D_800A33C4 / 2 - h;
    SetTile(tile);
    tile->r0 = 0;
    tile->g0 = 0;
    tile->b0 = 0;
    ot = gCurOt + 1;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, tile++);
    }
    gNextPrim = tile;
    if (data->unk32 > 0x1068) {
        D_800A3114 = 2;
    }
}

void func_80060348(void) {
    ((Unk80060200 *)gCurTask->vals)->unk32 = 0;
    gCurTask->func = func_80060200;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x18];
    s16 unk1C;
    u8 pad1E[4];
    s16 unk22;
    u8 pad24[2];
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    u8 pad32[2];
    s16 unk34;
    u8 pad36[2];
    s32 unk38;
    u8 pad3C[4];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    u8 pad48[8];
    s32 unk50;
} Unk80060370;

void func_80060370(void) {
    Unk80060370 *obj = (Unk80060370 *)gCurTask->vals;

    D_800A2FEC = 0;
    createTask(func_8003E85C, 1, 0x2C);
    D_800A30EC = -1;
    D_800A305C[0] = 0;
    D_800A305C[1] = 0;
    func_80063DEC();
    obj->unk2 = 8000;
    obj->unk0 = 0;
    if (D_800A346C == 2) {
        createTask(func_80063D8C, 3, 0xE);
        D_800A3114 = 2;
        gCurTask->func = func_800619C8;
        return;
    }
    obj->unk1C = 0;
    obj->unk30 = 50;
    if (D_800A34AC != 0) {
        obj->unk26 = 100 - (D_800A2EE8 * 100) / D_800A34AC;
    } else {
        obj->unk26 = 100;
    }
    obj->unk28 = 0;
    obj->unk40 = -1;
    obj->unk38 = 0;
    obj->unk46 = ((s16)D_8007C268[D_800A307C].unk0 + 1) * 100;
    obj->unk50 = D_801D2068.score + D_801D2068.pendingScore;
    obj->unk50 += (100 - obj->unk26) * obj->unk46;
    obj->unk22 = 0;
    obj->unk2C = 1;
    obj->unk2E = 1;
    obj->unk2A = -1;
    obj->unk34 = -1;
    obj->unk44 = obj->unk26;
    obj->unk42 = 4;
    func_8005EBF4(2);
    gCurTask->func = func_8005F98C;
    func_8005F98C();
}

typedef struct {
    SVECTOR pos;
    s16 dist[16];
    s16 angle[16];
    s16 speed[16];
    s16 pad68[16];
    s16 size[16];
    s16 grow[16];
    s16 rot[16];
    s16 spin[16];
    s16 time;
    s16 pad10A;
    s16 unk10C;
    u8 pad10E[0xA];
    s16 vx;
    s16 pad11A;
    s16 vz;
} Obj8006057C;

void func_8006057C(void) {
    Unk8004A7E8_Prim *prim = gNextPrim;
    Obj8006057C *obj = (Obj8006057C *)gCurTask->vals;
    s32 end = D_800AA8EC[gFrameIndex].end;
    Unk8004A7E8_Prim *p;
    Unk8004A7E8_Prim *q;
    u8 *tex;
    u32 *ot;
    s16 sxy[2];
    s32 otz;
    s32 shade;
    s16 size;
    s16 z;
    s16 a;
    s32 s;
    s32 c;
    s32 x;
    s32 y;
    s16 i;

    obj->unk10C += 0x20;
    SetRotMatrix(&D_801C0B64);
    end -= 0x320;
    SetTransMatrix(&D_801C0B64);
    otz = RotTransPers(&obj->pos, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    D_800A326C = otz;
    z = otz;
    if (sxy[0] >= -100 && sxy[0] <= 420) {
        obj->time += 0x20;
        if (obj->time > 0x280) {
            removeCurrentTask();
            return;
        }
        if (D_800A326C > 0x40 && D_800A326C < 0x9FF && !(D_800A3394 & 0xFFFFE000)) {
            D_800A326C -= 0x40;
            shade = 0x80;
            if (obj->time > 0x180) {
                shade = (u32)(0x280 - obj->time) >> 1;
            }
            i = 15;
            p = prim;
            do {
                size = (obj->size[i] * D_800A33B4) / z;
                x = (D_800854C0[obj->angle[i] & 0xFFF] * obj->dist[i] * 4) >> 16;
                y = (D_800854C0[(obj->angle[i] + 0x400) & 0xFFF] * obj->dist[i] * 4) >> 16;
                x = (x * D_800A33B4) / D_800A326C;
                y = (y * D_800A33B4) / D_800A326C;
                p->x0 = x + sxy[0];
                p->y0 = y + sxy[1];
                a = obj->rot[i];
                s = (D_800854C0[a & 0xFFF] * size) >> 12;
                c = (D_800854C0[(a + 0x400) & 0xFFF] * size) >> 12;
                obj->rot[i] = a + obj->spin[i];
                if ((s32)prim < end) {
                    p->x1 = s + p->x0;
                    p->y1 = c + p->y0;
                    p->x2 = p->x0 - s;
                    p->y2 = p->y0 - c;
                    p->x3 = c + p->x0;
                    p->y3 = p->y0 - s;
                    p->x0 = p->x0 - c;
                    p->y0 = s + p->y0;
                    tex = D_800A3154;
                    p->uvc0 = *(u32 *)(tex + 0xCE4);
                    p->uvt1 = *(u32 *)(tex + 0xCF8);
                    p->uv2 = *(u16 *)(tex + 0xCEC);
                    *(s16 *)&p->uv3 = *(u16 *)(tex + 0xCF0);
                    setcode(p, 0x2C);
                    setlen(p, 9);
                    p->r0 = shade;
                    p->g0 = shade;
                    p->b0 = shade;
                    setSemiTrans(p, 1);
                    ot = gCurOt + D_800A326C;
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        q = p++;
                        prim++;
                        AddPrim(ot, q);
                    }
                }
                obj->dist[i] += obj->speed[i] * 3;
                obj->size[i] += obj->grow[i] * 3;
                if (obj->speed[i] != 0 && obj->time > 0x180) {
                    obj->speed[i]--;
                }
            } while (i--);
            gNextPrim = prim;
            obj->pos.vx += obj->vx;
            obj->pos.vz += obj->vz;
        }
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 size[16];
    s16 rotA[16];
    s16 life[16];
    s16 velX[16];
    s16 velY[16];
    s16 velZ[16];
    s16 rotB[16];
    s16 spin[16];
    s16 unk108;
    s16 pad10A;
    s16 unk10C;
    s16 pad10E[5];
    s16 dx;
    s16 pad11A;
    s16 dz;
    s16 pad11E;
} Unk80060A80_Data;

void func_80060A80(Vec3s *pos, s16 angle, s16 speed) {
    struct Task *t;
    Unk80060A80_Data *d;
    s16 i;

    if (D_800A2F0C == 11) {
        t = func_80021358(func_8006057C, 3, 0x120);
    } else {
        t = func_80021454(gCurTask, func_8006057C, 3, 0x120);
    }
    if (t != NULL) {
        d = (Unk80060A80_Data *)t->vals;
        d->unk108 = 0;
        d->unk10C = 0x140;
        d->dx = (D_800854C0[angle & 0xFFF] * speed) >> 12;
        d->dz = (D_800854C0[(u16)(angle + 0x400) & 0xFFF] * speed) >> 12;
        d->x = pos->x;
        d->y = pos->y;
        d->z = pos->z;
        i = 15;
        do {
            d->size[i] = randRange(0x10) + 0x10;
            d->rotA[i] = randRange(0x1000);
            d->rotB[i] = randRange(0x1000);
            d->spin[i] = randRange(0x40) - 0x20;
            d->life[i] = randRange(4) + 6;
            d->velX[i] = randRange(0x40) - 0x20;
            d->velY[i] = randRange(0x30) + 0x20;
            d->velZ[i] = randRange(2) + 1;
        } while (i--);
    }
}
