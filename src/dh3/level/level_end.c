#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libspu.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/engine/volume.h"
#include "dh3/gfx/mesh.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_end.h"
#include "dh3/ui/menu.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

s16 func_80074910(s32);
extern char *func_80077DC8(char *);
extern s16 func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void removeTasksByFlags(s16 mask);
void func_80026710(s32 mask);
void func_80026158(void);
extern s16 D_800B5F4C;
extern s16 D_800B640C;
extern s32 D_800B5CD0;

INCLUDE_SDATA("asm/dh3/nonmatchings/level/level_end", D_800B5A30);

INCLUDE_SDATA("asm/dh3/nonmatchings/level/level_end", D_800B5A38);

extern RECT D_800B5A30;
extern RECT D_800B5A38;
extern s32 *D_800B632C;
extern s32 D_800B5CF4;
extern s32 D_800B5E24;

s32 func_80070C34(void) {
    RECT rect = D_800B5A30;
    RECT unused = D_800B5A38;
    s32 ret;

    DrawSync(0);
    StoreImage(&rect, (u32 *)D_800B632C);
    DrawSync(0);
    D_800B5E24 = func_80077128(D_800B632C, 0x28000);
    if (D_800B5E24 == D_800B5CF4) {
        D_800B632C = 0;
        ret = -1;
    } else {
        D_800B632C = 0;
        ret = 0;
    }
    return ret;
}

void func_80070D00(void) {
    SpuCommonAttr attr;

    attr.cd.volume.left = 0x3FFF;
    attr.cd.volume.right = 0x3FFF;
    attr.mask = 0xC0;
    SpuSetCommonAttr(&attr);
}

void func_80026710(s32);
void func_80073158(void);

void func_80070D34(void) {
    func_80026710(10);
    DrawSync(0);
    func_8001F444();
    removeTasksByFlags(1);
    func_80073158();
    func_80068C70();
    func_800279E4(0x140);
    D_800B5E5C = D_800B636C >> 1;
    D_800B5E64 = D_800B645C >> 1;
    func_80072E40();
    func_80070D00();
}

void func_80070DC4(void) {
    D_800B5FB4 = 0;
    D_800B5D0C = 2;
    D_800B604C->args[0] = 0;
    func_80077878(5, D_800BA780);
    func_80072374(func_80052DB4, 0x48);
}

void func_80077878(s16 id, u32 *buf);

void func_80070E1C(void) {
    func_80070D34();
    D_800B5FB4 = 0;
    D_800B5D0C = 2;
    D_800B604C->args[0] = 0;
    func_80077878(6, D_800BA780);
}

void func_80070E6C(void) {
    func_80070D34();
    D_800B5FB4 = 0;
    D_800B5D0C = 2;
    D_800B604C->args[0] = 0;
    func_80077878(7, D_800BA780);
}

extern s16 D_800B5728;
void func_80065C54(void);
void func_80025158(void);
void func_80025764(void);
void func_80025DA0(void);

void func_80070EBC(void) {
    func_800279E4(0x140);
    D_800B5F64++;
    D_800B5F8C++;
    D_800B604C->args[0]++;
    func_800266C8();
    if (D_800B5D0C == 3 || D_800B5D0C == 5) {
        if (D_800B658C != 0) {
            return;
        }
        func_80053AB0();
        func_80026710(0xF);
        func_80053B1C();
        func_8006F9EC();
        D_800B644C = 0x100;
        if (D_800B5D0C == 3) {
            D_800B5F8C = 0;
        }
        if (D_800B632C != NULL && (s16)func_80070C34() == 0) {
            D_800B66DC = -1;
        }
        D_800B5F54 = -1;
        removeTasksByFlags(0x14);
        D_800B62F4 = 0;
        DrawSync(0);
        func_800279E4(0x140);
        D_800B5E5C = D_800B636C >> 1;
        D_800B5E64 = D_800B645C >> 1;
        func_80072E40();
        D_800B5F34 = D_80091708;
        D_800B6694 = 0;
        if (D_800B6504 != D_800B66DC) {
            D_800B604C->func = func_80025DA0;
        } else {
            func_80026158();
            func_8004FFE4(D_800B6504);
            runTask(func_80072374(fadeInInitTask, 0x58));
            func_8005D2B0();
            func_80053AB0();
            D_800B6364 = 0x18;
            func_8001F39C();
            D_800B604C->func = func_80025158;
        }
    } else if (D_800B5D0C == 9) {
        func_800258A4();
    } else {
        if (D_800B658C != 0) {
            return;
        }
        if (D_800B640C != 0) {
            if (D_800B632C != NULL && (s16)func_80070C34() == 0) {
                D_800B66DC = -1;
            }
            D_800B5FB4 = 2;
            D_800B5728 = -1;
            D_800B6554 = 2;
            func_80072374(func_80065C54, 1000);
            D_800B604C->func = func_80025764;
        } else {
            D_800B5D0C = 5;
        }
        D_800B5CD0 = 0;
        D_800B5EDC = 0;
        D_800B5F4C = 2;
        D_800B5F8C = 0;
    }
}

