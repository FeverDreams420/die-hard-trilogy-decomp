#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/menu.h"
#include "dh1/object.h"
#include "dh1/psyq.h"
#include "dh1/vec.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/name_entry.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern char D_8007B4AC[];
extern char D_8007B4C0[];
extern SVECTOR D_800A2BC4;
extern SVECTOR D_800A2BCC;
extern s16 D_800A2BDC;
extern char D_800A2BE0[];
extern s16 D_800A3556;
extern void drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern int lerp12(s32 a, s32 b, s32 t);
void changeAnim(Anim *anim, s16 id, s16 time, s16 speed, s16 blend);
s16 advanceAnim(Anim *anim);
s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);

/* Not volatile here, unlike in end.c (docs/tu-map.md). */
extern struct Task *D_801F7D74;

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/name_entry", D_8007B4AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/name_entry", D_8007B4C0);

typedef struct {
    s16 a;
    s16 b;
    u8 pad4[4];
} Unk80062A78_Seg;

typedef struct {
    u8 pad0[0x38];
    Anim anim0;
    u8 pad58[0x40];
    Unk8005E91C_Anim anim[8];
    Unk80062A78_Seg seg[8];
    s16 unk258;
    s16 unk25A;
    u8 pad25C[0x6A];
    u8 unk2C6[8];
    s16 unk2CE[8];
    u16 count;
    s16 mode;
    s16 unk2E2;
    u8 pad2E4[4];
    s16 unk2E8;
} Unk80062A78;

