#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh2/anim.h"
#include "dh2/dh2.h"
#include "dh2/movie.h"
#include "dh2/texture.h"
#include "dh2/unk_80063ACC.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/cd_audio.h"
#include "dh2/engine/system.h"
#include "dh2/gfx/anim.h"
#include "dh2/level/level_setup.h"
#include "dh2/ui/high_score.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

extern char D_8009396C[];
extern char D_80093980[];
extern char D_80093990[];
extern Color4 D_800B66DC;
extern Color4 D_800B66E0;
extern Color4 D_800B66E4;
extern Color4 D_800B66E8;
extern char D_800B66EC[];
extern Color4 D_800B66F4;
extern Color4 D_800B66F8;
extern Color4 D_800B6704;
extern Color4 D_800B6708;

void func_800645A8(void);
extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);

extern void MoveImage(RECT *rect, s32 x, s32 y);

void func_80062400(void) {
    RECT r0 = {0x280, 0x100, 0x80, 0x100};
    RECT r1 = {0x300, 0x100, 0x100, 0x100};
    s16 i;
    s32 x;

    DrawSync(0);
    MoveImage(&r0, 0x280, 0);
    DrawSync(0);
    MoveImage(&r1, 0x300, 0);
    DrawSync(0);
    i = 0x2FF;
    do {
        x = ((i + 0x40) & 0x40) + 0x280;
        D_8015EB78[i].tpage0 = GetTPage(0, 0, x, 0);
        D_8015EB78[i].tpage1 = GetTPage(0, 1, x, 0);
        D_8015EB78[i].tpage2 = GetTPage(0, 2, x, 0);
        D_8015EB78[i].clut = GetClut(D_8015EB78[i].cx * 16, D_8015EB78[i].cy);
    } while (i--);
}

extern SVECTOR D_800B66C4;
extern SVECTOR D_800B66CC;

void func_80062594(void) {
    Unk800628E4 *obj = (Unk800628E4 *)D_800B6DE0->vals;
    SVECTOR offset = D_800B66C4;
    SVECTOR zero = D_800B66CC;
    SVECTOR pos;
    s16 alive;
    s16 i;
    s16 fade;
    s16 t;

    fade = 0;
    t = 0;
    alive = 0;
    i = 4;
    while (i--) {
        if (obj->state[i] != 5) {
            alive = -1;
            switch (obj->state[i]) {
            case 0:
                t = obj->unk1C8[i] += 100;
                fade = func_80072734(0, 0xFE5, (s16)t);
                if (obj->unk1C8[i] > 0x1000) {
                    obj->state[i] = 2;
                    if (obj->unk1F4[i] == 0x16) {
                        func_80035448(&obj->anim[i].anim, 0x39, 0, 0x52, 8);
                    } else if (obj->unk1F4[i] == 0x15) {
                        func_80035448(&obj->anim[i].anim, 0x22, 0, 0x52, 8);
                    } else if (obj->unk1F4[i] == 0x17) {
                        func_80035448(&obj->anim[i].anim, 0x38, 0, 0x52, 8);
                    }
                }
                break;
            case 2:
                t = 0x1000;
                fade = 0x1000;
                break;
            case 3:
                t = 0x1000;
                if (obj->unk30[i].vy != 0) {
                    obj->rot[i].vx += 0;
                    obj->rot[i].vy += 90;
                    obj->rot[i].vz += 70;
                    obj->pos[i].vx += obj->unk30[i].vx;
                    obj->pos[i].vy += obj->unk30[i].vy;
                    obj->pos[i].vz += obj->unk30[i].vz;
                }
                fade = 0x1000;
                break;
            case 4:
                t = obj->unk1C8[i] += 100;
                func_80072734(0x1000, 0, (s16)t * 2 - 0x2000);
                fade = 0;
                obj->state[i] = 5;
                break;
            }
            func_80025D44(&obj->out[i].vx, &obj->pos[i].vx, t, &pos.vx);
            func_80035A18(&pos, &obj->rot[i], fade, 0, &obj->anim[i].anim);
            func_8003580C(&obj->anim[i].anim);
        }
    }
    if (alive == 0) {
        func_8007345C();
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66C4);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66CC);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66DC);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66E0);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66E4);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66E8);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66EC);

extern SVECTOR D_800B66D4;

void func_800628E4(Unk800628E4 *obj, s16 idx, s16 arg2) {
    SVECTOR v = D_800B66D4;

    obj->pos[idx].vx = idx * 500 - 750;
    obj->pos[idx].vy = 0;
    obj->pos[idx].vz = obj->unk1F2;
    obj->rot[idx].vx = 0;
    obj->rot[idx].vy = func_800754C8(0x1000);
    obj->rot[idx].vz = 0;
    obj->state[idx] = 0;
    obj->unk1C8[idx] = func_800754C8(0x800);
    obj->unk1E0[idx] = 0;
    func_80024F70(&obj->rot[idx], &v, &obj->pos[idx], &obj->out[idx]);
    func_80035384(&obj->anim[idx]);
    func_80034DF4(&obj->anim[idx], arg2);
    func_80035448(&obj->anim[idx], 14, func_800353DC(14), 0xA4, 8);
    obj->unk1F4[idx] = arg2;
}

extern void func_80062594();

Unk800628E4 *func_80062A3C(s16 a, s16 b) {
    struct Task *task;
    Unk800628E4 *obj;
    s16 i;
    s16 n;

    task = (struct Task *)func_8007307C(func_80062594, 9, 0x200);
    i = 3;
    if (task != NULL) {
        obj = (Unk800628E4 *)task->vals;
        obj->unk1F2 = a;
        while (1) {
            func_800628E4(obj, i, b);
            n = i--;
            if (n == 0) break;
        }
        obj->unk1EE = 0;
        obj->unk1EC = 0;
        return obj;
    }
    return NULL;
}

void func_80062AD8(void) {
    Unk80063ACC *d = (Unk80063ACC *)D_800B6DE0->vals;
    s16 i, j;

    i = 3;
    do {
        Unk800628E4 *o = d->unk4[i];
        j = 3;
        do {
            o->state[j] = 5;
        } while (j--);
    } while (i--);
}

void func_80062B38(s32 b) {
    Unk80063ACC *d = (Unk80063ACC *)D_800B6DE0->vals;
    s16 i = 3;

    do {
        d->unk4[i] = func_80062A3C((s16)(i * 500 - 750), (s16)b);
    } while (i--);
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk80062BD0;

void func_80062BD0(void) {
    Unk80062BD0 *p = (Unk80062BD0 *)D_800B6DE0->vals;

    func_8006851C(p->unk0, p->unk2);
    p->unk0 += 8;
    p->unk2 += 0x40;
    func_80067E08();
    func_8003D5C8();
    if (D_800B6B08 == 6) {
        if (D_800B72A0 == 1 || D_800B72A0 == 4) {
            func_800735F8(8);
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_80069518;
            }
        } else {
            D_800B6D38 = 0;
            func_800246A8(0x200);
            D_800B6BD8 = D_800B70E8 >> 1;
            D_800B6BE0 = D_800B71C8 >> 1;
            func_800739F8();
            func_800735F8(8);
            func_80023754(0x14);
            func_8007345C();
        }
    }
}

