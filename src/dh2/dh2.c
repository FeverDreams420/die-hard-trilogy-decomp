#include "common.h"
#include "packed_prim.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/movie.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/unk_801F7548.h"
#include "dh2/vec.h"
#include "dh2/engine/exe_load.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/cd_audio.h"
#include "dh2/engine/memcard.h"
#include "dh2/engine/system.h"
#include "dh2/engine/volume.h"
#include "dh2/game_3DE84.h"
#include "dh2/gfx/backdrop.h"
#include "dh2/level/level_setup.h"
#include "dh2/ui/menu.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B621C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6230);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6238);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6240);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6250);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6258);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B625C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6260);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6268);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B626C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6278);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6280);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6288);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6290);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6294);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6298);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62A0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62A8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62B0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62B8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62C0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62C8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62DC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62E4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62EC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62F4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62FC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6304);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B630C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6314);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B631C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6324);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B632C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6334);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B633C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6344);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B634C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6354);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B635C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6364);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B636C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6374);

void func_80025E38(void);
void func_80023AC0(void);
long func_80024314();
extern void func_80030E08(Unk80020030_Prim *p);
s32 *func_80031FBC();
void func_80031FB4();
void func_80031F90();
MATRIX *func_80027674(SVECTOR *rot, MATRIX *m);

extern s16 D_800BD994[];
extern s16 D_80169F98[];

void func_80033730(s16 *angle, s16 *speed);
void func_800223BC(void);
void func_8006FDB8(void);

void func_800234D8(void) {
    D_801F7540[23] = func_80072F2C(func_8006E740, 0x4C);
    if (D_800B7430 == 5 || D_800B7430 == 6) {
        func_80072F2C(func_800469A8, 0);
    }
    if (D_800B7430 == 7) {
        func_80072F2C(func_8006FDB8, 0x164);
        func_80072F2C(func_8006FDB8, 0x164);
        func_80072F2C(func_8006FDB8, 0x164);
        func_80072F2C(func_8006FDB8, 0x164);
    }
    D_801F7540[24] = func_80072F2C(func_80046498, 0x28);
}

void func_80022CA8(void);

void func_8002359C(void) {
    func_8003DBC4();
    DrawSync(0);
    func_80022CA8();
    func_80024314();
    func_80024314();
    func_800665E4();
    if (D_800B6AA0 == 9) {
        func_80023858();
    } else if (D_800B6B08 == 6 && D_800B6D38 == 0) {
        D_800B7040 = 0;
        DrawSync(0);
        VSync(0);
        func_8001EA84();
        func_80024124();
        func_80072F2C(func_800643F0, 0x58);
        func_8001EA84();
        if (D_800B6AA0 == 2) {
            func_80071F20();
            func_80071FDC();
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_800720E4;
            }
        } else {
            func_8003D1F8(D_800B7260);
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_8002318C;
            }
        }
    }
}

extern s16 D_800B6FC0;

void func_8002370C(void) {
    if (D_800B6FC0 != 0 && --D_800B6FC0 == 0) {
        SetDispMask(1);
    }
}

void func_80023754(s32 mask) {
    VSync(0);
    SetDispMask(0);
    D_800B6FC0 = mask;
}

void func_8002378C(void) {
    s16 i;

    if (D_800B6AF8 == 2) {
        D_800B6AA0 = 2;
        i = 19;
        func_800789FC();
        CdControlB(8, 0, 0);
        do {
            VSync(0);
        } while (i--);
        func_800739C0();
        func_80071EEC();
        D_800B70B8 = 2;
        func_80022B58();
        func_80071FDC();
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_800720E4;
        }
    }
}

void func_80023920(void);

void func_80023858(void) {
    D_800B6DE0->args[0] = 0;
    if (D_800B72E0 == 0) {
        func_8003D7BC();
        D_800B6AF8 = 1;
        D_800B6D38 = 0;
        D_800B6AA0 = 2;
        func_80023754(2);
        DrawSync(0);
        func_8001EB30();
        StopPAD();
        func_800735F8(1);
        func_80073D10();
    }
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80023920;
    }
    func_80023920();
}

extern SVECTOR D_800B621C;

extern void func_8007870C(void);

void func_80023920(void) {
    SVECTOR unused = D_800B621C;

    D_800B6DE0->args[0]++;
    func_800246A8(0x140);
    D_800B6CC8++;
    D_800B6D08++;
    func_8002370C();
    if (D_800B6DE0->args[0] >= 5) {
        if (D_800B72E0 != 0) {
            func_8007870C();
        }
        func_800223BC();
        if (D_800B72A0 == 4) {
            func_80078EBC(5);
        } else {
            func_80078EBC(1);
        }
    } else {
        func_80076478(0xA0, 0x78, func_80078980("LOADING"), 0x800, 0x400, D_800B63E0, D_800B63F4);
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6384);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6390);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6394);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63A0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63A8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63AC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63B0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63B4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63B8);

void func_8002378C(void);

void func_80023A68(void) {
    struct Task *t;

    if (D_800B6B08 == 6) {
        D_800B6AF8 = 1;
        t = D_800B6DE0;
        if (t->func == D_800B7350) {
            TRAP();
        } else {
            t->func = func_8002378C;
        }
    }
}

void func_80023AC0(void) {
    struct Task *t;

    func_80072F2C(func_8003DAC4, 0x10);
    t = D_800B6DE0;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_80023A68;
    }
}

extern char D_80093A1C[];
extern s16 D_800B6A64;

void func_80023B20(void) {
    DrawSync(0);
    VSync(0);
    func_80022CA8();
    func_80024314();
    func_800665E4();
    *func_8007891C(func_80078980(D_80093A1C)) = (u8)D_800B7260 + '1';
    func_80076478(0x100, 0x64, func_80078980(D_80093A1C), 0xC00, 0x800, D_800B63E0, D_800B63E8);
    func_80076EF4(0x100, 0xAA, 100 - D_800B6A64 / 10, 0xC00, 0x800, D_800B63E0, D_800B63E8);
    D_800B6A64 = func_80025570(D_800B6A64, 1000, 2);
    if (D_800B6A64 < D_800B6C10 * 10) {
        D_800B6A64 = func_80025570(D_800B6A64, D_800B6C10 * 10, 20);
    }
    if (D_800B6B08 == 6 && D_800B6A64 == 1000) {
        func_800735F8(20);
        D_800B7040 = 0;
        DrawSync(0);
        func_80023754(10);
        func_8001EA84();
        D_800B73D8 = 0;
        func_800246A8(0x200);
        D_800B71C0 = 0x100;
        func_800863D0(D_800B70E8 >> 1, D_800B71C8 >> 1);
        D_800B6430 = 0;
        func_80024124();
        func_8001EA84();
        func_8003D1F8(D_800B7260);
        func_80073980(func_80072F2C(func_800643F0, 0x58));
        func_80023754(10);
        func_8003DE20();
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8002318C;
        }
    }
}

extern s16 D_800B6A64;

void func_80023E40(void);
void func_80023B20(void);

void func_80023DA0(void) {
    D_800B6B08 = 7;
    D_800B6A64 = 0;
    D_800B6C10 = 0;
    D_800B6430 = -1;
    D_800B7430 = D_800B7260;
    func_80023E40();
    func_80072F2C(func_8003DAC4, 0x10);
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80023B20;
    }
}

extern s16 D_800B63BA;
extern s16 D_800B6B20;
extern s16 D_800B6B58;
extern s16 D_800B6B60;
extern u16 D_800B7208;
extern s16 D_800B7150;
extern s32 D_800B63A0;
extern s16 D_800BD974[];
extern u32 *D_800B7060;

void func_80022460(void);
void func_800226B0(void);

void func_80023E40(void) {
    s16 i;

    D_800B63B4 = 0;
    D_800B63B6 = 0;
    D_800B63B8 = 0;
    D_800B73C8 = 20;
    VSync(0);
    DrawSync(0);
    D_800B73C8 = 21;
    D_800B6B20 = 0;
    D_800B73C8 = 22;
    func_8001EB30();
    ResetGraph(3);
    D_800B73C8 = 23;
    func_800735F8(1);
    D_800B73C8 = 24;
    D_800B6B58 = 0x4000;
    D_800B6B60 = 0;
    D_800B73C8 = 25;
    func_80022460();
    D_800B73C8 = 26;
    D_800B7208 = 0;
    D_800B7150 = 0;
    D_800B6CC8 = 1;
    D_800B63A0 = 1;
    D_800B639E = 1;
    D_800B63BA = 0;
    *(volatile s32 *)D_800B7258 = 0;
    D_800B725C = 0;
    i = 7;
    do {
        D_800BD974[i] = 0;
    } while (i--);
    D_800B73C0 = 0;
    D_8016A2F8[0].prim = D_801DA35C;
    D_8016A2F8[1].prim = D_801E835C;
    func_800226B0();
    D_800B7018 = D_8016A2F8[(D_800B73C0 + 1) & 1].ot;
    D_800B7060 = D_8016A2F8[(D_800B73C0 + 1) & 1].ot2;
    ClearOTagR(D_800B7018, 0x400);
    ClearOTagR(D_800B7060, 5);
    D_800B7018 = D_8016A2F8[D_800B73C0].ot;
    D_800B7060 = D_8016A2F8[D_800B73C0].ot2;
    ClearOTagR(D_800B7018, 0x400);
    ClearOTagR(D_800B7060, 5);
    D_800B6B90 = (PackedFT4 *)D_8016A2F8[D_800B73C0].data;
    D_800B6B28 = (u8 *)D_800B6B90;
    D_800B70A8 = D_800B7140 = D_8016A2F8[D_800B73C0].prim;
    func_800862A0(0x100);
    D_800B639E = 1;
    D_801F7540[0] = D_800B6DE0;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63C0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63C4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63C8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63CC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63DC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63E0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63E4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63E8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63EC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63F0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63F4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63F8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6400);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6404);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6418);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B641C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6420);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6424);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B642C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6430);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6434);

void func_80024124(void) {
    struct Task *t;

    func_80023E40();
    if (D_800B7260 != D_800B7430) {
        t = func_80072F2C(func_8003DAC4, 0x10);
        if (t != NULL) {
            D_800B6B08 = 7;
            t->flags = 0;
            D_800B7430 = D_800B7260;
            func_80072F2C(func_800645F8, 0x3FF);
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_8002359C;
            }
        }
    } else if (D_800B6D38 == 2) {
        func_800735F8(1);
        if (func_80072F2C(func_800645F8, 0x3FF) != NULL) {
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_8002359C;
            }
        }
    } else {
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8002318C;
        }
    }
}

typedef struct {
    u8 disp[0x14];
    u8 draw[0x5C];
} Unk801D9A20;

extern Unk801D9A20 D_801D9A20[];
extern volatile s16 D_800B6F10;

void func_80024274(void) {
    PutDispEnv(&D_801D9A20[(s16)D_800B7400]);
    D_800B6F80 = D_800B7400;
    D_800B6F10 = 0;
}

extern TILE D_800934EC;

void func_800242D4(void) {
    DrawSync(-1);
    SetTile(&D_800934EC);
    DrawPrim(&D_800934EC);
}

extern s32 D_800B7410;
extern s32 D_801C9540;
extern s16 D_800B6CD0;
extern s16 D_800B6E20;
extern s16 D_800B73E0;
extern DISPENV D_800932D4[];
extern DISPENV D_800933B0[];
s32 func_80080004(void);
void func_80080014();
void func_80074DFC(void);

long func_80024314(void) {
    s32 n;
    s32 v;

    D_800B7410 = func_80080004();
    func_80080014(&D_801C9540);
    D_800B6F80 = D_800B7400;
    if (D_800B7370->unk178A != 0) {
        v = D_800982E4[(D_800B6CC8 * 1024) & 0xFFF] * D_800B6434 >> 24;
        D_800932D4[D_800B6F80].screen.x = v + 4;
        v = D_800982E4[(D_800B6CC8 * 1324) & 0xFFF] * D_800B6434 >> 24;
        D_800932D4[D_800B6F80].screen.y = v + 8;
        PutDispEnv(&D_800932D4[D_800B6F80]);
    } else {
        v = D_800982E4[(D_800B6CC8 * 1024) & 0xFFF] * D_800B6434 >> 24;
        D_800933B0[D_800B6F80].screen.x = v + 4;
        v = D_800982E4[(D_800B6CC8 * 1324) & 0xFFF] * D_800B6434 >> 24;
        D_800933B0[D_800B6F80].screen.y = v + 0x12;
        PutDispEnv(&D_800933B0[D_800B6F80]);
    }
    if (D_800B7208 == 0) {
        D_800B6434 = func_80025570(D_800B6434, 0, 400);
        D_800B6CC8++;
        D_800B6D08++;
    }
    D_800B6CD0 = 0;
    n = D_800B6CC8 >> 2;
    D_800B6E20 = (n & 3) * 60;
    D_800B73E0 = 0x1F - (n & 0x1F);
    func_80074DFC();
    func_8002370C();
    func_80080014(D_800B7410);
}

s32 func_80024664(s16 n) {
    if (D_800B7198 & 0xFFFFE000) {
        return -1;
    }
    if (D_800B6F30 < n) {
        return -1;
    }
    if (D_800B6F30 > 6000) {
        return -1;
    }
    return 0;
}

void func_800246A8(s16 arg0) {
    D_800B70E8 = arg0;
    if (D_800B7370->unk178A == 0) {
        D_800B71C8 = 0x100;
    } else {
        D_800B71C8 = 0xF0;
    }
}

s32 func_800246DC(u8 *p, s32 n) {
    s32 sum = 0;

    while (n--) {
        sum += *p++;
    }
    return sum;
}

s16 func_8002470C(s16 a, s16 b) {
    s16 t = D_800B639E * 682;

    if (D_800B639E < 3) {
        return a;
    }
    if (t > 0x1000) {
        t = 0x1000;
    }
    return func_80072734(a, b, t);
}

s16 func_80024790(s32 v, s32 lim) {
    s32 m = ABS(v);

    lim = ABS(lim);
    if (m < lim) {
        return v;
    }
    if (v < 0) {
        return -lim;
    }
    return lim;
}