void func_80062A78(void) {
    Unk80062A78 *v = (Unk80062A78 *)gCurTask->vals;
    SVECTOR rot;
    SVECTOR p1;
    SVECTOR off = D_800A2BC4;
    SVECTOR unused = D_800A2BCC;
    SVECTOR p2;
    s16 fade;
    s16 dist;
    s16 r;
    s16 i;
    Unk8005E91C_Anim *a;

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = v->unk258;
    off.vz = -0xC4E;
    func_80043E14(&rot, &off, &D_800A2F04, &D_800A34B4);
    D_800A3544.vx = 0;
    D_800A3544.vz = 0;
    D_800A3544.vy = v->unk25A + rot.vy;
    dist = func_80061A58(&D_800A34B4);
    if (dist < 0xC00) {
        dist = 0xC00;
    }
    r = func_8002501C(&D_800A34B4, &D_800A3544, dist, 0, &v->anim0);
    if (D_800A326C > 8 && r >= 8) {
        u32 *ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
        }
    }
    off.vz = -0xA8C;
    if (v->unk2E8 > 0x10C0) {
        fade = 0x1000 - (v->unk2E2 - 0x10C0) * 8;
        if (fade > 0x1000) {
            fade = 0x1000;
        }
    } else {
        fade = 0x1000;
    }
    i = v->count;
    while (i--) {
        rot.vy += 100;
        func_80043E14(&rot, &off, &D_800A2F04, &p1);
        D_800A34B4.vx = 0;
        D_800A34B4.vy = 0;
        D_800A34B4.vz = v->seg[i].a;
        D_800A3544.vx = 0;
        D_800A3544.vz = 0;
        D_800A3544.vy = v->seg[i].b;
        func_80043E14(&D_800A3544, &D_800A34B4, &D_800A2F04, &p2);
        v->seg[i].a = stepTowards(v->seg[i].a, v->unk2E8, 0x28);
        v->seg[i].b = stepAngleTowards(v->seg[i].b, rot.vy, 0x20);
        if (v->mode == 2) {
            D_800A3544.vy = rot.vy + 0x800;
        } else {
            D_800A3544.vy = angleXZ((Vec3s *)&p1, (Vec3s *)&p2);
        }
        if (distanceXZ((Vec3s *)&p1, (Vec3s *)&p2) > 10) {
            changeAnim((Anim *)&v->anim[i], 7, func_80024D64(7), ((s16)randRange(0x14) + 0x52) * 3, 8);
        } else {
            D_800A3544.vy = rot.vy + 0x800;
            setAnim(&v->anim[i], 0, 0, 0, 8);
        }
        a = &v->anim[i];
        advanceAnim((Anim *)a);
        D_800A3544.vy = v->unk2CE[i] = stepAngleTowards(v->unk2CE[i], D_800A3544.vy, 0xA0);
        dist = fade;
        func_80024B28((Obj80024D00 *)a, (v->unk2C6[i] - 0x41) % D_800A324C);
        r = func_8002501C(&p2, &D_800A3544, dist, 0, (Anim *)a);
        if (D_800A326C > 8 && r >= 8) {
            u32 *ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        func_800620A8(&p2, v->unk2C6[i], 0x400, D_800A3344, 0);
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/name_entry", D_800A2BC4);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/name_entry", D_800A2BCC);

void func_80062F8C(s16 angle, s16 height) {
    D_800A34B4.vx = 0;
    D_800A34B4.vz = 0;
    D_800A34B4.vy = angle;
    D_800A3544.vx = 0;
    D_800A3544.vz = -0x1130;
    D_800A3544.vy = height;
    func_80043E14(&D_800A34B4, &D_800A3544, &D_800A2F04, &gCameraPos);
    func_80028E14((Vec3s *)&D_800A2F04, (Vec3s *)&gCameraPos, (Vec3s *)&gCameraRot);
    if (height > 1500) {
        height = 1500;
    }
    gCameraRot.vx -= lerp12(-0x80, 0x1B8, height);
    func_80070FBC(D_800A3334 / 2, D_800A33C4 / 2);
    SetFogNear(0x7D00, 0x100);
    func_80070FDC(0x100);
    D_800A33B4 = 0x100;
    func_80021BE4();
    gCameraRot.vy = -gCameraRot.vy;
}

/* The high-score name entry: a wheel of 26 letters. */
typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    Unk8005E91C_Anim anim0;
    Unk8005E91C_Anim anim1;
    Unk8005E91C_Anim anim2;
    Unk8005E91C_Anim anims[8];
    struct {
        s16 unk0;
        s16 unk2;
        s32 pad4;
    } unk218[8];
    s16 unk258;
    s16 unk25A;
    s16 unk25C;
    s16 unk25E[26];
    u8 unk292[26];
    u8 unk2AC[26];
    char unk2C6[8];
    s16 unk2CE[8];
    s16 unk2DE;
    s16 unk2E0;
    s16 unk2E2;
    s16 unk2E4;
    s16 unk2E6;
    s16 unk2E8;
    s16 unk2EA[26];
    s16 unk31E;
    s16 unk320;
} Unk80063E0C;