s32 func_80070C34(void);

void func_800711C0(void) {
    func_800279E4(0x140);
    func_800266C8();
    func_800758C0(0xA0, 0x78, func_80077DC8(D_80091B5C), 0x800, 0x400, D_800B56D8, D_800B56E4);
    func_80051500();
    if ((D_8009730E & ((volatile s32 *)D_800B64FC)[0]) || (D_80097300 & ((volatile s32 *)D_800B64FC)[0])) {
        D_800B5F54 = 1;
    }
    if (D_800B658C == 0) {
        if (D_800B632C != NULL && (s16)func_80070C34() == 0) {
            D_800B66DC = -1;
        }
        func_80053AB0();
        removeTasksByFlags(0x14);
        func_80026710(0xA);
        D_800B6694 = 0;
        func_8003A130();
        D_800B5FB4 = 2;
        D_800B6554 = 1;
        func_80026158();
    }
}

extern char D_80091B38[];

void func_80071308(void) {
    func_800279E4(320);
    func_800266C8();
    func_800758C0(160, 120, D_80091B38, 0x800, 0x400, D_800B56D8, D_800B56E4);
    if (D_800B658C == 0) {
        if (D_800B632C != NULL && !(s16)func_80070C34()) {
            D_800B66DC = -1;
        }
        func_80053AB0();
        removeTasksByFlags(20);
        func_80026710(10);
        D_800B6694 = 0;
        func_8003A130();
        D_800B5FB4 = 2;
        D_800B6554 = 4;
        func_80026158();
    }
}

typedef struct {
    s16 unk0;
    s16 ang;
    s16 vel;
    s16 len;
    s16 dlen;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 amp;
    s16 unk12;
    s16 unk14;
    SVECTOR rot;
    s16 spin;
} Unk800713F4;

typedef struct {
    u8 pad0[0x114];
    s16 unk114;
    s16 pad116;
    s16 unk118;
    u8 pad11A[0x32];
    s16 unk14C;
    u8 pad14E[0x48];
    s16 unk196;
} Unk800713F4_Car;

extern s16 D_800B6128;
extern s16 D_800B61EC;
extern s16 D_80094174[];
extern void *D_801FAB4C;
extern u8 D_800B8730[];
void func_80021518();
s16 func_80074910(s32 n);

