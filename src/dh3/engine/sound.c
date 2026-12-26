#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/gfx/transform.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

s32 func_80074910(s32);
extern SpuVoiceAttr D_801F76E4;
extern s16 D_801F76F8;
extern s16 D_80094174[];
extern Unk801DA6D0 D_801DA6D0[];

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/sound", D_80086F1C);

s16 D_800B59A4 = 6000;

s16 D_800B59A6 = 100;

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

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", D_800B59A8);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", D_800B59B0);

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

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", D_800B59B8);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", D_800B59C0);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", D_800B59C8);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", D_800B59D0);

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

INCLUDE_DATA("asm/dh3/nonmatchings/engine/sound", D_80093970);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/sound", D_80093990);
