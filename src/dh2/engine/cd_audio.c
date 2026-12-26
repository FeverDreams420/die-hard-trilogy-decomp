#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "dh2/dh2.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/effect/effect.h"
#include "dh2/engine/cd_audio.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/gfx/anim.h"
#include "dh2/gfx/transform.h"
#include "dh2/level/level_setup.h"
#include "dh2/ui/results.h"

long SpuIsTransferCompleted(long flag);

static u8 D_800B69E0[8];

void func_8003D858(void) {
    D_800B73C8 = 3;
    func_80034A18();
    D_800B6C10 = 0x19;
}

void func_8003D890(s16 n) {
    while (n--) {
        VSync(0);
    }
}

typedef struct {
    s16 unk0;
    u8 pad2[0xA];
    s16 unkC;
} Unk8003D8D4;

void func_8003D8D4(void) {
    Unk8003D8D4 *p = (Unk8003D8D4 *)D_800B6DE0->vals;

    D_800B73C8 = 1;
    if (p->unk0 == 0) {
        func_80066474();
        func_80066F18();
        D_800B6C10 = 15;
        func_80066ECC(0x3FFF, 0);
        func_8006704C(0, D_800B71F0);
        p->unk0 = 1;
    } else if (SpuIsTransferCompleted(0)) {
        D_800B6C30 = 0xFFFF;
        p->unk0 = 0;
        D_800B73C8 = 2;
        if (D_800B6E68) {
            func_80072B00(D_800B6BC8, D_800B7430 + 0x2D);
            D_800B72C8 = func_8003CF4C;
        } else {
            func_80072B00(D_8019B140, 0x45);
            D_800B72C8 = func_8003D858;
        }
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80072884;
        }
    } else if (++p->unkC > 60) {
        D_800B6C30 = 0xFFFF;
        p->unk0 = 0;
        if (D_800B6E68) {
            func_80072B00(D_800B6BC8, D_800B7430 + 0x2D);
            D_800B72C8 = func_8003CF4C;
        } else {
            func_80072B00(D_8019B140, 0x45);
            D_800B72C8 = func_8003D858;
        }
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80072884;
        }
    }
}

extern s32 D_800BDF04[];

void func_8003D8D4(void);

typedef struct {
    s16 unk0;
    u8 pad2[0xA];
    s16 unkC;
} Unk8003DAC4;

void func_8003DAC4(void) {
    Unk8003DAC4 *p = (Unk8003DAC4 *)D_800B6DE0->vals;

    D_800B6C10 = 0;
    D_800B73D0 = 0;
    D_800B63AC = 0;
    D_800B6B18 = -1;
    D_800B6BC8 = (void *)func_80024F60((s32)D_800BDB04);
    D_800B71F0 = (s32 *)func_80024F60((s32)D_800BDF04);
    func_800336C0();
    func_80072B00(D_800B71F0, D_800B7430 + 0x3D);
    D_800B72C8 = func_8003D8D4;
    func_80066474();
    p->unk0 = 0;
    p->unkC = 0;
    D_800B6C30 = 0;
    D_800B73C8 = 0;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80072884;
    }
}

extern s16 D_800B6420;
extern s32 D_800B6D80;

void func_8003DBC4(void) {
    if (D_800B7238 == 0) {
        D_800B6420 -= D_800B639E;
        if (D_800B6420-- < 0) {
            CdControlB(0x11, 0, D_800B69E0);
            D_800B6420 = 20;
            if ((u32)(D_800B69E0[5] * 90 + D_800B69E0[6]) >= D_800B6D80) {
                func_8003DC78(D_800B6EB0 - 2);
            }
        }
    }
}

s32 func_8003DC78(s16 track) {
    u8 unused[56];
    s16 t;

    D_800B7238 = 0;
    D_800B6EB0 = t = track + 2;
    D_800B6D80 = D_801DA1CC[t + 1][1] + D_801DA1CC[t + 1][0] * 90 - 2;
    CdControlB(2, D_801DA1CC[t], 0);
    CdControlB(0xE, (unsigned char *)5, 0);
    CdControl(3, 0, 0);
    D_800B6C60[0] = track;
    D_800B6C60[1] = 30;
    return -1;
}

void func_8003DD54(void) {
    u8 result[8];

    if (D_800B7238 != 2) {
        CdControlB(8, 0, result);
        VSync(0);
        D_800B7238 = 2;
    }
}

void func_8003DDA0(void) {
    u8 result[8];

    if (D_800B7238 == 1) {
        CdControlB(3, 0, result);
        D_800B7238 = 0;
    }
}

void func_8003DDE0(void) {
    u8 result[8];

    if (D_800B7238 == 0) {
        CdControlB(9, 0, result);
        D_800B7238 = 1;
    }
}

void func_8003DE20(void) {
    func_8003DC78(D_800B7430);
    func_8003DE50(0x3FF);
}

typedef struct {
    u8 val0;
    u8 val1;
    u8 val2;
    u8 val3;
} CdlATV;

int CdMix(CdlATV *vol);

void func_8003DE50(void) {
    CdlATV atv;

    atv.val0 = 0xFF;
    atv.val2 = 0xFF;
    atv.val3 = 0;
    atv.val1 = 0;
    CdMix(&atv);
}