void func_800247D0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_8002702C(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

u8 func_80024864(v)
SVECTOR *v;
{
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    RotTrans(v, &D_801F6C7C, &D_800B7198);
    if (D_801F6C7C.vz < 0x100) {
        return 1;
    }
    if (D_801F6C7C.vz > 0x3000) {
        return 3;
    }
    if (D_801F6C7C.vz < func_80025B40(D_801F6C7C.vx)) {
        return 2;
    }
    return 6;
}

void func_80024914(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *out) {
    s32 ax, ay, az;
    s32 cx, cy, cz;
    s32 nx, ny, nz;
    s32 len;

    ax = (a->vx - b->vx) >> 2;
    ay = (a->vy - b->vy) >> 2;
    az = (a->vz - b->vz) >> 2;
    cx = (c->vx - b->vx) >> 2;
    cy = (c->vy - b->vy) >> 2;
    cz = (c->vz - b->vz) >> 2;
    nx = ay * cz - az * cy;
    ny = az * cx - ax * cz;
    nz = ax * cy - ay * cx;
    len = nx * nx + ny * ny + nz * nz;
    if (len > 0) {
        len = SquareRoot0(len);
    } else {
        len = 0;
    }
    if (len != 0) {
        out->vx = (nx << 12) / len;
        out->vy = (ny << 12) / len;
        out->vz = (nz << 12) / len;
    } else {
        out->vx = 0x1000;
        out->vy = 0;
        out->vz = 0;
    }
}

void func_80024AF8(s32 *src, u32 size) {
    u32 n = (size + 15) >> 4;
    s32 *dst = D_800B71F0;

    while (n-- != 0) {
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    }
    D_800B71F0 = (s32 *)func_80024F60((s32)dst);
}

void func_80024B8C(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out) {
    Unk8002A35C d;

    out->y = -func_80025254(from, to);
    d.z = func_80077398(from, to);
    d.x = to->y - from->y;
    out->x = func_80025254(&D_800B67D0, &d) - 0x800;
    out->z = 0;
}

extern VECTOR D_801F7848;

s32 func_800253D0(VECTOR *a, VECTOR *b);

void func_80024C0C(VECTOR *from, VECTOR *to, SVECTOR *rot) {
    rot->vy = -func_800253D0(from, to);
    D_801F7848.vx = to->vy - from->vy;
    D_801F7848.vz = func_800257F4(from, to);
    rot->vx = func_800253D0(&D_80093A3C, &D_801F7848) - 0x800;
    rot->vz = 0;
}

extern VECTOR D_8009351C[];

void func_80024C98(MATRIX *m) {
    s32 k = 0;

    m->m[0][0] = (m->m[0][0] * D_8009351C[k].vx) >> 12;
    m->m[0][1] = (m->m[0][1] * D_8009351C[k].vx) >> 12;
    m->m[0][2] = (m->m[0][2] * D_8009351C[k].vx) >> 12;
    m->m[1][0] = (m->m[1][0] * D_8009351C[k].vy) >> 12;
    m->m[1][1] = (m->m[1][1] * D_8009351C[k].vy) >> 12;
    m->m[1][2] = (m->m[1][2] * D_8009351C[k].vy) >> 12;
    m->m[2][0] = (m->m[2][0] * D_8009351C[k].vz) >> 12;
    m->m[2][1] = (m->m[2][1] * D_8009351C[k].vz) >> 12;
    m->m[2][2] = (m->m[2][2] * D_8009351C[k].vz) >> 12;
}

void func_80024DE4(MATRIX *m, s16 scale) {
    m->m[2][0] = (m->m[2][0] * scale) >> 12;
    m->m[2][1] = (m->m[2][1] * scale) >> 12;
    m->m[2][2] = (m->m[2][2] * scale) >> 12;
}

typedef struct {
    s16 x, y, z;
    s16 rx, ry, rz;
} Unk80024E40;

void func_80024E40(Unk80024E40 *p) {
    p->x = p->x * 2;
    p->y = p->y * 2;
    p->z = p->z * 2;
    p->rx = p->rx * 381 >> 9;
    p->ry = p->ry * 381 >> 9;
    p->rz = p->rz * 381 >> 9;
}

void func_80024EBC(s16 *p) {
    p[3] = (p[3] * 0x800) >> 12;
    p[4] = (p[4] * 0x800) >> 12;
    p[5] = (p[5] * 0x800) >> 12;
    p[0] = (p[0] * 0x800) >> 12;
    p[1] = (p[1] * 0x800) >> 12;
    p[2] = (p[2] * 0x800) >> 12;
}

s32 func_80024F08(s32 a, s32 b, s32 t) {
    s32 d = (b - a) << 20 >> 20;

    return a + (t * d >> 12);
}

s32 func_80024F30(s32 a, s32 b) {
    if (b < a) {
        return b;
    }
    return a;
}

s32 func_80024F4C(s32 base, s32 size) {
    return (base + size + 3) & ~3;
}

s32 func_80024F60(s32 size) {
    return (size + 3) & ~3;
}

void func_80024F70(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80027898(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80025004(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80026E04(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80025098(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out) {
    VECTOR tmp;

    func_80027898(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_8002512C(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out) {
    VECTOR tmp;

    func_8002702C(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_800251C0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80027444(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern s16 D_8009F164[];

s32 func_80025254(Unk8002A35C *a, Unk8002A35C *b) {
    s32 dx = a->x - b->x;
    s32 dz = a->z - b->z;
    s32 adx = func_80025B40(dx);
    s32 adz = func_80025B40(dz);
    s32 dist;
    s32 s;
    s32 c;
    s32 ang;

    dist = (SquareRoot0((adx * adx + adz * adz) >> 4) + 2) << 2;
    if (dist < 2) {
        return -1;
    }
    s = (adx << 10) / dist;
    c = (adz << 10) / dist;
    if (s >= 0x400) {
        s = 0x3FF;
    }
    if (c >= 0x400) {
        c = 0x3FF;
    }
    if (s >= 0x2D5) {
        ang = 0x400 - D_8009F164[c];
    } else {
        ang = D_8009F164[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return (s16)(0x1000 - ang);
}

s32 func_800253D0(VECTOR *a, VECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 dz = a->vz - b->vz;
    s32 adx = func_80025B40(dx);
    s32 adz = func_80025B40(dz);
    s32 dist;
    s32 s;
    s32 c;
    s32 ang;

    if (adx > 0x8000 || adz > 0x8000) {
        adx >>= 8;
        adz >>= 8;
    }
    dist = (SquareRoot0((adx * adx + adz * adz) >> 4) + 2) << 2;
    if (dist < 2) {
        return -1;
    }
    s = (adx << 10) / dist;
    c = (adz << 10) / dist;
    if (s >= 0x400) {
        s = 0x3FF;
    }
    if (c >= 0x400) {
        c = 0x3FF;
    }
    if (s >= 0x2D5) {
        ang = 0x400 - D_8009F164[c];
    } else {
        ang = D_8009F164[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return (s16)(0x1000 - ang);
}

s32 func_80025570(s32 value, s32 target, s32 step) {
    s32 d = value - target;

    if (d == 0) {
        return value;
    }
    if (d < 0) {
        if (-d < step) {
            return target;
        }
        return value + step;
    }
    if (d < step) {
        return target;
    }
    return value - step;
}

s32 func_800255BC(s32 value, s32 target, s32 step) {
    s32 d = (value - target) << 20 >> 20;

    if (func_80025B40(d) <= (s16)step) {
        return target & 0xFFF;
    }
    if (d < 0) {
        return (value + step) & 0xFFF;
    }
    return (value - step) & 0xFFF;
}

s32 func_80025634(SVECTOR *a, SVECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 dy = a->vy - b->vy;
    s32 dz = a->vz - b->vz;

    return SquareRoot0(dx * dx + dy * dy + dz * dz);
}

s32 func_800256A4(VECTOR *a, VECTOR *b) {
    s32 dx = (a->vx - b->vx) >> 4;
    s32 dy = (a->vy - b->vy) >> 4;
    s32 dz = (a->vz - b->vz) >> 4;

    if (func_80025B40(dx) <= 0x4000 && func_80025B40(dz) <= 0x4000) {
        return SquareRoot0(dx * dx + dy * dy + dz * dz) << 4;
    }
    return 0xFFFF;
}

s32 func_8002576C(SVECTOR *a, SVECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 dz = a->vz - b->vz;

    if ((dx < 0 ? -dx : dx) > 0x400 || (dz < 0 ? -dz : dz) > 0x400) {
        return 0xFFFF;
    }
    return SquareRoot0(dx * dx + dz * dz);
}

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} Vec32;

s32 func_800257F4(Vec32 *a, Vec32 *b) {
    s32 dx = a->vx - b->vx;
    s32 dz;
    s32 sum;

    dx = (dx < 0) ? -dx : dx;
    sum = dx * dx;
    dz = a->vz - b->vz;
    dz = (dz < 0) ? -dz : dz;
    return SquareRoot0(sum + dz * dz);
}

void func_80025860(SVECTOR *v) {
    s16 x = v->vx;
    s16 y = v->vy;
    s16 z = v->vz;
    s32 len = SquareRoot0(x * x + y * y + z * z);

    if (len != 0) {
        v->vx = (x << 12) / len;
        v->vy = (y << 12) / len;
        v->vz = (z << 12) / len;
    } else {
        v->vx = 0;
        v->vy = 0x1000;
        v->vz = 0;
    }
}

s32 func_80025998(SVECTOR *v) {
    return SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
}

s32 func_800259F8(VECTOR *v) {
    return SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
}

s16 func_80025A58(s16 cur, s16 target) {
    s16 s;

    target -= cur;
    s = target & 0xFFF;
    if (s > 0x800) {
        s = 0x1000 - s;
    }
    if (s != 0) {
        s >>= 3;
        if (s == 0) {
            s = 1;
        }
        if (target & 0x800) {
            return cur - s;
        }
        return cur + s;
    }
    return cur;
}

s16 func_80025AC0(s16 cur, s16 target) {
    s16 d = target - cur;

    if (d == 0) {
        return target;
    }
    if (func_80025B40(d) < 8) {
        if (d < 0) {
            d = -8;
        } else {
            d = 8;
        }
    }
    return (cur + (d >> 3));
}

s32 func_80025B40(s32 x) {
    if (x < 0) {
        x = -x;
    }
    return x;
}

s32 func_80025B58(VECTOR *p, VECTOR *a, VECTOR *b) {
    s32 dot;
    s32 len;

    dot = ((p->vz - b->vz) * (p->vz - a->vz) - (p->vx - b->vx) * (a->vx - p->vx) + 0x800) >> 12;
    len = ((p->vx - a->vx) * (p->vx - a->vx) + (p->vz - a->vz) * (p->vz - a->vz) + 0x800) >> 12;
    if (len + 0x800 < dot) {
        return -1;
    }
    if (dot < -0x800 || len == 0) {
        return -1;
    }
    return (dot << 12) / len;
}

s32 func_80025C30(VECTOR *a, VECTOR *b, VECTOR *p) {
    s32 ax = a->vx;
    s32 az = a->vz;
    s32 bx = b->vx;
    s32 bz = b->vz;
    s32 dz = az - p->vz;
    s32 ux = bx - ax;
    s32 dx = ax - p->vx;
    s32 dist = func_80025B40(dz * ux - dx * (bz - az)) >> 16;
    s32 vz = az - bz;
    s32 dot = (dz * vz - dx * ux + 0x800) >> 12;
    s32 vx = ax - bx;

    if (((vx * vx + vz * vz + 0x800) >> 12) + 0x800 < dot) {
        return -1;
    }
    if (dot < -0x800) {
        return -1;
    }
    return dist;
}

void func_80025D44(s16 *a, s16 *b, s16 t, s16 *out) {
    out[0] = func_80072734(a[0], b[0], t);
    out[1] = func_80072734(a[1], b[1], t);
    out[2] = func_80072734(a[2], b[2], t);
}

void func_80025DC8(u8 *a, u8 *b, s16 t, u8 *out) {
    out[0] = func_80072734(a[0], b[0], t);
    out[1] = func_80072734(a[1], b[1], t);
}

extern u8 D_801F635C[];

void func_80025E38(void) {
    s16 i, j, t;

    i = 7;
    do {
        j = 0xFF;
        do {
            t = j - 20;
            if (t < 0) {
                t = 0;
            }
            t += i;
            if (t > 7) {
                t = 7;
            }
            D_801F635C[i * 256 + j] = t + 0x16;
        } while (j--);
    } while (i--);
}

typedef struct {
    s16 unk0;
    s16 pages;
    s16 row;
} Unk80025EC4;

extern RECT D_800B6230;
extern s16 D_8009357C[];
extern s16 D_800935AC[];
extern s16 D_800935BC[];
extern unsigned short D_801F9DCC[];
extern s16 D_800B7348;
void func_800269D8(unsigned short *src, s16 t, u8 r, u8 g, u8 b, s16 flag);

void func_80025EC4(void) {
    Unk80025EC4 *d = (Unk80025EC4 *)D_800B6DE0->vals;
    s16 unused[10] = {32, 33, 34, 35, 40, 41, 32, 42, 52};
    void *rows = func_80072768(D_800B6BC8, 7);
    RECT r = D_800B6230;
    s16 *fade = D_800935AC;
    s16 x0 = 0x300;
    s16 y0 = 0x100;
    s16 i;
    s16 j;
    s16 x;
    s16 y;
    s16 flag;
    s16 t;
    unsigned short *data;

    if (D_8009357C[D_800B7430] != 0) {
        fade = D_800935BC;
    }
    DrawSync(0);
    if (d->row < func_80072780(D_800B6BC8, 6) >> 5) {
        i = 14;
        do {
            data = (unsigned short *)func_80024F4C((s32)func_80072768(D_800B6BC8, 6), d->row << 5);
            if (d->row >= func_80072780(D_800B6BC8, 6) >> 5) {
                return;
            }
            j = 0;
            flag = 0;
            for (x = 16; x < 0x90; x += 16) {
                if (fade[j] < 0) {
                    func_800269D8(data, -fade[j], 0xFF, 0xFF, 0xFF, flag);
                } else {
                    func_800269D8(data, fade[j], D_800B63B4, D_800B63B6, D_800B63B8, flag);
                }
                r.x = x0 + x;
                r.y = y = y0 + d->row;
                if (y >= 0x200) {
                    r.x = x0;
                    t = y0 - 0x200;
                    r.y = y + t + x - 16;
                }
                LoadImage(&r, (unsigned long *)D_801F9DCC);
                j++;
            }
            d->row++;
        } while (i--);
    } else if (d->pages != 0) {
        s16 px;
        s16 py;
        unsigned long *img;

        px = (D_800B7348 - d->pages--) * 0x40 + 0x400;
        if (px >= 0x400) {
            px -= 0x400;
            py = 0x100;
        } else {
            py = 0;
        }
        img = (unsigned long *)func_80024F4C((s32)func_80072768(D_800B6BC8, 0), d->pages << 15);
        DrawSync(0);
        LoadTPage(img, 0, 0, px, py, 0x100, 0x100);
        DrawSync(0);
    } else {
        func_80072768(D_800B6BC8, 0);
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = D_800B6DE0->saved;
        }
    }
}

void func_8002625C(void) {
    Unk8015EB78 *t;
    s16 k;
    u16 i;
    u16 j;
    u16 x;
    u16 y;
    u16 u;
    u16 v;

    t = D_8015EB78;
    i = 0x2FF;
    do {
        u = (i & 7) << 5;
        v = ((i >> 3) & 7) << 5;
        D_8015EB78[i].u0 = u;
        D_8015EB78[i].v0 = v;
        D_8015EB78[i].u1 = u + 31;
        D_8015EB78[i].v1 = v;
        D_8015EB78[i].u2 = u;
        D_8015EB78[i].v2 = v + 31;
        D_8015EB78[i].u3 = u + 31;
        D_8015EB78[i].v3 = v + 31;
    } while (i--);

    for (k = 0; k < 12; k++) {
        x = (11 - k) * 0x40 + 0x400;
        if (x >= 0x400) {
            x -= 0x400;
            y = 0x100;
        } else {
            y = 0;
        }
        for (j = 0; j < 64; j++) {
            t->clut = GetClut(t->cx << 4, t->cy | 0x100);
            t->tpage0 = GetTPage(0, 0, x, y);
            t->tpage2 = GetTPage(0, 2, x, y);
            t->tpage1 = GetTPage(0, 1, x, y);
            t->u1b = t->u1c = t->u1;
            t->v1b = t->v1c = t->v1;
            t++;
        }
    }
}

extern s16 D_80093594[];
extern s16 D_800B7348;
extern void *func_80072768(void *data, s16 i);
extern u32 func_80072780(void *data, s16 i);
void func_80025EC4(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk80026464;

void func_80026464(void) {
    u16 k = 0;
    u16 x0 = 0x300;
    s16 y0 = 0x100;
    Unk8015EB78 *t = D_8015EB78;
    u16 *src = func_80072768(D_800B6BC8, 7);
    Unk80026464 *w = D_800B6DE0->vals;
    u16 j;
    u16 m;
    u16 px;
    u16 py;
    s16 d;
    s16 i;
    s16 x;
    s16 y;
    s16 n;
    u16 u;
    u16 v;
    struct Task *task;

    m = 0x2FF;
    do {
        u = (m & 7) << 5;
        v = ((m >> 3) & 7) << 5;
        D_8015EB78[m].u0 = u;
        D_8015EB78[m].v0 = v;
        D_8015EB78[m].u1 = u + 0x1F;
        D_8015EB78[m].v1 = v;
        D_8015EB78[m].u2 = u;
        D_8015EB78[m].v2 = v + 0x1F;
        D_8015EB78[m].u3 = u + 0x1F;
        D_8015EB78[m].v3 = v + 0x1F;
    } while (m--);
    D_800B7348 = func_80072780(D_800B6BC8, 7) >> 7;
    func_80072768(D_800B6BC8, 0);
    for (i = 0; i < D_800B7348; i++) {
        px = (D_800B7348 - 1 - i) * 0x40 + 0x400;
        if (px >= 0x400) {
            px -= 0x400;
            py = 0x100;
        } else {
            py = 0;
        }
        for (j = 0; j < 0x40; j++) {
            x = x0 + 0x10 + D_80093594[D_800B7430] * 16;
            y = y0 + src[k];
            if (y >= 0x200) {
                d = y0 - 0x200;
                y += d;
                x = 0x300;
            }
            t->cx = x / 16;
            t->cy = y;
            t->clut1 = GetClut(x, y);
            n = 0;
            for (x = 0x10; x < 0x90; x += 0x10) {
                y = y0 + src[k];
                if (y >= 0x200) {
                    d = y0 - 0x200;
                    y = x + (y + d) - 0x10;
                    t->cluts[n++] = GetClut(x0, y);
                } else {
                    t->cluts[n++] = GetClut(x0 + x, y);
                }
            }
            k++;
            t++;
        }
    }
    w->unk4 = 0;
    w->unk2 = D_800B7348;
    task = D_800B6DE0;
    task->saved = task->func;
    if (task->func == D_800B7350) {
        TRAP();
    } else {
        task->func = func_80025EC4;
    }
}

extern void DpqColor(CVECTOR *v0, long p, CVECTOR *v1);

extern unsigned short D_801F9DCC[];

void func_800267F0(u16 *src, s16 depth) {
    u16 *dst = D_801F9DCC;
    CVECTOR c;
    u16 i;
    s32 stp;
    u16 l;

    SetFarColor(0, 0, 0);
    for (i = 0; i < 16; i++) {
        if (*src == 0) {
            stp = 0;
            c.r = 0;
            c.g = 0;
            c.b = 0;
            src++;
        } else {
            stp = 0x8000;
            c.r = (*src & 0x1F) << 3;
            c.g = (*src >> 2) & 0xF8;
            c.b = (*src >> 7) & 0xF8;
            src++;
            l = SquareRoot0(c.r * c.r + c.g * c.g + c.b * c.b);
            c.r = (l * 39) >> 7;
            c.g = (u32)(l * 5) >> 4;
            c.b = l >> 1;
            DpqColor(&c, depth, &c);
        }
        *dst++ = stp | (((c.r >> 3) + ((c.g >> 3) << 5) + ((c.b >> 3) << 10)) & 0x7FFF);
    }
}

u8 func_80026988(u8 c, s16 k) {
    s16 v = ((c - 0x80) * k >> 12) + 0x80;

    if (v < 0) {
        return 0;
    }
    if (v < 0x100) {
        return v;
    }
    return 0xFF;
}

void func_800267F0(unsigned short *src, s16 t);

void func_800269D8(unsigned short *src, s16 t, u8 r, u8 g, u8 b, s16 flag) {
    unsigned short *dst;
    u8 col[3];
    unsigned short i;
    int semi;
    unsigned short stp;

    SetFarColor(r, g, b);
    dst = D_801F9DCC;
    if (flag) {
        func_800267F0(src, t);
        return;
    }
    i = 0;
    semi = 0;
    for (; i < 16; i++) {
        stp = 0;
        if (*src == 0) {
            col[0] = 0;
            col[1] = 0;
            col[2] = 0;
            src++;
        } else {
            if (semi) {
                stp = (i < 4) << 15;
            } else {
                stp = 0x8000;
            }
            col[0] = (*src & 0x1F) << 3;
            col[1] = ((*src >> 5) & 0x1F) << 3;
            col[2] = ((*src >> 10) & 0x1F) << 3;
            src++;
            col[0] = func_80072734(col[0], 0, t);
            col[1] = func_80072734(col[1], 0, t);
            col[2] = func_80072734(col[2], 0, t);
        }
        *dst++ = stp | (((col[0] >> 3) + ((col[1] >> 3) << 5) + ((col[2] >> 3) << 10)) & 0x7FFF);
    }
}

extern unsigned short D_801F9DCC[16];

void func_80026B68(unsigned short *src) {
    unsigned short *dst = D_801F9DCC;
    unsigned short i;
    int unused[2];

    for (i = 0; i < 16; i++) {
        if (*src == 0) {
            *dst = 0;
        } else {
            *dst = 0xFFFF;
        }
        dst++;
        src++;
    }
}

extern s32 D_800B6FB4;

void func_80026BB8(void) {
    s16 *page = (s16 *)D_800B6DE0->vals;
    POLY_FT4 *p;
    u32 *src;
    s16 idx;
    s16 y;
    s16 x;
    s32 k;

    *page = func_80025B40(*page % 12);
    k = *page << 6;
    idx = k;
    FntPrint("TEXTURE %d\n", *page);
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++) {
            p = (POLY_FT4 *)D_800B6B90;
            p->x0 = p->x2 = x * 24 + 16;
            p->x1 = p->x3 = x * 24 + 41;
            p->y0 = p->y1 = y * 24 + 16;
            p->y2 = p->y3 = y * 24 + 41;
            src = (u32 *)&D_8015EB78[idx++];
            *(u32 *)&p->u0 = *src++;
            *(u32 *)&p->u1 = *src++;
            *(u32 *)&p->u2 = *src++;
            *(u32 *)&p->u3 = *src++;
            D_800B6B90 = (void *)(p + 1);
            AddPrim(D_800B7018 + 5, p);
        }
    }
    if (D_8009B468[1] & *(volatile s32 *)&D_800B725C) {
        (*page)++;
    }
    if (D_8009B468[0] & *(volatile s32 *)&D_800B725C) {
        (*page)--;
    }
    if (!(D_8009B468[4] & *(volatile s32 *)&D_800B6FB4)) {
        func_8007345C();
    }
}

MATRIX *func_80026E04(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    s16 cxsy, sxsy;

    cx = D_800982E4[(-(u16)r->vx + 0x400) & 0xFFF];
    sy = D_800982E4[-(u16)r->vy & 0xFFF];
    sx = D_800982E4[-(u16)r->vx & 0xFFF];
    cxsy = (cx * sy) >> 12;
    sxsy = (sx * sy) >> 12;
    cy = D_800982E4[(-(u16)r->vy + 0x400) & 0xFFF];
    cz = D_800982E4[(-(u16)r->vz + 0x400) & 0xFFF];
    sz = D_800982E4[-(u16)r->vz & 0xFFF];
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-cx * sz - sxsy * cz) >> 12;
    m->m[0][2] = (u32)(sx * sz - cxsy * cz) >> 12;
    m->m[1][0] = (u32)(cy * sz) >> 12;
    m->m[1][1] = (u32)(cx * cz - sxsy * sz) >> 12;
    m->m[1][2] = (u32)(-sx * cz - cxsy * sz) >> 12;
    m->m[2][0] = sy;
    m->m[2][1] = (u32)(sx * cy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

MATRIX *func_8002702C(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    u16 ax, ay, az;
    s32 cxsy, cxcy, sxsy, sxcy;

    ax = r->vx;
    ay = r->vy;
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
    sy = D_800982E4[ay & 0xFFF];
    cxsy = cx * sy;
    cy = D_800982E4[(ay + 0x400) & 0xFFF];
    cxcy = cx * cy;
    sx = D_800982E4[ax & 0xFFF];
    sxsy = sx * sy;
    sxcy = sx * cy;
    az = r->vz;
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-(s16)(cxcy >> 12) * sz - sxsy) >> 12;
    m->m[0][2] = (u32)((s16)(sxcy >> 12) * sz - cxsy) >> 12;
    m->m[1][0] = sz;
    m->m[1][1] = (u32)(cx * cz) >> 12;
    m->m[1][2] = (u32)(-sx * cz) >> 12;
    m->m[2][0] = (u32)(sy * cz) >> 12;
    m->m[2][1] = (u32)(-(s16)(cxsy >> 12) * sz + sxcy) >> 12;
    m->m[2][2] = (u32)((s16)(sxsy >> 12) * sz + cxcy) >> 12;
    return m;
}

MATRIX *func_80027230(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    u16 ax, ay, az;
    s32 cxsy, cxcy, sxsy, sxcy;

    ax = r->vx;
    ay = r->vy;
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
    sy = D_800982E4[-ay & 0xFFF];
    cxsy = cx * sy;
    cy = D_800982E4[(-ay + 0x400) & 0xFFF];
    cxcy = cx * cy;
    sx = D_800982E4[ax & 0xFFF];
    sxsy = sx * sy;
    sxcy = sx * cy;
    az = r->vz;
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
    m->m[0][0] = -(cy * cz >> 12);
    m->m[0][1] = -((-(s16)(cxcy >> 12) * sz - sxsy) >> 12);
    m->m[0][2] = -(((s16)(sxcy >> 12) * sz - cxsy) >> 12);
    m->m[1][0] = sz;
    m->m[1][1] = (u32)(cx * cz) >> 12;
    m->m[1][2] = (u32)(-sx * cz) >> 12;
    m->m[2][0] = (u32)(sy * cz) >> 12;
    m->m[2][1] = (u32)(-(s16)(cxsy >> 12) * sz + sxcy) >> 12;
    m->m[2][2] = (u32)((s16)(sxsy >> 12) * sz + cxcy) >> 12;
    return m;
}

MATRIX *func_80027444(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800982E4[ax & 0xFFF];
    sy = D_800982E4[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800982E4[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
    m->m[0][0] = -((cy * cz + (s16)(sxsy >> 12) * sz) >> 12);
    m->m[0][1] = -((-cx * sz) >> 12);
    m->m[0][2] = -((-sy * cz + (s16)(sxcy >> 12) * sz) >> 12);
    m->m[1][0] = -((cy * sz - (s16)(sxsy >> 12) * cz) >> 12);
    m->m[1][1] = -((cx * cz) >> 12);
    m->m[1][2] = -((-sy * sz - (s16)(sxcy >> 12) * cz) >> 12);
    m->m[2][1] = sx;
    m->m[2][0] = (u32)(cx * sy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

MATRIX *func_80027674(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800982E4[ax & 0xFFF];
    sy = D_800982E4[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800982E4[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
    m->m[0][0] = (u32)(cy * cz + (s16)(sxsy >> 12) * sz) >> 12;
    m->m[0][1] = (u32)(-cx * sz) >> 12;
    m->m[0][2] = (u32)(-sy * cz + (s16)(sxcy >> 12) * sz) >> 12;
    m->m[1][0] = -((cy * sz - (s16)(sxsy >> 12) * cz) >> 12);
    m->m[1][1] = -((cx * cz) >> 12);
    m->m[1][2] = -((-sy * sz - (s16)(sxcy >> 12) * cz) >> 12);
    m->m[2][1] = sx;
    m->m[2][0] = (u32)(cx * sy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

MATRIX *func_80027898(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, sy, sz;
    s32 cy, cz;
    u16 ax, ay, az;
    s32 cxsy, sxsy;

    ax = r->vx;
    ay = r->vy;
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
    sy = D_800982E4[ay & 0xFFF];
    cxsy = cx * sy;
    sx = D_800982E4[ax & 0xFFF];
    sxsy = sx * sy;
    az = r->vz;
    cy = D_800982E4[(ay + 0x400) & 0xFFF];
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
    m->m[0][2] = -sy;
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-cy * sz) >> 12;
    m->m[1][0] = (u32)(cx * sz - (s16)(sxsy >> 12) * cz) >> 12;
    m->m[1][1] = (u32)((s16)(sxsy >> 12) * sz + cx * cz) >> 12;
    m->m[1][2] = (u32)(-sx * cy) >> 12;
    m->m[2][0] = (u32)((s16)(cxsy >> 12) * cz + sx * sz) >> 12;
    m->m[2][1] = (u32)(sx * cz - (s16)(cxsy >> 12) * sz) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

void func_80027AB4(Unk8002B728_Face *f) {
    SVECTOR s0;
    SVECTOR s1;
    VECTOR a;
    VECTOR b;
    s32 half;
    s32 x;
    s32 dx;
    s32 dy;
    s32 len;
    s32 nx;
    s32 ny;
    POLY_FT4 *prim;
    u16 *tex;

    RotTrans(f->v[0], &a, &D_800B7198);
    RotTrans(f->v[3], &b, &D_800B7198);
    half = func_80025634(f->v[0], f->v[1]) >> 1;
    if (D_800B7198 & ~0x1FFF) {
        return;
    }
    if (a.vz < 0x80 || b.vz < 0x80) {
        return;
    }
    if (a.vz < func_80025B40(a.vx / 2)) {
        return;
    }
    x = D_800B71C0 * a.vx / a.vz + D_800B6BD8;
    if (x > 0x3C0) {
        return;
    }
    if (x < -0x140) {
        return;
    }
    s0.vx = x;
    x = D_800B71C0 * a.vy / a.vz + D_800B6BE0;
    s0.vy = x;
    x = D_800B71C0 * b.vx / b.vz + D_800B6BD8;
    s1.vx = x;
    if (x > 0x3C0) {
        return;
    }
    if (x < -0x140) {
        return;
    }
    x = D_800B71C0 * b.vy / b.vz + D_800B6BE0;
    s1.vy = x;
    dx = b.vx - a.vx;
    dy = b.vy - a.vy;
    D_800B6F30 = a.vz >> 2;
    len = SquareRoot0(dx * dx + dy * dy);
    if (len == 0 || D_800B6F30 == 0) {
        return;
    }
    nx = dx * D_800B71C0 * half / (len * D_800B6F30);
    ny = dy * D_800B71C0 * half / (len * D_800B6F30);
    prim = (POLY_FT4 *)D_800B6B90;
    prim->x0 = s1.vx + ny;
    prim->y0 = s1.vy - nx;
    prim->x1 = s1.vx - ny;
    prim->y1 = s1.vy + nx;
    prim->x2 = s0.vx + ny;
    prim->y2 = s0.vy - nx;
    prim->x3 = s0.vx - ny;
    prim->y3 = s0.vy + nx;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    *(u32 *)&prim->u0 = *(u32 *)tex;
    *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
    *(u16 *)&prim->u2 = tex[4];
    *(u16 *)&prim->u3 = tex[6];
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}

Unk8002B728_Face *func_80027F18(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
            prim = D_800B6B90;
            tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[6];
            D_800B6B90 = prim + 1;
            prim->clut = tex[(f->clut >> 8) + 22];
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk8002B728_Face *func_80028068(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B6B90->xy2, &D_800B6B90->xy3, &D_800B6B90->xy1, &D_800B6B90->xy0, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
            prim = D_800B6B90;
            tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[6];
            D_800B6B90 = prim + 1;
            prim->clut = tex[(f->clut >> 8) + 22];
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk8002B728_Face *func_800281B8(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
        f++;
    }
    return f;
}

void func_800282F4(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

extern s32 D_800B6DA0;
extern s32 D_800B6DA8;
extern s32 D_800B6DB0;

extern void func_80085190(s32 *sz0, s32 *sz1, s32 *sz2);

void func_80028408(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        D_800B6F30 = (D_800B6DA0 >> 2) - 0x80;
        if (D_800B6F30 > 0) {
            prim++;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
            D_800B7140 = prim;
        }
    }
}

void func_800285C8(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF)) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        D_800B6F30 = (D_800B6DA0 >> 2) - 0x80;
        if (D_800B6F30 >= 0x80 && D_800B6F30 < 0x1771) {
            prim++;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
            D_800B7140 = prim;
        }
    }
}

extern s32 D_800B6DB8;

extern void func_800851B0(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);

void func_800287A8(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = (D_800B6DA0 >> 2) - 0x80;
        if (D_800B6F30 > 0) {
            D_800B6B90 = prim + 1;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        }
    }
}

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 unkA;
    u16 uv3;
    u16 unkE;
    u8 pad10[0x10];
    u32 uv1b;
    u32 uv1c;
    u8 pad28[0x14];
} TexWords;

void func_80028978(Unk8002B728_Face *f) {
    u32 pos = (u16)f->v[0]->vx + (u16)f->v[0]->vz;
    s16 phase = (D_800B6CC8 >> 3) & 7;
    POLY_FT4 *prim = D_800B7140;
    POLY_FT4 *start = prim;
    s32 cell;
    s16 c;
    s16 cx;
    s16 cy;
    s16 w;
    POLY_FT4 *q;
    u16 *tex;
    Unk8015EB78 *e;

    if ((u8 *)prim - D_800B70A8 > 0xD75F) {
        return;
    }
    cell = (pos >> 10) & 7;
    c = 0x81 - ((D_800B6CC8 & 7) << 4);
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x80 && D_800B6F30 <= 6000) {
        q = (POLY_FT4 *)D_800B6B90;
        e = D_8015EB78;
        tex = (u16 *)(f->tex + (s32)e);
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 18);
        *(u16 *)&q->u2 = tex[4];
        *(u16 *)&q->u3 = tex[6];
        q->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        if (phase == cell) {
            w = D_800B71C0 * 128 / D_800B6F30;
            if (w < 2) {
                w = 2;
            }
            prim->x0 = prim->x2 = cx - w;
            prim->x1 = prim->x3 = w + cx;
            prim->y0 = prim->y1 = cy - w;
            prim->y2 = prim->y3 = w + cy;
            tex = (u16 *)&D_8015EB78[68];
            *(u32 *)&prim->u0 = *(u32 *)&tex[0];
            *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
            *(u16 *)&prim->u2 = tex[4];
            *(u16 *)&prim->u3 = tex[6];
            SetPolyFT4(prim);
            SetSemiTrans(prim, 1);
            SetShadeTex(prim, 0);
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            D_800B6F30 -= 0x100;
            prim++;
            if (D_800B6F30 > 8) {
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
                D_800B7140 = prim;
            }
        }
    }
}

void func_80028CF0(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x80 && D_800B6F30 < 0x1771) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[6];
        prim->tpage = tex[3];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_80028E40(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B6B90->xy2, &D_800B6B90->xy3, &D_800B6B90->xy1, &D_800B6B90->xy0, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[6];
        prim->tpage = tex[3];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_80028F60(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    D_800B6B90 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
}

void func_80029064(Unk8002B728_Face *f) {
    PackedFT4 *prim = D_800B7140;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD75F) {
        return;
    }
    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF)) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        if (func_80086B40(prim->xy0, prim->xy1, prim->xy3) < 0) {
            if (D_800B6DA8 > D_800B6DA0) {
                D_800B6DA0 = D_800B6DA8;
            }
            if (D_800B6DB0 > D_800B6DA0) {
                D_800B6DA0 = D_800B6DB0;
            }
            if (D_800B6DB8 > D_800B6DA0) {
                D_800B6DA0 = D_800B6DB8;
            }
            D_800B6F30 = (D_800B6DA0 >> 2) + 0x40;
        } else {
            if (D_800B6DA8 < D_800B6DA0) {
                D_800B6DA0 = D_800B6DA8;
            }
            if (D_800B6DB0 < D_800B6DA0) {
                D_800B6DA0 = D_800B6DB0;
            }
            if (D_800B6DB8 < D_800B6DA0) {
                D_800B6DA0 = D_800B6DB8;
            }
            D_800B6F30 = D_800B6DA0 >> 2;
        }
        if (D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
            D_800B7140 = prim;
        }
    }
}

void func_80029334(Unk8002B728_Face *f) {
    PackedFT4 *prim = D_800B7140;
    PackedFT4 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD75F) {
        return;
    }
    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF)) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = D_800B6DA0 >> 2;
        if (D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            prim++;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
            D_800B7140 = prim;
        }
    }
}

extern void SetPolyGT4(void *p);

void func_80029558(Unk8002B728_Face *f) {
    POLY_GT4 *prim = (POLY_GT4 *)D_800B7140;
    u16 *tex;
    s16 c;

    if ((u8 *)prim - D_800B70A8 > 0xD7D7) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->x0, &prim->x1, &prim->x3, &prim->x2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x80 && D_800B6F30 <= 6000) {
            tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
            *(u16 *)&prim->u0 = tex[0];
            *(u32 *)&prim->u1 = *(u32 *)(tex + 2);
            *(u16 *)&prim->u2 = tex[4];
            *(u16 *)&prim->u3 = tex[6];
            prim->clut = tex[(f->clut >> 8) + 22];
            SetPolyGT4(prim);
            c = f->v[0]->pad;
            if (c < 0x80) {
                prim->r2 = (D_800982E4[(D_800B6CC8 << 6) & 0xFFF] >> 7) + 0x40;
                prim->g2 = c;
                prim->b2 = c;
            } else {
                prim->r2 = c;
                prim->g2 = c;
                prim->b2 = c;
            }
            c = f->v[1]->pad;
            if (c < 0x80) {
                prim->r3 = (D_800982E4[(D_800B6CC8 << 5) & 0xFFF] >> 7) + 0x40;
                prim->g3 = c;
                prim->b3 = c;
            } else {
                prim->r3 = c;
                prim->g3 = c;
                prim->b3 = c;
            }
            c = f->v[2]->pad;
            if (c < 0x80) {
                prim->r1 = (D_800982E4[(D_800B6CC8 << 4) & 0xFFF] >> 7) + 0x40;
                prim->g1 = c;
                prim->b1 = c;
            } else {
                prim->r1 = c;
                prim->g1 = c;
                prim->b1 = c;
            }
            c = f->v[3]->pad;
            if (c < 0x80) {
                prim->r0 = (D_800982E4[(D_800B6CC8 << 3) & 0xFFF] >> 7) + 0x40;
                prim->g0 = c;
                prim->b0 = c;
            } else {
                prim->r0 = c;
                prim->g0 = c;
                prim->b0 = c;
            }
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
            D_800B7140 = (PackedFT4 *)prim;
        }
    }
}

void func_80029868(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    D_800B6B90 = prim + 1;
    AddPrim(D_800B7018 + 0x300, prim);
}

void func_80029960(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        D_800B6B90 = prim + 1;
        AddPrim(D_800B7018 + 0x300, prim);
    }
}

void func_80029A6C(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    D_800B6B90 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
}

void func_80029B70(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    D_800B6B90 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
}

void func_80029C74(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    D_800B6B90 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
}

extern s16 D_800B73E0;

void func_80029D84(Unk8002B728_Face *f) {
    POLY_FT4 *prim;
    u16 *tex;
    u8 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        prim = (POLY_FT4 *)D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        v = prim->v1 | D_800B73E0;
        prim->v1 = v;
        prim->v0 = v;
        prim->v3 = v + 0x1F;
        prim->v2 = v + 0x1F;
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = D_800B6DA0 >> 2;
        if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        }
    }
}

void func_80029F98(Unk8002B728_Face *f) {
    POLY_FT4 *prim;
    u16 *tex;
    u8 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        prim = (POLY_FT4 *)D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        v = prim->v1 | D_800B73E0;
        prim->v1 = v;
        prim->v0 = v;
        prim->v3 = v + 0x1F;
        prim->v2 = v + 0x1F;
        if (D_800B6DA8 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = (D_800B6DA0 >> 2) + 0x80;
        if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        }
    }
}

