#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/cd_audio.h"
#include "dh3/engine/system.h"
#include "dh3/game_6DE04.h"
#include "dh3/gfx/anim.h"
#include "dh3/ui/high_score.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80060200;

s32 func_80074910(s32);
extern char *func_80077DC8(char *);
extern s16 func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void func_80072A40(s16 mask);
void func_80026710(s32 mask);
s32 func_80028648(VECTOR *a, VECTOR *b);
void func_8006772C(void);
s32 func_80028A48(VECTOR *a, VECTOR *b);
void func_80048B74();
void func_80048C14();
void func_80067394(void *p, s16 arg);
void func_8006723C(void);
void func_80067210(void);
extern void func_80048830(void *anim, s16 idx);

extern void MoveImage(RECT *rect, s32 x, s32 y);

void func_80063C4C(void) {
    RECT r0 = {0x1C0, 0x100, 0x40, 0x100};
    RECT r1 = {0x2E0, 0x100, 0x20, 0x100};
    s16 i;

    MoveImage(&r0, 0x280, 0);
    DrawSync(0);
    MoveImage(&r1, 0x2C0, 0);
    DrawSync(0);
    i = 0x2FF;
    do {
        D_8018CDD4[i].tpage0 = GetTPage(0, 0, 0x280, 0);
        D_8018CDD4[i].tpage1 = GetTPage(0, 1, 0x280, 0);
        D_8018CDD4[i].tpage2 = GetTPage(0, 2, 0x280, 0);
        D_8018CDD4[i].clut = GetClut(D_8018CDD4[i].cx * 16 - 0x20, D_8018CDD4[i].cy);
    } while (i--);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5960);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5968);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B596C);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5970);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5974);

typedef struct {
    u8 pad0[0x30];
} Unk800640A8_Anim;

typedef struct {
    VECTOR pos[6];
    SVECTOR unk60[6];
    SVECTOR rot[6];
    VECTOR out[6];
    Unk800640A8_Anim anim[6];
    s16 unk240[6];
    s16 state[6];
    s16 unk258[6];
    s16 unk264;
    s16 unk266;
    u8 pad268[2];
    s16 unk26A;
    s16 unk26C[6];
} Unk800640A8;

void func_80063DC0(void) {
    Unk800640A8 *d = (Unk800640A8 *)D_800B604C->vals;
    s16 scale = 0;
    s16 t = 0;
    s16 alive = 0;
    s16 i = 3;
    VECTOR v;

    do {
        if (d->state[i] != 5) {
            alive = -1;
            switch (d->state[i]) {
            case 0:
                t = d->unk240[i] += 0x50;
                scale = func_80071B7C(0, 0xFE5, t);
                if (d->unk240[i] > 0x1000) {
                    d->state[i] = 2;
                    if (d->unk26C[i] == 0) {
                        func_80048C14(&d->anim[i], 14, 0, 0x52, 8);
                    } else if (d->unk26C[i] == 1) {
                        func_80048C14(&d->anim[i], 16, 0, 0x52, 8);
                    } else if (d->unk26C[i] == 2) {
                        func_80048C14(&d->anim[i], 15, 0, 0x52, 8);
                    }
                }
                break;
            case 2:
                t = 0x1000;
                scale = 0x1000;
                break;
            case 3:
                t = 0x1000;
                if (d->unk60[i].vy != 0) {
                    d->rot[i].vx += 0;
                    d->rot[i].vy += 0x5A;
                    d->rot[i].vz += 0x46;
                    d->pos[i].vx += d->unk60[i].vx;
                    d->pos[i].vy += d->unk60[i].vy;
                    d->pos[i].vz += d->unk60[i].vz;
                }
                scale = 0x1000;
                break;
            case 4:
                t = d->unk240[i] += 0x50;
                func_80071B7C(0x1000, 0, t * 2 - 0x2000);
                scale = 0;
                d->state[i] = 5;
                break;
            }
            func_800290E4(&d->out[i], &d->pos[i], t, &v);
            func_80048E70(&v, &d->rot[i], scale, 1, &d->anim[i]);
            func_80048D54(&d->anim[i]);
        }
    } while (i--);
    if (alive == 0) {
        func_800728A4();
    }
}

extern SVECTOR D_800B5960;

void func_800640A8(Unk800640A8 *obj, s16 idx, s16 arg2) {
    SVECTOR v = D_800B5960;

    obj->pos[idx].vx = idx * 350 - 525;
    obj->pos[idx].vy = 0;
    obj->pos[idx].vz = obj->unk26A;
    obj->rot[idx].vx = 0;
    obj->rot[idx].vy = func_80074910(0x1000);
    obj->rot[idx].vz = 0;
    obj->state[idx] = 0;
    obj->unk240[idx] = func_80074910(0x800);
    obj->unk258[idx] = 0;
    func_80028310(&obj->rot[idx], &v, &obj->pos[idx], &obj->out[idx]);
    func_80048B74(&obj->anim[idx]);
    func_80048830(&obj->anim[idx], arg2);
    func_80048C14(&obj->anim[idx], 0, func_80048BD0(3), 0xA4, 8);
    obj->unk26C[idx] = arg2;
}

typedef struct {
    u8 pad0[0x264];
    s16 unk264;
    s16 unk266;
    u8 pad268[2];
    s16 unk26A;
} Unk8005EA78;

typedef struct {
    u8 pad[0x1C];
    Unk8005EA78 *data;
} Unk8005EA78_Task;

extern void func_80063DC0();

s32 func_8006420C(s16 a, s16 b) {
    Unk8005EA78_Task *task;
    Unk8005EA78 *obj;
    s16 i;
    s16 n;

    task = (Unk8005EA78_Task *)func_800724C4(func_80063DC0, 9, 0x278);
    i = 3;
    if (task != NULL) {
        obj = task->data;
        obj->unk26A = a;
        while (1) {
            func_800640A8(obj, i, b);
            n = i--;
            if (n == 0) break;
        }
        obj->unk266 = 0;
        obj->unk264 = 0;
        return (s32)obj;
    }
    return 0;
}

typedef struct {
    u8 pad0[0x24C];
    s16 unk24C[4];
} Unk800642A8_Obj;

typedef struct {
    s32 unk0;
    Unk800642A8_Obj *unk4[4];
} Unk800642A8;

void func_800642A8(void) {
    Unk800642A8 *d = (Unk800642A8 *)D_800B604C->vals;
    s16 i, j;

    i = 3;
    do {
        Unk800642A8_Obj *o = d->unk4[i];
        j = 3;
        do {
            o->unk24C[j] = 5;
        } while (j--);
    } while (i--);
}

typedef struct {
    s32 pad0;
    s32 objs[4];
} Unk80064308;

s32 func_8006420C(s16 a, s16 b);

void func_80064308(s32 b) {
    Unk80064308 *d = (Unk80064308 *)D_800B604C->vals;
    s16 i = 3;

    do {
        d->objs[i] = func_8006420C((s16)(i * 350 - 525), (s16)b);
    } while (i--);
}

typedef struct {
    s16 x;
    s16 y;
} Unk800643A8;

extern void func_80062D14(void);

void func_800643A8(void) {
    Unk800643A8 *p = (Unk800643A8 *)D_800B604C->vals;

    func_80061E48(p->x, p->y);
    p->x += 8;
    p->y += 0x40;
    func_80061784();
    func_8006DE64();
    if (D_800B5D5C == 6) {
        if (D_800B6554 == 1 || D_800B6554 == 4) {
            func_80072A40(8);
            D_800B604C->func = func_80062D14;
        } else {
            func_80026710(0x14);
            D_800B5FB4 = 0;
            func_80072A40(8);
            func_800728A4();
        }
    }
}

void func_80064478(void) {
}

typedef struct {
    u8 c[4];
} Color4;

extern Color4 D_800B5968;
extern Color4 D_800B596C;
extern Color4 D_800B5970;
extern Color4 D_800B5974;
extern char D_80091AD8[];
extern char D_80091AE8[];
extern char D_80091AF8[];

typedef struct {
    u8 pad0[0x22];
    s16 unk22;
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x18];
    s16 unk46;
    s16 unk48;
} Unk80064480;

void func_80064480(Unk80064480 *p) {
    Color4 top1 = D_800B5968;
    Color4 bottom1 = D_800B596C;
    Color4 top2 = D_800B5970;
    Color4 bottom2 = D_800B5974;
    char text[6] = "X100";
    s32 w;
    s32 h;

    if (p->unk46 / 100 < 10) {
        text[1] = p->unk46 / 100 + '0';
        text[4] = 0;
    } else {
        text[1] = p->unk46 / 1000 + '0';
        text[2] = p->unk46 / 100 % 10 + '0';
        text[5] = 0;
        text[4] = '0';
    }
    if (p->unk48 < 0x100) {
        p->unk48 += D_800B56A2 * 20;
        if (p->unk48 >= 0x100) {
            top1.c[0] = 0xFF;
            top1.c[1] = 0xFF;
            top1.c[2] = 0xFF;
            bottom1.c[0] = 0xFF;
            bottom1.c[1] = 0xFF;
            bottom1.c[2] = 0xFF;
            p->unk48 = 0x100;
            func_800758C0(0xA0, 0x4C, text, 0xEA6, 600, top1.c, bottom1.c);
        }
    } else {
        p->unk48 = 0x100;
        func_800758C0(0xA0, 0x4C, text, 0xEA6, 600, top2.c, bottom2.c);
    }
    w = 0xBB800 / p->unk48;
    h = 0x38400 / p->unk48;
    switch (p->unk2C) {
    case 0:
        func_800758C0(0xA0, 0x34, func_80077DC8(D_80091AD8), ((s16)w * 5) >> 3, (s16)h, top1.c, bottom1.c);
        p->unk2A = p->unk22;
        break;
    case 1:
        func_800758C0(0xA0, 0x34, func_80077DC8(D_80091AE8), ((s16)w * 5) >> 3, (s16)h, top1.c, bottom1.c);
        p->unk2A = 100 - p->unk22;
        break;
    case 2:
        func_800758C0(0xA0, 0x34, func_80077DC8(D_80091AF8), ((s16)w * 5) >> 3, (s16)h, top1.c, bottom1.c);
        p->unk2A = 100 - p->unk22;
        break;
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5980);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5984);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5988);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B598C);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5990);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5994);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5998);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B599C);

