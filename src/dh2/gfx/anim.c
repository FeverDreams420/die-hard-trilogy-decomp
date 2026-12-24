#include "common.h"
#include "psyq/libgte.h"
#include "dh2/anim.h"
#include "dh2/dh2.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/system.h"
#include "dh2/gfx/anim.h"
#include "dh2/level/level_setup.h"

extern u8 D_801F9664[];

INCLUDE_RODATA("asm/dh2/nonmatchings/gfx/anim", D_80088100);

INCLUDE_SDATA("asm/dh2/nonmatchings/gfx/anim", D_800B6438);

// NON_MATCHING: registers only: the original keeps prev (anim + offset after the join in loop 3) in a0, ours in v0; same as DH1 orientAnim, 4 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/gfx/anim", func_800341A4);
#else
typedef struct {
    SVECTOR v[27];
} Unk800341A4_Frame;

typedef struct {
    s32 unk0;
    s32 count;
    u8 pad8[0x10];
    Unk800341A4_Frame frames[1];
} Unk800341A4;

typedef struct {
    s16 unk0;
    s16 pad2[8];
} Unk80096108;

extern Unk80096108 D_80096108[];
extern SVECTOR D_800B73F8;

void func_800341A4(s16 id) {
    Unk800341A4 *anim = (Unk800341A4 *)D_800B73F0[id].p;
    Unk800341A4_Frame *f;
    Unk800341A4_Frame *prev;
    s32 dz;
    s32 dx;
    s16 acc;
    s16 n;
    s16 j;
    s32 d;

    dx = 0;
    dz = 0;
    acc = 0;
    if (D_80096108[id].unk0 == 0) {
        n = anim->count;
        while (n--) {
            f = &anim->frames[n];
            dx += f->v[20].vx - f->v[14].vx;
            dz += f->v[20].vz - f->v[14].vz;
        }
        D_800B73F8.vx = dx / anim->count;
        D_800B73F8.vz = dz / anim->count;
        D_800B7408.vx = 0;
        D_800B7408.vz = 0;
    } else {
        D_800B73F8.vx = anim->frames[0].v[20].vx - anim->frames[0].v[14].vx;
        D_800B73F8.vz = anim->frames[0].v[20].vz - anim->frames[0].v[14].vz;
        D_800B7408.vx = 0;
        D_800B7408.vz = 0;
    }
    D_800B72E8.vy = 0x400 - func_80025254((Unk8002A35C *)&D_800B73F8, (Unk8002A35C *)&D_800B7408);
    D_800B72E8.vx = 0;
    D_800B72E8.vz = 0;
    func_80027898(&D_800B72E8, &D_801F9644);
    n = anim->count;
    while (n--) {
        f = &anim->frames[n];
        anim->frames[n].v[26].vx = 0;
        j = 25;
        do {
            ApplyMatrix(&D_801F9644, &f->v[j], &D_801F6C7C);
            f->v[j].vx = D_801F6C7C.vx;
            f->v[j].vy = D_801F6C7C.vy;
            f->v[j].vz = D_801F6C7C.vz;
        } while (j--);
        anim->frames[n].v[26].vy = func_80025254((Unk8002A35C *)&f->v[4], (Unk8002A35C *)&f->v[8]) + 0x400;
    }
    for (n = 0; n < anim->count; n++) {
        f = &anim->frames[n];
        if (n != 0) {
            prev = &anim->frames[n - 1];
        } else {
            prev = &anim->frames[anim->count - 1];
        }
        d = prev->v[19].vz - f->v[19].vz;
        dx = prev->v[25].vz - f->v[25].vz;
        if (dx < d) {
            d = dx;
        }
        acc += d;
        anim->frames[n].v[26].vz = acc;
    }
}
#endif

void func_8003456C(SVECTOR *a, SVECTOR *b, SVECTOR *out) {
    out->vx = a->vx + b->vx;
    out->vy = a->vy + b->vy;
    out->vz = a->vz + b->vz;
}

