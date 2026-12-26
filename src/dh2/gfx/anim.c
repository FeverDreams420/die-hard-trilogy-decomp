#include "common.h"
#include "psyq/libgte.h"
#include "dh2/anim.h"
#include "dh2/dh2.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/system.h"
#include "dh2/gfx/anim.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/transform.h"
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

// NON_MATCHING: order of the setup code before the bone loop, and how shift is set
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/gfx/anim", func_80035A18);

INCLUDE_RODATA("asm/dh2/nonmatchings/gfx/anim", jtbl_80088110);
#else
#include "psyq/libgpu.h"
#include "dh2/texture.h"

typedef struct {
    SVECTOR v[26];
    s16 heading;
    u8 padD2[6];
} Unk80035A18_Frame;

typedef struct {
    u32 period;
    u32 count;
    u32 frameTime;
    u32 scale;
    u8 pad10[8];
    Unk80035A18_Frame frames[1];
} Unk80035A18_Data;

typedef struct {
    SVECTOR *v[3];
    s16 width;
    s16 unkE;
    s16 wobble;
    u16 tex;
    u16 unk14;
    u16 unk16;
    s16 unk18;
    s16 type;
} Unk80035A18_Bone;

typedef struct {
    u16 prevId;
    u16 id;
    u8 pad4[4];
    u32 prevTime;
    u32 time;
    s32 blend;
    u8 unk14;
    u8 unk15;
    u16 state;
    u16 next;
    u16 blendSpeed;
    u16 unk1C;
    u16 headTex;
    u16 shirtTex;
    u16 legsTex;
    u16 shoesTex;
    u16 overlayTex;
    s16 height;
    u8 width;
    u8 body;
} Unk80035A18_Anim;

#define TEX_AT(base, off) ((Unk8015EB78 *)((u8 *)(base) + (off)))
#define WIDE(x) (((x) * 0x19A0) >> 12)

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 unkA;
    u16 uv3;
    u16 unkE;
    u8 pad10[0x14];
    u32 uv1c;
    u8 pad28[0x14];
} TexWords;

extern SVECTOR D_800B67D0;
extern u32 *D_800B6B80;
extern u8 D_80094B54[];
extern u8 D_80094B64[];
extern SVECTOR D_80094B74[4];
extern Unk80035A18_Bone *D_80094B94[];
extern SVECTOR D_800BD678[];
extern SVECTOR D_801F9CAC[];
extern VECTOR D_800BD758;
extern VECTOR D_8015EB68;
extern VECTOR D_801D99B4;
extern MATRIX D_801F77C8;
extern void func_80048E64(void);
extern u32 D_8015ECE0;
extern u32 D_8015FB2C;