s16 D_800B59A4 = 6000;

s16 D_800B59A6 = 100;

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    s16 pad4A;
    s16 unk4C;
} Unk80064884;

void func_80064884(Unk80064884 *o) {
    Color4 c0 = D_800B5968;
    Color4 c1 = D_800B596C;
    Color4 c2 = D_800B5970;
    Color4 c3 = D_800B5974;
    s16 t;
    s32 a;
    s32 b;

    if (o->unk48 > 0x300) {
        return;
    }
    t = o->unk48 + D_800B56A2 * 32;
    a = 0xBB800 / t;
    b = 0x38400 / t;
    o->unk48 = t;
    switch (o->unk4C) {
    case 0:
        func_800758C0(0xA0, 0x34, func_80077DC8(D_80091AD8), ((s16)a * 5) >> 3, (s16)b, (u8 *)&c0, (u8 *)&c1);
        break;
    case 1:
        func_800758C0(0xA0, 0x34, func_80077DC8(D_80091AE8), ((s16)a * 5) >> 3, (s16)b, (u8 *)&c0, (u8 *)&c1);
        break;
    case 2:
        func_800758C0(0xA0, 0x34, func_80077DC8(D_80091AF8), ((s16)a * 5) >> 3, (s16)b, (u8 *)&c0, (u8 *)&c1);
        break;
    }
}

typedef struct {
    u8 anim[0x14];
    s16 busy;
    u8 pad16[0x1A];
} Unk80064A7C_Anim;

typedef struct {
    VECTOR pos[4];
    u8 pad40[0x20];
    SVECTOR vel[4];
    u8 pad80[0xA0];
    Unk80064A7C_Anim anim[4];
    u8 pad1E0[0x6C];
    s16 unk24C[4];
    u8 pad254[4];
    s16 unk258[4];
} Unk80064A7C_Part;

typedef struct {
    u8 pad0[4];
    Unk80064A7C_Part *part[4];
    u8 pad14[8];
    s16 unk1C;
    s16 unk1E;
    s16 pad20;
    s16 unk22;
    u8 pad24[0x10];
    s16 unk34;
    u8 pad36[0xA];
    s16 unk40;
    s16 pad42;
    s16 unk44;
} Unk80064A7C;

void func_800685C0(s16 arg0, s16 arg1, s16 arg2);
void func_8006661C(VECTOR *pos);

void func_80064A7C(Unk80064A7C *o) {
    Unk80064A7C_Part *q;
    s16 k;
    s16 i;

    if (o->unk1E >= 0) {
        return;
    }
    if (o->unk22 == o->unk44) {
        return;
    }
    o->unk1E = 1;
    k = (o->unk22 * 16) / 100;
    o->unk1C = k;
    i = k / 4;
    if (i < 0) {
        i = 0;
    }
    if (i >= 4) {
        i = 3;
    }
    q = o->part[i];
    i = k % 4;
    if (o->unk34 != i) {
        switch ((s16)func_80074910(2)) {
        case 0:
            func_800685C0(0x10, 0x17D0, (s16)func_80074910(0xFFF));
        case 1:
            func_800685C0(0x11, 0x17D0, (s16)func_80074910(0xFFF));
        }
        func_800685C0((s16)func_80074910(3), 0x2000, (s16)func_80074910(0xFFF));
    }
    o->unk34 = i;
    q->unk24C[i] = 3;
    q->unk258[i] = 0;
    q->vel[i].vx = func_80074910(0x20) - 0x10;
    q->vel[i].vz = func_80074910(0x20) - 0x10;
    q->vel[i].vy = 0;
    func_80048C14(q->anim[i].anim, (s16)func_80074910(3) + 6, 0, 0xA4, 4);
    q->anim[i].busy = 1;
    func_8006661C(&q->pos[i]);
    o->unk40 = 0;
    o->unk22++;
}

extern Color4 D_800B5980;
extern Color4 D_800B5984;

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad2C[0x1C];
    s16 unk48;
    s16 unk4A;
} Unk80064CD8_Obj;

void func_80064CD8(Unk80064CD8_Obj *o) {
    Color4 c1 = D_800B5980;
    Color4 c2 = D_800B5984;

    if (o->unk4A < 0x100) {
        o->unk4A += D_800B56A2 * 32;
        if (o->unk4A >= 0x100) {
            func_80068500(10);
            c1.c[0] = 0xFF;
            c1.c[1] = 0xFF;
            c1.c[2] = 0xFF;
            c2.c[0] = 0xFF;
            c2.c[1] = 0xFF;
            c2.c[2] = 0xFF;
        }
    } else {
        o->unk48 = 0x100;
    }
    func_8007633C(0xA0, 0x7F, o->unk2A, (0x3E8000 / o->unk4A * 0xA00) >> 12, 0xAF000 / o->unk4A, (u8 *)&c1, (u8 *)&c2);
}

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad2C[0x1E];
    s16 unk4A;
} Unk80064E40;

void func_80064E40(Unk80064E40 *p) {
    Color4 top = D_800B5980;
    Color4 bottom = D_800B5984;

    if (p->unk4A >= 0x30) {
        p->unk4A -= D_800B56A2 * 32;
        if (p->unk4A >= 0x30) {
            func_8007633C(160, 127, p->unk2A, (0x3E8000 / p->unk4A) * 0xA00 >> 12, 0xAF000 / p->unk4A, top.c, bottom.c);
        }
    }
}

typedef struct {
    u8 pad0[0x38];
    s32 value;
} Unk80064F68;

extern Color4 D_800B5988;
extern Color4 D_800B598C;
extern char D_800B5638[];

void func_80064F68(Unk80064F68 *p) {
    Color4 top1 = D_800B5988;
    Color4 bottom1 = D_800B598C;
    Color4 top2 = D_800B5970;
    Color4 bottom2 = D_800B5974;

    func_800758C0(90, 190, func_80077DC8(D_800B5638), 0xC00, 1280, top1.c, bottom1.c);
    func_8007633C(228, 188, p->value, 0xC00, 1280, top2.c, bottom2.c);
}

typedef struct {
    u8 pad0[0x38];
    u32 unk38;
    u32 unk3C;
} Unk8005F880;