void func_800630D0(void) {
    s16 on;
    SVECTOR rot;
    SVECTOR pos = { 0, 0, 0x780, 0 };
    SVECTOR v;
    SVECTOR selPos;
    s32 sound[6];
    s16 selAngle;
    Unk80063E0C *d;
    Anim *walk;
    s16 sel;
    s16 i;
    s16 n;
    s16 scale;
    s16 z;
    s16 moving;
    s16 r;
    s16 delta;
    s32 adelta;
    s16 step;
    u32 *ot;
    struct Task **tp;

    d = (Unk80063E0C *)gCurTask->vals;
    selAngle = 0;
    sel = -1;
    d->unk320 -= 2;
    if (d->unk320 < 0) {
        D_801F7D74 = NULL;
        gCurTask->func = func_800619C8;
        return;
    }
    drawNumber(0xA0, 0x40, d->unk320 / 90, 0x800, 0x400, D_800A2A3C, D_800A2A40);
    tp = &D_801F7D74;
    *tp = gCurTask;
    if (gPadPressed[0] & 0x800) {
        if (d->unk2E0 == 1) {
            d->unk2E0 = 0;
            i = 25;
            do {
                d->unk292[i] = 0;
            } while (i-- != 0);
            D_801F7D74 = NULL;
        } else if (d->unk2E0 == 2) {
            *tp = NULL;
            gCurTask->func = func_800619C8;
            return;
        } else {
            d->unk2E8 = -0x12C0;
            d->unk2E0 = 2;
            setAnim((Anim *)&d->anim0, 4, func_80024D64(4), 0xF6, 8);
            if (d->unk2DE != 0) {
                d->unk2C6[d->unk2DE] = '\0';
                func_80060C3C((Unk80060C3C_Table *)&D_800A350C->players[D_800A350C->unk1780].unk20, d->unk4, d->unk2C6);
            } else {
                func_80060C3C((Unk80060C3C_Table *)&D_800A350C->players[D_800A350C->unk1780].unk20, d->unk4, D_800A2BE0);
            }
            sound[0] = 0x28;
            sound[1] = 0x3FFF;
            sound[2] = 0;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 1;
            sound[3] = D_801C1EF6 + 0x400;
            func_8004FB78(sound);
        }
    }
    if (d->unk2E0 == 1) {
        drawText(0xA0, 0x78, D_8007B4AC, 0x753, 0x708, D_800A2A30, D_800A2A3C);
        if (d->unk2E6-- < 0) {
            d->unk2E0 = 0;
            setAnim((Anim *)&d->anim0, 0x16, 0, 0, 8);
            setAnim((Anim *)&d->anim0, 0x26, 0, 0, 8);
        }
    } else if (d->unk2E0 == 2) {
        d->unk2E2 += 0x20;
        if (d->unk2E2 > 0x12C0) {
            D_801F7D74 = NULL;
            gCurTask->func = func_800619C8;
        }
    } else {
        drawText(0xA0, 0x1E, D_8007B4C0, 0x753, 0x400, D_800A2A30, D_800A2A3C);
    }
    advanceAnim((Anim *)&d->anim0);
    rot.vx = 0;
    rot.vz = 0;
    moving = 0;
    if (D_800A32AC[0] & 0x8000) {
        moving = -1;
        if (d->unk25C < 6) {
            d->unk25C = 6;
        } else {
            d->unk25C = stepTowards(d->unk25C, 0x20, 4);
        }
        advanceAnim((Anim *)&d->anim1);
        advanceAnim((Anim *)&d->anim2);
        d->unk258 += d->unk25C;
        d->unk25A = stepAngleTowards(d->unk25A, 0xD90, 0x80);
        changeAnim((Anim *)&d->anim1, 7, 0, 0xF6, 8);
    } else if (D_800A32AC[0] & 0x2000) {
        moving = -1;
        if (d->unk25C > -6) {
            d->unk25C = -6;
        } else {
            d->unk25C = stepTowards(d->unk25C, -0x20, 4);
        }
        d->unk258 += d->unk25C;
        advanceAnim((Anim *)&d->anim1);
        advanceAnim((Anim *)&d->anim2);
        d->unk25A = stepAngleTowards(d->unk25A, 0x270, 0x80);
        changeAnim((Anim *)&d->anim1, 7, 0, 0xF6, 8);
    } else {
        d->unk25C = stepTowards(d->unk25C, 0, 8);
        d->unk258 += d->unk25C;
        d->unk25A = stepAngleTowards(d->unk25A, -0x80, 0x80);
        changeAnim((Anim *)&d->anim1, 8, 0, 0, 8);
        advanceAnim((Anim *)&d->anim1);
    }
    if (moving) {
        u16 *fp = (u16 *)D_800A353C[((Anim *)&d->anim1)->id].p;

        switch (D_800A2BDC) {
        case 0:
            if (fp[10] < ((Anim *)&d->anim1)->time) {
                sound[0] = 0x21;
                sound[1] = 0x800;
                sound[2] = -0x400;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                D_800A2BDC = 1;
            }
            break;
        case 1:
            if (((Anim *)&d->anim1)->time < fp[10]) {
                sound[0] = 0x21;
                sound[1] = 0x800;
                sound[2] = 0x400;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                D_800A2BDC = 0;
            }
        }
    }
    d->unk2 = stepTowards(d->unk2, 0x800, 0x40);
    delta = (s32)(((u16)d->unk0 - (u16)d->unk258 - d->unk2DE * 50) << 20) >> 20;
    if (delta != 0) {
        step = delta >> 3;
        if (step == 0) {
            step = delta < 0 ? -1 : 0;
            if (delta >= 2) {
                step = 1;
            }
        }
        d->unk0 -= step;
    }
    func_80062F8C(d->unk0, d->unk2);
    D_800A3344 = RotTransPers(&D_800A2F04, (s32 *)&v, &D_800A2EFC, &D_800A3394);
    func_800627B8();
    func_80062A78();
    pos.vz = d->unk2E2;
    pos.vy = 0;
    if (d->unk2E2 > 0x10C0) {
        scale = 0x1000 - (d->unk2E2 - 0x10C0) * 8;
        if (scale > 0x1000) {
            scale = 0x1000;
        }
    } else {
        scale = 0x1000;
    }
    i = 25;
    do {
        if (d->unk292[i] == 0) {
            rot.vy = -i * 0x9D;
            func_80043E14(&rot, &pos, &D_800A2F04, &v);
            z = func_80061A58(&v);
            if (z < 0x800) {
                z = 0x800;
            }
            z = (z * scale) >> 12;
            if (d->unk2E0 == 0) {
                ((Anim *)&d->anim0)->time = d->unk2EA[i];
            }
            adelta = (s32)(((u16)rot.vy - (u16)d->unk258 + 0x800) << 20) >> 20;
            if (adelta < 0) {
                adelta = -adelta;
            }
            if (adelta < 0x4E) {
                d->unk2AC[i] = 0xFF;
                sel = i;
                selAngle = rot.vy;
                selPos.vx = v.vx;
                selPos.vy = v.vy;
                selPos.vz = v.vz;
            }
            func_80024B28((Obj80024D00 *)&d->anim0, i % D_800A324C);
            r = func_8002501C(&v, &rot, z, 0, (Anim *)&d->anim0);
            if (D_800A326C >= 9 && r >= 8) {
                ot = &gCurOt[D_800A326C];
                if (ot >= gCurOt && ot < &gCurOt[0x9FF]) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
                on = sel == i;
                func_800620A8(&v, i + 0x41, d->unk25E[i], D_800A3344, -on);
            }
            if (d->unk2AC[i] != 0) {
                d->unk2EA[i] = stepTowards(d->unk2EA[i], func_80061A30(((Anim *)&d->anim0)->id) / 2, 0x300);
                if (d->unk2EA[i] == func_80061A30(((Anim *)&d->anim0)->id) / 2) {
                    d->unk2AC[i] = 0;
                }
            } else {
                d->unk2EA[i] = stepTowards(d->unk2EA[i], 0, 0x200);
            }
        }
    } while (i-- != 0);
    if ((gPadPressed[0] & 0x40) && d->unk2E0 != 2) {
        d->unk2E0 = 0;
        if (sel != -1 && d->unk2DE != 8) {
            d->unk2C6[d->unk2DE] = sel + 'A';
            d->unk2CE[d->unk2DE] = selAngle;
            d->unk292[sel] = 0xFF;
            d->unk2AC[sel] = 0;
            d->unk2EA[sel] = 0;
            d->unk218[d->unk2DE].unk2 = selAngle + 0x800;
            d->unk218[d->unk2DE].unk0 = -0x780;
            func_80061C90(sel, 0);
            d->unk2DE++;
            sound[0] = 6;
            sound[1] = 0x3FFF;
            sound[2] = 0x400;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 0;
            func_8004FB78(sound);
        }
    }
    if ((gPadPressed[0] & 0x20) || (gPadPressed[0] & 0x10)) {
        if (d->unk2DE != 0) {
            n = --d->unk2DE;
            func_80061FF4(d->unk2C6[n], d->unk218[n].unk0, d->unk218[n].unk2);
            sound[0] = (s16)randRange(3) + 0x29;
            sound[1] = 0x3FFF;
            sound[2] = 0x400;
            sound[3] = (s16)randRange(0xC0) + 0x3A0;
            sound[4] = 0;
            sound[5] = 0;
            func_8004FB78(sound);
        }
    }
}

