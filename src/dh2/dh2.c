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
#include "dh2/unk_801F7548.h"
#include "dh2/effect/effect.h"
#include "dh2/engine/exe_load.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/cd_audio.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/engine/volume.h"
#include "dh2/game_3DE84.h"
#include "dh2/gfx/backdrop.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/transform.h"
#include "dh2/level/level_end.h"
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

void func_80023AC0(void);
long func_80024314();
s32 *func_80031FBC();
void func_80031FB4();
void func_80031F90();

extern s16 D_800BD994[];
extern s16 D_80169F98[];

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