void func_80065060(Unk8005F880 *arg0) {
    if (arg0->unk38 != 0) {
        if (arg0->unk38 < arg0->unk3C) {
            func_8006DE2C(arg0->unk38);
            arg0->unk38 = 0;
        } else {
            func_8006DE2C(arg0->unk3C);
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

void func_800650D0(Unk8005F8F0 *obj) {
    obj->unk38 = obj->unk2A * obj->unk46;
    obj->unk3C = obj->unk38 >> 5;
    if (obj->unk3C == 0) {
        obj->unk3C = 1;
    }
}

extern char D_80091B14[];

void func_8006510C(void) {
    if (D_800B5F64 & 8) {
        func_800758C0(160, 211, func_80077DC8(D_80091B14), 0x320, 0x12C, D_800B56D8, D_800B56D0);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x18];
    s16 unk1C;
    s16 unk1E;
    u8 pad20[2];
    s16 unk22;
    s16 unk24;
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
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[2];
    s32 unk50;
    s32 unk54;
} Unk80065178;

extern Color4 D_800B5980;
extern Color4 D_800B5984;
extern Color4 D_800B5990;
extern Color4 D_800B5994;
extern Color4 D_800B5998;
extern char D_800B599C[];
extern char D_80091B28[];
extern char D_80091B48[];
extern char D_80091B5C[];
extern char D_800B55A4[];

void func_80065178(void) {
    Unk80065178 *p = (Unk80065178 *)D_800B604C->vals;
    Color4 c0 = D_800B5990;
    Color4 c1 = D_800B5994;
    Color4 c2 = D_800B5998;
    Color4 c3 = D_800B596C;
    Color4 c4 = D_800B5980;
    Color4 c5 = D_800B5984;
    s16 s;

    func_800266C8();
    func_80061E48(p->unk0, p->unk2);
    p->unk0 += 8;
    func_80061784();
    func_8006DE64();
    if (D_800B5D5C == 6) {
        func_8006510C();
        if (D_8009730E & *(volatile s32 *)D_800B64FC) {
            D_800B5CD0 = p->unk50;
            D_800B5EDC = 0;
            func_800642A8();
            D_800B604C->func = func_800643A8;
        }
    }
    switch (p->unk42) {
    case 4:
        p->unk48 = 0x10;
        if (D_800B6554 == 4) {
            s = D_80094174[((p->unk30 << 5) + 0x400) & 0xFFF];
            s = abs(s);
            c4.c[0] = func_80071B7C(200, c4.c[0], s);
            c4.c[1] = func_80071B7C(0, c4.c[1], s);
            c4.c[2] = func_80071B7C(0, c4.c[2], s);
            s = D_80094174[((p->unk30 << 5) + 0x800) & 0xFFF];
            s = abs(s);
            c5.c[0] = func_80071B7C(200, c5.c[0], s);
            c5.c[1] = func_80071B7C(0, c5.c[1], s);
            c5.c[2] = func_80071B7C(0, c5.c[2], s);
            func_800758C0(0xA0, 0x44, func_80077DC8(D_80091B28), 0x600, 1000, c3.c, c2.c);
            func_800758C0(0xA0, 0x78, func_80077DC8(D_800B55A4), 0x1400, 0x960, c4.c, c5.c);
        } else if (D_800B6554 == 0) {
            s = D_80094174[((p->unk30 << 4) + 0x400) & 0xFFF];
            s = abs(s);
            c4.c[0] = func_80071B7C(200, c4.c[0], s);
            c4.c[1] = func_80071B7C(0, c4.c[1], s);
            c4.c[2] = func_80071B7C(0, c4.c[2], s);
            s = D_80094174[((p->unk30 << 4) + 0x800) & 0xFFF];
            s = abs(s);
            c5.c[0] = func_80071B7C(200, c5.c[0], s);
            c5.c[1] = func_80071B7C(0, c5.c[1], s);
            c5.c[2] = func_80071B7C(0, c5.c[2], s);
            func_800758C0(0xA0, 0x44, func_80077DC8(D_80091B48), 0x600, 1000, c3.c, c2.c);
            func_800758C0(0xA0, 0x78, func_80077DC8(D_800B55A4), 0x1400, 0x960, c4.c, c5.c);
        } else if (D_800B61A4->unk1A != 0) {
            func_800758C0(0xA0, 0x78, D_800B599C, 0x753, 0x7D0, c0.c, c1.c);
        } else {
            func_800758C0(0xA0, 0x78, func_80077DC8(D_80091B5C), 0x753, 0x7D0, c0.c, c1.c);
        }
        p->unk2 = func_8002881C(p->unk2, 0x280, 0x40);
        if (p->unk30-- < 0 && D_800B5EB4 != 0) {
            p->unk1E = 1;
            p->unk42 = 0;
            p->unk30 = 10;
            p->unk48 = 0x10;
            func_80068500(3);
        }
        break;
    case 0:
        func_80064480(p);
        p->unk2 = func_8002881C(p->unk2, 0x280, 0x40);
        if (p->unk30-- < 0) {
            p->unk42 = 5;
            p->unk30 = 14;
            p->unk4A = 0x30;
        }
        break;
    case 5:
        func_80064480(p);
        func_80064CD8(p);
        p->unk2 = func_8002881C(p->unk2, 0x280, 0x40);
        if (p->unk30-- < 0) {
            p->unk1E = 1;
            p->unk42 = 1;
        }
        break;
    case 1:
        p->unk1E--;
        p->unk2 = func_8002881C(p->unk2, 0x280, 0x40);
        func_80064A7C(p);
        func_80064480(p);
        func_80064CD8(p);
        func_800650D0(p);
        func_80064F68(p);
        if (p->unk22 == p->unk44) {
            p->unk42 = 2;
            p->unk30 = 10;
        }
        break;
    case 2:
        func_80064480(p);
        func_80064CD8(p);
        func_80064F68(p);
        p->unk2 = func_8002881C(p->unk2, 0x280, 0x40);
        if (p->unk30-- < 0) {
            func_800642A8();
            p->unk1E = 1;
            p->unk42 = 3;
            p->unk30 = 10;
            p->unk22 = 0;
            p->unk54 = p->unk38;
            p->unk4C = p->unk2C;
            switch (p->unk2C) {
            case 0:
                func_80064308(1);
                p->unk2C = 1;
                p->unk44 = p->unk26;
                break;
            case 1:
                func_80064308(2);
                p->unk2C = 2;
                p->unk44 = p->unk28;
                break;
            case 2:
                p->unk2C = 3;
                break;
            }
        }
        break;
    case 3:
        func_80064884(p);
        func_80064E40(p);
        if (p->unk2C == 3) {
            p->unk2 = func_8002881C(p->unk2, 0x1000, 0x40);
        }
        if (p->unk38 != 0 && p->unk54 != 0) {
            func_800685C0(9, 0x1000, (u32)(p->unk38 * 0xFFF) / p->unk54);
            func_80065060(p);
            func_80064F68(p);
            return;
        }
        if (p->unk30-- < 0) {
            if (p->unk2C != 3) {
                func_80068500(3);
                p->unk42 = 0;
                p->unk30 = 10;
                p->unk48 = 0x10;
                return;
            }
            D_800B604C->func = func_800643A8;
        }
        break;
    }
}

INCLUDE_RODATA("asm/dh3/nonmatchings/ui/results", D_80086F1C);

void func_8006595C(u8 c) {
    TILE *t = D_800B63AC;
    DR_MODE *m;

    t->x0 = 0;
    t->y0 = 0;
    t->w = 0x1FF;
    t->h = 0x100;
    SetTile(t);
    t->r0 = c;
    t->g0 = c;
    t->b0 = c;
    SetSemiTrans(t, 1);
    AddPrim(D_800B62CC + 1, t++);
    m = (DR_MODE *)t;
    SetDrawMode(m, 1, 1, GetTPage(0, 2, 0, 0), 0);
    AddPrim(D_800B62CC + 1, m);
    D_800B63AC = m + 1;
}

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80060168;

extern void func_8006595C(u8 shade);

void func_80065A28(void) {
    Unk80060168 *obj = (Unk80060168 *)D_800B604C->vals;

    func_8006595C(obj->unk32);
    obj->unk32 -= 0x20;
    if (obj->unk32 < 0) {
        func_800728A4();
    }
}

void func_80065A28(void);

void func_80065A84(void) {
    ((Unk80060200 *)D_800B604C->vals)->unk32 = 0xFF;
    D_800B604C->func = func_80065A28;
    func_80065A28();
}

void func_80065AC0(void) {
    Unk80060200 *data = (Unk80060200 *)D_800B604C->vals;
    TILE *tile = D_800B63AC;
    s16 w, h;

    if ((u32)((u8 *)tile - D_800B6334) > 0xD7EF) {
        func_8005D108();
        D_800B5FB4 = 2;
        func_800728A4();
        return;
    }
    data->unk32 += 0x100;
    w = func_80071B7C(0, D_800B636C / 2, data->unk32);
    h = func_80071B7C(0, D_800B645C / 2, data->unk32);
    tile->w = w * 2;
    tile->h = h * 2;
    tile->x0 = D_800B636C / 2 - w;
    tile->y0 = D_800B645C / 2 - h;
    SetTile(tile);
    tile->r0 = 0;
    tile->g0 = 0;
    tile->b0 = 0;
    AddPrim(D_800B62CC + 1, tile);
    D_800B63AC = tile + 1;
    if (data->unk32 > 0x1068) {
        D_800B5FB4 = 2;
    }
}

extern void func_80065AC0(void);

void func_80065C2C(void) {
    ((Unk80060200 *)D_800B604C->vals)->unk32 = 0;
    D_800B604C->func = func_80065AC0;
}

extern Unk800B5F34 D_800916E4[];
extern s16 D_800B5728;
void func_80065178(void);
void func_80062C94(void);
void func_80063BC8(void);
extern s16 D_800B64EC;
extern s16 D_800B5CE8;
extern s16 D_800B649C;
extern s16 D_800B6664;
extern s16 D_800B63BC;
extern s16 D_800B64B4;

void func_80065C54(void) {
    Unk80065178 *p = (Unk80065178 *)D_800B604C->vals;

    D_800B6364 = 0;
    D_800B5728 = -1;
    func_800279E4(0x140);
    D_800B5E5C = D_800B636C >> 1;
    D_800B5E64 = D_800B645C >> 1;
    func_80072E40();
    func_80026710(10);
    func_80072A40(1);
    func_80068C70();
    func_80025E50();
    D_800B6694 = 0;
    D_800B5F34 = D_800916E4;
    DrawSync(0);
    VSync(0);
    func_80062CF4();
    p->unk2 = 0x1000;
    p->unk0 = 0;
    if (D_800B6554 == 2) {
        D_800B5D0C = 8;
        func_800724C4(func_80062C94, 3, 0xE);
        D_800B604C->func = func_80063BC8;
        return;
    }
    func_80063C4C();
    if (D_800B6554 == 1 || D_800B6554 == 4) {
        D_800B5D0C = 2;
    }
    p->unk1C = 0;
    p->unk30 = 70;
    if (D_800B64EC != 0) {
        p->unk24 = D_800B5CE8 * 100 / D_800B64EC;
    } else {
        p->unk24 = 0;
    }
    if (p->unk24 < 0) {
        p->unk24 = 0;
    }
    if (p->unk24 > 100) {
        p->unk24 = 100;
    }
    if (D_800B649C != 0) {
        p->unk26 = (D_800B649C - D_800B6664) * 100 / D_800B649C;
    } else {
        p->unk26 = 0;
    }
    if (p->unk26 < 0) {
        p->unk26 = 0;
    }
    if (p->unk26 > 100) {
        p->unk26 = 100;
    }
    p->unk26 = 100 - p->unk26;
    p->unk28 = D_800B63BC;
    if (p->unk28 > 100) {
        p->unk28 = 100;
    }
    if (p->unk28 < 0) {
        p->unk28 = 0;
    }
    p->unk40 = -1;
    p->unk38 = 0;
    p->unk46 = (D_800B64B4 + 1) * 100;
    D_800B5CD0 += D_800B5EDC;
    D_800B5EDC = 0;
    if (D_800B5CD0 < 0) {
        D_800B5CD0 = 0;
    }
    p->unk50 = D_800B5CD0;
    p->unk50 += p->unk24 * p->unk46;
    p->unk50 += (100 - p->unk26) * p->unk46;
    p->unk50 += (100 - p->unk28) * p->unk46;
    p->unk22 = 0;
    p->unk2C = 0;
    p->unk2E = 0;
    p->unk2A = -1;
    p->unk34 = -1;
    p->unk44 = p->unk24;
    p->unk42 = 4;
    func_80064308(0);
    D_800B604C->func = func_80065178;
    func_80065178();
}

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 padC;
    s16 size[32];
    s16 rotA[32];
    s16 life[32];
    s16 velX[32];
    s16 velY[32];
    s16 velZ[32];
    s16 rotB[32];
    s16 spin[32];
    s16 unk210;
    s16 unk212;
    s16 unk214;
} Unk8006661C;

void func_80066030(void) {
    Unk8006661C *obj = (Unk8006661C *)D_800B604C->vals;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    s16 sxy[2];
    s32 shade;
    s16 depth;
    s16 dist;
    s16 z;
    s16 size;
    s16 a;
    s32 s;
    s32 c;
    s32 x;
    s16 y;
    s16 i;

    obj->unk214 += 0x20;
    D_800B6574.vx = obj->x - D_801981F4.vx;
    D_800B6574.vy = obj->y - D_801981F4.vy;
    D_800B6574.vz = obj->z - D_801981F4.vz;
    prim = D_800B63AC;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    D_800B61CC = RotTransPers(&D_800B5A74, (s32 *)sxy, &D_800B5CFC, &D_800B642C);
    obj->unk210 += 0x20;
    depth = D_800B61CC;
    if (obj->unk210 > 0x280) {
        func_800728A4();
        return;
    }
    if (D_800B61CC > 0x40 && !(D_800B642C & ~0x1FFF)) {
        D_800B61CC -= 0x40;
        if (obj->unk210 > 0x180) {
            shade = (u32)(0x280 - obj->unk210) >> 1;
        } else {
            shade = 0x80;
        }
        size = D_800B61CC;
        dist = size;
        if (dist < 0x200) {
            dist = 0x200;
        }
        i = 3;
        p = prim;
        do {
            size = (obj->velY[i] * D_800B644C) / depth;
            if (size > 0x40) {
                size = 0x40;
            }
            x = (D_80094174[obj->rotA[i] & 0xFFF] * obj->size[i] * 4) >> 16;
            y = (D_80094174[(obj->rotA[i] + 0x400) & 0xFFF] * obj->size[i] * 4) >> 16;
            x = (x * D_800B644C) / dist;
            y = (y * D_800B644C) / dist;
            p->x0 = x + sxy[0];
            p->y0 = sxy[1] - ABS(y);
            a = obj->rotB[i];
            s = (D_80094174[a & 0xFFF] * size) >> 12;
            c = (D_80094174[(a + 0x400) & 0xFFF] * size) >> 12;
            obj->rotB[i] = a + obj->spin[i];
            p->x1 = s + p->x0;
            p->y1 = c + p->y0;
            p->x2 = p->x0 - s;
            p->y2 = p->y0 - c;
            p->x3 = c + p->x0;
            p->y3 = p->y0 - s;
            p->x0 = p->x0 - c;
            p->y0 = s + p->y0;
            if (sxy[1] < p->y0) {
                p->y0 = sxy[1];
            }
            if (sxy[1] < p->y1) {
                p->y1 = sxy[1];
            }
            if (sxy[1] < p->y2) {
                p->y2 = sxy[1];
            }
            if (sxy[1] < p->y3) {
                p->y3 = sxy[1];
            }
            *(u32 *)&p->u0 = *(u32 *)&D_8018CDD4[0x22C].u0;
            *(u32 *)&p->u1 = *(u32 *)&D_8018CDD4[0x22C].u1c;
            *(u16 *)&p->u2 = *(u16 *)&D_8018CDD4[0x22C].u2;
            *(u16 *)&p->u3 = *(u16 *)&D_8018CDD4[0x22C].u3;
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            p->r0 = shade;
            p->g0 = shade;
            p->b0 = shade;
            SetSemiTrans(prim, 1);
            AddPrim(D_800B62CC + (D_800B61CC >> 3), p++);
            prim++;
            obj->size[i] += obj->life[i] * D_800B56A2;
            obj->velY[i] += obj->velZ[i] * D_800B56A2;
            if (obj->life[i] != 0 && obj->unk210 > 0x180) {
                obj->life[i]--;
            }
        } while (i--);
        D_800B63AC = prim;
    }
}

void func_8006661C(VECTOR *pos) {
    Unk8003BA6C_Task *t = func_800724C4(func_80066030, 3, 0x218);
    Unk8006661C *d;
    s16 i = 3;

    if (t != NULL) {
        d = (Unk8006661C *)t->data;
        d->unk210 = 0;
        d->unk214 = 0x140;
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
        do {
            d->size[i] = func_80074910(0x10) + 0x10;
            d->rotA[i] = func_80074910(0x1000);
            d->rotB[i] = func_80074910(0x1000);
            d->spin[i] = func_80074910(0x40) - 0x20;
            d->life[i] = func_80074910(4) + 6;
            d->velX[i] = func_80074910(0x40) - 0x20;
            d->velY[i] = func_80074910(0x30) + 0x20;
            d->velZ[i] = func_80074910(2) + 1;
        } while (i--);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    u32 unkC;
    union {
        s32 any;
        struct {
            s16 pan;
            s16 vol;
        } d;
    } fade;
    s16 bend;
    s16 unk16;
    u8 pad18[0xC];
    s32 unk24;
} Unk801DA6D0;

// NON_MATCHING: one constant is loaded early
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/ui/results", func_80066730);
#else
extern SpuVoiceAttr D_801F76E4;
extern s16 D_801F76F8;
extern s16 D_80094174[];
extern Unk801DA6D0 D_801DA6D0[];

void func_80066730(pos, ang, voice)
VECTOR *pos;
s32 ang;
s16 voice;
{
    Unk801DA6D0 *e = &D_801DA6D0[voice];
    SVECTOR v;
    VECTOR out;
    SVECTOR r;
    s16 a;
    s32 range;
    s32 dist;
    s16 vol;
    s16 t;
    s16 *yaw;
    s32 off;

    if (voice == -1) {
        return;
    }
    yaw = &D_800B6126;
    range = 6000;
    a = (*yaw + func_80028648(&D_801981F4, pos)) & 0xFFF;
    dist = func_80028A48(pos, &D_801981F4);
    if (dist > range) {
        func_80066B58(0, 0, voice);
        D_801F76E4.mask = 3;
        D_801F76E4.voice = 1 << voice;
        SpuSetVoiceAttr(&D_801F76E4);
        return;
    }
    vol = func_80071B7C(e->fade.d.vol, 0, (dist << 12) / range);
    e->unk0 = (D_80094174[a] + 0x1000) >> 1;
    func_80066B58((vol * (u16)e->unk0) >> 12, (vol * (0x1000 - (u16)e->unk0)) >> 12, voice);
    D_801F76E4.mask = 3;
    v.vx = 0;
    v.vy = 0;
    r.vx = 0;
    r.vy = a;
    r.vz = 0;
    t = abs(((ang + (u16)*yaw) << 20) >> 20);
    v.vz = -t >> 3;
    func_8002CCB4(&r, &D_801FA428);
    ApplyMatrix(&D_801FA428, &v, &out);
    if (out.vx < 0) {
        off = out.vz / 4 + 0x640;
    } else {
        off = out.vz + 0x640;
    }
    D_801F76E4.pitch = off + (u16)e->unk16;
    D_801F76E4.voice = 1 << voice;
    D_801F76E4.mask |= 0x10;
    SpuSetVoiceAttr(&D_801F76E4);
}
#endif

void func_800669C0(Unk800B659C *obj, s16 side) {
    s16 l;
    s16 r;
    s32 d;

    if (D_800B61A4->unk0 == 5 && obj == D_800B659C) {
        if (side > 0) {
            l = 0x10;
            r = 0xA;
        } else {
            l = 0xA;
            r = 0x10;
        }
        D_8018CC68.unk0 = 0;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = 0x1FFF;
        D_8018CC68.unk6 = func_80074910(0x100) + 0x400;
        D_8018CC68.unk8 = func_80074910(2) + 3;
        D_8018CC68.unk16 = l;
        func_800691E8(&D_8018CC68, (s32)func_80067DEC);
        D_8018CC68.unk0 = 0x1000;
        D_8018CC68.unk2 = func_80074910(0x100);
        d = func_80074910(0x80) - 0x40;
        D_8018CC68.unk16 = r;
        D_8018CC68.unk6 += d;
        func_800691E8(&D_8018CC68, (s32)func_80067DEC);
    } else {
        func_800686A0((s16)func_80074910(2) + 3, &obj->pos, (s16)func_80074910(8) + 0xC);
    }
}

extern s16 D_801F76F8;

void func_80066B1C(s32 v) {
    if (*(s16 *)&D_800B5FFC != 1) {
        D_801F76F8 = v;
    } else {
        D_801F76F8 = v / 2;
    }
}

extern SpuVoiceAttr D_801F76E4;
extern SpuVolume D_801FA254[];

void func_80066B58(s32 left, s32 right, s16 voice) {
    if (D_800B6614->unk178C != 0) {
        left = (left + right) >> 1;
        D_801F76E4.volume.left = (left * D_800B6614->unk1786) >> 12;
        D_801F76E4.volume.right = (left * D_800B6614->unk1786) >> 12;
    } else {
        D_801F76E4.volume.left = (left * D_800B6614->unk1786) >> 12;
        D_801F76E4.volume.right = (right * D_800B6614->unk1786) >> 12;
    }
    D_801FA254[voice].left = D_801F76E4.volume.left;
    D_801FA254[voice].right = D_801F76E4.volume.right;
}

void func_80066C30(void) {
    D_801F76E4.volume.left = 0;
    D_801F76E4.volume.right = 0;
    D_801F76E4.mask = 3;
    D_801F76E4.voice = 0xFFFFFF;
    SpuSetVoiceAttr(&D_801F76E4);
}

void func_80066C7C(void) {
    s16 i = 23;

    do {
        D_801F76E4.volume.left = D_801FA254[i].left;
        D_801F76E4.volume.right = D_801FA254[i].right;
        D_801F76E4.mask = 3;
        D_801F76E4.voice = 1 << i;
        SpuSetVoiceAttr(&D_801F76E4);
    } while (i-- != 0);
}

void func_8006902C(s16 v);

void func_80066D18(s16 id) {
    s32 unused[2];

    D_8018CC68.unk0 = 0x800;
    D_8018CC68.unk10 = func_80074910(0x40) + 0x40;
    D_8018CC68.unk2 = 5;
    D_8018CC68.unk4 = 3000;
    D_8018CC68.unk12 = 100;
    D_8018CC68.unk6 = 0x400;
    D_8018CC68.unk14 = -func_80074910(3) - 3;
    D_8018CC68.unk8 = id;
    func_800691E8(&D_8018CC68, (s32)func_8006902C);
    D_8018CC68.unk10 = -func_80074910(0x40) - 0x40;
    D_8018CC68.unk14 = -func_80074910(3) - 3;
    D_8018CC68.unk8 = id;
    func_800691E8(&D_8018CC68, (s32)func_8006902C);
}

extern Unk801DA6D0 D_801DA6D0[];

void func_80066E0C(s16 n) {
    Unk801DA6D0 *p = &D_801DA6D0[n];
    s16 d;
    s16 v;

    if (D_800B622C == 0 || D_801F80B0[3] == NULL || D_800B5D0C == 5) {
        func_80068BD4(n);
        return;
    }
    if ((D_80097304[2] & D_800B6224[0]) || (D_80097304[0] & D_800B6224[0])) {
        p->unk4 = func_8002881C(p->unk4, p->fade.d.vol, 0xFD0);
        p->unk6 = p->unk16;
    } else if (p->unk16 == 0x800) {
        p->unk6 = func_8002881C((u16)p->unk6, p->unk16 >> 1, 8);
        p->unk4 = func_8002881C(p->unk4, 0, 0x400);
    } else {
        p->unk4 = 0;
    }
    if (D_800B659C->unk196 != 0) {
        d = func_80028A48(&D_800B659C->pos, &D_801981F4);
        if (d > 0x2000) {
            d = 0x2000;
        }
        p->unk0 = (D_80094174[((u16)D_800B6126 + func_80028648(&D_801981F4, &D_800B659C->pos)) & 0xFFF] + 0x1000) >> 1;
        v = func_80071B7C(p->unk4, 0, d / 3);
    } else {
        p->unk0 = p->fade.d.pan;
        v = p->unk4;
    }
    func_80066B1C((u16)p->unk6 + p->bend);
    func_80066B58((s16)((v * (u16)p->unk0) >> 12), (s16)((v * (0x1000 - (u16)p->unk0)) >> 12), n);
    D_801F76E4.mask = 0x13;
    D_801F76E4.voice = 1 << n;
    SpuSetVoiceAttr(&D_801F76E4);
}

extern s16 D_800B5748;

void func_800670B8(void) {
    D_8018CC68.unk0 = 0;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0;
    D_8018CC68.unk6 = 0x400;
    D_8018CC68.unk14 = 0;
    switch (D_800B5748) {
    case 0:
        D_8018CC68.unk12 = 0x3000;
        D_8018CC68.unk8 = 0x28;
        D_8018CC68.unk16 = 0x800;
        break;
    case 2:
        D_8018CC68.unk14 = 1;
        D_8018CC68.unk12 = 0x2710;
        D_8018CC68.unk8 = 0x36;
        D_8018CC68.unk16 = 0x4C8;
        break;
    case 3:
        D_8018CC68.unk14 = 1;
        D_8018CC68.unk12 = 0x2FA8;
        D_8018CC68.unk8 = 0x35;
        D_8018CC68.unk16 = 0x384;
        break;
    default:
        D_8018CC68.unk14 = 1;
        D_8018CC68.unk12 = 0x2710;
        D_8018CC68.unk8 = 0x35;
        D_8018CC68.unk16 = 0x4C8;
        break;
    }
    D_8018CC68.unk10 = 0x200;
    func_800691E8(&D_8018CC68, (s32)func_80066E0C);
    D_8018CC68.unk10 = 0xE00;
    D_8018CC68.unk14 = 0;
    func_800691E8(&D_8018CC68, (s32)func_80066E0C);
}

void func_80067210(void) {
    D_800B6374 = func_80074910(4) + 0x24;
}

void func_8006723C(void) {
    D_800B6374 = func_80074910(4) + 0x20;
}

void func_80067268(void) {
    if (D_800B604C->args[0]-- < 0) {
        D_800B6374 = func_80074910(4) + 0x20;
        func_800728A4();
    }
}

void func_80067268(void);

void func_800672BC(void) {
    D_800B5EFC[0] = func_80074910(20) + 30;
    func_80072374(func_80067268, 0);
}

extern s16 D_800B5D2C;

s16 func_800672F8(s16 flag) {
    s32 r;

    if (flag) {
        D_800B5D2C = func_80074910(2) + (s16)(D_800B5D2C + 1);
    }
    r = D_800B5D2C % 6;
    return (r < 0 ? -r : r) + 10;
}

void func_8006738C(void) {
}

void func_80067394(void *p, s16 arg) {
    if (D_800B64E4 == 0) {
        func_800683FC(func_800672F8(1), p);
    } else if (D_800B61A4->unk0 == 5) {
        func_80068200(func_800672F8(1), p);
        func_8006862C(5);
        func_80068500(func_800672F8(1));
    } else {
        func_80068200(func_800672F8(1), p);
        func_800683FC(func_800672F8(1), &D_800B659C->unk50);
    }
}

extern s16 D_800B5D34;

void func_80067470(s16 voice) {
    Unk801DA6D0 *e = &D_801DA6D0[voice];
    s16 d;
    s16 v;
    s16 l;
    s16 r;

    if (D_800B659C->unk196 != 0) {
        d = func_80028A48(&D_800B659C->pos, &D_801981F4);
        if (d > 0x2000) {
            return;
        }
        D_800B5D34 = (D_80094174[((u16)D_800B6126 + func_80028648(&D_800B659C->pos, &D_801981F4)) & 0xFFF] + 0x1000) >> 1;
        v = func_80071B7C(e->unk4, 0, d / 2);
        l = (v * D_800B5D34) >> 12;
        r = (v * (0x1000 - D_800B5D34)) >> 12;
    } else {
        l = (e->unk4 * (u16)e->unk0) >> 12;
        r = (e->unk4 * (0x1000 - (u16)e->unk0)) >> 12;
    }
    func_80066B58(l, r, voice);
}

extern s16 D_800B59A8[];
extern s16 D_800B59B0[];

s32 func_800675D8(s16 a) {
    s32 v = a;

    v *= D_800B59A8[D_800B5748];
    v >>= 12;
    v += D_800B59B0[D_800B5748];
    return (s16)v;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B59A8);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B59B0);

extern s16 D_800B59A4;
extern u16 D_800B5764[];

void func_80067630(void) {
    D_8018CC68.unk2 = 0;
    if (D_800B659C->unk196 != 0) {
        D_8018CC68.unk0 = 0x800;
        D_8018CC68.unk4 = D_800B59A4 / 2;
    } else {
        D_8018CC68.unk0 = 0;
        D_8018CC68.unk6 = 0x41A;
        D_8018CC68.unk4 = D_800B59A4;
        D_8018CC68.unk8 = D_800B5764[D_800B5748];
        func_800691E8(&D_8018CC68, 0);
        D_8018CC68.unk0 = 0x1000;
    }
    D_8018CC68.unk6 = 0x418;
    D_8018CC68.unk8 = D_800B5764[D_800B5748];
    func_800691E8(&D_8018CC68, 0);
}

extern s16 D_800B5736;
extern s16 D_800B5738;
extern s16 D_800B65BC;

void func_8006772C(void) {
    D_800B5736 = 1;
    D_800B5738 = 0x226;
    D_800B65BC = 0;
}

extern s16 D_800B573A;
extern s16 D_800B573C;
extern s16 D_800B66E4;
extern s16 D_800B59B8[];
extern s16 D_800B59C0[];
extern s16 D_80093970[][4];
extern s16 D_80093990[][4];

typedef struct {
    u8 pad0[0x60];
    s16 unk60;
    u8 pad62[0x42];
    SVECTOR vel;
    u8 padAC[0xCA];
    s16 unk176;
} Unk80067754_Car;

void func_80067754(voice)
s16 voice;
{
    Unk801DA6D0 *e = &D_801DA6D0[voice];
    s16 max = *(s16 *)&D_80092480[D_800B659C->unk8].pad2E[8];
    s16 speed = func_80028AF8(&((Unk80067754_Car *)D_800B659C)->vel);
    s16 k;
    s16 d;
    s32 limit;
    s32 p;

    if (D_800B622C == 0 || D_801F80B0[3] == NULL) {
        func_80068BD4(voice);
        return;
    }
    k = speed * 4095 / max;
    if (D_800B573C < speed || ((Unk80067754_Car *)D_800B659C)->unk60 == max) {
        if (D_800B66E4 <= 0) {
            func_80067630();
        }
        D_800B66E4 = 16;
    }
    D_800B573C = func_80028AF8(&((Unk80067754_Car *)D_800B659C)->vel);
    D_800B66E4--;
    if (D_800B66E4 > 0) {
        D_800B5738 = func_8002881C(D_800B5738, D_800B59C0[D_800B5736], D_80093990[D_800B5748][D_800B5736] * D_800B56A2);
        if (D_800B5738 == D_800B59C0[D_800B5736]) {
            D_800B65BC += D_800B56A2;
            if (D_800B5736 == 3) {
                D_800B59A6--;
                if (D_800B59A6 < 0) {
                    D_800B59A6 = func_80074910(120) + 200;
                    D_800B65BC = 0;
                }
            } else if (D_80093970[D_800B5748][D_800B5736] < D_800B65BC) {
                D_800B573A = 0xC78;
                D_800B5736++;
                D_800B5738 = D_800B59B8[D_800B5736];
                D_800B65BC = 0;
                ((Unk80067754_Car *)D_800B659C)->unk176 = 0x1180;
            }
        }
    } else {
        limit = (D_800B5738 << 12) / 1200;
        D_800B65BC = 0;
        if (k < limit) {
            d = (limit - k) >> 5;
            if (d > 8) {
                d = 8;
            }
            if (d == 0) {
                d = 1;
            }
            D_800B5738 = func_8002881C(D_800B5738, D_800B59B8[D_800B5736], d * D_800B56A2);
        }
        if (D_800B5738 == D_800B59B8[D_800B5736] && D_800B5736 != 0) {
            D_800B5736--;
        }
    }
    D_800B573A = func_8002881C(D_800B573A, 6000, D_800B56A2 << 6);
    e->unk4 = (D_800B573A * e->fade.d.vol) >> 12;
    func_80067470(voice);
    p = func_800675D8((s16)(D_800B5738 + e->unk16));
    if (D_800B659C->unk124 != 0) {
        D_800B5738 = D_800B59C0[D_800B5736];
        D_800B5736 = 3;
        p += D_800B659C->unk124 * 20;
    } else if (D_800B659C->unk14C > 8) {
        p += 0x200;
    }
    func_80066B1C((s16)p);
    D_801F76E4.mask = 0x13;
    D_801F76E4.voice = 1 << voice;
    SpuSetVoiceAttr(&D_801F76E4);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B59B8);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B59C0);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B59C8);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B59D0);