void func_80062D04(void) {
}

void func_80062D0C(Unk80063ACC *p) {
    Color4 top1 = D_800B66DC;
    Color4 bottom1 = D_800B66E0;
    Color4 top2 = D_800B66E4;
    Color4 bottom2 = D_800B66E8;
    s32 w;
    s32 h;

    D_800B66EC[1] = p->unk46 / 100 + '0';
    if (p->unk48 < 0x100) {
        p->unk48 += D_800B639E * 20;
        if (p->unk48 >= 0x100) {
            top1.c[0] = 0xFF;
            top1.c[1] = 0xFF;
            top1.c[2] = 0xFF;
            bottom1.c[0] = 0xFF;
            bottom1.c[1] = 0xFF;
            bottom1.c[2] = 0xFF;
            p->unk48 = 0x100;
            func_80076478(0xA0, 0x4C, D_800B66EC, 0x1000, 600, top1.c, bottom1.c);
        }
    } else {
        p->unk48 = 0x100;
        func_80076478(0xA0, 0x4C, D_800B66EC, 0x1000, 600, top2.c, bottom2.c);
    }
    w = 0x80000 / p->unk48;
    h = 0x38400 / p->unk48;
    switch (p->unk2C) {
    case 0:
        func_80076478(0xA0, 0x34, func_80078980(D_8009396C), (s16)w, (s16)h, top1.c, bottom1.c);
        p->unk2A = p->unk22;
        break;
    case 1:
        func_80076478(0xA0, 0x34, func_80078980(D_80093980), (s16)w, (s16)h, top1.c, bottom1.c);
        p->unk2A = 100 - p->unk22;
        break;
    case 2:
        func_80076478(0xA0, 0x34, func_80078980(D_80093990), (s16)w, (s16)h, top1.c, bottom1.c);
        p->unk2A = 100 - p->unk22;
        break;
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66F4);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66F8);

void func_80063004(Unk80063ACC *p) {
    Color4 top1 = D_800B66DC;
    Color4 bottom1 = D_800B66E0;
    Color4 top2 = D_800B66E4;
    Color4 bottom2 = D_800B66E8;
    s16 n;
    s32 w;
    s32 h;
    u8 *t1 = top1.c;
    u8 *b1 = bottom1.c;

    if (p->unk48 > 0x300) {
        return;
    }
    n = p->unk48 + D_800B639E * 32;
    w = 0x80000 / n;
    h = 0x38400 / n;
    p->unk48 = n;
    switch (p->unk4C) {
    case 0:
        func_80076478(0xA0, 0x34, func_80078980(D_8009396C), (s16)w, (s16)h, t1, b1);
        break;
    case 1:
        func_80076478(0xA0, 0x34, func_80078980(D_80093980), (s16)w, (s16)h, t1, b1);
        break;
    case 2:
        func_80076478(0xA0, 0x34, func_80078980(D_80093990), (s16)w, (s16)h, t1, b1);
        break;
    }
}

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
    u8 pad15[0x17];
} Unk800631EC_Anim;

extern u8 D_800B6424[];
extern s16 D_800B6A74;
extern s16 D_800B6D28;

typedef struct {
    SVECTOR pos[4];
    u8 pad20[0x10];
    SVECTOR vel[4];
    u8 pad50[0x70];
    Unk800631EC_Anim anim[4];
    u8 pad170[0x64];
    s16 unk1D4[4];
    u8 pad1DC[4];
    s16 unk1E0[4];
} Unk800631EC_Part;

typedef struct {
    u8 pad0[4];
    Unk800631EC_Part *part[4];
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
} Unk800631EC;

void func_800653C4(s16 arg0, s16 arg1, s16 arg2);
void func_800651C8(SVECTOR *pos);

void func_800631EC(Unk800631EC *o) {
    Unk800631EC_Part *q;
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
        switch ((s16)func_800754C8(3)) {
        case 0:
            func_800653C4(0x3E, 0x17D0, (s16)func_800754C8(0xFFF));
        case 1:
            func_800653C4(0x3F, 0x17D0, (s16)func_800754C8(0xFFF));
        case 2:
            func_800653C4(0x40, 0x17D0, (s16)func_800754C8(0xFFF));
        }
        D_800B6A74 = (D_800B6A74 + (s16)func_800754C8(2) + 1) % 7;
        func_800653C4(D_800B6A74 + 0x43, 0x17D0, (s16)func_800754C8(0xFFF));
    }
    o->unk34 = i;
    q->unk1D4[i] = 3;
    q->unk1E0[i] = 0;
    q->vel[i].vx = func_800754C8(0x20) - 0x10;
    q->vel[i].vz = func_800754C8(0x20) - 0x10;
    q->vel[i].vy = 0;
    func_80035448(&q->anim[i], D_800B6424[D_800B6D28 & 7], 0, 0xA4, 4);
    q->anim[i].unk14 = 1;
    D_800B6D28++;
    func_800651C8(&q->pos[i]);
    o->unk40 = 0;
    o->unk22++;
}

typedef struct {
    u8 c[3];
} Color3;

extern Color3 D_800B66FC;
extern char D_800B6700[];

void func_800634FC(Unk80063ACC *p) {
    Color4 top = D_800B66F4;
    Color4 bottom = D_800B66F8;
    Color3 unused = D_800B66FC;
    s32 w;
    s32 h;

    if (p->unk4A < 0x100) {
        p->unk4A += D_800B639E * 32;
        if (p->unk4A >= 0x100) {
            func_80065C10(0x27);
            top.c[0] = 0xFF;
            top.c[1] = 0xFF;
            top.c[2] = 0xFF;
            bottom.c[0] = 0xFF;
            bottom.c[1] = 0xFF;
            bottom.c[2] = 0xFF;
        }
    } else {
        p->unk48 = 0x100;
    }
    w = 0x200000 / p->unk4A;
    h = 0xAF000 / p->unk4A;
    func_80076EF4(0xA0, 0x7F, p->unk2A, w, h, top.c, bottom.c);
    if (p->unk2A == 100) {
        func_80076478(0x118, 0x7F, D_800B6700, w / 3, h / 2, top.c, bottom.c);
    } else {
        func_80076478(0x104, 0x7F, D_800B6700, w / 3, h / 2, top.c, bottom.c);
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66FC);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B6700);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B6704);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B6708);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B670C);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B6710);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B6714);

void func_80063748(Unk80063ACC *p) {
    Color4 top = D_800B66F4;
    Color4 bottom = D_800B66F8;

    if (p->unk4A >= 0x30) {
        p->unk4A -= D_800B639E * 32;
        if (p->unk4A >= 0x30) {
            func_80076EF4(160, 127, p->unk2A, 0x300000 / p->unk4A, 0xAF000 / p->unk4A, top.c, bottom.c);
        }
    }
}

extern char D_800B6374[];