void func_8002A1B0(Unk8002B728_Face *f) {
    POLY_FT4 *prim;
    u16 *tex;
    u8 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        prim = (POLY_FT4 *)D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        v = prim->v1 | (0x1F - D_800B73E0);
        prim->v1 = v;
        prim->v0 = v;
        prim->v3 = v + 0x1F;
        prim->v2 = v + 0x1F;
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = D_800B6DA0 >> 2;
        if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        }
    }
}

void func_8002A3CC(Unk8002B728_Face *f) {
    POLY_G4 *prim = D_800B7140;
    POLY_G4 *start = prim;
    u16 *tex;
    s16 c;
    s16 c2;
    s16 w;

    if ((u8 *)prim - D_800B70A8 > 0xD76F) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x100 && D_800B6F30 <= 6000) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        D_800B6B90->uv0 = tex[0];
        *(u32 *)&D_800B6B90->uv1 = *(u32 *)(tex + 18);
        D_800B6B90->uv2 = tex[4];
        D_800B6B90->uv3 = tex[6];
        D_800B6B90->clut = tex[(f->clut >> 8) + 22];
        c = func_800754C8(0x20) + 0xBE;
        c2 = func_800754C8(0x20) + 0x64;
        D_800B72E8.vx = (((POLY_FT4 *)D_800B6B90)->x0 + ((POLY_FT4 *)D_800B6B90)->x3) >> 1;
        D_800B72E8.vy = (((POLY_FT4 *)D_800B6B90)->y0 + ((POLY_FT4 *)D_800B6B90)->y3) >> 1;
        w = D_800B71C0 * 48 / D_800B6F30;
        D_800B72E8.vy += w;
        prim->x0 = D_800B72E8.vx - (w >> 1);
        prim->x1 = D_800B72E8.vx;
        prim->x2 = D_800B72E8.vx - (w << 1);
        prim->x3 = D_800B72E8.vx;
        prim->y0 = D_800B72E8.vy - w;
        prim->y1 = D_800B72E8.vy - w;
        prim->y2 = D_800B72E8.vy + (w << 2);
        prim->y3 = D_800B72E8.vy + (w << 2);
        SetPolyG4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = c;
        prim->g1 = c;
        prim->b1 = c2;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        prim++;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, start);
        prim->x0 = D_800B72E8.vx + (w >> 1);
        prim->x1 = D_800B72E8.vx;
        prim->x2 = D_800B72E8.vx + (w << 1);
        prim->x3 = D_800B72E8.vx;
        prim->y0 = D_800B72E8.vy - w;
        prim->y1 = D_800B72E8.vy - w;
        prim->y2 = D_800B72E8.vy + (w << 2);
        prim->y3 = D_800B72E8.vy + (w << 2);
        SetPolyG4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = c;
        prim->g1 = c;
        prim->b1 = c2;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, prim++);
        SetDrawMode((DR_MODE *)prim, 1, 1, D_8015EB78[0].tpage1, 0);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, prim);
        D_800B7140 = (u8 *)prim + sizeof(DR_MODE);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    }
}