typedef struct {
    u8 pad[0x20];
    SVECTOR pt[8];
    u8 pad60[0x78];
} Unk800345AC_Ent;

typedef struct {
    u8 pad[4];
    u16 count;
    u8 pad6[0x12];
    Unk800345AC_Ent ent[1];
} Unk800345AC_Obj;

void func_800345AC(s16 id) {
    Unk800345AC_Obj *obj = (Unk800345AC_Obj *)D_800B73F0[id].p;
    SVECTOR d;
    s16 n = obj->count;

    while (n--) {
        SVECTOR *pt = obj->ent[n].pt;

        func_80025D44((s16 *)&pt[0], (s16 *)&pt[1], 0x800, (s16 *)&d);
        func_80025D44((s16 *)&pt[0], (s16 *)&d, 0x200, (s16 *)&pt[0]);
        func_80025D44((s16 *)&pt[1], (s16 *)&d, 0x200, (s16 *)&pt[1]);
        func_80025D44((s16 *)&pt[2], (s16 *)&pt[3], 0x800, (s16 *)&d);
        func_80025D44((s16 *)&pt[2], (s16 *)&d, 0x200, (s16 *)&pt[2]);
        func_80025D44((s16 *)&pt[4], (s16 *)&pt[5], 0x800, (s16 *)&d);
        func_80025D44((s16 *)&pt[4], (s16 *)&d, 0x200, (s16 *)&pt[4]);
        func_80025D44((s16 *)&pt[5], (s16 *)&d, 0x200, (s16 *)&pt[5]);
        func_80025D44((s16 *)&pt[6], (s16 *)&pt[7], 0x800, (s16 *)&d);
        func_80025D44((s16 *)&pt[6], (s16 *)&d, 0x200, (s16 *)&pt[6]);
        func_80025D44((s16 *)&pt[0], (s16 *)&pt[4], 0x400, (s16 *)&d);
        d.vx = pt[0].vx - d.vx;
        d.vy = pt[0].vy - d.vy;
        d.vz = pt[0].vz - d.vz;
        func_8003456C(&d, &pt[0], &pt[0]);
        func_8003456C(&d, &pt[1], &pt[1]);
        func_8003456C(&d, &pt[2], &pt[2]);
        func_8003456C(&d, &pt[3], &pt[3]);
        d.vx = -d.vx;
        d.vy = -d.vy;
        d.vz = -d.vz;
        func_8003456C(&d, &pt[4], &pt[4]);
        func_8003456C(&d, &pt[5], &pt[5]);
        func_8003456C(&d, &pt[6], &pt[6]);
        func_8003456C(&d, &pt[7], &pt[7]);
        func_80025D44((s16 *)&pt[2], (s16 *)&pt[3], 0x800, (s16 *)&d);
        func_80025D44((s16 *)&pt[2], (s16 *)&d, 0x400, (s16 *)&pt[2]);
        func_80025D44((s16 *)&pt[3], (s16 *)&d, 0x400, (s16 *)&pt[3]);
        func_80025D44((s16 *)&pt[6], (s16 *)&pt[7], 0x800, (s16 *)&d);
        func_80025D44((s16 *)&pt[6], (s16 *)&d, 0x400, (s16 *)&pt[6]);
        func_80025D44((s16 *)&pt[7], (s16 *)&d, 0x400, (s16 *)&pt[7]);
    }
}

typedef struct {
    s32 v0;
    s32 v1;
    s32 v2;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
} Unk800348D4;

void func_800348D4(Unk800348D4 *f) {
    s16 i = 0;

    while (f[i].v0 != -1) {
        f[i].v0 = f[i].v0 * 8 + (s32)D_800B7398;
        f[i].v1 = f[i].v1 * 8 + (s32)D_800B7398;
        f[i].v2 = f[i].v2 * 8 + (s32)D_800B7398;
        f[i].unk12 = f[i].unk12 * 60;
        f[i].unk14 = f[i].unk14 * 60;
        f[i].unkC = f[i].unkC * 375 >> 8;
        f[i].unkE = f[i].unkE * 375 >> 8;
        f[i].unk10 = f[i].unk10 * 375 >> 8;
        f[i].unk16 = f[i].unk16;
        f[i].unk18 = f[i].unk18;
        f[i].unk1A = f[i].unk1A;
        i++;
    }
}