void func_8006385C(Unk80063ACC *p) {
    Color4 top1 = D_800B6704;
    Color4 bottom1 = D_800B6708;
    Color4 top2 = D_800B66E4;
    Color4 bottom2 = D_800B66E8;

    func_80076478(80, 190, func_80078980(D_800B6374), 0xC00, 1280, top1.c, bottom1.c);
    func_80076EF4(240, 188, p->unk38, 0xC00, 1280, top2.c, bottom2.c);
}

void func_80063954(Unk80063ACC *arg0) {
    if (arg0->unk38 != 0) {
        if (arg0->unk38 < arg0->unk3C) {
            func_8003D590(arg0->unk38);
            arg0->unk38 = 0;
        } else {
            func_8003D590(arg0->unk3C);
            arg0->unk38 -= arg0->unk3C;
        }
    }
}

void func_800639C4(Unk80063ACC *obj) {
    obj->unk38 = obj->unk2A * obj->unk46;
    obj->unk3C = obj->unk38 >> 5;
    if (obj->unk3C == 0) {
        obj->unk3C = 1;
    }
}

extern char D_800939A0[];

void func_80063A00(void) {
    if (D_800B6CC8 & 8) {
        if (D_800B70E8 == 0x200) {
            func_80076478(256, 210, func_80078980(D_800939A0), 0x400, 300, D_800B63E8, D_800B63E0);
        } else {
            func_80076478(160, 210, func_80078980(D_800939A0), 0x200, 300, D_800B63E8, D_800B63E0);
        }
    }
}

extern Color4 D_800B670C;
extern Color4 D_800B6710;
extern Color4 D_800B6714;
extern char D_800939B4[];
extern char D_800939C4[];
extern char D_800939D8[];
extern char D_800B6278[];

void func_80063ACC(void) {
    Unk80063ACC *p = (Unk80063ACC *)D_800B6DE0->vals;
    Color4 c0 = D_800B670C;
    Color4 c1 = D_800B6710;
    Color4 c2 = D_800B6714;
    Color4 c3 = D_800B66E0;
    Color4 c4 = D_800B66F4;
    Color4 c5 = D_800B66F8;
    s16 s;

    D_800B639E = 1;
    func_8006851C(p->unk0, p->unk2);
    p->unk0 += 8;
    func_80067E08();
    func_8003D5C8();
    if (D_800B6B08 == 6) {
        func_80063A00();
        if ((s16)func_800622D4()) {
            D_800B6C48 = 0;
            D_800B6A6C = p->unk50;
            func_80062AD8();
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_80062BD0;
            }
        }
    }
    switch (p->unk42) {
    case 4:
        p->unk48 = 0x10;
        if (D_800B72A0 == 4) {
            s = D_800982E4[((p->unk30 << 4) + 0x400) & 0xFFF];
            s = abs(s);
            c4.c[0] = func_80072734(200, c4.c[0], s);
            c4.c[1] = func_80072734(0, c4.c[1], s);
            c4.c[2] = func_80072734(0, c4.c[2], s);
            s = D_800982E4[((p->unk30 << 4) + 0x800) & 0xFFF];
            s = abs(s);
            c5.c[0] = func_80072734(200, c5.c[0], s);
            c5.c[1] = func_80072734(0, c5.c[1], s);
            c5.c[2] = func_80072734(0, c5.c[2], s);
            func_80076478(0xA0, 0x44, func_80078980(D_800939B4), 0x600, 1000, c3.c, c2.c);
            func_80076478(0xA0, 0x78, func_80078980(D_800B6278), 0x1400, 0x960, c4.c, c5.c);
        } else if (D_800B72A0 == 0) {
            s = D_800982E4[((p->unk30 << 4) + 0x400) & 0xFFF];
            s = abs(s);
            c4.c[0] = func_80072734(200, c4.c[0], s);
            c4.c[1] = func_80072734(0, c4.c[1], s);
            c4.c[2] = func_80072734(0, c4.c[2], s);
            s = D_800982E4[((p->unk30 << 4) + 0x800) & 0xFFF];
            s = abs(s);
            c5.c[0] = func_80072734(200, c5.c[0], s);
            c5.c[1] = func_80072734(0, c5.c[1], s);
            c5.c[2] = func_80072734(0, c5.c[2], s);
            func_80076478(0xA0, 0x44, func_80078980(D_800939C4), 0x600, 1000, c3.c, c2.c);
            func_80076478(0xA0, 0x78, func_80078980(D_800B6278), 0x1400, 0x960, c4.c, c5.c);
        } else {
            func_80076478(0xA0, 0x78, func_80078980(D_800939D8), 0x800, 0x7D0, c0.c, c1.c);
        }
        p->unk2 = func_80025570(p->unk2, 0x400, 0x40);
        if (p->unk30-- < 0 && D_800B6C30 != 0) {
            p->unk1E = 1;
            p->unk42 = 0;
            p->unk30 = 10;
            p->unk48 = 0x10;
            func_8005C5C0();
        }
        break;
    case 0:
        func_80062D0C(p);
        p->unk2 = func_80025570(p->unk2, 0x400, 0x40);
        if (p->unk30-- < 0) {
            p->unk42 = 5;
            p->unk30 = 14;
            p->unk4A = 0x30;
        }
        break;
    case 5:
        func_80062D0C(p);
        func_800634FC(p);
        p->unk2 = func_80025570(p->unk2, 0x400, 0x40);
        if (p->unk30-- < 0) {
            p->unk1E = 1;
            p->unk42 = 1;
        }
        break;
    case 1:
        p->unk1E--;
        p->unk2 = func_80025570(p->unk2, 0x400, 0x40);
        func_800631EC(p);
        func_80062D0C(p);
        func_800634FC(p);
        func_800639C4(p);
        func_8006385C(p);
        if (p->unk22 == p->unk44) {
            p->unk42 = 2;
            p->unk30 = 10;
        }
        break;
    case 2:
        func_80062D0C(p);
        func_800634FC(p);
        func_8006385C(p);
        p->unk2 = func_80025570(p->unk2, 0x400, 0x40);
        if (p->unk30-- < 0) {
            func_80062AD8();
            p->unk1E = 1;
            p->unk42 = 3;
            p->unk30 = 10;
            p->unk22 = 0;
            p->unk54 = p->unk38;
            p->unk4C = p->unk2C;
            switch (p->unk2C) {
            case 0:
                func_80062B38(0x15);
                p->unk2C = 1;
                p->unk44 = p->unk26;
                break;
            case 1:
                func_80062B38(0x17);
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
        func_80063004(p);
        func_80063748(p);
        if (p->unk2C == 3) {
            p->unk2 = func_80025570(p->unk2, 5000, 0x40);
        }
        if (p->unk38 != 0 && p->unk54 != 0) {
            func_800653C4(0x25, 0x1000, (u32)(p->unk38 * 0xFFF) / p->unk54);
            func_80063954(p);
            func_8006385C(p);
            return;
        }
        if (p->unk30-- < 0) {
            if (p->unk2C != 3) {
                func_8005C5C0();
                p->unk42 = 0;
                p->unk30 = 10;
                p->unk48 = 0x10;
                return;
            }
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_80062BD0;
            }
        }
        break;
    }
}

