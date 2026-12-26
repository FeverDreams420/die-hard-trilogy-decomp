#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/cd_audio.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/engine/volume.h"
#include "dh3/gfx/anim.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"

s16 func_80074910(s32);

void func_8005CD78(void) {
    D_800B6674 = 3;
    func_800484A4();
    D_800B5EA4 = 0x19;
}

typedef struct {
    s16 state;
    u8 pad2[0xA];
    s16 timer;
} Unk8005CDB0;

void func_8005CD78(void);

void func_8005CDB0(void) {
    Unk8005CDB0 *p = (Unk8005CDB0 *)D_800B604C->vals;

    D_800B6674 = 2;
    if (p->state == 0) {
        func_80068C70();
        func_800695DC();
        D_800B5EA4 = 0xF;
        func_80068C70();
        func_800697A8(0, D_800B6464);
        p->state = 1;
        return;
    }
    if (SpuIsTransferCompleted(0)) {
        func_80053AB0();
        D_800B5EB4 = -1;
        p->state = 0;
        if (D_800B60F4 != 0) {
            func_80071F48(D_800B5E4C, D_800B66DC + 0x13);
            D_800B657C = func_8004FCD8;
        } else {
            func_80071F48(D_801C1A34, 0x12);
            D_800B657C = func_8005CD78;
        }
        D_800B604C->func = func_80071CCC;
    } else if (++p->timer > 0x3C) {
        D_800B5EB4 = -1;
        p->state = 0;
        if (D_800B60F4 != 0) {
            func_80071F48(D_800B5E4C, D_800B66DC + 0x13);
            D_800B657C = func_8004FCD8;
        } else {
            func_80071F48(D_801C1A34, 0x12);
            D_800B657C = func_8005CD78;
        }
        D_800B604C->func = func_80071CCC;
    }
}

typedef struct {
    s16 unk0;
    u8 pad2[0xA];
    s16 unkC;
} Unk8005CF28;

extern s32 D_800BAB80[];
extern s16 D_800B65CC;

void func_8005CF28(void) {
    Unk8005CF28 *p = (Unk8005CF28 *)D_800B604C->vals;
    s16 n;

    D_800B5EA4 = 0;
    D_800B6684 = 0;
    D_800B5D64 = -1;
    D_800B5E4C = (void *)func_8002826C((s32)D_800BA780);
    D_800B6464 = (s32 *)func_8002826C((s32)D_800BAB80);
    D_800B6674 = 1;
    p->unk0 = 0;
    p->unkC = 0;
    if (D_800B65CC == 1 && D_800B640C == 0) {
        D_800B65CC = (D_800B65CC + (s16)func_80074910(2) + 1) % 5;
    }
    if (D_800936C4[D_800B640C].unkA != 0) {
        D_800B65CC = 5;
    }
    func_80071F48(D_800B6464, D_800B65CC + 12);
    n = (D_800B65CC + (s16)func_80074910(2) + 1) % 5;
    D_800B5EB4 = 0;
    D_800B657C = func_8005CDB0;
    D_800B604C->func = func_80071CCC;
    D_800B65CC = n;
}

void func_8005D108(void) {
    u8 result[8];

    if (D_800B64D4 != 1) {
        CdControlB(8, 0, result);
        VSync(0);
        D_800B64D4 = 1;
    }
}

void func_8005D154(void) {
    u8 result[8];

    if (D_800B64D4 == 2) {
        CdControlB(3, 0, result);
        D_800B64D4 = 0;
    }
}

void func_8005D194(void) {
    u8 result[8];

    if (D_800B64D4 == 0) {
        CdControlB(9, 0, result);
        D_800B64D4 = 2;
    }
}

extern s32 D_800B5FDC;

s32 func_8005D1D4(s16 track) {
    u8 unused[56];
    s16 t;

    D_800B6164 = t = track + 2;
    D_800B5FDC = D_801DAA90[t + 1][1] + D_801DAA90[t + 1][0] * 90 - 2;
    CdControlB(2, D_801DAA90[t], 0);
    CdControlB(0xE, (unsigned char *)5, 0);
    CdControl(3, 0, 0);
    D_800B5EFC[0] = track;
    D_800B5EFC[1] = 30;
    D_800B64D4 = 0;
    return -1;
}

typedef struct {
    s16 v;
    u8 pad2[10];
} Unk800936CA;

extern Unk800936CA D_800936CA[];

void func_8005D2B0(void) {
    func_80071C10();
    func_8005D1D4(D_800936CA[D_800B640C].v + 8);
    func_8005D308(0x3FF);
}

typedef struct {
    u8 val0;
    u8 val1;
    u8 val2;
    u8 val3;
} CdlATV;

int CdMix(CdlATV *vol);

void func_8005D308(void) {
    CdlATV atv;

    atv.val0 = 0xFF;
    atv.val2 = 0xFF;
    atv.val3 = 0;
    atv.val1 = 0;
    CdMix(&atv);
}

extern s16 D_800B5F1C;
extern u8 D_800B62BC[];

s32 func_8005D1D4(s16 track);

void func_8005D33C(void) {
    if (D_800B64D4 == 0 && D_800B5F1C < 0) {
        CdControlB(0x11, 0, D_800B62BC);
        D_800B5F1C = 20;
        if (D_800B62BC[5] * 90 + D_800B62BC[6] >= (u32)D_800B5FDC) {
            func_8005D1D4(D_800B6164 - 2);
        }
    }
}