void func_8002A86C(Unk8002B728_Face *f) {
    POLY_G4 *prim = D_800B7140;
    POLY_G4 *start = prim;
    u16 *tex;
    s16 c;
    s16 w;

    if ((u8 *)prim - D_800B70A8 > 0xD76F) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x80 && D_800B6F30 <= 6000) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        D_800B6B90->uv0 = tex[0];
        *(u32 *)&D_800B6B90->uv1 = *(u32 *)(tex + 18);
        D_800B6B90->uv2 = tex[4];
        D_800B6B90->uv3 = tex[6];
        D_800B6B90->clut = tex[(f->clut >> 8) + 22];
        c = func_800754C8(8) + 0x28;
        func_800754C8(8);
        D_800B72E8.vx = (((POLY_FT4 *)D_800B6B90)->x0 + ((POLY_FT4 *)D_800B6B90)->x3) >> 1;
        D_800B72E8.vy = (((POLY_FT4 *)D_800B6B90)->y0 + ((POLY_FT4 *)D_800B6B90)->y3) >> 1;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        w = D_800B71C0 * 48 / D_800B6F30;
        prim->x0 = D_800B72E8.vx - (w >> 1);
        prim->x1 = D_800B72E8.vx;
        prim->x2 = D_800B72E8.vx - (w << 2);
        prim->x3 = D_800B72E8.vx;
        prim->y0 = D_800B72E8.vy;
        prim->y1 = D_800B72E8.vy;
        prim->y2 = D_800B72E8.vy + w * 4;
        prim->y3 = D_800B72E8.vy + w * 4;
        SetPolyG4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = c;
        prim->g1 = c;
        prim->b1 = c;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        prim++;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 8, start);
        prim->x0 = D_800B72E8.vx + (w >> 1);
        prim->x1 = D_800B72E8.vx;
        prim->x2 = D_800B72E8.vx + (w << 2);
        prim->x3 = D_800B72E8.vx;
        prim->y0 = D_800B72E8.vy;
        prim->y1 = D_800B72E8.vy;
        prim->y2 = D_800B72E8.vy + w * 4;
        prim->y3 = D_800B72E8.vy + w * 4;
        SetPolyG4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = c;
        prim->g1 = c;
        prim->b1 = c;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 8, prim++);
        SetDrawMode((DR_MODE *)prim, 1, 1, D_8015EB78[0].tpage1, 0);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 8, prim);
        D_800B7140 = (u8 *)prim + sizeof(DR_MODE);
    }
}