s32 func_80035A18(pos, rot, fade, shadow, anim)
SVECTOR *pos;
SVECTOR *rot;
s16 fade;
u16 shadow;
Unk80035A18_Anim *anim;
{
    VECTOR a;
    VECTOR b;
    VECTOR c;
    u8 col[4];
    VECTOR unused1;
    VECTOR scl = {0x1000, 0x1000, 0x1000};
    s16 ys[20];
    CVECTOR shadowCol = {64, 64, 64};
    DVECTOR center;
    CVECTOR unusedCol = {128, 128, 128};
    VECTOR unused3;
    VECTOR unused4;
    VECTOR unused5;
    s16 ret;
    s16 wy;
    s16 relyaw;
    u32 scale;
    Unk80035A18_Bone *bone;
    POLY_FT4 *p;
    s16 n;
    u32 headZ2;
    u32 headZ;
    s16 depth;
    s16 sn;
    s16 cs;
    s16 headTex;
    s16 mirror;
    Unk80035A18_Data *data;
    POLY_FT4 *q;
    POLY_FT4 *r;
    s32 *z;
    Unk8015EB78 *tex;
    u32 t;
    s16 shift;
    s32 w, w2;
    s32 len;
    s16 t0, t1;
    s16 lo;
    s16 i;
    s16 frame, next;
    s16 dx, dy;
    s16 dx2, dy2;
    s16 ex, ey;
    s16 fx, fy;
    s16 ax, ay, bx, by;
    s16 k, m;
    s16 h;

    n = 0;
    if (anim->unk1C != 0) {
        return 6;
    }
    z = (s32 *)D_800B7398;
    i = 13;
    do {
        *z++ = 0;
        *z++ = 0;
        *z++ = 0;
        *z++ = 0;
    } while (i--);
    if (anim->state == 1) {
        anim->state = 2;
        anim->blend = 0;
    }
    if (anim->state == 2) {
        data = (Unk80035A18_Data *)D_800B73F0[anim->prevId].p;
        t = anim->prevTime % data->period;
        frame = (t / data->frameTime) % data->count;
        next = (frame + 1) % (s32)data->count;
        D_800B6A90 = ((t % data->frameTime) * data->scale) >> 12;
        z = (s32 *)D_801F9CAC;
        i = 13;
        do {
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
        } while (i--);
        z = (s32 *)D_800BD678;
        i = 13;
        do {
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
        } while (i--);
        gteMIMefunc(D_801F9CAC, data->frames[frame].v, 0x1C, 0x1000 - D_800B6A90);
        gteMIMefunc(D_801F9CAC, data->frames[next].v, 0x1C, D_800B6A90);
        data = (Unk80035A18_Data *)D_800B73F0[anim->id].p;
        if (anim->time >= data->period) {
            t = data->period - 1;
        } else {
            t = anim->time % data->period;
        }
        next = t / data->frameTime;
        frame = (t / data->frameTime) % data->count;
        D_800B6A90 = ((t % data->frameTime) * data->scale) >> 12;
        gteMIMefunc(D_800BD678, data->frames[frame].v, 0x1C, 0x1000 - D_800B6A90);
        gteMIMefunc(D_800BD678, data->frames[next].v, 0x1C, D_800B6A90);
        D_800B6A90 = anim->blend;
        gteMIMefunc((SVECTOR *)D_800B7398, D_801F9CAC, 0x1C, 0x1000 - D_800B6A90);
        gteMIMefunc((SVECTOR *)D_800B7398, D_800BD678, 0x1C, D_800B6A90);
    } else {
        data = (Unk80035A18_Data *)D_800B73F0[anim->id].p;
        t = anim->time % data->period;
        frame = (t / data->frameTime) % data->count;
        next = (frame + 1) % (s32)data->count;
        D_800B6A90 = ((t % data->frameTime) * data->scale) >> 12;
        gteMIMefunc((SVECTOR *)D_800B7398, data->frames[frame].v, 0x1C, 0x1000 - D_800B6A90);
        gteMIMefunc((SVECTOR *)D_800B7398, data->frames[next].v, 0x1C, D_800B6A90);
    }
    D_800B72C0.vx = pos->vx - D_800B6E00.vx;
    D_800B72C0.vy = pos->vy - D_800B6E00.vy;
    D_800B72C0.vz = pos->vz - D_800B6E00.vz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    D_800B6C98.vx = rot->vx;
    D_800B6C98.vz = rot->vz;
    D_800B6C98.vy = rot->vy + 0x800;
    scl.vy = anim->height;
    func_8002702C(&D_800B6C98, &D_801F77C8);
    ScaleMatrix(&D_801F77C8, &scl);
    MulMatrix0(&D_80169F78, &D_801F77C8, &D_801F9644);
    SetRotMatrix(&D_801F9644);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    RotTrans(&D_800B67D0, &a, &D_800B7198);
    depth = a.vz;
    D_800B6F30 = a.vz >> 5;
    RotTransPers(&D_800B67D0, (s32 *)&D_800B72E8, &D_800B6A90, &D_800B7198);
    if (D_800B72E8.vy < -0x80 || D_800B72E8.vy > 0x320) {
        func_80048E64();
        return 2;
    }
    if (D_800B6F30 <= 0 || (D_800B7198 & 0xFFFFE000)) {
        func_80048E64();
        return 1;
    }
    if (D_800B6F30 > 6000) {
        func_80048E64();
        return 3;
    }
    D_800B6F30 -= 8;
    if (D_800B6F30 <= 0) {
        D_800B6F30 = 1;
    }
    if (D_800B72E8.vx < -0x80 || D_800B72E8.vx > D_800B70E8 + 0x80) {
        func_80048E64();
        return 2;
    }
    if (D_800B72E8.vx < -0x20 || D_800B72E8.vx > D_800B70E8 + 0x20) {
        ret = 4;
    } else if (D_800B72E8.vx < 0x20 || D_800B72E8.vx > D_800B70E8 - 0x20) {
        ret = 5;
    } else {
        ret = 6;
    }
    if ((u8 *)D_800B7140 - D_800B70A8 > 0xD1BF) {
        func_80048E64();
        goto end;
    }
    D_800B7140 = (void *)func_80024F60((s32)D_800B7140);
    if (fade == -1) {
        D_800B6B80 = D_800B7140;
        D_800B7140 = D_800B6B80 + 7;
        ClearOTagR(D_800B6B80, 6);
        AddPrims(D_800B7018, D_800B6B80 + 5, D_800B6B80);
    } else {
        D_800B6B80 = D_800B7140;
        D_800B7140 = D_800B6B80 + 7;
        ClearOTagR(D_800B6B80, 6);
        AddPrims(D_800B7018 + D_800B6F30, D_800B6B80 + 5, D_800B6B80);
        func_80048E64();
    }
    p = D_800B7140;
    if (fade == -1) {
        fade = 0xFFF;
    }
    col[0] = fade >> 5;
    col[1] = fade >> 5;
    col[2] = fade >> 5;
    relyaw = -rot->vy - D_800B6E92;
    wy = (relyaw + 0x400) & 0x7FF;
    i = ((0x800 - data->frames[frame].heading - relyaw + 0x80) >> 8) & 0xF;
    headTex = D_80094B54[i] * 60;
    mirror = D_80094B64[i];
    scale = (D_800B71C0 << 16) / a.vz;
    center.vx = D_800B70E8 >> 1;
    center.vy = D_800B71C8 >> 1;
    sn = D_800982E4[(rot->vy + 0x400) & 0xFFF];
    cs = D_800982E4[(rot->vy + 0x800) & 0xFFF];
    bone = D_80094B94[anim->body];
    shift = 16;
    if (D_800B6F00->unkE != 0) {
        bone = (Unk80035A18_Bone *)D_8009402C;
    }
    if (bone != (Unk80035A18_Bone *)D_80094198 && fade > 8000) {
        bone = (Unk80035A18_Bone *)D_80093EC0;
    }
    for (; bone->v[0] != (SVECTOR *)-1; bone++) {
        switch ((s16)(bone->type - 1)) {
        case 1:
            q = p;
            RotTrans(&((SVECTOR *)D_800B7398)[4], &c, &D_800B7198);
            RotTrans(&((SVECTOR *)D_800B7398)[8], &a, &D_800B7198);
            dx2 = c.vx - a.vx;
            dy2 = c.vy - a.vy;
            RotTrans((SVECTOR *)D_800B7398, &a, &D_800B7198);
            RotTrans(&((SVECTOR *)D_800B7398)[1], &b, &D_800B7198);
            func_80025D44(&((SVECTOR *)D_800B7398)[13].vx, &((SVECTOR *)D_800B7398)[12].vx, 0x1130, &D_800B72E8.vx);
            p++;
            RotTrans(&D_800B72E8, &b, &D_800B7198);
            if (b.vz == 0) {
                break;
            }
            a.vx = D_800B71C0 * b.vx / b.vz + center.vx;
            a.vy = D_800B71C0 * b.vy / b.vz + center.vy;
            func_80025D44(&((SVECTOR *)D_800B7398)[13].vx, &((SVECTOR *)D_800B7398)[12].vx, 0x658, &D_800B72E8.vx);
            RotTrans(&D_800B72E8, &b, &D_800B7198);
            if (b.vz == 0) {
                break;
            }
            b.vx = D_800B71C0 * b.vx / b.vz + center.vx;
            b.vy = D_800B71C0 * b.vy / b.vz + center.vy;
            func_80025D44(&((SVECTOR *)D_800B7398)[13].vx, &((SVECTOR *)D_800B7398)[12].vx, 0, &D_800B72E8.vx);
            RotTrans(&D_800B72E8, &c, &D_800B7198);
            if (c.vz == 0) {
                break;
            }
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            c.vx = D_800B71C0 * c.vx / c.vz + center.vx;
            c.vy = D_800B71C0 * c.vy / c.vz + center.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (anim->width * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            w2 = SquareRoot0(dx2 * dx2 + dy2 * dy2);
            w2 = (w2 * 0x9C8) >> 12;
            if (w2 < 64) {
                w2 = 64;
            }
            if (w2 > 90) {
                w2 = 90;
            }
            w = (w2 * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            fx = dx * w / len;
            fy = dy * w / len;
            q->x0 = a.vx - WIDE(fy);
            q->y0 = fx + a.vy;
            q->x1 = a.vx + WIDE(fy);
            q->y1 = a.vy - fx;
            p->x0 = q->x2 = b.vx - WIDE(ey);
            p->y0 = q->y2 = b.vy + ex;
            p->x1 = q->x3 = b.vx + WIDE(ey);
            p->y1 = q->y3 = b.vy - ex;
            fy = (fy * 0xE74) >> 12;
            p->x2 = c.vx - WIDE(fy);
            fx = (fx * 0xE74) >> 12;
            p->y2 = fx + c.vy;
            p->x3 = c.vx + WIDE(fy);
            p->y3 = c.vy - fx;
            tex = TEX_AT(D_8015EB78, anim->shirtTex);
            *(u32 *)&q->u0 = *(u32 *)&tex->u0;
            *(u32 *)&q->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&q->u2 = *(u16 *)&tex->u2;
            *(u16 *)&q->u3 = *(u16 *)&tex->u3;
            tex = TEX_AT(D_8015EB78 + 2, anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&q->r0 = *(u32 *)col;
            SetPolyFT4(q);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(D_800B6B80 + 2, p++);
            relyaw &= 0xFFF;
            if (relyaw > 0x1A8 && relyaw < 0xE58) {
                if (anim->overlayTex != 0) {
                    lo = relyaw - 0x258;
                    if (lo < 0x400) {
                        lo = 0x400;
                    }
                    t0 = (((D_800982E4[-lo & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                    lo = relyaw + 0x258;
                    if (lo > 0xC00) {
                        lo = 0xC00;
                    }
                    t1 = (((D_800982E4[-lo & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                    p->x0 = func_80072734(q->x0, q->x1, t0);
                    p->y0 = func_80072734(q->y0, q->y1, t0);
                    p->x1 = func_80072734(q->x0, q->x1, t1);
                    p->y1 = func_80072734(q->y0, q->y1, t1);
                    p->x2 = func_80072734(q->x2, q->x3, t0);
                    p->y2 = func_80072734(q->y2, q->y3, t0);
                    p->x3 = func_80072734(q->x2, q->x3, t1);
                    p->y3 = func_80072734(q->y2, q->y3, t1);
                    tex = TEX_AT(D_8015EB78, anim->overlayTex);
                    *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                    *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
                    *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                    *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                    *(u32 *)&p->r0 = *(u32 *)col;
                    SetPolyFT4(p);
                    AddPrim(D_800B6B80 + 2, p++);
                }
            }
            AddPrim(D_800B6B80 + 2, q);
            break;
        case 4:
            RotTrans(bone->v[0], &a, &D_800B7198);
            RotTrans(bone->v[1], &b, &D_800B7198);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((D_800982E4[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800B71C0 * a.vx / a.vz + center.vx;
            ay = D_800B71C0 * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = D_800B71C0 * b.vx / b.vz + center.vx;
            by = D_800B71C0 * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            p->y3 = by - ex;
            p->y2 = by + ex;
            p->x0 = ax - ey;
            p->x1 = ax + ey;
            p->x3 = bx + ey;
            p->x2 = bx - ey;
            tex = TEX_AT(TEX_AT(D_8015EB78, bone->tex), anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(D_800B6B80 + D_800B6F30, p++);
            break;
        case 5:
            RotTrans(bone->v[0], &a, &D_800B7198);
            RotTrans(bone->v[1], &b, &D_800B7198);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                D_800B6F30 = 3;
                break;
            }
            w = ((bone->width + ((D_800982E4[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800B71C0 * a.vx / a.vz + center.vx;
            ay = D_800B71C0 * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = D_800B71C0 * b.vx / b.vz + center.vx;
            by = D_800B71C0 * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            k = (ex * 0x1CB) >> 9;
            p->y3 = by - k;
            p->y2 = by + k;
            m = WIDE(ey);
            p->x0 = ax - m;
            p->x1 = ax + m;
            m = (ey * 0x1CB) >> 9;
            m = WIDE(m);
            p->x3 = bx + m;
            p->x2 = bx - m;
            tex = TEX_AT(TEX_AT(D_8015EB78, bone->tex), anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if ((u32)D_800B6F30 < headZ) {
                D_800B6F30 = 3;
            } else {
                D_800B6F30 = 4;
            }
            AddPrim(D_800B6B80 + D_800B6F30, p++);
            break;
        case 13:
            RotTrans(bone->v[0], &D_801D99B4, &D_800B7198);
            RotTrans(bone->v[1], &D_8015EB68, &D_800B7198);
            dx = D_8015EB68.vx - D_801D99B4.vx;
            dy = D_8015EB68.vy - D_801D99B4.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                D_800B6F30 = 0;
                break;
            }
            w = ((bone->width + ((D_800982E4[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (D_801D99B4.vz == 0) {
                break;
            }
            ax = D_800B71C0 * D_801D99B4.vx / D_801D99B4.vz + center.vx;
            ay = D_800B71C0 * D_801D99B4.vy / D_801D99B4.vz + center.vy;
            if (D_8015EB68.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            RotTransPers(bone->v[1], (s32 *)&D_800B72E8, &D_800B7198, &D_800B6A90);
            p->x0 = ax + WIDE(ey - ex);
            p->y0 = (ay - ex) - ey;
            p->x1 = ax + WIDE(-ey - ex);
            p->y1 = (ay + ex) - ey;
            p->x2 = D_800B72E8.vx + WIDE(ey + ex);
            p->y2 = ey + (D_800B72E8.vy - ex);
            p->x3 = D_800B72E8.vx + WIDE(-ey + ex);
            p->y3 = ey + (ex + D_800B72E8.vy);
            tex = TEX_AT(TEX_AT(D_8015EB78, bone->tex), anim->shirtTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            D_800B6F30 = D_8015EB68.vz + 0x20;
            if ((u32)D_800B6F30 < headZ2) {
                D_800B6F30 = 0;
            } else {
                D_800B6F30 = 5;
            }
            AddPrim(D_800B6B80 + D_800B6F30, p++);
            break;
        case 12:
            RotTrans(bone->v[0], &D_801D99B4, &D_800B7198);
            RotTrans(bone->v[1], &D_800BD758, &D_800B7198);
            dx = D_800BD758.vx - D_801D99B4.vx;
            dy = D_800BD758.vy - D_801D99B4.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                D_800B6F30 = 0;
                break;
            }
            w = ((bone->width + ((D_800982E4[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (D_801D99B4.vz == 0) {
                break;
            }
            ax = D_800B71C0 * D_801D99B4.vx / D_801D99B4.vz + center.vx;
            ay = D_800B71C0 * D_801D99B4.vy / D_801D99B4.vz + center.vy;
            if (D_800BD758.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            RotTransPers(bone->v[1], (s32 *)&D_800B72E8, &D_800B7198, &D_800B6A90);
            p->x0 = ax + WIDE(ey - ex);
            p->y0 = (ay - ex) - ey;
            p->x1 = ax + WIDE(-ey - ex);
            p->y1 = (ay + ex) - ey;
            p->x2 = D_800B72E8.vx + WIDE(ey + ex);
            p->y2 = ey + (D_800B72E8.vy - ex);
            p->x3 = D_800B72E8.vx + WIDE(-ey + ex);
            p->y3 = ey + (ex + D_800B72E8.vy);
            tex = TEX_AT(TEX_AT(D_8015EB78, bone->tex), anim->shirtTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            D_800B6F30 = D_800BD758.vz + 0x20;
            if ((u32)D_800B6F30 < headZ2) {
                D_800B6F30 = 0;
            } else {
                D_800B6F30 = 5;
            }
            AddPrim(D_800B6B80 + D_800B6F30, p++);
            break;
        case 2:
            RotTrans(bone->v[0], &a, &D_800B7198);
            RotTrans(bone->v[1], &b, &D_800B7198);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (bone->width * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800B71C0 * a.vx / a.vz + center.vx;
            ay = D_800B71C0 * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = D_800B71C0 * b.vx / b.vz + center.vx;
            by = D_800B71C0 * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            k = (ex * 3) >> 2;
            bx += k;
            p->x0 = (ax - ey) - ex;
            p->y0 = (ay + ex) - ey;
            p->x1 = ey + (ax - ex);
            p->y1 = (ay - ey) - ex;
            m = (ey * 3) >> 2;
            p->x3 = m + bx;
            by += m;
            p->y3 = by - k;
            p->x2 = bx - m;
            p->y2 = k + by;
            tex = TEX_AT(D_8015EB78, anim->shoesTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(D_800B6B80 + D_800B6F30, p++);
            break;
        case 0:
            RotTrans(bone->v[0], &a, &D_800B7198);
            RotTrans(bone->v[1], &b, &D_800B7198);
            a.vz = a.vy;
            b.vz = b.vy;
            h = (func_800253D0(&a, &b) & 0xFFF) + 0x200;
            func_80025D44(&((SVECTOR *)D_800B7398)[14].vx, &((SVECTOR *)D_800B7398)[20].vx, 0x800, &D_800B72E8.vx);
            RotTrans(&D_800B72E8, &b, &D_800B7198);
            headZ = b.vz;
            func_80025D44(&((SVECTOR *)D_800B7398)[13].vx, &((SVECTOR *)D_800B7398)[12].vx, 0x1068, &D_800B72E8.vx);
            RotTrans(&D_800B72E8, &b, &D_800B7198);
            headZ2 = b.vz + 0x20;
            if (b.vz == 0) {
                break;
            }
            bx = D_800B71C0 * b.vx / b.vz + center.vx;
            by = D_800B71C0 * b.vy / b.vz + center.vy;
            w = (bone->width * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            {
                s16 s = D_800982E4[h & 0xFFF];
                s16 cc = D_800982E4[(h + 0x400) & 0xFFF];
                s16 rx = (scale * 100) >> shift;
                s16 ry = (scale * 71) >> shift;

                bx -= ((s - cc) * rx) >> 13;
                by += ((s + cc) * ry) >> 13;
                k = (s * rx) >> 12;
                m = (cc * ry) >> 12;
                p->x1 = bx - k;
                p->x2 = bx + k;
                p->y1 = by + m;
                p->y2 = by - m;
                k = (cc * rx) >> 12;
                p->x3 = bx - k;
                p->x0 = bx + k;
                m = (s * ry) >> 12;
                p->y3 = by - m;
                p->y0 = by + m;
            }
            if (D_800B6F00->unk10 != 0) {
                *(u32 *)&p->u0 = *(u32 *)&D_8015EB78[47].u0;
                *(u32 *)&p->u1 = ((TexWords *)D_8015EB78)[47].uv1c;
                *(u16 *)&p->u2 = ((TexWords *)D_8015EB78)[47].uv2;
                *(u16 *)&p->u3 = ((TexWords *)D_8015EB78)[47].uv3;
            } else {
                if (anim->unk15 != 0 && (u16)headTex < 180) {
                    tex = TEX_AT(D_8015EB78 + 9, anim->headTex);
                } else {
                    tex = TEX_AT(TEX_AT(D_8015EB78, headTex), anim->headTex);
                }
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            }
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if (mirror != 0) {
                p->u0 ^= 0x1F;
                p->u1 ^= 0x1F;
                p->u2 ^= 0x1F;
                p->u3 ^= 0x1F;
            }
            AddPrim(D_800B6B80 + 1, p++);
            break;
        case 6:
            RotTrans(bone->v[0], &a, &D_800B7198);
            RotTrans(bone->v[1], &b, &D_800B7198);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                D_800B6F30 = 0;
                break;
            }
            w = ((bone->width + ((D_800982E4[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800B71C0 * a.vx / a.vz + center.vx;
            ay = D_800B71C0 * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = D_800B71C0 * b.vx / b.vz + center.vx;
            by = D_800B71C0 * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->x2 = bx + WIDE(ey + ex);
            p->y2 = ey + (by - ex);
            p->x3 = bx + WIDE(ex - ey);
            p->y3 = ey + (by + ex);
            k = (ex * 0x271) >> 9;
            m = (ey * 0x271) >> 9;
            p->x0 = ax + WIDE(m - k);
            p->y0 = (ay - k) - m;
            p->x1 = ax + WIDE(-m - k);
            p->y1 = (ay + k) - m;
            if (p->y0 < p->y1) {
                ys[n++] = p->y0;
            } else {
                ys[n++] = p->y1;
            }
            tex = TEX_AT(TEX_AT(D_8015EB78, bone->tex), anim->shirtTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            D_800B6F30 = (s16)func_8003594C(a.vz, b.vz);
            if ((u32)D_800B6F30 < headZ2) {
                D_800B6F30 = 0;
            } else {
                D_800B6F30 = 5;
            }
            AddPrim(D_800B6B80 + D_800B6F30, p++);
            break;
        case 8:
            q = p;
            RotTrans(&((SVECTOR *)D_800B7398)[4], &c, &D_800B7198);
            RotTrans(&((SVECTOR *)D_800B7398)[8], &a, &D_800B7198);
            dx2 = c.vx - a.vx;
            dy2 = c.vy - a.vy;
            RotTrans((SVECTOR *)D_800B7398, &a, &D_800B7198);
            RotTrans(&((SVECTOR *)D_800B7398)[1], &b, &D_800B7198);
            func_80025D44(&((SVECTOR *)D_800B7398)[13].vx, &((SVECTOR *)D_800B7398)[12].vx, 0x1130, &D_800B72E8.vx);
            p++;
            RotTrans(&D_800B72E8, &b, &D_800B7198);
            if (b.vz == 0) {
                break;
            }
            a.vx = D_800B71C0 * b.vx / b.vz + center.vx;
            a.vy = D_800B71C0 * b.vy / b.vz + center.vy;
            func_80025D44(&((SVECTOR *)D_800B7398)[13].vx, &((SVECTOR *)D_800B7398)[12].vx, 0x658, &D_800B72E8.vx);
            RotTrans(&D_800B72E8, &b, &D_800B7198);
            if (b.vz == 0) {
                break;
            }
            b.vx = D_800B71C0 * b.vx / b.vz + center.vx;
            b.vy = D_800B71C0 * b.vy / b.vz + center.vy;
            func_80025D44(&((SVECTOR *)D_800B7398)[13].vx, &((SVECTOR *)D_800B7398)[12].vx, -0x9F4, &D_800B72E8.vx);
            RotTrans(&D_800B72E8, &c, &D_800B7198);
            if (c.vz == 0) {
                break;
            }
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            c.vx = D_800B71C0 * c.vx / c.vz + center.vx;
            c.vy = D_800B71C0 * c.vy / c.vz + center.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (anim->width * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            w2 = SquareRoot0(dx2 * dx2 + dy2 * dy2);
            w2 = (w2 * 0x800) >> 12;
            if (w2 < 64) {
                w2 = 64;
            }
            if (w2 > 90) {
                w2 = 90;
            }
            w = (w2 * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            fx = dx * w / len;
            fy = dy * w / len;
            q->x0 = a.vx - WIDE(fy);
            q->y0 = fx + a.vy;
            q->x1 = a.vx + WIDE(fy);
            q->y1 = a.vy - fx;
            p->x0 = q->x2 = b.vx - WIDE(ey);
            p->y0 = q->y2 = b.vy + ex;
            p->x1 = q->x3 = b.vx + WIDE(ey);
            p->y1 = q->y3 = b.vy - ex;
            fy = (fy * 0x271) >> 9;
            p->x2 = c.vx - WIDE(fy);
            fx = (fx * 0x271) >> 9;
            p->y2 = fx + c.vy;
            p->x3 = c.vx + WIDE(fy);
            p->y3 = c.vy - fx;
            tex = TEX_AT(D_8015EB78, anim->shirtTex);
            *(u32 *)&q->u0 = *(u32 *)&tex->u0;
            *(u32 *)&q->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&q->u2 = *(u16 *)&tex->u2;
            *(u16 *)&q->u3 = *(u16 *)&tex->u3;
            tex = TEX_AT(D_8015EB78 + 1, anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&q->r0 = *(u32 *)col;
            SetPolyFT4(q);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(D_800B6B80 + 2, p++);
            relyaw &= 0xFFF;
            if (relyaw > 0x1A8 && relyaw < 0xE58) {
                if (anim->overlayTex != 0) {
                    lo = relyaw - 0x258;
                    if (lo < 0x400) {
                        lo = 0x400;
                    }
                    t0 = (((D_800982E4[-lo & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                    lo = relyaw + 0x258;
                    if (lo > 0xC00) {
                        lo = 0xC00;
                    }
                    t1 = (((D_800982E4[-lo & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                    p->x0 = func_80072734(q->x0, q->x1, t0);
                    p->y0 = func_80072734(q->y0, q->y1, t0);
                    p->x1 = func_80072734(q->x0, q->x1, t1);
                    p->y1 = func_80072734(q->y0, q->y1, t1);
                    p->x2 = func_80072734((p - 1)->x2, (p - 1)->x3, t0);
                    p->y2 = func_80072734((p - 1)->y2, (p - 1)->y3, t0);
                    p->x3 = func_80072734((p - 1)->x2, (p - 1)->x3, t1);
                    p->y3 = func_80072734((p - 1)->y2, (p - 1)->y3, t1);
                    tex = TEX_AT(D_8015EB78, anim->overlayTex);
                    *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                    *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
                    *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                    *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                    *(u32 *)&p->r0 = *(u32 *)col;
                    SetPolyFT4(p);
                    AddPrim(D_800B6B80 + 2, p++);
                }
            }
            AddPrim(D_800B6B80 + 2, q);
            break;
        case 9:
            RotTrans(bone->v[0], &a, &D_800B7198);
            RotTrans(bone->v[1], &b, &D_800B7198);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                D_800B6F30 = 4;
                break;
            }
            w = ((bone->width + ((D_800982E4[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800B71C0 * a.vx / a.vz + center.vx;
            ay = D_800B71C0 * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = D_800B71C0 * b.vx / b.vz + center.vx;
            by = D_800B71C0 * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            k = (ex * 0x2AF80) >> 18;
            p->y3 = by - k;
            p->y2 = by + k;
            m = WIDE(ey);
            p->x0 = ax - m;
            p->x1 = ax + m;
            m = (ey * 0x2AF8) >> 12;
            m = WIDE(m);
            p->x3 = bx + m;
            p->x2 = bx - m;
            tex = TEX_AT(TEX_AT(D_8015EB78, bone->tex), anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if ((u32)D_800B6F30 < headZ) {
                D_800B6F30 = 3;
            } else {
                D_800B6F30 = 4;
            }
            AddPrim(D_800B6B80 + D_800B6F30, p++);
            break;
        case 10:
            RotTrans(bone->v[0], &a, &D_800B7198);
            RotTrans(bone->v[1], &b, &D_800B7198);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                D_800B6F30 = 3;
                break;
            }
            w = ((bone->width + ((D_800982E4[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800B71C0 * a.vx / a.vz + center.vx;
            ay = D_800B71C0 * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = D_800B71C0 * b.vx / b.vz + center.vx;
            by = D_800B71C0 * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            k = (ex * 0x177) >> 8;
            p->y3 = by - k;
            p->y2 = by + k;
            m = WIDE(ey);
            p->x0 = ax - m;
            p->x1 = ax + m;
            m = (ey * 0x177) >> 8;
            m = WIDE(m);
            p->x3 = bx + m;
            p->x2 = bx - m;
            tex = TEX_AT(D_8015EB78 + 1, anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if ((u32)D_800B6F30 < headZ) {
                D_800B6F30 = 3;
            } else {
                D_800B6F30 = 4;
            }
            AddPrim(D_800B6B80 + D_800B6F30, p++);
            break;
        case 11:
            q = p;
            RotTrans(&((SVECTOR *)D_800B7398)[4], &c, &D_800B7198);
            RotTrans(&((SVECTOR *)D_800B7398)[8], &a, &D_800B7198);
            dx2 = c.vx - a.vx;
            dy2 = c.vy - a.vy;
            RotTrans((SVECTOR *)D_800B7398, &a, &D_800B7198);
            RotTrans(&((SVECTOR *)D_800B7398)[1], &b, &D_800B7198);
            func_80025D44(&((SVECTOR *)D_800B7398)[13].vx, &((SVECTOR *)D_800B7398)[12].vx, 0x1130, &D_800B72E8.vx);
            p++;
            RotTrans(&D_800B72E8, &b, &D_800B7198);
            if (b.vz == 0) {
                break;
            }
            a.vx = D_800B71C0 * b.vx / b.vz + center.vx;
            a.vy = D_800B71C0 * b.vy / b.vz + center.vy;
            func_80025D44(&((SVECTOR *)D_800B7398)[13].vx, &((SVECTOR *)D_800B7398)[12].vx, 0x200, &D_800B72E8.vx);
            RotTrans(&D_800B72E8, &b, &D_800B7198);
            if (b.vz == 0) {
                break;
            }
            b.vx = D_800B71C0 * b.vx / b.vz + center.vx;
            b.vy = D_800B71C0 * b.vy / b.vz + center.vy;
            func_80025D44(&((SVECTOR *)D_800B7398)[13].vx, &((SVECTOR *)D_800B7398)[12].vx, 0, &D_800B72E8.vx);
            RotTrans(&D_800B72E8, &c, &D_800B7198);
            if (c.vz == 0) {
                break;
            }
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            c.vx = D_800B71C0 * c.vx / c.vz + center.vx;
            c.vy = D_800B71C0 * c.vy / c.vz + center.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (anim->width * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            w2 = SquareRoot0(dx2 * dx2 + dy2 * dy2);
            w2 = (w2 * 0x800) >> 12;
            if (w2 < 64) {
                w2 = 64;
            }
            if (w2 > 90) {
                w2 = 90;
            }
            w = (w2 * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            fx = dx * w / len;
            fy = dy * w / len;
            q->x0 = a.vx - WIDE(fy);
            q->y0 = fx + a.vy;
            q->x1 = a.vx + WIDE(fy);
            q->y1 = a.vy - fx;
            q->x2 = b.vx - WIDE(fy);
            k = ex >> 1;
            q->y2 = k + b.vy;
            q->x3 = b.vx + WIDE(fy);
            q->y3 = b.vy - k;
            func_80025D44(&((SVECTOR *)D_800B7398)[13].vx, &((SVECTOR *)D_800B7398)[12].vx, 0x658, &D_800B72E8.vx);
            RotTrans(&D_800B72E8, &b, &D_800B7198);
            if (b.vz == 0) {
                break;
            }
            b.vx = D_800B71C0 * b.vx / b.vz + center.vx;
            b.vy = D_800B71C0 * b.vy / b.vz + center.vy;
            p->x0 = b.vx - WIDE(ey);
            p->y0 = ex + b.vy;
            p->x1 = b.vx + WIDE(ey);
            p->y1 = b.vy - ex;
            p->x2 = c.vx - WIDE(fy);
            p->y2 = fx + c.vy;
            p->x3 = c.vx + WIDE(fy);
            p->y3 = c.vy - fx;
            tex = TEX_AT(D_8015EB78, anim->shirtTex);
            *(u32 *)&q->u0 = *(u32 *)&tex->u0;
            *(u32 *)&q->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&q->u2 = *(u16 *)&tex->u2;
            *(u16 *)&q->u3 = *(u16 *)&tex->u3;
            tex = TEX_AT(D_8015EB78 + 2, anim->legsTex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&q->r0 = *(u32 *)col;
            SetPolyFT4(q);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            r = p++;
            relyaw &= 0xFFF;
            if (relyaw > 0x1A8 && relyaw < 0xE58) {
                if (anim->overlayTex != 0) {
                    lo = relyaw - 0x258;
                    if (lo < 0x400) {
                        lo = 0x400;
                    }
                    t0 = (((D_800982E4[-lo & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                    lo = relyaw + 0x258;
                    if (lo > 0xC00) {
                        lo = 0xC00;
                    }
                    t1 = (((D_800982E4[-lo & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                    p->x0 = func_80072734(q->x0, q->x1, t0);
                    p->y0 = func_80072734(q->y0, q->y1, t0);
                    p->x1 = func_80072734(q->x0, q->x1, t1);
                    p->y1 = func_80072734(q->y0, q->y1, t1);
                    p->x2 = func_80072734(q->x2, q->x3, t0);
                    p->y2 = func_80072734(q->y2, q->y3, t0);
                    p->x3 = func_80072734(q->x2, q->x3, t1);
                    p->y3 = func_80072734(q->y2, q->y3, t1);
                    tex = TEX_AT(D_8015EB78, anim->overlayTex);
                    *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                    *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
                    *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                    *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                    *(u32 *)&p->r0 = *(u32 *)col;
                    SetPolyFT4(p);
                    AddPrim(D_800B6B80 + 2, p++);
                }
            }
            AddPrim(D_800B6B80 + 2, q);
            AddPrim(D_800B6B80 + 2, r);
            break;
        case 14:
            RotTrans(bone->v[0], &a, &D_800B7198);
            RotTrans(bone->v[1], &b, &D_800B7198);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (bone->width * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800B71C0 * a.vx / a.vz + center.vx;
            ay = D_800B71C0 * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = D_800B71C0 * b.vx / b.vz + center.vx;
            by = D_800B71C0 * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->x0 = (ax - ey) - ex;
            p->y0 = (ay + ex) - ey;
            p->x1 = ey + (ax - ex);
            p->y1 = (ay - ey) - ex;
            p->x3 = ey + (bx + ex);
            p->y3 = (by + ey) - ex;
            p->x2 = (bx + ex) - ey;
            p->y2 = ex + (by + ey);
            func_80035974(func_800754C8(4), (Unk80035974 *)p);
            SetPolyFT4(p);
            tex = &D_8015EB78[67];
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            lo = 0x80;
            p->r0 = lo;
            p->g0 = lo;
            p->b0 = lo;
            SetSemiTrans(p, 1);
            AddPrim(D_800B6B80 + 3, p++);
            ex = (ex * 0x177) >> 7;
            ey = (ey * 0x177) >> 7;
            bx = (ax + bx) >> 1;
            by = (ay + by) >> 1;
            p->x0 = (ax - ey) - ex;
            p->y0 = (ay + ex) - ey;
            p->x1 = ey + (ax - ex);
            p->y1 = (ay - ey) - ex;
            p->x3 = ey + (bx + ex);
            p->y3 = (by + ey) - ex;
            p->x2 = (bx + ex) - ey;
            p->y2 = ex + (by + ey);
            func_80035974(func_800754C8(4), (Unk80035974 *)p);
            tex = tex - 60;
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            SetPolyFT4(p);
            lo = func_800754C8(0x30) + 0x30;
            p->r0 = lo;
            p->g0 = lo;
            p->b0 = lo;
            SetSemiTrans(p, 1);
            AddPrim(D_800B6B80 + 2, p++);
            ex = (ex + ey) >> 1;
            lo = func_800754C8(0xFD0) + 0x1000;
            p->x0 = ax - ex;
            p->x1 = ex + ax;
            p->x3 = ex + bx;
            p->x2 = bx - ex;
            p->y0 = ay + ((-ex * lo) >> 12);
            k = (ex * lo) >> 12;
            p->y1 = ay - k;
            p->y3 = by + k;
            p->y2 = by + k;
            tex = tex + 14;
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            SetPolyFT4(p);
            lo = func_800754C8(0x30) + 0x30;
            p->r0 = lo;
            p->g0 = lo;
            p->b0 = lo;
            SetSemiTrans(p, 1);
            AddPrim(D_800B6B80 + 1, p++);
            break;
        case 15:
            RotTrans(bone->v[0], &a, &D_800B7198);
            RotTrans(bone->v[1], &b, &D_800B7198);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (bone->width * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800B71C0 * a.vx / a.vz + center.vx;
            ay = D_800B71C0 * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = D_800B71C0 * b.vx / b.vz + center.vx;
            by = D_800B71C0 * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            k = (ex * 3) >> 2;
            bx += k;
            p->x0 = (ax - ey) - ex;
            p->y0 = (ay + ex) - ey;
            p->x1 = ey + (ax - ex);
            p->y1 = (ay - ey) - ex;
            m = (ey * 3) >> 2;
            p->x3 = m + bx;
            by += m;
            p->y3 = by - k;
            p->x2 = bx - m;
            p->y2 = k + by;
            *(u32 *)&p->u0 = D_8015ECE0;
            *(u32 *)&p->u1 = ((TexWords *)D_8015EB78)[6].uv1c;
            *(u16 *)&p->u2 = ((TexWords *)D_8015EB78)[6].uv2;
            *(u16 *)&p->u3 = ((TexWords *)D_8015EB78)[6].uv3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(D_800B6B80 + 2, p++);
            break;
        case 16:
            RotTrans(bone->v[0], &a, &D_800B7198);
            RotTrans(bone->v[1], &b, &D_800B7198);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (bone->width * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800B71C0 * a.vx / a.vz + center.vx;
            ay = D_800B71C0 * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = D_800B71C0 * b.vx / b.vz + center.vx;
            by = D_800B71C0 * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            k = (ex * 3) >> 2;
            bx += k;
            p->x0 = (ax - ey) - ex;
            p->y0 = (ay + ex) - ey;
            p->x1 = ey + (ax - ex);
            p->y1 = (ay - ey) - ex;
            m = (ey * 3) >> 2;
            p->x3 = m + bx;
            by += m;
            p->y3 = by - k;
            p->x2 = bx - m;
            p->y2 = k + by;
            tex = TEX_AT(D_8015EB78, bone->tex);
            *(u32 *)&p->u0 = *(u32 *)&tex->u0;
            *(u32 *)&p->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&p->u2 = *(u16 *)&tex->u2;
            *(u16 *)&p->u3 = *(u16 *)&tex->u3;
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if (bone->tex == 0xFB4) {
                SetSemiTrans(p, 1);
            }
            AddPrim(D_800B6B80 + 2, p++);
            break;
        }
    }
    if (anim->body == 4) {
        if (shadow == 1) {
            RotTransPers4(&D_80094B74[0], &D_80094B74[1], &D_80094B74[2], &D_80094B74[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3, &D_800B6A90, &D_800B7198);
            *(u32 *)&p->u0 = *(u32 *)&D_8015EB78[66].u0;
            *(u32 *)&p->u1 = ((TexWords *)D_8015EB78)[66].uv1c;
            *(u16 *)&p->u2 = ((TexWords *)D_8015EB78)[66].uv2;
            *(u16 *)&p->u3 = ((TexWords *)D_8015EB78)[66].uv3;
            SetPolyFT4(p);
            SetSemiTrans(p, 1);
            k = func_800754C8(0x40) + 0x10;
            p->r0 = k * 2;
            p->g0 = k;
            p->b0 = k / 2;
            AddPrim(D_800B6B80 + 4, p++);
        }
    } else if (shadow != 0 && D_800B7430 != 7 && depth < 0x2000) {
        for (bone = (Unk80035A18_Bone *)D_800945DC; bone->v[0] != (SVECTOR *)-1; bone++) {
            h = shadow + bone->v[0]->vy;
            D_800B72E8.vx = bone->v[0]->vx + ((h * sn) >> 12);
            D_800B72E8.vz = bone->v[0]->vz + ((h * cs) >> 12);
            D_800B72E8.vy = -shadow;
            RotTrans(&D_800B72E8, &a, &D_800B7198);
            h = shadow + bone->v[1]->vy;
            D_800B72E8.vx = bone->v[1]->vx + ((h * sn) >> 12);
            D_800B72E8.vz = bone->v[1]->vz + ((h * cs) >> 12);
            RotTrans(&D_800B72E8, &b, &D_800B7198);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (u32)(bone->width * scale + 0x80) >> 16;
            if (a.vz == 0) {
                break;
            }
            ax = D_800B71C0 * a.vx / a.vz + center.vx;
            ay = D_800B71C0 * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = D_800B71C0 * b.vx / b.vz + center.vx;
            by = D_800B71C0 * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->x0 = ax + WIDE(ey - ex);
            p->y0 = (ay - ex) - ey;
            p->x1 = ax + WIDE(-ey - ex);
            p->y1 = (ay + ex) - ey;
            p->x2 = bx + WIDE(ey + ex);
            p->y2 = ey + (by - ex);
            p->x3 = bx + WIDE(-ey + ex);
            p->y3 = ey + (by + ex);
            *(u32 *)&p->u0 = D_8015FB2C;
            *(u32 *)&p->u1 = ((TexWords *)D_8015EB78)[67].uv1c;
            *(u16 *)&p->u2 = ((TexWords *)D_8015EB78)[67].uv2;
            *(u16 *)&p->u3 = ((TexWords *)D_8015EB78)[67].uv3;
            *(u32 *)&p->r0 = *(u32 *)&shadowCol;
            SetPolyFT4(p);
            SetSemiTrans(p, 1);
            D_800B6F30 = a.vz >> 5;
            if (D_800B6F30 > 8 && D_800B6F30 < 0x400) {
                AddPrim(D_800B7018 + D_800B6F30, p++);
            }
        }
    }
    D_800B7140 = p;
end:
    return ret;
}
#endif

INCLUDE_SDATA("asm/dh2/nonmatchings/gfx/anim", D_800B6444);

INCLUDE_SDATA("asm/dh2/nonmatchings/gfx/anim", D_800B6448);