INCLUDE_RODATA("asm/dh2/nonmatchings/ui/results", D_800889B8);

void func_800642A4(u8 shade) {
    u8 *p = D_800B7140;
    TILE *t = (TILE *)p;

    t->x0 = 0;
    t->y0 = 0;
    t->w = 511;
    t->h = 255;
    if (p - D_800B70A8 <= 0xD7FB) {
        SetTile(t);
        t->r0 = shade;
        t->g0 = shade;
        t->b0 = shade;
        SetSemiTrans(t, 1);
        p += sizeof(TILE);
        AddPrim(D_800B7018 + 1, t);
        SetDrawMode(p, 1, 1, GetTPage(0, 2, 0, 0), NULL);
        AddPrim(D_800B7018 + 1, p);
        D_800B7140 = p + 12;
    }
}

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80060168;

extern void func_800642A4(u8 shade);

void func_80064394(void) {
    Unk80060168 *obj = (Unk80060168 *)D_800B6DE0->vals;

    func_800642A4(obj->unk32);
    obj->unk32 -= 0x20;
    if (obj->unk32 < 0) {
        func_8007345C();
    }
}

void func_80064394(void);

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk800643F0;

void func_800643F0(void) {
    struct Task *t = D_800B6DE0;

    ((Unk800643F0 *)t->vals)->unk32 = 0xFF;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_80064394;
    }
    func_80064394();
}

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80064454;

void func_80064454(void) {
    Unk80064454 *data = (Unk80064454 *)D_800B6DE0->vals;
    TILE *tile = D_800B7140;
    s16 w, h;

    if ((u8 *)tile - D_800B70A8 > 0xD7EF) {
        return;
    }
    data->unk32 = func_80025570(data->unk32, 0x1068, 0x100);
    w = func_80072734(0, D_800B70E8 / 2, data->unk32);
    h = func_80072734(0, D_800B71C8 / 2, data->unk32);
    tile->w = w * 2;
    tile->h = h * 2;
    tile->x0 = D_800B70E8 / 2 - w;
    tile->y0 = D_800B71C8 / 2 - h;
    SetTile(tile);
    tile->r0 = 0;
    tile->g0 = 0;
    tile->b0 = 0;
    AddPrim(D_800B7018, tile);
    D_800B7140 = tile + 1;
    if (data->unk32 == 0x1068) {
        D_800B6D38 = 2;
        func_8003DD54();
    }
}

void func_80064454(void);

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk800645A8;

void func_800645A8(void) {
    struct Task *t = D_800B6DE0;

    ((Unk800645A8 *)t->vals)->unk32 = 0;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_80064454;
    }
}

extern s32 D_800973AC[];
extern s32 D_800973CC[];
extern u8 D_800934BC[];
extern void func_8001EB30(void);
extern s16 D_800B7220;
extern volatile s16 D_800B73D8;
void func_80063ACC(void);
void func_8006A474(void);
void func_80069474(void);
void func_80066474(void);
void func_800694F8(void);
void func_80023E40(void);

void func_800645F8(void) {
    Unk80063ACC *d = (Unk80063ACC *)D_800B6DE0->vals;

    D_800B73C8 = 0;
    func_8001EB30();
    D_800B73C8 = 1;
    D_800B71C0 = 0x100;
    func_800246A8(0x140);
    D_800B6BD8 = D_800B70E8 >> 1;
    D_800B6BE0 = D_800B71C8 >> 1;
    func_800739F8();
    D_800B73C8 = 2;
    func_80023754(3);
    func_800735F8(1);
    func_80023E40();
    D_800B73C8 = 3;
    func_80066474();
    D_800B73C8 = 4;
    D_800B73D8 = 0;
    D_800B61FC = D_800934BC;
    DrawSync(0);
    VSync(0);
    func_800694F8();
    d->unk2 = 8000;
    d->unk0 = 0;
    if (D_800B72A0 == 2) {
        func_80023754(10);
        D_800B61FC = D_8009348C;
        func_800246A8(0x200);
        D_800B6BD8 = D_800B70E8 >> 1;
        D_800B6BE0 = D_800B71C8 >> 1;
        func_800739F8();
        D_800B73C8 = 5;
        func_8007307C(func_80069474, 3, 14);
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8006A474;
        }
        return;
    }
    D_800B73C8 = 6;
    func_80062400();
    if (D_800B72A0 == 1 || D_800B72A0 == 4) {
        D_800B6AA0 = 2;
    }
    d->unk1C = 0;
    d->unk30 = 70;
    if (D_800B6E98 != 0) {
        if (D_800B72A0 == 4) {
            d->unk24 = D_800B6B88 * 100 / D_800B6E98;
        } else {
            d->unk24 = D_800B6B88 * 100 / D_800973AC[D_800B7220];
            if (d->unk24 >= 96) {
                d->unk24 = 95;
            }
            if (d->unk24 == 0 && D_800B6B88 != 0) {
                d->unk24 = 1;
            }
        }
    } else {
        d->unk24 = 0;
    }
    if (d->unk24 < 0) {
        d->unk24 = 0;
    }
    if (d->unk24 > 100) {
        d->unk24 = 100;
    }
    if (D_800B70F0 != 0) {
        if (D_800B72A0 == 4) {
            d->unk26 = D_800B6DF8 * 100 / D_800B70F0;
        } else if (D_800973CC[D_800B7220] != 0) {
            d->unk26 = 100 - D_800B6DF8 * 100 / D_800973CC[D_800B7220];
            if (d->unk26 >= 96) {
                d->unk26 = 95;
            }
            if (d->unk26 == 0 && D_800B6DF8 != 0) {
                d->unk26 = 1;
            }
        } else {
            d->unk26 = 0;
        }
    } else {
        d->unk26 = 100;
    }
    if (d->unk26 < 0) {
        d->unk26 = 0;
    }
    if (d->unk26 > 100) {
        d->unk26 = 100;
    }
    if (D_800B72A0 == 4) {
        d->unk28 = D_800B6CB0 * 20;
    } else {
        d->unk28 = D_800B6CB0 * 20;
    }
    if (d->unk28 > 100) {
        d->unk28 = 100;
    }
    if (d->unk28 < 0) {
        d->unk28 = 0;
    }
    d->unk28 = 100 - d->unk28;
    d->unk46 = (D_800B7220 + 1) * 100;
    D_800B6A6C += D_800B6C48;
    D_800B6C48 = 0;
    if (D_800B6A6C < 0) {
        D_800B6A6C = 0;
    }
    d->unk22 = 0;
    d->unk2C = 0;
    d->unk2E = 0;
    d->unk44 = d->unk24;
    d->unk50 = D_800B6A6C;
    d->unk50 += d->unk24 * d->unk46;
    d->unk50 += (100 - d->unk26) * d->unk46;
    d->unk50 += (100 - d->unk28) * d->unk46;
    d->unk2A = -1;
    d->unk34 = -1;
    d->unk42 = 4;
    func_80062B38(0x16);
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80063ACC;
    }
    func_80063ACC();
}