extern s16 D_800B573A;

void func_80067CA8(voice)
s16 voice;
{
    Unk801DA6D0 *e = &D_801DA6D0[voice];
    s32 p;

    if (D_800B622C == 0 || D_801F80B0[3] == NULL) {
        func_80068BD4(voice);
        return;
    }
    e->unk4 = (D_800B573A * e->fade.d.vol) >> 12;
    func_80067470(voice);
    p = func_800675D8((s16)(func_80074910(8) + (D_800B5738 + e->unk16)));
    if (D_800B659C->unk124 != 0) {
        p += D_800B659C->unk124 * 15;
    } else if (D_800B659C->unk14C > 8) {
        p += 0x200;
    }
    func_80066B1C((s16)p);
    D_801F76E4.mask = 0x13;
    D_801F76E4.voice = 1 << voice;
    SpuSetVoiceAttr(&D_801F76E4);
}

void func_80067DEC(s16 voice) {
    Unk801DA6D0 *e = &D_801DA6D0[voice];
    s16 st;

    if (e->unkC > 10) {
        st = SpuGetKeyStatus(1 << voice);
        if (st == 0 || st == 3) {
            func_80068BD4(voice);
            return;
        }
    }
    if (e->unk16 < e->unkC) {
        e->unk4 -= 0x100;
        if (e->unk4 < 0) {
            e->unk4 = 0;
        }
        func_80066B58((s16)((e->unk4 * (u16)e->unk0) >> 12), (s16)((e->unk4 * (0x1000 - (u16)e->unk0)) >> 12), voice);
        D_801F76E4.mask = 3;
        D_801F76E4.voice = 1 << voice;
        SpuSetVoiceAttr(&D_801F76E4);
    }
    if (e->unk4 == 0) {
        func_80068BD4(voice);
    }
}