s16 D_800A2BDC = 0;

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/name_entry", D_800A2BE0);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk80063C60;

void func_80063C60(void) {
    Unk80063C60 *p = (Unk80063C60 *)gCurTask->vals;
    SVECTOR v;
    SVECTOR rot;

    v.vz = p->unk0;
    v.vy = 0;
    v.vx = 0;
    rot.vy = p->unk2;
    rot.vx = 0;
    rot.vz = 0;
    func_80043E14(&rot, &v, &D_800A2F04, (SVECTOR *)&D_800A3554);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    p->unk0 += p->unk4;
    p->unk2 += p->unk6;
    if (p->unkC-- < 0) {
        p->unkC = randRange(0x20);
        p->unkA = randRange(0x80) - 0x40;
        p->unk8 = randRange(0xC4E);
    }
    p->unk6 = stepTowards(p->unk6, p->unkA, 1);
    if (p->unk0 < p->unk8) {
        p->unk4 = stepTowards(p->unk4, 0x40, 2);
    } else {
        p->unk4 = stepTowards(p->unk4, -0x40, 2);
    }
}

void func_80063D8C(void) {
    Unk80063C60 *p = (Unk80063C60 *)gCurTask->vals;

    p->unk0 = 0;
    p->unk8 = 0x500;
    p->unk4 = 0;
    p->unk6 = 0x20;
    p->unkC = randRange(0x20);
    gCurTask->func = func_80063C60;
}