void func_80064C6C(void) {
    Unk80061F6C_Data *d = (Unk80061F6C_Data *)D_800B6DE0->vals;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    s16 sxy[2];
    s32 otz;
    s32 shade;
    s16 z;
    s16 size;
    s16 a;
    s16 b;
    s16 r;
    u16 *tex;
    s32 dx;
    s32 dy;
    s32 s;
    s32 c;
    s16 i;
    s16 m;
    s16 h;

  if ((u8 *)D_800B7140 - D_800B70A8 >= 0xD760) {
        func_8007345C();
        return;
    }
    prim = D_800B7140;
    d->unk20C += 0x20;
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    otz = RotTransPers((SVECTOR *)d, (s32 *)sxy, &D_800B6A90, &D_800B7198);
    D_800B6F30 = otz;
    d->unk208 += 0x10;
    z = D_800B6F30;
    if (d->unk208 > 0x280) {
        func_8007345C();
        return;
    }
    if (otz > 0x40 && !(D_800B7198 & 0xFFFFE000)) {
        D_800B6F30 = otz - 0x40;
        if (d->unk208 <= 0x180) {
            shade = 0x80;
        } else {
            shade = (u32)(0x280 - d->unk208) >> 1;
        }
        r = D_800B6F30;
        m = r;
        if (m < 0x200) {
            m = 0x200;
        }
        i = 3;
        p = prim;
        do {
            size = (d->velY[i] * D_800B71C0) / z;
            a = d->rotA[i];
            r = d->size[i];
            dx = (D_800982E4[a & 0xFFF] * r * 4) >> 16;
            dy = (D_800982E4[(a + 0x400) & 0xFFF] * r * 4) >> 16;
            p->x0 = (dx * D_800B71C0) / m + sxy[0];
            h = (dy * D_800B71C0) / m;
            p->y0 = sxy[1] - abs(h);
            b = d->rotB[i];
            s = (D_800982E4[b & 0xFFF] * size) >> 12;
            c = (D_800982E4[(b + 0x400) & 0xFFF] * size) >> 12;
            d->rotB[i] += d->spin[i];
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
            tex = (u16 *)&D_8015EB78[7];
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = ((u32 *)tex)[9];
            *(u16 *)&p->u2 = tex[4];
            *(u16 *)&p->u3 = tex[6];
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            p->r0 = shade;
            p->g0 = shade;
            p->b0 = shade;
            SetSemiTrans(prim, 1);
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), p++);
            prim++;
            d->size[i] += d->life[i] * D_800B639E;
            d->velY[i] += d->velZ[i] * D_800B639E;
            if (d->life[i] != 0 && d->unk208 > 0x180) {
                d->life[i]--;
            }
        } while (i--);
        D_800B7140 = prim;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 size[32];
    s16 rotA[32];
    s16 life[32];
    s16 velX[32];
    s16 velY[32];
    s16 velZ[32];
    s16 rotB[32];
    s16 spin[32];
    s16 unk208;
    s16 unk20A;
    s16 unk20C;
} Unk800651C8;

void func_80064C6C(void);

void func_800651C8(SVECTOR *pos) {
    struct Task *t = (struct Task *)func_8007307C(func_80064C6C, 3, 0x218);
    Unk800651C8 *d;
    s16 i = 3;

    if (t != NULL) {
        d = (Unk800651C8 *)t->vals;
        d->unk208 = 0;
        d->unk20C = 0x140;
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
        do {
            d->size[i] = func_800754C8(8) + 0x10;
            d->rotA[i] = func_800754C8(0x1000);
            d->rotB[i] = func_800754C8(0x1000);
            d->spin[i] = func_800754C8(0x40) - 0x20;
            d->life[i] = func_800754C8(3) + 4;
            d->velX[i] = func_800754C8(0x40) - 0x20;
            d->velY[i] = func_800754C8(0x40) + 0x30;
            d->velZ[i] = func_800754C8(2) + 1;
        } while (i--);
    }
}

extern SpuVoiceAttr D_801F6CB0;

void func_800652DC(void) {
    D_801F6CB0.volume.left = 0;
    D_801F6CB0.volume.right = 0;
    D_801F6CB0.mask = 3;
    D_801F6CB0.voice = 0xFFFFFF;
    SpuSetVoiceAttr(&D_801F6CB0);
}

extern SpuVolume D_801F9548[];

void func_80065328(void) {
    s16 i = 23;

    do {
        D_801F6CB0.volume.left = D_801F9548[i].left;
        D_801F6CB0.volume.right = D_801F9548[i].right;
        D_801F6CB0.mask = 3;
        D_801F6CB0.voice = 1 << i;
        SpuSetVoiceAttr(&D_801F6CB0);
    } while (i-- != 0);
}

void func_800653C4(s16 arg0, s16 arg1, s16 arg2) {
    s32 unused[2];

    D_8015EB3C.unk0 = arg2;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = arg1;
    D_8015EB3C.unk6 = func_800754C8(100) + 0x400;
    D_8015EB3C.unk8 = arg0;
    func_80066B70(&D_8015EB3C, 0);
}

void func_80065430(s16 arg0) {
    s32 unused[2];

    D_8015EB3C.unk0 = 0x800;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0x3FFF;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = arg0;
    func_80066B70(&D_8015EB3C, 0);
}

void func_8006548C(s32 left, s32 right, s16 voice) {
    if (D_800B7370->unk178C != 0) {
        left = (left + right) >> 1;
        D_801F6CB0.volume.left = (left * D_800B7370->unk1786) >> 12;
        D_801F6CB0.volume.right = (left * D_800B7370->unk1786) >> 12;
    } else {
        D_801F6CB0.volume.left = (left * D_800B7370->unk1786) >> 12;
        D_801F6CB0.volume.right = (right * D_800B7370->unk1786) >> 12;
    }
    D_801F9548[voice].left = D_801F6CB0.volume.left;
    D_801F9548[voice].right = D_801F6CB0.volume.right;
}

void func_80065564(void) {
    struct Task *t = D_800B6DE0;

    t->args[1] -= D_800B639E;
    if (t->args[1] < 0) {
        func_80065D58(t->args[0]);
        func_8007345C();
    }
}