void func_800713F4(void) {
    Unk800713F4 *p = (Unk800713F4 *)D_800B604C->vals;
    LINE_F2 *line = D_800B63AC;
    DVECTOR a;
    DVECTOR b;
    s16 w;
    s16 target;
    s16 n;
    s16 d;
    s16 e;
    s16 h;
    s16 t0;
    s16 t1;
    s16 amt;

    target = -D_800B6128 + D_800B604C->args[0] + -((Unk800713F4_Car *)D_800B659C)->unk114 * 3 - ((Unk800713F4_Car *)D_800B659C)->unk118 * 2;
    if (((Unk800713F4_Car *)D_800B659C)->unk14C >= 9) {
        p->dlen = 0;
        p->len = stepTowards(p->len, 0x48, D_800B56A2);
        p->unk14 = -1;
    } else if (p->unk14 != 0) {
        D_800B61EC = 2;
        p->unk14 = 0;
    }
    if (((Unk800713F4_Car *)D_800B659C)->unk196 != 0 || (u8 *)D_800B63AC - D_800B6334 > 0xD73FU) {
        return;
    }
    p->unkC += p->unkE;
    n = D_800B56A2;
    while (n--) {
        p->ang += p->vel;
        e = (s16)(p->ang - target) << 20 >> 20;
        if (e > 0 && p->vel > -0x40) {
            p->vel -= D_800B604C->args[1];
        }
        if (e < 0 && p->vel < 0x40) {
            p->vel += D_800B604C->args[1];
        }
        p->ang = stepTowards(p->ang, target, 20);
    }
    if (D_800B61EC != 0) {
        if (p->dlen == 0) {
            p->dlen = func_80074910(10) + 8;
        }
        p->unkA = func_80074910(20) + 50;
        p->spin = func_80074910(0x100) - 0x80;
        d = func_80074910(0x80);
        n = p->vel - 0x40;
        p->vel = d + n;
        D_800B61EC--;
    }
    h = 0x48 - p->len;
    w = func_80071B7C(0x18, 0, (h << 12) / 0x48);
    p->len += p->dlen;
    if (p->len <= 0) {
        p->len = 0;
        p->amp = -p->amp;
        p->dlen = abs(p->dlen / 2);
        if (p->dlen < 4) {
            p->dlen = 0;
        }
    } else if (((Unk800713F4_Car *)D_800B659C)->unk14C < 8) {
        p->dlen -= D_800B56A2 * 2;
    }
    a.vx = 160;
    a.vy = -8;
    b.vx = (D_80094174[p->ang & 0xFFF] * h >> 12) + 160;
    b.vy = (D_80094174[(p->ang + 0x400) & 0xFFF] * h >> 12) - 8;
    n = 9;
    if (D_800B66DC == 12) {
        n = 12;
    }
    while (n--) {
        amt = w * p->amp;
        t0 = (n << 11) / 12;
        t1 = ((n + 1) << 11) / 12;
        line->x0 = func_80071B7C(a.vx, b.vx, t0 * 2) + (D_80094174[t0 & 0xFFF] * amt >> 12);
        line->y0 = func_80071B7C(a.vy, b.vy, t0 * 2);
        line->x1 = func_80071B7C(a.vx, b.vx, t1 * 2) + (D_80094174[t1 & 0xFFF] * amt >> 12);
        line->y1 = func_80071B7C(a.vy, b.vy, t1 * 2);
        SetLineF2(line);
        line->r0 = 200;
        line->g0 = 120;
        line->b0 = 40;
        AddPrim(D_800B62CC + 0x20, line++);
    }
    p->rot.vy += p->spin;
    p->rot.vz = -p->ang;
    D_800B63AC = line;
    if (p->rot.vy > 0x400) {
        p->spin--;
    }
    if (p->rot.vy < -0x400) {
        p->spin++;
    }
    if (D_800B66DC == 12) {
        func_80021518(D_801FAB4C, &b, &p->rot, 0x1770, p->unk12);
    } else {
        func_80021518(D_800B8730, &b, &p->rot, 0x600, p->unk12);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Unk80071A98;

void func_800713F4(void);

void func_80071A98(void) {
    Unk80071A98 *p = (Unk80071A98 *)D_800B604C->vals;

    p->unk10 = 1;
    p->unkC = func_80074910(0x1000);
    p->unkE = func_80074910(20) - 10;
    p->unkA = func_80074910(40);
    p->unk18 = func_80074910(0x1000) - 0x800;
    p->unk16 = 0;
    p->unk1A = 0;
    p->unk1E = func_80074910(0x100) - 0x80;
    p->unk12 = D_800B604C->args[2];
    p->unk2 = 0;
    p->unk4 = func_80074910(0x20);
    p->unk6 = 0;
    p->unk8 = 0;
    D_800B604C->func = func_800713F4;
}