void func_8002ACD0(Unk8002B728_Face *f) {
    POLY_G4 *prim = D_800B7140;
    POLY_G4 *start = prim;
    u16 *tex;
    s16 c;
    s16 c2;
    s16 w;

    if ((u8 *)prim - D_800B70A8 > 0xD76F) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF)) {
        if (D_800B6F30 > 6000) {
            return;
        }
        if (D_800B6F30 < 0x100) {
            return;
        }
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        D_800B6B90->uv0 = tex[0];
        *(u32 *)&D_800B6B90->uv1 = *(u32 *)(tex + 18);
        D_800B6B90->uv2 = tex[4];
        D_800B6B90->uv3 = tex[6];
        D_800B6B90->clut = tex[(f->clut >> 8) + 22];
        if ((s16)func_800754C8(2) == 0) {
            c = func_800754C8(0x40) + 0x14;
            c2 = func_800754C8(0xA) + 0xA;
            D_800B72E8.vx = (((POLY_FT4 *)D_800B6B90)->x0 + ((POLY_FT4 *)D_800B6B90)->x3) >> 1;
            D_800B72E8.vy = (((POLY_FT4 *)D_800B6B90)->y0 + ((POLY_FT4 *)D_800B6B90)->y3) >> 1;
            w = D_800B71C0 * 48 / D_800B6F30;
            D_800B72E8.vy += w;
            prim->x0 = D_800B72E8.vx - (w >> 1);
            prim->x1 = D_800B72E8.vx;
            prim->x2 = D_800B72E8.vx - (w << 1);
            prim->x3 = D_800B72E8.vx;
            prim->y0 = D_800B72E8.vy - w;
            prim->y1 = D_800B72E8.vy - w;
            prim->y2 = D_800B72E8.vy + (w << 2);
            prim->y3 = D_800B72E8.vy + (w << 2);
            SetPolyG4(prim);
            SetSemiTrans(prim, 1);
            prim->r0 = 0;
            prim->g0 = 0;
            prim->b0 = 0;
            prim->r1 = c;
            prim->g1 = c;
            prim->b1 = c2;
            prim->r2 = 0;
            prim->g2 = 0;
            prim->b2 = 0;
            prim->r3 = 0;
            prim->g3 = 0;
            prim->b3 = 0;
            prim++;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, start);
            prim->x0 = D_800B72E8.vx + (w >> 1);
            prim->x1 = D_800B72E8.vx;
            prim->x2 = D_800B72E8.vx + (w << 1);
            prim->x3 = D_800B72E8.vx;
            prim->y0 = D_800B72E8.vy - w;
            prim->y1 = D_800B72E8.vy - w;
            prim->y2 = D_800B72E8.vy + (w << 2);
            prim->y3 = D_800B72E8.vy + (w << 2);
            SetPolyG4(prim);
            SetSemiTrans(prim, 1);
            prim->r0 = 0;
            prim->g0 = 0;
            prim->b0 = 0;
            prim->r1 = c;
            prim->g1 = c;
            prim->b1 = c2;
            prim->r2 = 0;
            prim->g2 = 0;
            prim->b2 = 0;
            prim->r3 = 0;
            prim->g3 = 0;
            prim->b3 = 0;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, prim++);
            SetDrawMode((DR_MODE *)prim, 1, 1, D_8015EB78[0].tpage1, 0);
            AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, prim);
            D_800B7140 = (u8 *)prim + sizeof(DR_MODE);
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    }
}

void func_8002B188(Unk8002B728_Face *f) {
    POLY_G4 *prim = D_800B7140;
    POLY_G4 *start = prim;
    u16 *tex;
    s16 c;
    s16 w;

    if ((u8 *)prim - D_800B70A8 > 0xD76F) {
        return;
    }
    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x100 && D_800B6F30 <= 6000) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        D_800B6B90->uv0 = tex[0];
        *(u32 *)&D_800B6B90->uv1 = *(u32 *)(tex + 18);
        D_800B6B90->uv2 = tex[4];
        D_800B6B90->uv3 = tex[6];
        D_800B6B90->clut = tex[(f->clut >> 8) + 22];
        c = func_800754C8(0x20) + 0x78;
        w = D_800B71C0 * 48 / D_800B6F30;
        D_800B72E8.vx = (((POLY_FT4 *)D_800B6B90)->x0 + ((POLY_FT4 *)D_800B6B90)->x3) >> 1;
        D_800B72E8.vy = (((POLY_FT4 *)D_800B6B90)->y0 + ((POLY_FT4 *)D_800B6B90)->y3) >> 1;
        prim->x0 = D_800B72E8.vx - (w >> 1);
        prim->x1 = D_800B72E8.vx;
        prim->x2 = D_800B72E8.vx - (w << 1);
        prim->x3 = D_800B72E8.vx;
        prim->y0 = D_800B72E8.vy;
        prim->y1 = D_800B72E8.vy;
        prim->y2 = D_800B72E8.vy - w * 8;
        prim->y3 = D_800B72E8.vy - w * 9;
        if (prim->y2 < -0x100) {
            prim->y2 = -0x100;
        }
        if (prim->y3 < -0x100) {
            prim->y3 = -0x100;
        }
        SetPolyG4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = c;
        prim->g1 = c;
        prim->b1 = c;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        prim++;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, start);
        prim->x0 = D_800B72E8.vx + (w >> 1);
        prim->x1 = D_800B72E8.vx;
        prim->x2 = D_800B72E8.vx + (w << 1);
        prim->x3 = D_800B72E8.vx;
        prim->y0 = D_800B72E8.vy;
        prim->y1 = D_800B72E8.vy;
        prim->y2 = D_800B72E8.vy - w * 8;
        prim->y3 = D_800B72E8.vy - w * 9;
        if (prim->y2 < -0x100) {
            prim->y2 = -0x100;
        }
        if (prim->y3 < -0x100) {
            prim->y3 = -0x100;
        }
        SetPolyG4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = c;
        prim->g1 = c;
        prim->b1 = c;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, prim++);
        SetDrawMode((DR_MODE *)prim, 1, 1, D_8015EB78[0].tpage1, 0);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, prim);
        D_800B7140 = (u8 *)prim + sizeof(DR_MODE);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    }
}

void func_8002B61C(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B7018 + ((D_800B6F30 + 64) >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002B728(Unk8002B728_Face *f) {
    PackedFT4 *prim = D_800B7140;
    PackedFT4 *q = D_800B6B90;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &q->xy0, &q->xy1, &q->xy3, &q->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        D_800B7140 = prim;
    }
}

void func_8002B86C(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002B974(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        D_800B7140 = prim;
    }
}

void func_8002BA84(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002BB98(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        D_800B7140 = prim;
    }
}

void func_8002BCB4(void) {
}

extern s16 D_800B6E20;

void func_8002BCBC(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF)) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex + D_800B6E20);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_8002BDF4(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex + D_800BD974[f->tex & 7]);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_8002BF28(Unk8002B728_Face *f) {
    POLY_FT4 *prim = D_800B7140;
    POLY_FT4 *q;
    u16 *tex;
    u16 cx;
    u16 cy;
    s32 size;
    s16 i;
    s32 phase;
    s32 a;
    s32 r;
    s32 t;
    s16 ang;
    s32 s;
    s32 c;
    s16 y;
    s32 b;

    if ((u8 *)prim - D_800B70A8 > 0xD7D7) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)(f->tex + (s32)D_8015EB78);
        q = (POLY_FT4 *)D_800B6B90;
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 18);
        *(u16 *)&q->u2 = tex[4];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        *(u16 *)&q->u3 = tex[6];
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        q->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        size = (s16)(0x4000 / D_800B6F30);
        phase = D_800B6CC8 * 40;
        i = 2;
        do {
            a = phase & 0xFFF;
            t = size * a;
            r = t >> 12;
            ang = D_800982E4[a] / 16 + (u16)(s32)f->v[0];
            t = D_800982E4[ang & 0xFFF];
            s = (t * r) >> 12;
            c = (D_800982E4[(ang + 0x400) & 0xFFF] * r) >> 12;
            y = cy - (r >> 1);
            prim->x1 = cx + s;
            prim->x2 = cx - s;
            prim->y3 = y - s;
            prim->y0 = y + s;
            prim->y1 = y + c;
            prim->y2 = y - c;
            prim->x3 = cx + c;
            prim->x0 = cx - c;
            tex = (u16 *)&D_8015EB78[9];
            *(u32 *)&prim->u0 = *(u32 *)tex;
            *(u32 *)&prim->u1 = ((TexWords *)D_8015EB78)[9].uv1c;
            *(u16 *)&prim->u2 = ((TexWords *)D_8015EB78)[9].uv2;
            *(u16 *)&prim->u3 = ((TexWords *)D_8015EB78)[9].uv3;
            b = ((0x1000 - a) * 255) >> 12;
            SetPolyFT4(prim);
            SetSemiTrans(prim, 1);
            SetShadeTex(prim, 0);
            prim->r0 = b;
            prim->g0 = b;
            prim->b0 = b;
            D_800B6F30 -= 0x40;
            if (D_800B6F30 > 8) {
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
                D_800B7140 = prim;
            }
            phase += 0x555;
        } while (i--);
    }
}

void func_8002C2E8(Unk8002B728_Face *f) {
    POLY_FT4 *prim = D_800B7140;
    POLY_FT4 *q;
    u16 *tex;
    u16 cx;
    u16 cy;
    s32 size;
    s16 i;
    s32 phase;
    s32 a;
    s32 r;
    s32 t;
    s16 ang;
    s32 s;
    s32 c;
    s16 y;
    s32 b;

    if ((u8 *)prim - D_800B70A8 > 0xD7D7) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)(f->tex + (s32)D_8015EB78);
        q = (POLY_FT4 *)D_800B6B90;
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 18);
        *(u16 *)&q->u2 = tex[4];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        *(u16 *)&q->u3 = tex[6];
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        q->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        size = (s16)(0x8000 / D_800B6F30);
        phase = D_800B6CC8 * 30;
        i = 2;
        do {
            a = phase & 0xFFF;
            t = size * a;
            r = t >> 12;
            ang = D_800982E4[a] / 16 + (u16)(s32)f->v[0];
            t = D_800982E4[ang & 0xFFF];
            s = (t * r) >> 12;
            c = (D_800982E4[(ang + 0x400) & 0xFFF] * r) >> 12;
            y = cy - (r >> 1);
            prim->x1 = cx + s;
            prim->x2 = cx - s;
            prim->y3 = y - s;
            prim->y0 = y + s;
            prim->y1 = y + c;
            prim->y2 = y - c;
            prim->x3 = cx + c;
            prim->x0 = cx - c;
            tex = (u16 *)&D_8015EB78[9];
            *(u32 *)&prim->u0 = *(u32 *)tex;
            *(u32 *)&prim->u1 = ((TexWords *)D_8015EB78)[9].uv1c;
            *(u16 *)&prim->u2 = ((TexWords *)D_8015EB78)[9].uv2;
            *(u16 *)&prim->u3 = ((TexWords *)D_8015EB78)[9].uv3;
            b = ((0x1000 - a) * 255) >> 12;
            SetPolyFT4(prim);
            SetSemiTrans(prim, 1);
            SetShadeTex(prim, 0);
            prim->r0 = b;
            prim->g0 = b;
            prim->b0 = b;
            D_800B6F30 -= 0x40;
            if (D_800B6F30 > 8) {
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
                D_800B7140 = prim;
            }
            phase += 0x555;
        } while (i--);
    }
}

Unk8002B728_Face *func_8002C6A8(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
            prim = D_800B6B90;
            tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[6];
            prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
            D_800B6B90 = prim + 1;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk8002B728_Face *func_8002C810(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        D_800B6B90 = prim + 1;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        f++;
    }
    return f;
}

void func_8002C964(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        D_800B6B90 = prim + 1;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_8002CA94(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[6];
        prim->tpage = tex[3];
        prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        D_800B6B90 = prim + 1;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_8002CBCC(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    D_800B6B90 = prim + 1;
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
}

void func_8002CCE8(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    D_800B6B90 = prim + 1;
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
}

void func_8002CE08(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    D_800B6B90 = prim + 1;
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
}

void func_8002CF34(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
        D_800B7140 = prim;
    }
}

void func_8002D08C(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    prim++;
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
    D_800B7140 = prim;
}

void func_8002D1D0(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    prim++;
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), start);
    D_800B7140 = prim;
}

s16 func_8003BE74(PackedFT4 *p);