extern s16 D_800B6C78[];
extern s16 D_800B59C8[];
extern s16 D_800B59D0[];
extern s16 D_800B574C[];
extern s16 D_800B5754[];
extern s16 D_800B575C[];
extern s16 D_800B576C[];
void func_80067CA8();
void func_80067754();

void func_80067F3C(void) {
    D_800B5748 = D_800B6C78[D_800B659C->unk8] - 1;
    D_800B622C = 1;
    D_800B573A = 0xC78;
    D_8018CC68.unk0 = 0x800;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk12 = D_800B59C8[D_800B5748];
    D_8018CC68.unk8 = D_800B574C[D_800B5748];
    D_8018CC68.unk16 = 2;
    func_800691E8(&D_8018CC68, (s32)func_80067CA8);
    D_8018CC68.unk0 = 0x800;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk12 = D_800B59C8[D_800B5748];
    D_8018CC68.unk8 = D_800B574C[D_800B5748];
    D_8018CC68.unk16 = 3;
    func_800691E8(&D_8018CC68, (s32)func_80067754);
    D_8018CC68.unk0 = 0x200;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk12 = D_800B59D0[D_800B5748];
    D_8018CC68.unk8 = D_800B5754[D_800B5748];
    D_8018CC68.unk16 = 0;
    func_800691E8(&D_8018CC68, (s32)func_80067CA8);
    D_8018CC68.unk0 = 0xE00;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk12 = D_800B59D0[D_800B5748];
    D_8018CC68.unk8 = D_800B575C[D_800B5748];
    D_8018CC68.unk16 = 1;
    func_800691E8(&D_8018CC68, (s32)func_80067CA8);
    D_8018CC68.unk0 = 0x1000;
    D_8018CC68.unk2 = 200;
    D_8018CC68.unk4 = 0x3FFF;
    D_8018CC68.unk6 = 0x402;
    D_8018CC68.unk8 = D_800B576C[D_800B5748];
    func_800691E8(&D_8018CC68, 0);
    D_8018CC68.unk0 = 0;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0x3FFF;
    D_8018CC68.unk6 = 0x400;
    func_800691E8(&D_8018CC68, 0);
    D_800B64CC = 0x2D;
    func_800670B8();
}