void func_80063DEC(void) {
    D_800A3554 = 0;
    D_800A3556 = 0;
    D_800A3558 = 0;
}

void func_80063E0C(void) {
    Unk80063E0C *d = (Unk80063E0C *)gCurTask->vals;
    s16 i;
    s16 found;

    *(s16 *)((u8 *)d + 0x320) = 3600;
    D_801F7D74 = gCurTask;
    createTask(func_80063D8C, 3, 0xE);
    func_80024D00((Obj80024D00 *)&d->anim0);
    func_80024B28((Obj80024D00 *)&d->anim0, 1);
    setAnim(&d->anim0, 0x16, 0, 0, 8);
    setAnim(&d->anim0, 0x26, 0, 0, 8);
    i = 7;
    do {
        func_80024D00((Obj80024D00 *)&d->anims[i]);
        func_80024B28((Obj80024D00 *)&d->anims[i], 1);
        setAnim(&d->anims[i], 0x16, 0, 0xF6, 8);
        setAnim(&d->anim0, 0x26, 0, 0, 8);
    } while (i--);
    func_80024D00((Obj80024D00 *)&d->anim1);
    func_80024B28((Obj80024D00 *)&d->anim1, 0);
    setAnim(&d->anim1, 4, func_80024D64(4), 0xF6, 8);
    d->unk25A = -0x80;
    d->unk0 = 0x800;
    d->unk258 = 0x800;
    d->unk2E8 = -0xA8C;
    d->unk31E = 0x5D0;
    d->unk4 = D_801D2068.score;
    d->unk2DE = 0;
    d->unk2E2 = 0x780;
    d->unk25C = 0;
    d->unk2E0 = 1;
    d->unk2E4 = 26;
    d->unk2E6 = 60;
    found = func_80060C3C((Unk80060C3C_Table *)((u8 *)&D_800A350C->players[D_800A350C->unk1780] + 0x20), d->unk4, NULL);
    if (found) {
        i = 25;
        do {
            d->unk292[i] = 0xFF;
            d->unk2EA[i] = 0;
            d->unk2AC[i] = 0;
            func_80061C90(i, i * 3);
        } while (i--);
        func_800630D0();
        gCurTask->func = func_800630D0;
    } else {
        func_800619C8();
        gCurTask->func = func_800619C8;
    }
}