extern Unk800348D4 D_80093EC0[];
extern Unk800348D4 D_8009402C[];
extern Unk800348D4 D_80094470[];
extern Unk800348D4 D_80094198[];
extern Unk800348D4 D_80094304[];
extern Unk800348D4 D_8009487C[];
extern Unk800348D4 D_80094710[];
extern Unk800348D4 D_800945DC[];
extern Unk800348D4 D_800949E8[];

void func_80034BA0(void);

void func_80034A18(void) {
    s32 base;
    s32 n;
    Entry16 *e;

    if (D_800B6E68 == 0) {
        D_800B6E68 = -1;
        D_800B7398 = (Unk800B7398 *)func_80024F60((s32)D_801F9664);
        func_800348D4(D_80093EC0);
        func_800348D4(D_8009402C);
        func_800348D4(D_80094470);
        func_800348D4(D_80094198);
        func_800348D4(D_80094304);
        func_800348D4(D_8009487C);
        func_800348D4(D_80094710);
        func_800348D4(D_800945DC);
        func_800348D4(D_800949E8);
        n = D_8019B140[0];
        D_800B73F0 = (Entry16 *)&D_8019B140[1];
        base = (s32)D_8019B140;
        while (n--) {
            e = D_800B73F0++;
            e->p = (int *)(base + (s32)e->p);
        }
        D_800B73F0 = (Entry16 *)&D_8019B140[1];
        D_800B7288 = 0;
        D_800B7038 = (s32 *)D_8019B140[0];
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80034BA0;
        }
    }
}

void func_800341A4(s16 id);
void func_800345AC(s16 id);

typedef struct {
    s16 unk0;
} Unk80034BA0;

void func_80034BA0(void) {
    s16 i = 9;
    Unk80034BA0 *p = (Unk80034BA0 *)D_800B6DE0->vals;

    do {
        func_800341A4(D_800B7288);
        func_800345AC(D_800B7288);
        if (++D_800B7288 == (s32)D_800B7038) {
            p->unk0 = 0;
            func_80072B00(D_800B6BC8, D_800B7430 + 0x2D);
            D_800B72C8 = func_8003CF4C;
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_80072884;
            }
            return;
        }
    } while (i--);
}

void func_80034C88(SVECTOR *pos, SVECTOR *vel, s32 count, s32 scale) {
    s32 unused;
    s32 i;

    for (i = 0; i < count; i++) {
        pos[i].vx += (vel[i].vx * scale) >> 12;
        pos[i].vy += (vel[i].vy * scale) >> 12;
        pos[i].vz += (vel[i].vz * scale) >> 12;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 unk14;
    u8 unk15;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 unk2A;
} Unk80034D1C;

void func_80034D1C(Unk80034D1C *src, Unk80034D1C *dst) {
    dst->unk0 = src->unk0;
    dst->unk2 = src->unk2;
    dst->unk4 = src->unk4;
    dst->unk6 = src->unk6;
    dst->unk8 = src->unk8;
    dst->unkC = src->unkC;
    dst->unk10 = src->unk10;
    dst->unk14 = src->unk14;
    dst->unk16 = src->unk16;
    dst->unk18 = src->unk18;
    dst->unk1A = src->unk1A;
    dst->unk1E = src->unk1E;
    dst->unk20 = src->unk20;
    dst->unk22 = src->unk22;
    dst->unk24 = src->unk24;
    dst->unk26 = src->unk26;
    dst->unk2A = src->unk2A;
    dst->unk15 = src->unk15;
}

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 padB[0xF];
} Unk80096CB0;

typedef struct {
    u8 pad0[0x15];
    u8 unk15;
    u8 pad16[8];
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    u8 pad28[3];
    u8 unk2B;
} Unk80034DF4;