void func_8002D318(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    func_8002EDC4((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}

void func_8002D5AC(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_8002D920(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) <= 0) {
        return;
    }
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_8002DCA0(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    func_8002EDC4((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}

void func_8002DF34(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}


void func_8002E2A8(Unk8002B728_Face *f) {
    PackedGT4 *prim = D_800B7140;
    PackedGT4 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7CB) {
        return;
    }
    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    prim->uv2 = tex[4];
    prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    prim->r0 = 0;
    prim->g0 = 0;
    prim->b0 = 0;
    prim->r1 = 0;
    prim->g1 = 0;
    prim->b1 = 0;
    prim->r2 = 0x80;
    prim->g2 = 0x80;
    prim->b2 = 0x80;
    prim->r3 = 0x80;
    prim->g3 = 0x80;
    prim->b3 = 0x80;
    SetPolyGT4(prim);
    prim++;
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
    D_800B7140 = prim;
}

void func_8002E434(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
        if (D_800B6F30 < 0) {
            D_800B6F30 = 0;
        }
    } else {
        if (prim->y0 > 0x154) {
            prim->y0 = 0x154;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x154) {
            prim->y1 = 0x154;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x154) {
            prim->y2 = 0x154;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0xc8) {
            prim->x0 = -0xc8;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0xc8) {
            prim->x1 = -0xc8;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0xc8) {
            prim->x2 = -0xc8;
        }
    }
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002E75C(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B6F30, &D_800B7198) <= 0) {
        return;
    }
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
        if (D_800B6F30 < 0) {
            D_800B6F30 = 0;
        }
    } else {
        if (prim->y0 > 0x154) {
            prim->y0 = 0x154;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x154) {
            prim->y1 = 0x154;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x154) {
            prim->y2 = 0x154;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0xc8) {
            prim->x0 = -0xc8;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0xc8) {
            prim->x1 = -0xc8;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0xc8) {
            prim->x2 = -0xc8;
        }
    }
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002EA90(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
        if (D_800B6F30 < 0) {
            D_800B6F30 = 0;
        }
    } else {
        if (prim->y0 > 0x154) {
            prim->y0 = 0x154;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x154) {
            prim->y1 = 0x154;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x154) {
            prim->y2 = 0x154;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0xc8) {
            prim->x0 = -0xc8;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0xc8) {
            prim->x1 = -0xc8;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0xc8) {
            prim->x2 = -0xc8;
        }
    }
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    D_800B6F30 += 0x40;
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002EDC4(POLY_FT4 *p, POLY_FT4 *q) {
    *(u32 *)&q->u0 = *(u32 *)&p->u0;
    *(u32 *)&q->u1 = *(u32 *)&p->u1;
    *(u16 *)&q->u3 = *(u16 *)&p->u3;
    *(u32 *)&q->x0 = *(u32 *)&p->x0;
    *(u32 *)&q->x3 = *(u32 *)&p->x3;
    *(u32 *)&q->x1 = *(u32 *)&p->x2;
    q->x2 = p->x2 = (p->x0 + p->x1 + p->x2 + p->x3) >> 2;
    q->y2 = p->y2 = (p->y0 + p->y1 + p->y2 + p->y3) >> 2;
    *(u16 *)&q->u1 = *(u16 *)&p->u2;
    q->u2 = p->u2 = (p->u0 + p->u1 + p->u2 + p->u3) >> 2;
    q->v2 = p->v2 = (p->v0 + p->v1 + p->v2 + p->v3) >> 2;
}

void func_8002EEBC(POLY_FT4 *p, POLY_FT4 *q) {
    *(u32 *)&q->u2 = *(u32 *)&p->u2;
    *(u32 *)&q->u3 = *(u32 *)&p->u3;
    q->clut = p->clut;
    q->tpage = p->tpage;
    *(u32 *)&q->x2 = *(u32 *)&p->x2;
    *(u32 *)&q->x3 = *(u32 *)&p->x3;
    q->x0 = p->x2 = (p->x0 + p->x2 + 1) >> 1;
    q->y0 = p->y2 = (p->y0 + p->y2 + 1) >> 1;
    q->x1 = p->x3 = (p->x1 + p->x3 + 1) >> 1;
    q->y1 = p->y3 = (p->y1 + p->y3 + 1) >> 1;
    q->u0 = p->u2 = (p->u0 + p->u2) >> 1;
    q->v0 = p->v2 = (p->v0 + p->v2) >> 1;
    q->u1 = p->u3 = (p->u1 + p->u3) >> 1;
    q->v1 = p->v3 = (p->v1 + p->v3) >> 1;
}

void func_8002EFF8(POLY_FT4 *p, POLY_FT4 *q) {
    *(u32 *)&q->u1 = *(u32 *)&p->u1;
    *(u32 *)&q->u3 = *(u32 *)&p->u3;
    q->clut = p->clut;
    q->tpage = p->tpage;
    *(u32 *)&q->x1 = *(u32 *)&p->x1;
    *(u32 *)&q->x3 = *(u32 *)&p->x3;
    q->x0 = p->x1 = (p->x0 + p->x1 + 1) >> 1;
    q->y0 = p->y1 = (p->y0 + p->y1 + 1) >> 1;
    q->x2 = p->x3 = (p->x3 + p->x2 + 1) >> 1;
    q->y2 = p->y3 = (p->y3 + p->y2 + 1) >> 1;
    q->u0 = p->u1 = (p->u0 + p->u1 + 1) >> 1;
    q->v0 = p->v1 = (p->v0 + p->v1 + 1) >> 1;
    q->u2 = p->u3 = (p->u3 + p->u2 + 1) >> 1;
    q->v2 = p->v3 = (p->v3 + p->v2 + 1) >> 1;
}

void func_8002F144(s16 *out, VECTOR *v) {
    s32 x, y;

    if (v->vz < 16) {
        x = D_800B70E8 / 2 + v->vx * 16;
        y = D_800B71C8 / 2 + v->vy * 16;
        if (x > 800) {
            x = 800;
        }
        if (x < -300) {
            x = -300;
        }
        if (y > 511) {
            y = 511;
        }
        if (y < -250) {
            y = -250;
        }
        out[0] = x;
        out[1] = y;
    }
}

void func_8002F1E4(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
    } else {
        if (prim->y0 > 0x1ff) {
            prim->y0 = 0x1ff;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x1ff) {
            prim->y1 = 0x1ff;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x1ff) {
            prim->y2 = 0x1ff;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0x12c) {
            prim->x0 = -0x12c;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0x12c) {
            prim->x1 = -0x12c;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0x12c) {
            prim->x2 = -0x12c;
        }
    }
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002F510(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B6F30, &D_800B7198) <= 0) {
        return;
    }
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
    } else {
        if (prim->y0 > 0x1ff) {
            prim->y0 = 0x1ff;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x1ff) {
            prim->y1 = 0x1ff;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x1ff) {
            prim->y2 = 0x1ff;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0x12c) {
            prim->x0 = -0x12c;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0x12c) {
            prim->x1 = -0x12c;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0x12c) {
            prim->x2 = -0x12c;
        }
    }
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002F834(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
    } else {
        if (prim->y0 > 0x1ff) {
            prim->y0 = 0x1ff;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x1ff) {
            prim->y1 = 0x1ff;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x1ff) {
            prim->y2 = 0x1ff;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0x12c) {
            prim->x0 = -0x12c;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0x12c) {
            prim->x1 = -0x12c;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0x12c) {
            prim->x2 = -0x12c;
        }
    }
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002FB58(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    func_8002EDC4((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}

void func_8002FDCC(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

s32 func_80086B40(s32 xy0, s32 xy1, s32 xy2);

void func_80030120(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = v0.vz >> 2;
    }
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    if (func_80086B40(D_800B6B90->xy0, D_800B6B90->xy1, D_800B6B90->xy3) < 0) {
        return;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_800304A4(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = v0.vz >> 2;
    }
    if (func_80086B40(D_800B6B90->xy0, D_800B6B90->xy1, D_800B6B90->xy3) < 0) {
        return;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_80030834(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[3], &v0, &D_800B7198);
        RotTrans(f->v[2], &v1, &D_800B7198);
        RotTrans(f->v[1], &v2, &D_800B7198);
        RotTrans(f->v[0], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 22];
    func_8002EDC4((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}

void func_80030AB4(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[3], &v0, &D_800B7198);
        RotTrans(f->v[2], &v1, &D_800B7198);
        RotTrans(f->v[1], &v2, &D_800B7198);
        RotTrans(f->v[0], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_80030E08(Unk80020030_Prim *f) {
    PackedFT4 *prim = D_800B7140;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x40 && (u8 *)D_800B7140 - D_800B70A8 <= 0xD7D7) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        if (D_800B6DA8 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = D_800B6DA0 >> 2;
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        D_800B7140 = prim;
    }
}

void func_8003101C(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        if (D_800B6F30 > 0x40) {
            D_800B6B90 = prim + 1;
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim);
        }
    }
}

void func_80031138(Unk8002B728_Face *f) {
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&D_800B6B90->uv0 = *(u32 *)tex;
        *(u32 *)&D_800B6B90->uv1 = *(u32 *)(tex + 18);
        D_800B6B90->uv2 = tex[4];
        D_800B6B90->uv3 = tex[6];
        SetPolyFT4(D_800B6B90);
        SetShadeTex(D_800B6B90, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), D_800B6B90++);
        }
    }
}

void func_80031290(Unk8002B728_Face *f) {
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        D_800B6B90->uv1 = tex[0];
        D_800B6B90->uv0 = tex[2];
        D_800B6B90->uv3 = tex[4];
        D_800B6B90->uv2 = tex[6];
        D_800B6B90->tpage = tex[3];
        D_800B6B90->clut = tex[1];
        SetPolyFT4(D_800B6B90);
        SetShadeTex(D_800B6B90, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), D_800B6B90++);
        }
    }
}

void func_80031400(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        if (D_800B6F30 > 0x40) {
            D_800B6B90 = prim + 1;
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim);
        }
    }
}

void func_8003151C(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        D_800B6F30 = (D_800B6DA0 + D_800B6DA8 + D_800B6DB0) / 12;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim++);
        }
        D_800B7140 = prim;
    }
}

void func_800316B0(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        D_800B6F30 = (D_800B6DA0 + D_800B6DA8 + D_800B6DB0) / 12;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim++);
        }
        D_800B7140 = prim;
    }
}

void func_80031858(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        D_800B6F30 = (D_800B6DA0 + D_800B6DA8 + D_800B6DB0) / 12;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim++);
        }
        D_800B7140 = prim;
    }
}

void func_800319EC(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        D_800B6F30 = (D_800B6DA0 + D_800B6DA8 + D_800B6DB0) / 12;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim++);
        }
        D_800B7140 = prim;
    }
}

void func_80031B94(void) {
}

void func_80031B9C(void) {
    if (D_800B7370->unk178E != 0) {
        D_800B7260 = 0;
    } else {
        D_800B7260 = D_800B7370->maps[D_800B7370->unk1780][0xE];
    }
}

typedef struct {
    SVECTOR *verts;
    s16 count;
} Unk80031C00_Model;

void func_80031C00(Unk80031C00 *o) {
    s16 top = -0x4000;
    s16 bottom = 0x4000;
    SVECTOR *box = &o->box;
    Unk80031C00_Model *m;
    SVECTOR *v;
    s32 n;

    if (o->unk3C == -1) {
        box->vx = 0;
        box->vy = 0;
        box->vz = 0;
        return;
    }
    m = (Unk80031C00_Model *)D_801F9A5C[o->unk3C];
    box->vx = 0;
    box->vy = 0;
    box->vz = 0;
    if (m == NULL) {
        return;
    }
    v = m->verts;
    n = m->count;
    while (--n != -1) {
        if (func_80025B40(v->vx) > box->vx) {
            box->vx = v->vx;
        }
        if (top < v->vy) {
            top = v->vy;
        }
        if (v->vy < bottom) {
            bottom = v->vy;
        }
        if (func_80025B40(v->vz) > box->vz) {
            box->vz = v->vz;
        }
        v++;
    }
    box->vy = bottom;
    box->pad = top;
    box->vx = ((box->vx * 6560) >> 12) + 50;
    box->vz += 50;
    o->unk1A = top - bottom + 100;
    o->unk16 = -top - 50;
}

typedef struct {
    Unk8002A35C *v[4];
    u16 tex;
    u16 flags;
} Unk80031DA8_Face;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 dist;
} Unk80031DA8_Vert;

void func_80031DA8(Unk80031DA8_Face *f) {
    SVECTOR c;

    f = (Unk80031DA8_Face *)((u8 *)f + 8);
    do {
        ((Unk80031DA8_Vert *)f->v[0])->dist = func_80025254(f->v[0], &D_800B67D0);
        ((Unk80031DA8_Vert *)f->v[1])->dist = func_80025254(f->v[1], &D_800B67D0);
        ((Unk80031DA8_Vert *)f->v[2])->dist = func_80025254(f->v[2], &D_800B67D0);
        if (f->v[3] != (Unk8002A35C *)-1) {
            ((Unk80031DA8_Vert *)f->v[3])->dist = func_80025254(f->v[3], &D_800B67D0);
            c.vx = (f->v[0]->x + f->v[1]->x + f->v[2]->x + f->v[3]->x) >> 2;
            c.vz = (f->v[0]->z + f->v[1]->z + f->v[2]->z + f->v[3]->z) >> 2;
        } else {
            c.vx = (f->v[0]->x + f->v[1]->x + f->v[2]->x) / 3;
            c.vz = (f->v[0]->z + f->v[1]->z + f->v[2]->z) / 3;
        }
    } while (!(f++->flags & 0x80));
}

void func_80031F90(void) {
    u8 unused[16];
}

void func_80031F9C(void) {
    D_800B71F0 = D_800BDB04;
}

void func_80031FB4(void) {
}

typedef struct {
    s32 v[4];
    u16 tex;
    u16 flags;
} ModelSrcFace;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    s32 unk14;
    s32 unk18;
} ModelFace;

typedef struct {
    SVECTOR *verts;
    s16 nvert;
    s16 nface;
    ModelFace faces[1];
} Model;

extern s32 D_80093E08[];