void func_800681F0(void) {
    D_800B622C = 0;
}

extern s16 D_800B63DC;

void func_80068200(s16 id, void *pos) {
    u8 unused[8];
    s32 dist = func_80028A48(pos, &D_801981F4);

    if (dist < 0x2001) {
        s32 ang = func_80028648(&D_801981F4, pos);

        D_800B5D34 = (D_80094174[((u16)D_800B6126 + ang) & 0xFFF] + 0x1000) >> 1;
        D_800B63DC = func_80071B7C(0x3FFF, 0, dist / 2);
        D_8018CC68.unk0 = D_800B5D34;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = D_800B63DC;
        D_8018CC68.unk6 = func_80074910(0x100) + 0x400;
        D_8018CC68.unk8 = id;
        func_800691E8(&D_8018CC68, 0);
    }
}

void func_80068304(s16 id, VECTOR *pos) {
    u8 unused[8];
    s32 dist = func_80028A48(pos, &D_801981F4);

    if (dist < 0x2001) {
        s32 ang = func_80028648(&D_801981F4, pos);

        D_800B5D34 = (D_80094174[((u16)D_800B6126 + ang) & 0xFFF] + 0x1000) >> 1;
        D_800B63DC = func_80071B7C(0x3FFF, 0, dist / 2);
        D_8018CC68.unk0 = D_800B5D34;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = D_800B63DC;
        D_8018CC68.unk6 = 0x400;
        D_8018CC68.unk8 = id;
        func_800691E8(&D_8018CC68, 0);
    }
}

