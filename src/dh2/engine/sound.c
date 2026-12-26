#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/unk_80063ACC.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/gfx/transform.h"
#include "dh2/ui/text.h"

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/sound", D_800889B8);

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

INCLUDE_DATA("asm/dh2/nonmatchings/engine/sound", D_800973EC);