s32 *func_80031FBC(s32 *src, ModelFace *f, s32 tex) {
    Model *dst;
    ModelSrcFace *sf;
    s32 n;
    s32 nv;
    s32 i;
    SVECTOR *verts;
    SVECTOR *sv;
    s16 minx, minz, maxx, maxz;

    dst = (Model *)f;
    f = dst->faces;
    n = src[3];
    nv = src[4];
    src += 5;
    sf = (ModelSrcFace *)src;
    verts = (SVECTOR *)(&f[n] + 1);
    dst->verts = verts;
    dst->nvert = nv;
    dst->nface = n;
    while (n-- != 0) {
        f->v[0] = &verts[sf->v[0]];
        f->v[1] = &verts[sf->v[1]];
        f->v[2] = &verts[sf->v[2]];
        if (sf->v[3] != -1) {
            f->v[3] = &verts[sf->v[3]];
        } else {
            f->v[3] = (SVECTOR *)sf->v[3];
        }
        f->flags = sf->flags;
        f->tex = tex + (sf->tex & 0x3F);
        f->tex *= 60;
        f->unk14 = D_80093E08[sf->flags & 0x1F];
        f++;
        sf++;
    }
    f->unk14 = 0;
    f->unk18 = 0;
    sv = (SVECTOR *)sf;
    minx = 0;
    minz = 0;
    maxx = 0;
    maxz = 0;
    i = nv;
    while (i-- != 0) {
        *verts = *sv;
        if (sv->vx < minx) {
            minx = sv->vx;
        }
        if (sv->vz < minz) {
            minz = sv->vz;
        }
        if (maxx < sv->vx) {
            maxx = sv->vx;
        }
        if (maxz < sv->vz) {
            maxz = sv->vz;
        }
        verts++;
        sv++;
    }
    return (s32 *)func_80024F60((s32)verts);
}

// NON_MATCHING: register choice, 14 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800321A8);
#else
s32 *func_800321A8(s32 *src, ModelFace *f, s32 tex) {
    Model *dst;
    ModelSrcFace *sf;
    s32 n;
    s32 nv;
    s32 i;
    SVECTOR *base;
    SVECTOR *verts;
    SVECTOR *sv;
    s16 minx, minz, maxx, maxz;

    dst = (Model *)f;
    f = dst->faces;
    n = src[3];
    nv = src[4];
    base = D_800B7398;
    src += 5;
    sf = (ModelSrcFace *)src;
    dst->verts = verts = (SVECTOR *)(&f[n] + 1);
    dst->nvert = nv;
    dst->nface = n;
    while (n-- != 0) {
        f->v[0] = &base[sf->v[0]];
        f->v[1] = &base[sf->v[1]];
        f->v[2] = &base[sf->v[2]];
        if (sf->v[3] != -1) {
            f->v[3] = &base[sf->v[3]];
        } else {
            f->v[3] = (SVECTOR *)sf->v[3];
        }
        f->flags = sf->flags;
        f->tex = tex + (sf->tex & 0x3F);
        f->tex *= 60;
        f->unk14 = D_80093E08[sf->flags & 0x1F];
        f++;
        sf++;
    }
    f->unk14 = 0;
    f->unk18 = 0;
    sv = (SVECTOR *)sf;
    minx = 0;
    minz = 0;
    maxx = 0;
    maxz = 0;
    i = nv;
    while (i-- != 0) {
        *verts = *sv;
        if (sv->vx < minx) {
            minx = sv->vx;
        }
        if (sv->vz < minz) {
            minz = sv->vz;
        }
        if (maxx < sv->vx) {
            maxx = sv->vx;
        }
        if (maxz < sv->vz) {
            maxz = sv->vz;
        }
        verts++;
        sv++;
    }
    return (s32 *)func_80024F60((s32)verts);
}
#endif

SVECTOR *func_8003239C(s32 *src, s32 *dst) {
    Model *m;
    ModelSrcFace *f;
    ModelSrcFace *sf;
    SVECTOR *verts;
    SVECTOR *sv;
    SVECTOR *a;
    SVECTOR *b;
    s32 n;
    s32 nv;
    s32 i;
    s32 k;
    s32 dx, dy, dz;

    n = src[3];
    nv = src[4];
    m = (Model *)dst;
    dst += 2;
    src += 5;
    verts = (SVECTOR *)((ModelSrcFace *)dst + n);
    sv = (SVECTOR *)((ModelSrcFace *)src + n);
    i = nv;
    while (i-- != 0) {
        *verts++ = *sv++;
    }
    f = (ModelSrcFace *)dst;
    sf = (ModelSrcFace *)src;
    verts = (SVECTOR *)(f + n);
    m->verts = verts;
    m->nvert = nv;
    m->nface = n;
    while (n-- != 0) {
        *f = *sf;
        k = f->v[0];
        a = &verts[k];
        k = f->v[2];
        b = &verts[k];
        dx = b->vx - a->vx;
        dy = b->vy - a->vy;
        dz = b->vz - a->vz;
        b->vx = SquareRoot0(dx * dx + dy * dy + dz * dz);
        k = f->v[0];
        f->v[0] = k * 8 + (s32)D_800B7398;
        k = f->v[1];
        f->v[1] = k * 8 + (s32)D_800B7398;
        k = f->v[2];
        f->v[2] = k * 8 + (s32)D_800B7398;
        f++;
        sf++;
    }
    return verts + nv;
}

void func_80032584(s16 n, s32 *a) {
    s32 t;

    while (n-- != 0) {
        if (a[3] != -1) {
            t = a[0];
            a[0] = a[1];
            a[1] = a[2];
            a[2] = a[3];
            a[3] = t;
        } else {
            t = a[0];
            a[0] = a[1];
            a[1] = a[2];
            a[2] = t;
        }
    }
}

void func_800325FC(SVECTOR **v) {
    s16 mid = (v[0]->vy + v[1]->vy + v[2]->vy + v[3]->vy) >> 2;

    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    func_80032584(1, (s32 *)v);
    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    func_80032584(1, (s32 *)v);
    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    func_80032584(1, (s32 *)v);
}

// NON_MATCHING: order of two stores
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800326FC);
#else
typedef struct {
    SVECTOR *v[4];
    u16 shade;
    u16 flags;
} MapFace;

typedef struct {
    MapFace *faces;
    u8 unk4;
    u8 pad5[7];
} MapFaceCell;

typedef struct {
    s16 unk0;
    u16 x;
    u16 z;
    u16 w;
    u16 h;
    u16 width;
    u16 depth;
    u8 padE[2];
    s32 nfaces;
    s32 nverts;
    MapFaceCell *cells;
    MapFace *faces;
    u8 pad20[4];
    SVECTOR *verts;
} FaceGrid;

typedef struct {
    u8 pad0[4];
    u16 w;
    u8 pad6[2];
    u16 h;
    u8 padA[2];
    s32 nfaces;
    s32 nverts;
    MapFace faces[1];
} MapHdr;

extern FaceGrid D_800BD62C;
extern s16 D_800B6EE0;
extern s16 D_800B6EE8;
extern s16 D_800B6EF0;

void func_800326FC(MapHdr *hdr) {
    MapFace *f;
    MapFaceCell *c;
    SVECTOR *v;
    MapFaceCell *vc;
    s32 i;
    s32 j;
    s16 k;
    s32 minX;
    s32 maxX;
    s32 minZ;
    s32 maxZ;
    s16 minY;
    u16 t;
    s32 nv;
    u16 w;
    u16 h;

    w = hdr->w;
    D_800BD62C.w = w;
    h = hdr->h;
    D_800BD62C.h = h;
    D_800BD62C.nfaces = hdr->nfaces;
    nv = hdr->nverts;
    D_800BD62C.unk0 = 1;
    D_800BD62C.faces = hdr->faces;
    f = D_800BD62C.faces;
    D_800BD62C.cells = (MapFaceCell *)&f[D_800BD62C.nfaces];
    vc = &D_800BD62C.cells[D_800BD62C.w * D_800BD62C.h];
    D_800BD62C.z = D_800BD62C.h >> 1;
    D_800BD62C.width = w << 9;
    D_800BD62C.depth = h << 9;
    D_800BD62C.x = D_800BD62C.w >> 1;
    D_800BD62C.nverts = nv;
    D_800BD62C.verts = (SVECTOR *)vc;
    c = D_800BD62C.cells;
    minX = 0x7FFF;
    maxX = -0x7FFF;
    minZ = 0x7FFF;
    maxZ = -0x7FFF;
    minY = 0x4000;
    i = D_800BD62C.nverts;
    v = D_800BD62C.verts;
    while (i--) {
        if (v->vy < minY) {
            minY = v->vy;
        }
        if (v->vx < minX) {
            minX = v->vx;
        }
        if (v->vx > maxX) {
            maxX = v->vx;
        }
        if (v->vz < minZ) {
            minZ = v->vz;
        }
        if (v->vz > maxZ) {
            maxZ = v->vz;
        }
        v++;
    }
    D_800B6EE0 = (minX + maxX) / 2;
    D_800B6EF0 = (minZ + maxZ) / 2;
    D_800B6EE8 = 0;
    minX = 0;
    minZ = 0;
    i = D_800BD62C.nverts;
    v = D_800BD62C.verts;
    while (i--) {
        v->vx -= minX;
        v->vz -= minZ;
        v->pad = v->vy -= minY;
        v++;
    }
    i = D_800BD62C.w * D_800BD62C.h;
    v = D_800BD62C.verts;
    while (i--) {
        c->unk4 = 0;
        if ((s32)c->faces == -1) {
            c->faces = NULL;
        } else {
            c->faces = &f[(s32)c->faces];
        }
        c++;
    }
    for (i = 0; i < D_800BD62C.nfaces; i++, f++) {
        j = (s32)f->v[0];
        f->v[0] = &v[j];
        j = (s32)f->v[1];
        f->v[1] = &v[j];
        j = (s32)f->v[2];
        f->v[2] = &v[j];
        if ((s32)f->v[3] == -1) {
            f->v[3] = f->v[2];
        } else {
            f->v[3] = &v[(s32)f->v[3]];
        }
        if (f->shade == 0) {
            if (D_800B7430 >= 3) {
                func_800754C8(0x20);
            }
            f->shade = 0x40;
        }
        f->shade *= 60;
        t = f->flags;
        k = t >> 8;
        if (k == 0) {
            k = 8;
        }
        k /= 2;
        if (k > 7) {
            k = 7;
        }
        f->flags = ((7 - k) << 8) | (t & 0xFF);
        if ((f->flags & 0x7F) == 30) {
            func_800325FC(f->v);
            f->v[0]->vx = (f->v[0]->vx + f->v[1]->vx) >> 1;
            f->v[0]->vy = (f->v[0]->vy + f->v[1]->vy) >> 1;
            f->v[0]->vz = (f->v[0]->vz + f->v[1]->vz) >> 1;
            f->v[3]->vx = (f->v[2]->vx + f->v[3]->vx) >> 1;
            f->v[3]->vy = (f->v[2]->vy + f->v[3]->vy) >> 1;
            f->v[3]->vz = (f->v[2]->vz + f->v[3]->vz) >> 1;
        }
    }
}
#endif

void func_80032BAC(SVECTOR **v, SVECTOR *out) {
    s16 ox;
    s16 oz;

    ox = D_800BD632 << 8;
    oz = D_800BD634 << 8;
    if (v[3] == (SVECTOR *)-1) {
        out->vx = (v[0]->vx + v[1]->vx + v[2]->vx) / 3;
        out->vz = (v[0]->vz + v[1]->vz + v[2]->vz) / 3;
    } else {
        out->vx = (v[0]->vx + v[1]->vx + v[2]->vx + v[3]->vx) >> 2;
        out->vz = (v[0]->vz + v[1]->vz + v[2]->vz + v[3]->vx) >> 2;
    }
    out->vx = (out->vx + ox + 0x100) >> 9;
    out->vz = (out->vz + oz + 0x100) >> 9;
}

s32 func_80032D24(s32 key, Unk800BD644 *skip) {
    Unk800BD644 *p = D_800BD644;
    s16 n = D_800BD632 * D_800BD634;

    while (n--) {
        if (skip != p && key == p->unk0) {
            return -1;
        }
        p++;
    }
    return 0;
}

void func_80032D94(void) {
    u8 unused[32];
}

typedef struct {
    u8 pad0[6];
    s16 unk6;
} Unk80032DA0_Sub;

typedef struct {
    u8 pad0[4];
    Unk80032DA0_Sub *unk4;
    u8 pad8[4];
    Unk80032DA0_Sub *unkC;
} Unk80032DA0;