void func_800655BC(void) {
    struct Task *t = D_800B6DE0;

    t->args[1] -= D_800B639E;
    if (t->args[1] < 0) {
        func_80065C10(t->args[0]);
        func_8007345C();
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    u32 state;
    union {
        s32 any;
        struct {
            s16 pan;
            s16 vol;
        } d;
    } fade;
    s16 bend;
    u8 pad16[0xA];
    s16 unk20;
    u8 pad22[6];
    s32 unk28;
} Unk801D9DAC;

extern Unk801D9DAC D_801D9DAC[];

void func_800663D0(s16 voice);

void func_80065614(s16 voice) {
    Unk801D9DAC *e = &D_801D9DAC[voice];
    s16 st;

    if (e->state > 10) {
        st = SpuGetKeyStatus(1 << voice);
        if (st == 0 || st == 3) {
            func_800663D0(voice);
            return;
        }
    }
    if (e->unk20 < e->state) {
        e->unk4 -= 0x100;
        if (e->unk4 < 0) {
            e->unk4 = 0;
        }
        func_8006548C((s16)((e->unk4 * e->unk0) >> 12), (s16)((e->unk4 * (0x1000 - e->unk0)) >> 12), voice);
        D_801F6CB0.mask = 3;
        D_801F6CB0.voice = 1 << voice;
        SpuSetVoiceAttr(&D_801F6CB0);
    }
    if (e->unk4 == 0) {
        func_800663D0(voice);
    }
}

void func_800666F0(s16 voice);

void func_8006576C(Unk8002A35C *pos) {
    s16 dist;
    s16 pan;
    s16 vol;
    SVECTOR unused;

    dist = func_80077398(pos, (Unk8002A35C *)&D_800B6E00);
    pan = (D_800982E4[((u16)D_800B6E92 + func_80025254((Unk8002A35C *)&D_800B6E00, pos)) & 0xFFF] + 0x1000) >> 1;
    vol = func_80072734(0x3FFF, 10000, dist / 2);
    if (vol < 0x400) {
        vol = 0x400;
    }
    D_8015EB3C.unk4 = vol;
    D_8015EB3C.unk0 = pan;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = 0x41;
    D_8015EB3C.unk20 = 20;
    func_80066B70(&D_8015EB3C, (s32)func_80065614);
    D_8015EB3C.unk0 = pan - 0x200;
    D_8015EB3C.unk2 = func_800754C8(0x200);
    D_8015EB3C.unk6 = func_800754C8(0x3F) + 0x4B0;
    func_80066B70(&D_8015EB3C, (s32)func_800666F0);
    D_8015EB3C.unk0 = pan + 0x200;
    D_8015EB3C.unk2 = func_800754C8(0x200);
    D_8015EB3C.unk6 = func_800754C8(0x109) + 0x384;
    func_80066B70(&D_8015EB3C, (s32)func_800666F0);
}

void func_800658EC(s16 id) {
    s32 unused[2];

    D_8015EB3C.unk0 = 0x800;
    D_8015EB3C.unk10 = func_800754C8(0x40) + 0x40;
    D_8015EB3C.unk2 = 5;
    D_8015EB3C.unk4 = 9000;
    D_8015EB3C.unk12 = 400;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk14 = -func_800754C8(3) - 3;
    D_8015EB3C.unk8 = id;
    func_80066B70(&D_8015EB3C, (s32)func_800669A0);
    D_8015EB3C.unk10 = -func_800754C8(0x40) - 0x40;
    D_8015EB3C.unk14 = -func_800754C8(3) - 3;
    D_8015EB3C.unk8 = id;
    func_80066B70(&D_8015EB3C, (s32)func_800669A0);
}

extern s16 D_800973EC[][10];

void func_800659E0(s16 id, struct Task *task) {
    s16 i;

    for (i = 0; i < 10; i++) {
        if (D_800973EC[D_800B7430][i] == id) {
            func_80065D58(D_800973EC[D_800B7430][i]);
            return;
        }
    }
    if (id == 0x37) {
        func_80066058(0x37, task->vals);
        return;
    }
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0;
    if (D_800B7430 == 0 && id == 0x14) {
        D_8015EB3C.unk6 = 0x800;
    } else {
        D_8015EB3C.unk6 = 0x400;
    }
    D_8015EB3C.unk8 = id;
    D_8015EB3C.task = task;
    D_8015EB3C.id = task->id;
    D_8015EB3C.unk24 = 1;
    func_80066B70(&D_8015EB3C, (s32)func_80066168);
}

extern s16 D_800973EC[][10];

void func_80065B0C(s16 id) {
    s16 i;
    s16 v;

    for (i = 0; i < 10; i++) {
        v = D_800973EC[D_800B7430][i];
        if (v == -1) {
            break;
        }
        if (v == id) {
            func_80065D58(id);
            return;
        }
    }
    if ((s16)func_800754C8(2)) {
        D_8015EB3C.unk0 = 0;
    } else {
        D_8015EB3C.unk0 = 0x1000;
    }
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0x3FFF;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = id;
    func_80066B70(&D_8015EB3C, (s32)func_800666F0);
}

void func_80065C10(s16 id) {
    u8 unused[8];

    D_8015EB3C.unk0 = 0;
    D_8015EB3C.unk2 = 5;
    D_8015EB3C.unk4 = 0x3FFF;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = id;
    D_8015EB3C.unk20 = 200;
    func_80066B70(&D_8015EB3C, (s32)func_80065614);
    D_8015EB3C.unk0 = 0x1000;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0x3FFF;
    func_80066B70(&D_8015EB3C, (s32)func_80065614);
}

extern s16 D_800B7020;

void func_80065CB0(s16 voice) {
    s16 status = SpuGetKeyStatus(1 << voice);
    Unk801D9DAC *p = &D_801D9DAC[voice];

    if (D_801D9DAC[voice].state >= 6 && (status == 0 || status == 3) && p->state >= 11) {
        D_800B7020 = 0;
        func_800663D0(voice);
    }
}

extern s16 D_800B6E40;
extern s16 D_800B6F88;

void func_80065D58(s16 voice) {
    s32 unused[2];

    if (D_800B7020 == 0 && (D_800B6E40 == 0 || voice != D_800B6F88)) {
        D_800B6F88 = voice;
        D_800B6E40 = 300;
        D_8015EB3C.unk0 = 0;
        D_8015EB3C.unk2 = 5;
        D_8015EB3C.unk4 = 0x3FFF;
        D_8015EB3C.unk6 = 0x400;
        D_8015EB3C.unk8 = voice;
        func_80066B70(&D_8015EB3C, (s32)func_800666F0);
        D_8015EB3C.unk0 = 0x1000;
        D_8015EB3C.unk2 = 0;
        D_8015EB3C.unk4 = 0x3FFF;
        func_80066B70(&D_8015EB3C, (s32)func_80065CB0);
        D_800B7020 = -1;
    }
}

void func_80065E44(s16 id, void *pos) {
    u8 unused[8];
    s16 dist = func_80077398(pos, (Unk8002A35C *)&D_800B6E00);
    s32 ang = func_80025254((Unk8002A35C *)&D_800B6E00, pos);
    s16 pan = (D_800982E4[((u16)D_800B6E92 + ang) & 0xFFF] + 0x1000) >> 1;
    s16 vol = func_80072734(0x3FFF, 0x2710, dist / 2);

    if (vol < 0x400) {
        vol = 0x400;
    }
    D_8015EB3C.unk0 = pan;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = vol;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = id;
    func_80066B70(&D_8015EB3C, 0);
}

void func_80065F3C(s16 id, void *pos) {
    u8 unused[8];
    s16 dist = func_80077398(pos, (Unk8002A35C *)&D_800B6E00);
    s32 ang = func_80025254((Unk8002A35C *)&D_800B6E00, pos);
    s16 pan = (D_800982E4[((u16)D_800B6E92 + ang) & 0xFFF] + 0x1000) >> 1;
    s16 vol = func_80072734(0x3FFF, 0x2710, dist / 2);

    if (vol < 0x400) {
        vol = 0x400;
    }
    D_8015EB3C.unk0 = pan + func_800754C8(0x200) - 0x100;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = vol;
    D_8015EB3C.unk6 = func_800754C8(0x100) + 0x380;
    D_8015EB3C.unk8 = id;
    func_80066B70(&D_8015EB3C, 0);
}

void func_80066058(s16 id, void *pos) {
    u8 unused[8];
    s16 dist = func_80077398(pos, (Unk8002A35C *)&D_800B6E00);
    s32 ang = func_80025254((Unk8002A35C *)&D_800B6E00, pos);
    s16 pan = (D_800982E4[((u16)D_800B6E92 + ang) & 0xFFF] + 0x1000) >> 1;
    s16 vol = func_80072734(0xFFF, 0x1388, dist);

    if (vol >= 0) {
        D_8015EB3C.unk0 = pan;
        D_8015EB3C.unk2 = func_800754C8(0x800);
        D_8015EB3C.unk4 = vol;
        D_8015EB3C.unk6 = dist / 256 + 0x400;
        D_8015EB3C.unk8 = id;
        func_80066B70(&D_8015EB3C, 0);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    u32 state;
    u8 pad10[8];
    struct Task *task;
    s32 id;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 pad26;
    s32 unk28;
} Unk80066168;

typedef struct {
    Unk8002A35C pos;
    s16 pad6;
    s16 unk8;
} Unk80066168_Obj;

extern void func_8006548C(s32 left, s32 right, s16 voice);

void func_80066168(s16 voice) {
    Unk80066168 *p = (Unk80066168 *)&D_801D9DAC[voice];
    struct Task *t = p->task;
    s32 unused[2];
    s16 status;
    s16 vol;
    s16 l;
    s16 r;

    if (p->id != -1) {
        if (t->id != p->id) {
            p->unk24 = 60;
            p->id = -1;
        } else {
            Unk80066168_Obj *o = (Unk80066168_Obj *)t->vals;
            s16 dist;
            s32 ang;

            if (o->unk8 != 0) {
                func_800663D0(voice);
                return;
            }
            dist = func_80077398(&o->pos, (Unk8002A35C *)&D_800B6E00);
            ang = func_80025254((Unk8002A35C *)&D_800B6E00, &o->pos);
            p->unk0 = (D_800982E4[((u16)D_800B6E92 + ang) & 0xFFF] + 0x1000) >> 1;
            p->unk4 = func_80072734(0x3FFF, 0x2710, dist / 4);
        }
    }
    vol = p->unk4 * p->unk22 >> 12;
    p->unk22 = func_80025570(p->unk22, 0, p->unk24 * D_800B639E);
    status = SpuGetKeyStatus(1 << voice);
    if ((status == 0 || status == 3 || p->unk22 == 0) && p->state >= 11) {
        func_800663D0(voice);
        return;
    }
    l = vol * p->unk0 >> 12;
    r = vol * (0x1000 - p->unk0) >> 12;
    func_8006548C(l, r, voice);
    if (D_801F6CB0.volume.left + D_801F6CB0.volume.right == 0) {
        func_8006548C(1, 1, voice);
    }
    D_801F6CB0.mask = 3;
    D_801F6CB0.voice = 1 << voice;
    SpuSetVoiceAttr(&D_801F6CB0);
}

void func_800663D0(s16 voice) {
    s32 bit;

    D_801D9DAC[voice].unk28 = 0;
    D_801D9DAC[voice].state = -1;
    func_8006548C(0, 0, voice);
    D_801F6CB0.mask = 3;
    bit = 1 << voice;
    D_801F6CB0.voice = bit;
    SpuSetVoiceAttr(&D_801F6CB0);
    SpuSetKey(0, bit);
}

extern s16 D_800B72A8;
extern s16 D_800B6C50;
extern u8 D_800B7228;
extern u32 D_800B6FA8;

void SpuSetKey(long on_off, unsigned long voice_bit);

void func_80066474(void) {
    SpuVoiceAttr attr;
    s16 i;

    D_800B72A8 = -1;
    D_800B6C50 = 0;
    D_800B6FA8 = 0;
    D_800B7228 = 0;
    D_800B6F88 = -1;
    D_800B6E40 = 0;
    i = 0x17;
    do {
        D_801D9DAC[i].state = -1;
        D_801D9DAC[i].unk28 = 0;
        D_801F9548[i].left = 0;
        D_801F9548[i].right = 0;
    } while (i--);
    D_800B7020 = 0;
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
    SpuSetVoiceAttr(&attr);
    D_800B72A8 = 0;
}

void func_800665B4(void) {
    SpuSetKey(1, D_800B6FA8);
    D_800B6FA8 = 0;
}

extern u8 D_800B72B8;

void func_800665E4(void) {
    s32 n;

    if (D_800B6C30 != 0 && D_800B72A8 == 0) {
        func_800665B4();
        n = 0x117;
        D_800B72B8 = n;
        do {
            if (D_801D9DAC[D_800B72B8].unk28 != 0) {
                D_801D9DAC[D_800B72B8].state += D_800B639E;
                ((void (*)())D_801D9DAC[D_800B72B8].unk28)(D_800B72B8);
            }
        } while (D_800B72B8--);
        D_800B6E40 = func_80025570(D_800B6E40, 0, D_800B639E);
    }
}

void func_800666F0(s16 voice) {
    s16 status = SpuGetKeyStatus(1 << voice);

    if (D_801D9DAC[voice].state >= 11 && (status == 0 || status == 3)) {
        func_800663D0(voice);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA[0x1E];
} Unk80066770;

void func_80066770(s16 voice) {
    Unk80066770 s;
    Unk801D9DAC *e = &D_801D9DAC[voice];

    if (e->state == 8 && e->unk4 > 0x100) {
        s.unk0 = 0x1000 - e->unk0;
        s.unk2 = e->unk2;
        s.unk4 = e->unk4 >> 1;
        s.unk6 = e->unk6;
        s.unk8 = e->unk8;
        func_80066B70((Unk8015EB3C *)&s, (s32)func_80066770);
    } else if (e->state > 8) {
        func_800666F0(voice);
    }
}

void func_8006684C(s32 vol, Unk8002A35C *pos) {
    s16 pan;
    s32 dir;
    s16 dist;

    pan = (D_800982E4[((u16)D_800B6E92 + func_80025254((Unk8002A35C *)&D_800B6E00, pos)) & 0xFFF] + 0x1000) >> 1;
    dir = (pan < 0x800) ? 0x100 : -0x100;
    dist = func_80077398(pos, (Unk8002A35C *)&D_800B6E00);
    if (dist < 0) {
        dist = 0;
    }
    if (dist > 0x1000) {
        dist = 0x1000;
    }
    D_8015EB3C.unk0 = pan;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = func_80072734(0x3FFF, 0x400, dist / 2);
    D_8015EB3C.unk6 = func_800754C8(0x200) + 0x300;
    D_8015EB3C.unk8 = vol;
    D_8015EB3C.unk14 = -func_800754C8(0x10);
    D_8015EB3C.unk10 = dir;
    D_8015EB3C.unk12 = 0;
    func_80066B70(&D_8015EB3C, (s32)func_800669A0);
}

void func_800663D0(s16 v);
void func_800666F0(s16 v);

void func_800669A0(s16 v) {
    Unk801D9DAC *e = &D_801D9DAC[v];
    s32 n;

    D_801F6CB0.mask = 0;
    if (e->fade.d.vol != 0) {
        e->unk4 += e->fade.d.vol;
        if (e->unk4 <= 0) {
            func_800663D0(v);
            return;
        }
        if (e->unk4 >= 0x4000) {
            e->unk4 = 0x3FFF;
        }
    }
    if (e->fade.any != 0) {
        e->unk0 += e->fade.d.pan;
        if (e->unk0 > 0x1000) {
            e->unk0 = 0x1000;
            e->fade.d.pan = 0;
        } else if (e->unk0 < 0) {
            e->unk0 = 0;
            e->fade.d.pan = 0;
        }
        func_8006548C((s16)((e->unk4 * e->unk0) >> 12), (s16)((e->unk4 * (0x1000 - e->unk0)) >> 12), v);
        D_801F6CB0.mask |= 3;
    }
    if (e->bend != 0) {
        n = (u16)e->unk6 + e->bend;
        D_801F6CB0.pitch = e->unk6;
        D_801F6CB0.mask |= 0x10;
        if (n <= 0) {
            func_800663D0(v);
            return;
        }
        e->unk6 = n;
    }
    D_801F6CB0.voice = 1 << v;
    SpuSetVoiceAttr(&D_801F6CB0);
    func_800666F0(v);
}

extern s32 D_801F93B8[];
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
    s32 unk18;
    s32 unk1C;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s32 unk28;
} Unk80066B70;

void func_80066B70(Unk8015EB3C *e, s32 arg1) {
    Unk80066B70 *p;
    s16 found = 0;
    s16 i;
    s32 bit;
    u32 old;

    if (D_800B6C30 == 0 || D_800B72A8 != 0) {
        return;
    }
    i = 23;
    do {
        D_800B6C50 = (D_800B6C50 + 1) % 24;
        if (D_801D9DAC[D_800B6C50].unk28 == 0) {
            found = -1;
            break;
        }
    } while (i--);
    if (found == 0) {
        return;
    }
    SpuSetKey(0, 1 << D_800B6C50);
    D_801F6CB0.voice = 1 << D_800B6C50;
    D_801F6CB0.mask = 0xFF93;
    D_801F6CB0.volmode.left = D_801F6CB0.volmode.right = 1;
    func_8006548C((s16)((e->unk4 * e->unk0) >> 12), (s16)((e->unk4 * (0x1000 - e->unk0)) >> 12), i);
    if ((u16)e->unk8 >= 0x4D) {
        return;
    }
    D_801F6CB0.pitch = e->unk6;
    D_801F6CB0.addr = D_801F93B8[(u16)e->unk8];
    bit = 1 << D_800B6C50;
    old = D_800B6FA8;
    D_800B6FA8 = old | bit;
    D_801F6CB0.a_mode = 1;
    D_801F6CB0.s_mode = 1;
    D_801F6CB0.r_mode = 3;
    D_801F6CB0.ar = 0x20;
    D_801F6CB0.dr = 0;
    D_801F6CB0.sr = 0;
    D_801F6CB0.rr = 2;
    D_801F6CB0.sl = 15;
    D_801F6CB0.voice = bit;
    SpuSetVoiceAttr(&D_801F6CB0);
    if (arg1 == 0) {
        D_801D9DAC[D_800B6C50].unk28 = 0;
    } else {
        p = (Unk80066B70 *)&D_801D9DAC[D_800B6C50];
        p->unk0 = e->unk0;
        p->unk2 = e->unk2;
        p->unk4 = e->unk4;
        p->unk6 = e->unk6;
        p->unk8 = e->unk8;
        p->unk10 = e->unk10;
        p->unk12 = e->unk12;
        p->unk14 = e->unk14;
        p->unkC = 0;
        p->unk18 = (s32)e->task;
        p->unk1C = e->id;
        p->unk20 = e->unk20;
        p->unk22 = 0x1000;
        p->unk24 = e->unk24;
        D_801D9DAC[D_800B6C50].unk28 = arg1;
    }
}

void func_80066ECC(s32 vol, s32 pan) {
    SpuCommonAttr attr;
    s32 d = (vol * pan) >> 14;

    attr.mask = 0x3;
    attr.mvol.left = vol - d;
    attr.mvol.right = vol + d;
    SpuSetCommonAttr(&attr);
}

extern char D_801F95B0[];

void func_80066F18(void) {
    SpuVoiceAttr v;
    SpuCommonAttr c;
    SpuReverbAttr r;

    SpuInitMalloc(16, D_801F95B0);
    SpuSetTransferMode(0);
    c.mask = 0x3F3;
    c.mvol.left = 0x3FFF;
    c.mvol.right = 0x3FFF;
    c.mvolx.left = 0x3FFF;
    c.mvolx.right = 0x3FFF;
    c.cd.volume.left = func_80072734(0, 0x3FFF, D_800B7370->unk1784);
    c.cd.volume.right = func_80072734(0, 0x3FFF, D_800B7370->unk1784);
    c.cd.reverb = 0;
    c.cd.mix = 1;
    SpuSetCommonAttr(&c);
    SpuReserveReverbWorkArea(0);
    r.mode = 5;
    r.mask = 0x1F;
    SpuSetReverbModeParam(&r);
    r.depth.left = 4000;
    r.depth.right = 4000;
    r.mask = 6;
    SpuSetReverb(0);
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

extern char D_800889B8[];
extern s32 D_801F93B8[];

s32 func_8006704C(s32 base, Unk8006704C *bank) {
    s32 count = bank->count;
    Unk8006704C_Entry *e = bank->entries;
    u8 *data = (u8 *)(e + count);
    s32 addr = SpuMalloc(bank->size);
    s32 i;

    if (addr == -1) {
        printf(D_800889B8);
    } else {
        SpuSetTransferStartAddr(addr);
        SpuRead(data, bank->size);
        for (i = count - 1; i != -1; i--) {
            D_801F93B8[base++] = addr + e->offset;
            e++;
        }
    }
    return addr;
}

void func_80067138(void) {
    D_8015EB3C.unk0 = 0x800;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0x3000;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = 0x4C;
    func_80066B70(&D_8015EB3C, 0);
}

void func_80067194(void) {
    D_8015EB3C.unk0 = 0x800;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0x3000;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = func_800754C8(8) + 0x42;
    func_80066B70(&D_8015EB3C, 0);
}

INCLUDE_DATA("asm/dh2/nonmatchings/ui/results", D_800973AC);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/results", D_800973CC);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/results", D_800973EC);