void func_800683FC(s16 id, void *pos) {
    u8 unused[8];
    s32 dist = func_80028A48(pos, &D_801981F4);

    if (dist < 0x2001) {
        s32 ang = func_80028648(&D_801981F4, pos);

        D_800B5D34 = (D_80094174[((u16)D_800B6126 + ang) & 0xFFF] + 0x1000) >> 1;
        D_800B63DC = func_80071B7C(0x3FFF, 0, dist / 2);
        D_8018CC68.unk0 = D_800B5D34;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = D_800B63DC;
        D_8018CC68.unk6 = func_80074910(0x100) + 0x400;
        D_8018CC68.unk8 = id;
        func_800691E8(&D_8018CC68, 0);
    }
}

void func_80068500(s32 id) {
    u8 unused[8];
    s32 d;

    D_8018CC68.unk0 = 0;
    D_8018CC68.unk2 = 10;
    D_8018CC68.unk4 = 0x3FFF;
    D_8018CC68.unk6 = func_80074910(100) + 0x400;
    D_8018CC68.unk8 = id;
    func_800691E8(&D_8018CC68, 0);
    D_8018CC68.unk0 = 0x1000;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0x3FFF;
    d = func_80074910(0x20) - 0x10;
    D_8018CC68.unk6 += d;
    func_800691E8(&D_8018CC68, 0);
}

void func_800685C0(s16 arg0, s16 arg1, s16 arg2) {
    s32 unused[2];

    D_8018CC68.unk0 = arg2;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = arg1;
    D_8018CC68.unk6 = func_80074910(100) + 0x400;
    D_8018CC68.unk8 = arg0;
    func_800691E8(&D_8018CC68, 0);
}

void func_8006862C(s16 arg0) {
    s32 unused[2];

    D_8018CC68.unk0 = 0x800;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0x3FFF;
    D_8018CC68.unk6 = func_80074910(0x80) + 0x400;
    D_8018CC68.unk8 = arg0;
    func_800691E8(&D_8018CC68, 0);
}

void func_800686A0(s16 id, VECTOR *pos, s16 arg2) {
    u8 unused[8];
    s16 dist = func_80028A48(pos, &D_801981F4);

    if (dist < 0x2001) {
        s32 ang = func_80028648(&D_801981F4, pos);
        s16 pan = (D_80094174[((u16)D_800B6126 + ang) & 0xFFF] + 0x1000) >> 1;
        s16 vol = func_80071B7C(0x3FFF, 0, dist / 2);

        D_8018CC68.unk0 = pan;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = vol;
        D_8018CC68.unk6 = func_80074910(0x200) + 0x300;
        D_8018CC68.unk8 = id;
        D_8018CC68.unk16 = arg2;
        func_800691E8(&D_8018CC68, (s32)func_80067DEC);
    }
}

void func_800687A8(id)
s16 id;
{
    s32 unused[2];
    s16 i = 3;

    do {
        D_8018CC68.unk0 = (i << 12) / 3;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = 0x3FFF;
        D_8018CC68.unk6 = func_80074910(0x200) + 0x300;
        D_8018CC68.unk8 = id;
        func_800691E8(&D_8018CC68, 0);
    } while (i--);
    D_8018CC68.unk0 = 0x800;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0x3FFF;
    D_8018CC68.unk6 = 0x100;
    D_8018CC68.unk8 = id;
    func_800691E8(&D_8018CC68, 0);
}

extern s32 D_801FA0C4[];
extern s16 D_800B6404;
extern u32 D_800B621C;

void func_80066B58(s32 left, s32 right, s16 voice);
void SpuSetKey(long on_off, unsigned long voice_bit);

void func_8006889C(s16 voice) {
    s32 ch = voice;
    s16 snd = D_800B64CC;
    u32 bit;
    s16 status;

    if (snd != 0) {
        if (snd != D_800B6404) {
            D_800B6404 = snd;
            bit = 1 << ch;
            status = SpuGetKeyStatus(bit);
            if (status != 0 && status != 3) {
                return;
            }
            SpuSetKey(0, bit);
            D_800B621C |= bit;
            func_80066B58(0xFB8, 0x3FFF, ch);
            D_801F76E4.mask |= 3;
            D_801F76E4.addr = D_801FA0C4[D_800B64CC];
            D_801F76E4.mask = 0x83;
            D_801F76E4.voice = bit;
            SpuSetVoiceAttr(&D_801F76E4);
        }
        D_800B64CC = 0;
    }
}

void func_8006899C(s32 n) {
    u8 unused[8];

    D_800B64CC = n;
}

void func_800689B0(void) {
    D_8018CC68.unk0 = 0x200;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0;
    D_8018CC68.unk6 = 0x400;
    D_8018CC68.unk8 = 5;
    D_8018CC68.unk18 = 200;
    D_8018CC68.unk19 = 120;
    D_8018CC68.unk1A = 80;
    D_800B64CC = 0;
    func_800691E8(&D_8018CC68, (s32)func_8006889C);
}

extern s16 D_800B62DC;

void func_80068A3C(s16 voice) {
    s32 ch = voice;
    s16 snd = D_800B6374;
    u32 bit;
    s16 status;

    if (snd != 0) {
        if (snd != D_800B62DC) {
            D_800B62DC = snd;
            bit = 1 << ch;
            status = SpuGetKeyStatus(bit);
            if (status != 0 && status != 3) {
                return;
            }
            SpuSetKey(0, bit);
            D_800B621C |= bit;
            func_80066B58(0x3FFF, 0xFB8, ch);
            D_801F76E4.addr = D_801FA0C4[D_800B6374];
            D_801F76E4.mask = 0x83;
            D_801F76E4.voice = bit;
            SpuSetVoiceAttr(&D_801F76E4);
        }
        D_800B6374 = 0;
    }
}

void func_80068B34(s32 n) {
    u8 unused[8];

    D_800B6374 = n;
}

void func_80068B48(void) {
    D_8018CC68.unk0 = 0x200;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0;
    D_8018CC68.unk6 = 0x400;
    D_8018CC68.unk8 = 5;
    D_8018CC68.unk18 = 80;
    D_8018CC68.unk19 = 30;
    D_8018CC68.unk1A = 10;
    D_800B6374 = 0;
    func_800691E8(&D_8018CC68, (s32)func_80068A3C);
}

typedef struct {
    u32 unk0;
    u8 pad4[0x14];
    s32 unk18;
    u8 pad1C[0xC];
} Unk801DA6DC;

extern Unk801DA6DC D_801DA6DC[];

void func_80068BD4(s16 voice) {
    s32 bit;

    D_801DA6DC[voice].unk18 = 0;
    D_801DA6DC[voice].unk0 = -1;
    func_80066B58(0, 0, voice);
    D_801F76E4.mask = 3;
    bit = 1 << voice;
    D_801F76E4.voice = bit;
    SpuSetVoiceAttr(&D_801F76E4);
    SpuSetKey(0, bit);
}

extern s16 D_800B655C;
extern s16 D_800B5EEC;
extern u8 D_800B64BC;

extern long SpuSetReverbVoice(long on_off, unsigned long voice_bit);

void func_80068C70(void) {
    SpuVoiceAttr attr;
    s16 i;

    D_800B655C = -1;
    D_800B5EEC = 0;
    D_800B621C = 0;
    D_800B64BC = 0;
    i = 0x17;
    do {
        D_801DA6DC[i].unk0 = -1;
        D_801DA6DC[i].unk18 = 0;
        D_801FA254[i].left = 0;
        D_801FA254[i].right = 0;
    } while (i--);
    D_800B622C = 0;
    D_800B6404 = -1;
    D_800B62DC = -1;
    D_800B64CC = 0;
    D_800B6374 = 0;
    SpuSetKey(0, 0xFFFFFF);
    attr.mask = 0xFF93;
    attr.voice = 0xFFFFFF;
    attr.volume.left = 0x3FFF;
    attr.volume.right = 0x3FFF;
    attr.pitch = 0x1000;
    attr.a_mode = 1;
    attr.s_mode = 1;
    attr.r_mode = 3;
    attr.ar = 0;
    attr.dr = 0;
    attr.sr = 0;
    attr.rr = 0;
    attr.sl = 15;
    SpuSetReverbVoice(0, 0xFFFFFF);
    SpuSetVoiceAttr(&attr);
    D_800B655C = 0;
}

void func_80068DCC(void) {
    SpuSetKey(1, D_800B621C);
    D_800B621C = 0;
}

extern u8 D_800B656C;

void func_80068DFC(void) {
    s32 n;

    if (D_800B5EB4 != 0 && D_800B655C == 0) {
        func_80068DCC();
        n = 0x117;
        D_800B656C = n;
        do {
            if (D_801DA6D0[D_800B656C].unk24 != 0) {
                D_801DA6D0[D_800B656C].unkC += D_800B56A2;
                ((void (*)())D_801DA6D0[D_800B656C].unk24)(D_800B656C);
            }
        } while (D_800B656C--);
    }
}