void func_80032DA0(Unk80032DA0 *obj) {
    if (obj->unk4->unk6 != 0x80 || obj->unkC->unk6 != 0x80) {
        func_80032584(1, (s32 *)obj);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk80032DF4;

void func_80032DF4(s32 a) {
    Unk80032DF4 *p = (Unk80032DF4 *)a;

    if (a != -1 && p->unk6 == p->unk2) {
        s16 r = func_800754C8(0x20);
        s16 v = p->unk2 - 0x10;

        r += v;
        p->unk2 = r;
    }
}

void func_80032DF4(s32);

void func_80032E50(s32 *p) {
    if (p != NULL) {
        func_80032DF4(p[0]);
        func_80032DF4(p[1]);
        func_80032DF4(p[2]);
        func_80032DF4(p[3]);
    }
}

s16 func_80032EA8(s16 v, s16 lim) {
    if (v > lim) {
        return lim;
    }
    if (v < -lim) {
        return -lim;
    }
    return v;
}

s16 func_80032EEC(s32 v, s16 dir, s32 step) {
    if (dir == 0) {
        return v;
    }
    if (dir > 0) {
        return v - step;
    }
    return v + step;
}

s16 func_80032F1C(s16 v, s16 a, s16 b) {
    if (a > 0) {
        return v;
    }
    return v + func_80024790((a * b) >> 12, 0x64);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 unk8;
    s16 unkA[12];
    s16 unk22[12];
    s16 unk3A[12];
    s16 unk52[12];
    s16 unk6A[12];
    s16 unk82[12];
    s16 unk9A[12];
    s16 padB2[2];
    s16 unkB6;
} Unk80033518;

// NON_MATCHING: order of 4 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80032F7C);
#else
void func_80032F7C(void) {
    SVECTOR unused;
    s16 sxy[2];
    s16 z;
    s16 dead = -1;
    Unk80033518 *d = (Unk80033518 *)D_800B6DE0->vals;
    POLY_FT4 *prim;
    TexWords *tex;
    s32 n;
    s16 i;
    s32 k;
    s32 v;
    s16 t;
    u16 glow;
    s32 size;
    s32 s;
    s32 c;

    if ((u8 *)D_800B7140 - D_800B70A8 > 0xD61F) {
        func_8007345C();
        return;
    }
    if (d->unkB6 < 900) {
        d->unkB6 += D_800B639E * 32;
    } else {
        d->unkB6 += D_800B639E * 2;
    }
    if (d->unkB6 < 0x3C0) {
        size = d->unkB6 * 3;
        func_80048B34(d, size, d->unkB6 * 5, d->unkB6 * 8, 2);
        func_800589F4((void *)d, size, 1);
    }
    PushMatrix();
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    D_800B6F30 = RotTransPers((SVECTOR *)d, (s32 *)sxy, &D_800B6A90, &D_800B7198);
    z = D_800B6F30;
    if (z < 300) {
        z = 300;
    }
    D_800B6F30 -= 0x100;
    prim = D_800B7140;
    if (sxy[1] > -100 && sxy[1] < 300 && sxy[0] > -160 && sxy[0] < 480) {
        n = func_8002470C(12, 6);
        i = n;
        while (i--) {
            if (D_800B6F30 < 0x20) {
                break;
            }
            if (d->unk82[i] > 0) {
                d->unk52[i] += d->unk6A[i];
                s = (D_800982E4[d->unk52[i] & 0xFFF] * d->unkA[i]) >> 12;
                c = (D_800982E4[(d->unk52[i] + 0x400) & 0xFFF] * d->unkA[i]) >> 12;
                s = s * D_800B71C0 / z;
                c = c * D_800B71C0 / z;
                dead = 0;
                d->unk82[i]--;
                d->unkA[i] += d->unk9A[i];
                if (d->unk22[i] > 0) {
                    d->unk22[i] -= d->unk3A[i];
                }
                prim->y0 = func_80032F1C(sxy[1], s, d->unk22[i]);
                prim->y1 = func_80032F1C(sxy[1], c, d->unk22[i]);
                prim->y2 = func_80032F1C(sxy[1], -c, d->unk22[i]);
                prim->y3 = func_80032F1C(sxy[1], -s, d->unk22[i]);
                s = func_80024790(s, 100);
                c = func_80024790(c, 100);
                prim->x0 = sxy[0] - c;
                prim->x1 = sxy[0] + s;
                prim->x2 = sxy[0] - s;
                prim->x3 = sxy[0] + c;
                glow = func_800754C8(0xBE8) + 0x1000;
                if ((i & 3) != 0 || i > n - 4) {
                    SetShadeTex(prim, 1);
                    tex = &((TexWords *)D_8015EB78)[7];
                    *(u32 *)&prim->u1 = tex->uv1c;
                    v = glow >> 5;
                    prim->r0 = v;
                    prim->g0 = v;
                    prim->b0 = 0x80;
                    k = 4;
                } else {
                    SetShadeTex(prim, 0);
                    tex = &((TexWords *)D_8015EB78)[65];
                    *(u32 *)&prim->u1 = tex->uv1b;
                    prim->r0 = 0x30;
                    prim->g0 = 0x30;
                    prim->b0 = 0x30;
                    k = 1;
                }
                *(u32 *)&prim->u0 = tex->uv0;
                *(u32 *)&prim->u2 = *(u32 *)&tex->uv2;
                *(u32 *)&prim->u3 = *(u32 *)&tex->uv3;
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                SetShadeTex(prim, 0);
                if (d->unk82[i] < 0x20) {
                    t = d->unk82[i] * k;
                    prim->g0 = t;
                    prim->b0 = t;
                    prim->r0 = (t * glow) >> 12;
                }
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
            }
        }
        D_800B7140 = prim;
    }
    PopMatrix();
    if (dead) {
        func_8007345C();
    }
}
#endif

void func_80032F7C(void);

void func_80033518(SVECTOR *v) {
    Unk801F7548 *s;
    struct Task *t;
    Unk80033518 *p;
    s16 i;
    s16 r;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    s = (Unk801F7548 *)D_801F7540[2]->vals;
    t = func_8007307C(func_80032F7C, 0x10, 0xB8);
    if (t == NULL) {
        return;
    }
    p = (Unk80033518 *)t->vals;
    D_800B6434 = 0x3FFF;
    func_800658EC(0x3E);
    func_80065C10(0x3F);
    p->x = v->vx;
    p->y = v->vy;
    p->z = v->vz;
    i = 11;
    do {
        r = func_800754C8(0x1000);
        p->unkA[i] = func_800754C8(0x40) + 0x40;
        p->unk22[i] = func_80072734(0x2000, 0x3000, r);
        p->unk9A[i] = func_80072734(3, 12, r);
        p->unk52[i] = func_800754C8(0x1000);
        p->unk6A[i] = func_800754C8(16) - 8;
        p->unk3A[i] = func_80072734(0x40, 0xC0, r);
        p->unk82[i] = func_80072734(0x40, 0x10, r);
    } while (i--);
    p->unkB6 = 0x2BC;
    p->unk8 = 0xFF;
    s->unk24E = func_800754C8(0x30) - 0x18;
    s->unk250 = func_800754C8(0x30) - 0x18;
    s->unk252 = func_800754C8(0x30) - 0x18;
}

void func_800336C0(void) {
    s16 i = 15;

    do {
        D_800BD994[i] = func_800754C8(0xB4);
        D_80169F98[i] = 0;
    } while (i--);
}

void func_80033730(s16 *angle, s16 *speed) {
    s16 i = 15;
    s16 n;

    while (1) {
        *angle += *speed;
        if (*angle > 0) {
            (*speed)--;
            if (*angle > 180) {
                *angle = 180;
            }
        } else {
            (*speed)++;
        }
        angle++;
        speed++;
        n = i--;
        if (n == 0) break;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0xA];
    SVECTOR v[8];
    u8 pad50[4];
    s16 unk54[8];
    s16 unk64[8];
    s16 unk74[8];
    u8 pad84[2];
    s16 unk86;
} Unk80033D4C;

extern u32 D_8015ED94;
extern u32 D_8015EDB4;
extern u16 D_8015ED9C;
extern u16 D_8015EDA0;

void func_800337B4(void) {
    Unk80033D4C *p;
    s32 z;
    POLY_FT4 *prim;
    s16 sxy[2];
    s32 t;
    s32 dx;
    s32 dz;
    s32 r;
    s16 c;
    s16 i;

    p = (Unk80033D4C *)D_800B6DE0->vals;
    prim = D_800B7140;

    dx = p->x - D_800B6E00.vx;
    dz = p->z - D_800B6E00.vz;
    if ((u8 *)prim - D_800B70A8 > 0xD6BF) {
        func_8007345C();
        return;
    }
    PushMatrix();
    D_800B72C0.vx = dx;
    D_800B72C0.vy = p->y - D_800B6E00.vy;
    D_800B72C0.vz = dz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    SetRotMatrix(&D_80169F78);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    RotTrans((SVECTOR *)&D_800B67D0, &D_801F6C7C, &D_800B7198);
    if (D_801F6C7C.vz < 0x20) {
        PopMatrix();
        func_8007345C();
        return;
    }
    i = 8;
    while (i--) {
        if (p->unk54[i] < 0x80) {
            p->v[i].vy += 2 + (p->unk54[i] >> 4);
            z = RotTransPers(&p->v[i], (s32 *)sxy, &D_800B6A90, &D_800B7198) * 4;
            if (z > 0x50 && (u16)(sxy[1] + 0x1F) < 0x11F) {
                r = ((p->unk54[i] + 0x40) * D_800B71C0) / z;
                if (r < 0x10) {
                    prim->x0 = sxy[0] - r;
                    prim->y0 = sxy[1] - r;
                    prim->x1 = sxy[0] + r;
                    prim->y1 = sxy[1] - r;
                    prim->x3 = sxy[0] + r;
                    prim->y3 = sxy[1] + r;
                    prim->x2 = sxy[0] - r;
                    prim->y2 = sxy[1] + r;
                } else {
                    prim->x0 = sxy[0] - r + (p->unk64[(i & 7) + 0] >> 5);
                    prim->y0 = sxy[1] - r + (p->unk64[(i & 7) + 1] >> 5);
                    prim->x1 = sxy[0] + r + (p->unk64[(i & 7) + 2] >> 5);
                    prim->y1 = sxy[1] - r + (p->unk64[(i & 7) + 3] >> 5);
                    prim->x3 = sxy[0] + r + (p->unk64[(i & 7) + 4] >> 5);
                    prim->y3 = sxy[1] + r + (p->unk64[(i & 7) + 5] >> 5);
                    prim->x2 = sxy[0] - r + (p->unk64[(i & 7) + 6] >> 5);
                    prim->y2 = sxy[1] + r + (p->unk64[(i & 7) + 7] >> 5);
                }
                *(u32 *)&prim->u0 = D_8015ED94;
                *(u32 *)&prim->u1 = D_8015EDB4;
                *(u16 *)&prim->u2 = D_8015ED9C;
                *(u16 *)&prim->u3 = D_8015EDA0;
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                t = p->unk54[i];
                if (t < 0x10) {
                    c = t * 8;
                } else {
                    t = 0x80 - t;
                    if (t < 0x10) {
                        c = t * 8;
                    } else {
                        c = 0x80;
                    }
                }
                if (c > 0x80) {
                    c = 0x80;
                }
                SetShadeTex(prim, 0);
                c >>= 1;
                prim->r0 = c;
                prim->g0 = c;
                prim->b0 = c;
                SetSemiTrans(prim, 1);
                if (z > 0x100) {
                    AddPrim(D_800B7018 + ((z - 0x100) >> 5), prim++);
                }
            }
            p->unk54[i]++;
        }
    }
    D_800B7140 = prim;
    func_80033730(p->unk64, p->unk74);
    z = (s16)func_800754C8(8);
    if (p->unk86 != 0) {
        p->unk86--;
    } else if (p->unk54[z] == 0x80) {
        p->unk86 = 0x10;
        p->unk54[z] = 0;
        p->v[z].vx = func_800754C8(0x40) - 0x20;
        p->v[z].vy = func_800754C8(0x40) - 0x20;
        p->v[z].vz = func_800754C8(0x40) - 0x20;
    }
    PopMatrix();
}

void func_80033D4C(Unk8002A35C *pos) {
    struct Task *t = (struct Task *)func_8007307C(func_800337B4, 0x10, 0x8C);
    Unk80033D4C *p;
    s16 i;

    if (t != NULL) {
        i = 15;
        p = (Unk80033D4C *)t->vals;
        p->x = pos->x;
        p->y = pos->y;
        p->z = pos->z;
        do {
            p->unk64[i] = func_800754C8(0xB4);
            p->unk74[i] = 0;
        } while (i--);
        i = 7;
        do {
            p->unk54[i] = 0x80;
            p->v[i].vx = func_800754C8(0x40) - 0x20;
            p->v[i].vz = func_800754C8(0x40) - 0x20;
            p->v[i].vy = i * 16;
        } while (i--);
        p->unk86 = 0;
    }
}

extern u32 D_8015EEFC[];

void func_80033E54(void) {
    s16 *s = (s16 *)D_800B6DE0->vals;
    POLY_FT4 *p = D_800B7140;
    u32 *uv = D_8015EEFC;
    s16 c;

    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 320;
    p->y1 = 0;
    p->x3 = 320;
    p->y3 = 240;
    p->x2 = 0;
    p->y2 = 240;
    *(u32 *)&p->u0 = *uv++;
    *(u32 *)&p->u1 = *uv++;
    *(u32 *)&p->u2 = *uv++;
    *(u32 *)&p->u3 = *uv++;
    p->tpage = GetTPage(0, 1, 320, 0);
    SetPolyFT4(p);
    SetShadeTex(p, 0);
    c = s[0];
    p->r0 = c;
    p->g0 = c;
    p->b0 = c;
    SetSemiTrans(p, 1);
    AddPrim(D_800B7018 + 16, p);
    c = s[0] - 4;
    D_800B7140 = p + 1;
    s[0] = c;
    if (c < 0x20) {
        func_8007345C();
    }
}

void func_80033F74(void) {
    POLY_FT4 *p = D_800B7140;
    s16 *s = (s16 *)D_800B6DE0->vals;
    s16 i;
    s16 z;
    u32 *uv;
    s16 c;

    for (i = 0; i < 0x800; i += 0x100) {
        p->x0 = 0;
        p->y0 = 0;
        p->x1 = 320;
        p->y1 = 0;
        p->x3 = 320;
        p->y3 = 240;
        p->x2 = 0;
        p->y2 = 240;
        uv = D_8015EEFC;
        *(u32 *)&p->u0 = *uv++;
        *(u32 *)&p->u1 = *uv++;
        *(u32 *)&p->u2 = *uv++;
        *(u32 *)&p->u3 = *uv++;
        p->tpage = GetTPage(0, 1, 320, 0);
        SetPolyFT4(p);
        SetShadeTex(p, 0);
        z = (u8)s[0] >> 2;
        if (i != 0) {
            p->r0 = z;
            p->g0 = z;
            p->b0 = z;
        } else {
            p->r0 = 0xFF;
            p->g0 = 0xFF;
            p->b0 = 0xFF;
        }
        SetSemiTrans(p, 1);
        z = 0x1000 - (i + ((u8)s[0] << 5));
        if (z < 16) {
            z = 16;
        }
        AddPrim(D_800B7018 + z, p++);
    }
    c = s[0] + 4;
    D_800B7140 = p;
    s[0] = c;
    if (c > 0x80) {
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80033E54;
        }
    }
}

void func_80033F74(void);

void func_80034154(void) {
    struct Task *t = D_800B6DE0;

    *(s16 *)t->vals = 0x20;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_80033F74;
    }
}

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80089804);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80089808);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80092AD4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80092B14);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800932D4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800932DC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800933B0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800933B8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009348C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800934BC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800934EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009351C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093520);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093524);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009357C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093594);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800935AC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800935BC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800935D8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800935EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800935F8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093604);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093610);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009361C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009362C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093638);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093648);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093658);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093668);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093674);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093680);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093694);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936B8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936C4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936D0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936DC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936FC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009370C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009371C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009372C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093738);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093744);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093750);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093760);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009376C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093780);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009378C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009379C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800937A8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800937B8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800937CC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800937D8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800937F8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009380C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093818);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093828);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093834);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093844);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093858);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093868);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093874);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093888);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009389C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938AC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938B8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938CC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938DC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938FC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009390C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093918);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093924);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093934);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093944);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093958);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009396C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093980);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093990);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800939A0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800939B4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800939C4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800939D8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800939E4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800939F4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093A04);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093A1C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093A3C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093A4C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093A58);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093B80);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093C3C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093CF4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093E08);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093EC0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009402C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094198);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094304);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094470);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800945DC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094710);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009487C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800949E8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094B54);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094B64);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094B74);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094B94);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094BAC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094BB0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094C0C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094CAC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094CB0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094CFC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094E00);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094E60);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095310);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095620);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095630);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095640);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095DC8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095E34);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095E84);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F70);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F78);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F88);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F8C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F90);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F94);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800960F8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096104);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096108);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096728);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096734);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096738);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800967C8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096828);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800968E8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800968F8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800968FC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800969C0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800969D0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096A80);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096A8C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096A90);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096CB0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096CB4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096CB8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096F20);