extern Unk80096CB0 D_80096CB0[];
extern s16 D_80093A4C[];
extern s16 D_800B6438;

void func_80034DF4(void *anim, s16 arg) {
    Unk80034DF4 *p = anim;
    s16 i;
    int v;
    int j;

    if (D_800B7370->unk1788 < 0x400) {
        i = arg % 21;
    } else {
        i = arg % 24;
    }
    p->unk2B = D_80096CB0[i].unkA;
    if (D_80096CB0[i].unk0 != 0) {
        p->unk1E = D_80096CB0[i].unk0 * 60;
    } else {
        j = (D_800B6438 + 1) % 6;
        v = D_80093A4C[j];
        D_800B6438 = j;
        p->unk1E = v * 60;
    }
    p->unk20 = D_80096CB0[i].unk2 * 60;
    p->unk22 = D_80096CB0[i].unk4 * 60;
    p->unk24 = D_80096CB0[i].unk6 * 60;
    p->unk26 = D_80096CB0[i].unk8 * 60;
    p->unk15 = 0;
}

void func_80034FD8(void *anim, s16 arg) {
    Unk80034DF4 *p = anim;
    s16 i;
    int v;

    if (D_800B7370->unk1788 < 0x400) {
        i = arg % 21;
    } else {
        i = arg % 24;
    }
    p->unk2B = D_80096CB0[i].unkA;
    if (D_80096CB0[i].unk0 == 0) {
        p->unk1E = D_80093A4C[i % 6] * 60;
    } else {
        p->unk1E = D_80096CB0[i].unk0 * 60;
    }
    p->unk20 = D_80096CB0[i].unk2 * 60;
    p->unk22 = D_80096CB0[i].unk4 * 60;
    p->unk24 = D_80096CB0[i].unk6 * 60;
    p->unk26 = D_80096CB0[i].unk8 * 60;
    p->unk15 = 0;
}

void func_800351A4(Unk80035384 *obj) {
    s16 r = func_800754C8(0x12);

    if (D_80096CB0[r].unk0 != 0) {
        obj->unk1E = D_80096CB0[r].unk0 * 60;
    } else {
        D_800B6438 = (D_800B6438 + 1) % 6;
        obj->unk1E = D_80093A4C[D_800B6438] * 60;
    }
    obj->unk20 = D_80096CB0[(s16)func_800754C8(0x15)].unk2 * 60;
    r = func_800754C8(0x12);
    obj->unk2B = D_80096CB0[r].unkA;
    obj->unk22 = D_80096CB0[r].unk4 * 60;
    obj->unk26 = D_80096CB0[r].unk8 * 60;
    obj->unk24 = D_80096CB0[(s16)func_800754C8(0x15)].unk6 * 60;
    obj->unk15 = 0;
}

void func_80035384(Unk80035384 *obj) {
    obj->unk14 = 0;
    obj->unk16 = 0;
    obj->unkC = 0;
    obj->unk8 = 0;
    obj->unk10 = 0;
    obj->unk1A = obj->unk28 = 0x1000;
    obj->unk0 = obj->unk2 = 0;
    obj->unk4 = 0;
    obj->unk2A = 0x40;
    obj->unk1C = 0xFFFF;
    func_800351A4(obj);
}

int func_800353DC(int i) {
    return (s16)func_800754C8(*D_800B73F0[(s16)i].p);
}

int func_80035420(short i) {
    return *D_800B73F0[i].p - 1;
}

void func_80035448(anim, id, time, arg3, blend)
Anim *anim;
s16 id;
s16 time;
s16 arg3;
s16 blend;
{
    if (anim->unk1C != 0) {
        blend = 0;
        anim->unk1C = 0;
    }
    anim->prevId = anim->id;
    anim->prevTime = anim->time;
    if (time != -1) {
        anim->time = time;
    }
    anim->time = anim->time / D_800B73F0[id].p[2] * D_800B73F0[id].p[2];
    anim->id = id;
    anim->unk6 = arg3;
    if (blend != 0) {
        anim->unk16 = 1;
        anim->unk1A = 0x1000 / blend;
    } else {
        anim->unk16 = 0;
    }
}