void func_80068EE0(s16 voice) {
    s16 status = SpuGetKeyStatus(1 << voice);

    if (D_801DA6DC[voice].unk0 >= 6 && (status == 0 || status == 3)) {
        func_80068BD4(voice);
    }
}

void func_80068F58(s16 voice) {
    Unk801DA6D0 s;
    Unk801DA6D0 *e = &D_801DA6D0[voice];

    if (e->unkC == 8 && e->unk4 > 0x100) {
        s.unk0 = 0x1000 - e->unk0;
        s.unk2 = e->unk2;
        s.unk4 = e->unk4 >> 1;
        s.unk6 = e->unk6;
        s.unk8 = e->unk8;
        func_800691E8((Unk8015EB3C *)&s, (s32)func_80068F58);
    } else if (e->unkC > 8) {
        func_80068EE0(voice);
    }
}

void func_8006902C(s16 v) {
    Unk801DA6D0 *e = &D_801DA6D0[v];
    s32 n;

    D_801F76E4.mask = 0;
    if (e->fade.d.vol != 0) {
        e->unk4 += e->fade.d.vol;
        if (e->unk4 <= 0) {
            e->unk4 = 0;
            D_801DA6D0[v].unk24 = 0;
        } else if (e->unk4 > 0x1000) {
            e->unk4 = 0x1000;
        }
    }
    if (e->fade.any != 0) {
        e->unk0 += e->fade.d.pan;
        func_80066B58((s16)((e->unk4 * (u16)e->unk0) >> 12), (s16)((e->unk4 * (0x1000 - (u16)e->unk0)) >> 12), v);
        D_801F76E4.mask |= 3;
    }
    if (e->bend != 0) {
        n = (u16)e->unk6 + e->bend;
        func_80066B1C((u16)e->unk6);
        D_801F76E4.mask |= 0x10;
        if (n <= 0) {
            e->unk4 = 0;
            D_801DA6D0[v].unk24 = 0;
        } else {
            e->unk6 = n;
        }
    }
    D_801F76E4.voice = 1 << v;
    SpuSetVoiceAttr(&D_801F76E4);
    func_80068EE0(v);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 pad1B;
    struct Task *task;
    s32 unk20;
    s32 unk24;
} Unk800691E8;

extern s16 D_800B5EB4;
extern s16 D_800B5FB4;
extern s16 D_800B655C;

s32 func_800691E8(Unk8015EB3C *e, s32 arg1) {
    Unk800691E8 *p;
    s16 found = 0;
    s16 i;

    if (D_800B5EB4 == 0 || D_800B655C != 0) {
fail:
        return -1;
    }
    i = 24;
    do {
        D_800B5EEC = (D_800B5EEC + 1) % 24;
        if (D_801DA6D0[D_800B5EEC].unk24 == 0) {
            found = -1;
            break;
        }
    } while (i--);
    if (found == 0) {
        goto fail;
    }
    D_800B655C = -1;
    SpuSetKey(0, 1 << D_800B5EEC);
    D_801F76E4.voice = 1 << D_800B5EEC;
    D_801F76E4.mask = 0xFF93;
    D_801F76E4.volmode.left = D_801F76E4.volmode.right = 1;
    func_80066B58((s16)((e->unk4 * (u16)e->unk0) >> 12), (s16)((e->unk4 * (0x1000 - (u16)e->unk0)) >> 12), D_800B5EEC);
    func_80066B1C((u16)e->unk6 + abs(e->unk2));
    D_801F76E4.addr = D_801FA0C4[(u16)e->unk8];
    D_801F76E4.a_mode = 1;
    D_801F76E4.s_mode = 1;
    D_801F76E4.r_mode = 3;
    D_801F76E4.ar = 0x28;
    D_801F76E4.dr = 0;
    D_801F76E4.sr = 0;
    D_801F76E4.rr = 2;
    D_801F76E4.sl = 15;
    D_801F76E4.voice = 1 << D_800B5EEC;
    if (D_800B5FB4 == 0) {
        SpuSetReverbVoice(1, 1 << D_800B5EEC);
    }
    SpuSetVoiceAttr(&D_801F76E4);
    if (arg1 == 0) {
        D_801DA6D0[D_800B5EEC].unk24 = 0;
        D_801DA6D0[D_800B5EEC].unkC = -1;
    } else {
        p = (Unk800691E8 *)&D_801DA6D0[D_800B5EEC];
        p->unk0 = e->unk0;
        p->unk2 = e->unk2;
        p->unk4 = e->unk4;
        p->unk6 = e->unk6;
        p->unk8 = e->unk8;
        p->unk10 = e->unk10;
        p->unk12 = e->unk12;
        p->unk14 = e->unk14;
        p->unk16 = e->unk16;
        p->unkC = 0;
        p->unk18 = e->unk18;
        p->unk19 = e->unk19;
        p->unk1A = e->unk1A;
        p->task = D_800B604C;
        p->unk20 = *(s32 *)((u8 *)D_800B604C + 0x20);
        D_801DA6D0[D_800B5EEC].unk24 = arg1;
    }
    D_800B621C |= D_801F76E4.voice;
    D_800B655C = 0;
    return D_800B5EEC;
}

void func_80069590(s32 vol, s32 pan) {
    SpuCommonAttr attr;
    s32 d = (vol * pan) >> 14;

    attr.mask = 0x3;
    attr.mvol.left = vol - d;
    attr.mvol.right = vol + d;
    SpuSetCommonAttr(&attr);
}

extern char D_801FA2BC[];

void func_800695DC(void) {
    SpuVoiceAttr v;
    SpuCommonAttr c;
    SpuReverbAttr r;

    SpuInitMalloc(16, D_801FA2BC);
    SpuSetTransferMode(0);
    c.mask = 0x3F3;
    c.mvol.left = 0x3FFF;
    c.mvol.right = 0x3FFF;
    c.mvolx.left = 0x3FFF;
    c.mvolx.right = 0x3FFF;
    c.cd.volume.left = func_80071B7C(0, 0x3FFF, D_800B6614->unk1784);
    c.cd.volume.right = func_80071B7C(0, 0x3FFF, D_800B6614->unk1784);
    c.cd.reverb = 0;
    c.cd.mix = 1;
    SpuSetCommonAttr(&c);
    if (D_800936C4[D_800B640C].unkA != 0) {
        r.mode = 5;
        r.mask = 0x1F;
        SpuSetReverbModeParam(&r);
        r.depth.left = 0;
        r.depth.right = 0;
        r.mask = 6;
        SpuSetReverbDepth(&r);
        SpuReserveReverbWorkArea(1);
        SpuClearReverbWorkArea(5);
        SpuSetReverb(1);
        r.depth.left = 0x2EE0;
        r.depth.right = 0x2EE0;
        r.mask = 6;
        SpuSetReverbDepth(&r);
    } else {
        r.depth.left = 0;
        r.depth.right = 0;
        r.mask = 6;
        SpuSetReverbDepth(&r);
        SpuClearReverbWorkArea(0x100);
        SpuReserveReverbWorkArea(0);
        SpuSetReverb(0);
    }
    v.mask = 0xFF93;
    v.voice = 0xFFFFFF;
    v.volume.left = 0x3FFF;
    v.volume.right = 0x3FFF;
    v.pitch = 0x1000;
    v.a_mode = 1;
    v.s_mode = 1;
    v.r_mode = 3;
    v.ar = 0;
    v.dr = 0;
    v.sr = 0;
    v.rr = 0;
    v.sl = 15;
    SpuSetVoiceAttr(&v);
}

typedef struct {
    u8 pad0[8];
    s32 offset;
    u8 padC[0x2C];
} Unk800697A8_Entry;

typedef struct {
    s32 count;
    s32 size;
    Unk800697A8_Entry entries[1];
} Unk800697A8;

extern char D_80086F1C[];

s32 func_800697A8(s32 base, Unk800697A8 *bank) {
    s32 count = bank->count;
    Unk800697A8_Entry *e = bank->entries;
    u8 *data = (u8 *)(e + count);
    s32 addr = SpuMalloc(bank->size);
    s32 i;

    if (addr == -1) {
        printf(D_80086F1C);
    } else {
        SpuSetTransferStartAddr(addr);
        SpuRead(data, bank->size);
        for (i = count - 1; i != -1; i--) {
            D_801FA0C4[base++] = addr + e->offset;
            e++;
        }
    }
    return addr;
}

void func_80069894(void) {
    D_8018CC68.unk0 = 0x800;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0x3000;
    D_8018CC68.unk6 = 0x400;
    D_8018CC68.unk8 = 0x48;
    func_800691E8(&D_8018CC68, 0);
}

void func_800698F0(void) {
    D_8018CC68.unk0 = 0x800;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0x3000;
    D_8018CC68.unk6 = 0x400;
    D_8018CC68.unk8 = func_80074910(20) + 20;
    func_800691E8(&D_8018CC68, 0);
}

INCLUDE_DATA("asm/dh3/nonmatchings/ui/results", D_80093970);

INCLUDE_DATA("asm/dh3/nonmatchings/ui/results", D_80093990);