void func_8003553C(Anim *anim, u16 id, s16 time, s16 arg3, s16 blend) {
    if (anim->id != id) {
        func_80035448(anim, id, time, arg3, blend);
    }
}

typedef struct {
    SVECTOR v[27];
} AnimFrame;

typedef struct {
    s32 len;
    s32 count;
    s32 step;
    s32 scale;
    s32 unk10;
    s32 unk14;
    AnimFrame frames[1];
} AnimInfo;

s16 func_80035584(Anim *anim) {
    AnimInfo *info = (AnimInfo *)D_800B73F0[anim->id].p;
    s16 t;
    s16 frame;
    s16 from;
    s16 to;
    s16 a;
    s16 wrap;

    t = anim->time % info->len;
    frame = t / info->step;
    D_800B6A90 = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    a = func_80072734(from, to, D_800B6A90);
    t = anim->time + anim->unk6 * D_800B639E;
    if (t > info->len) {
        wrap = info->frames[info->count - 1].v[26].vz;
        t = t - info->len;
    } else {
        wrap = 0;
    }
    frame = t / info->step;
    D_800B6A90 = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    return a - (wrap + func_80072734(from, to, D_800B6A90));
}

typedef struct {
    u8 pad0[0x208];
    s16 unk208;
} Unk8003580C_Vals;

extern s16 D_800B641C;

s16 func_8003580C(Anim *a) {
    AnimInfo *info;
    s16 ret = 0;
    u16 spd;
    s32 t;

    if (a->id >= 0x58) {
        D_800B641C = ((Unk8003580C_Vals *)D_800B6DE0->vals)->unk208;
        a->id = 0x55;
        return 0;
    }
    info = (AnimInfo *)D_800B73F0[a->id].p;
    if (a->unk16 == 2) {
        a->unk10 += a->unk1A * D_800B639E;
        if (a->unk10 >= 0x1000) {
            a->unk16 = 0;
            a->unk10 = 0x1000;
        }
    }
    spd = a->unk6;
    t = spd * D_800B639E + a->time;
    if (a->unk14 & 1) {
        if (spd == 0) {
            ret = -1;
        } else if (t + info->step * 2 >= info->len) {
            a->unk6 = 0;
            ret = -1;
        }
    }
    if (t >= info->len) {
        ret = -1;
        t -= info->len;
    }
    if (t < 0) {
        t += info->len;
    }
    a->time = t;
    return ret;
}

s32 func_8003594C(s16 a, s16 b) {
    s32 m;

    if (a <= b) {
        m = b - 0x100;
    } else {
        m = a - 0x100;
    }
    return m >> 6;
}

typedef struct {
    u32 tag;
    u32 code;
    s32 xy0;
    s32 uv0;
    s32 xy1;
    s32 uv1;
    s32 xy2;
    s32 uv2;
    s32 xy3;
    s32 uv3;
} Unk80035974;

void func_80035974(s16 rot, Unk80035974 *p) {
    s32 xy[4];

    xy[0] = p->xy0;
    xy[1] = p->xy1;
    xy[3] = p->xy2;
    xy[2] = p->xy3;
    p->xy0 = xy[rot & 3];
    p->xy1 = xy[(rot + 1) & 3];
    p->xy3 = xy[(rot + 2) & 3];
    p->xy2 = xy[(rot + 3) & 3];
}

INCLUDE_ASM("asm/dh2/nonmatchings/gfx/anim", func_80035A18);

INCLUDE_RODATA("asm/dh2/nonmatchings/gfx/anim", jtbl_80088110);

INCLUDE_SDATA("asm/dh2/nonmatchings/gfx/anim", D_800B6444);

INCLUDE_SDATA("asm/dh2/nonmatchings/gfx/anim", D_800B6448);
