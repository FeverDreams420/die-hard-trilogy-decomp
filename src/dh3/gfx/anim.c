#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/gfx/anim.h"
#include "dh3/level/level_setup.h"

s32 func_80074910(s32);
void func_80048B74();
void func_80048C14();
s32 func_8002826C(s32 size);
extern void func_80048830(void *anim, s16 idx);

INCLUDE_RODATA("asm/dh3/nonmatchings/gfx/anim", D_80086D00);

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/anim", D_800B586C);

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/anim", D_800B5874);

extern void func_800472C4(void);

typedef struct {
    u8 pad0[0xA0];
    s16 unkA0;
} Unk80047CAC;

void func_80047CAC(void) {
    ((Unk80047CAC *)D_800B604C->vals)->unkA0 = 0;
    D_800B604C->func = func_800472C4;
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

void func_80047CD4(s16 rot, Unk80035974 *p) {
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

typedef struct {
    SVECTOR v[27];
} Unk80047D78_Frame;

typedef struct {
    s32 unk0;
    s32 count;
    u8 pad8[0x10];
    Unk80047D78_Frame frames[1];
} Unk80047D78;

extern SVECTOR D_800B66C4;

void func_80047D78(s16 idx) {
    Unk80047D78 *anim = (Unk80047D78 *)D_800B66AC[idx].p;
    Unk80047D78_Frame *f;
    s32 dz;
    s32 dx;
    s16 n;
    s16 j;

    dx = 0;
    dz = 0;
    n = anim->count;
    while (n--) {
        f = &anim->frames[n];
        dx += f->v[20].vx - f->v[14].vx;
        dz += f->v[20].vz - f->v[14].vz;
    }
    D_800B66BC.vx = dx / anim->count;
    D_800B66BC.vz = dz / anim->count;
    D_800B66C4.vx = 0;
    D_800B66C4.vz = 0;
    D_800B6594.vy = 0x400 - func_800284CC(&D_800B66BC, &D_800B66C4);
    D_800B6594.vx = 0;
    D_800B6594.vz = 0;
    func_8002CCB4(&D_800B6594, &D_801FA428);
    n = anim->count;
    while (n--) {
        f = &anim->frames[n];
        anim->frames[n].v[26].vx = 0;
        j = 25;
        do {
            ApplyMatrix(&D_801FA428, &f->v[j], &D_801F76D0);
            f->v[j].vx = D_801F76D0.vx;
            f->v[j].vy = D_801F76D0.vy;
            f->v[j].vz = D_801F76D0.vz;
        } while (j--);
        anim->frames[n].v[26].vy = func_800284CC(&f->v[4], &f->v[8]) + 0x400;
    }
}

void func_80047FF8(SVECTOR *a, SVECTOR *b, SVECTOR *out) {
    out->vx = a->vx + b->vx;
    out->vy = a->vy + b->vy;
    out->vz = a->vz + b->vz;
}

typedef struct {
    u8 pad[0x20];
    SVECTOR pt[8];
    u8 pad60[0x78];
} Unk80048038_Ent;

typedef struct {
    u8 pad[4];
    u16 count;
    u8 pad6[0x12];
    Unk80048038_Ent ent[1];
} Unk80048038_Obj;

void func_80048038(s16 id) {
    Unk80048038_Obj *obj = (Unk80048038_Obj *)D_800B66AC[id].p;
    SVECTOR d;
    s16 n = obj->count;

    while (n--) {
        SVECTOR *pt = obj->ent[n].pt;

        func_80029060((s16 *)&pt[0], (s16 *)&pt[1], 0x800, (s16 *)&d);
        func_80029060((s16 *)&pt[0], (s16 *)&d, 0x200, (s16 *)&pt[0]);
        func_80029060((s16 *)&pt[1], (s16 *)&d, 0x200, (s16 *)&pt[1]);
        func_80029060((s16 *)&pt[2], (s16 *)&pt[3], 0x800, (s16 *)&d);
        func_80029060((s16 *)&pt[2], (s16 *)&d, 0x200, (s16 *)&pt[2]);
        func_80029060((s16 *)&pt[4], (s16 *)&pt[5], 0x800, (s16 *)&d);
        func_80029060((s16 *)&pt[4], (s16 *)&d, 0x200, (s16 *)&pt[4]);
        func_80029060((s16 *)&pt[5], (s16 *)&d, 0x200, (s16 *)&pt[5]);
        func_80029060((s16 *)&pt[6], (s16 *)&pt[7], 0x800, (s16 *)&d);
        func_80029060((s16 *)&pt[6], (s16 *)&d, 0x200, (s16 *)&pt[6]);
        func_80029060((s16 *)&pt[0], (s16 *)&pt[4], 0x400, (s16 *)&d);
        d.vx = pt[0].vx - d.vx;
        d.vy = pt[0].vy - d.vy;
        d.vz = pt[0].vz - d.vz;
        func_80047FF8(&d, &pt[0], &pt[0]);
        func_80047FF8(&d, &pt[1], &pt[1]);
        func_80047FF8(&d, &pt[2], &pt[2]);
        func_80047FF8(&d, &pt[3], &pt[3]);
        d.vx = -d.vx;
        d.vy = -d.vy;
        d.vz = -d.vz;
        func_80047FF8(&d, &pt[4], &pt[4]);
        func_80047FF8(&d, &pt[5], &pt[5]);
        func_80047FF8(&d, &pt[6], &pt[6]);
        func_80047FF8(&d, &pt[7], &pt[7]);
        func_80029060((s16 *)&pt[2], (s16 *)&pt[3], 0x800, (s16 *)&d);
        func_80029060((s16 *)&pt[2], (s16 *)&d, 0x400, (s16 *)&pt[2]);
        func_80029060((s16 *)&pt[3], (s16 *)&d, 0x400, (s16 *)&pt[3]);
        func_80029060((s16 *)&pt[6], (s16 *)&pt[7], 0x800, (s16 *)&d);
        func_80029060((s16 *)&pt[6], (s16 *)&d, 0x400, (s16 *)&pt[6]);
        func_80029060((s16 *)&pt[7], (s16 *)&d, 0x400, (s16 *)&pt[7]);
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
} Unk80048360;

extern s32 D_800B663C;

void func_80048360(Unk80048360 *f) {
    s16 i = 0;

    while (f[i].v0 != -1) {
        f[i].v0 = f[i].v0 * 8 + D_800B663C;
        f[i].v1 = f[i].v1 * 8 + D_800B663C;
        f[i].v2 = f[i].v2 * 8 + D_800B663C;
        f[i].unk12 = f[i].unk12 * 40;
        f[i].unk14 = f[i].unk14 * 40;
        f[i].unkC = f[i].unkC * 775 >> 10;
        f[i].unkE = f[i].unkE * 775 >> 10;
        f[i].unk10 = f[i].unk10 * 775 >> 10;
        f[i].unk16 = f[i].unk16;
        f[i].unk18 = f[i].unk18;
        f[i].unk1A = f[i].unk1A;
        i++;
    }
}

extern u8 D_801FA350[];
extern Unk80048360 D_80092C88;
extern Unk80048360 D_80092B1C;
extern Unk80048360 D_80092DF4;
extern Unk80048360 D_80093078;
extern Unk80048360 D_80093024;
extern Unk80048360 D_80092F60;
extern Unk80048360 D_800929B0;

void func_800485EC();

void func_800484A4(void) {
    s32 n;
    Entry16 *e;
    s32 *base;

    if (D_800B60F4 == 0) {
        D_800B60F4 = -1;
        D_800B663C = func_8002826C((s32)D_801FA350);
        func_80048360(&D_80092C88);
        func_80048360(&D_80092B1C);
        func_80048360(&D_80092DF4);
        func_80048360(&D_80093078);
        func_80048360(&D_80093024);
        func_80048360(&D_80092F60);
        func_80048360(&D_800929B0);
        n = D_801C1A34[0];
        D_800B66AC = (Entry16 *)&D_801C1A34[1];
        base = D_801C1A34;
        while (n--) {
            e = D_800B66AC++;
            e->p = (int *)((s32)base + (s32)e->p);
        }
        D_800B66AC = (Entry16 *)&D_801C1A34[1];
        D_800B6544 = 0;
        D_800B62EC = (s32 *)D_801C1A34[0];
        D_800B604C->func = func_800485EC;
    }
}

typedef struct {
    s16 unk0;
} Unk800485EC;

void func_800485EC(void) {
    Unk800485EC *p = (Unk800485EC *)D_800B604C->vals;
    s16 i = 4;

    do {
        func_80047D78(D_800B6544);
        func_80048038(D_800B6544);
        D_800B6544++;
        if (D_800B6544 == (s32)D_800B62EC) {
            p->unk0 = 0;
            func_80071F48(D_800B5E4C, D_800B66DC + 0x13);
            D_800B657C = func_8004FCD8;
            D_800B604C->func = func_80071CCC;
            break;
        }
    } while (i--);
}

void func_800486B4(SVECTOR *pos, SVECTOR *vel, s32 count, s32 scale) {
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
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[4];
    u8 unk2A;
} Unk80048748;

void func_80048748(Unk80048748 *src, Unk80048748 *dst) {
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
    dst->unk2A = src->unk2A;
}

typedef struct {
    u8 pad0[0x1E];
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    u8 pad28[3];
    u8 unk2B;
} Unk80048808;

void func_80048808(Unk80048808 *p) {
    p->unk2B = 0;
    p->unk1E = 0x4920;
    p->unk20 = 0x4A60;
    p->unk22 = 0x4948;
    p->unk24 = 0x4948;
    p->unk26 = 0;
}

void func_80048830(void *anim, s16 idx) {
    Unk80048808 *p = anim;

    idx %= 16;
    if (D_800B61A4->unk1A != 0) {
        func_80048808(p);
        return;
    }
    p->unk2B = D_800928CC[idx].unkA;
    p->unk1E = D_800928CC[idx].unk0 * 40;
    p->unk20 = D_800928CC[idx].unk2 * 40;
    p->unk22 = D_800928CC[idx].unk4 * 40;
    p->unk24 = D_800928CC[idx].unk6 * 40;
    p->unk26 = D_800928CC[idx].unk8 * 40;
}

void func_8004896C(void *obj) {
    Unk80048808 *o = obj;
    s32 r;

    if (D_800B61A4->unk1A != 0) {
        func_80048808(obj);
        return;
    }
    r = (s16)func_80074910(16);
    o->unk2B = D_800928CC[r].unkA;
    if (o->unk2B == 2) {
        o->unk22 = D_800928CC[r].unk4 * 40;
        o->unk1E = D_800928CC[r].unk0 * 40;
    } else {
        o->unk1E = D_800928CC[(s16)func_80074910(16)].unk0 * 40;
        o->unk22 = D_800928CC[(s16)func_80074910(16)].unk4 * 40;
    }
    o->unk20 = D_800928CC[(s16)func_80074910(16)].unk2 * 40;
    o->unk26 = D_800928CC[(s16)func_80074910(16)].unk8 * 40;
    o->unk24 = D_800928CC[(s16)func_80074910(16)].unk6 * 40;
}

void func_80048B74(Unk80048B74 *obj) {
    obj->unk8 = 0;
    obj->unk10 = 0;
    obj->unk4 = 0;
    obj->unk14 = 0;
    obj->unk16 = 0;
    obj->unkC = 0;
    obj->unk1C = 0xFFFF;
    obj->unk28 = 3500;
    obj->unk1A = 0x1000;
    obj->unk0 = obj->unk2 = 0;
    obj->unk2A = 0x40;
    func_8004896C(obj);
}

int func_80048BD0(int i) {
    return (s16)func_80074910(*D_800B66AC[(s16)i].p);
}

void func_80048C14(anim, id, time, arg3, blend)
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
    anim->time = anim->time / D_800B66AC[id].p[2] * D_800B66AC[id].p[2];
    anim->id = id;
    anim->unk6 = arg3;
    if (blend != 0) {
        anim->unk16 = 1;
        anim->unk1A = 0x1000 / blend;
    } else {
        anim->unk16 = 0;
    }
}

void func_80048D08(Anim *anim, s16 id, s16 time, s16 arg3, s16 blend) {
    if ((s16)anim->id != id) {
        func_80048C14(anim, id, time, arg3, blend);
    }
}

typedef struct {
    s32 len;
    s32 pad4;
    s32 step;
} Unk80048D54_Seq;

typedef struct {
    u16 pad0;
    u16 seq;
    u16 pad4;
    u16 speed;
    u8 pad8[4];
    s32 frame;
    u32 blend;
    u16 flags;
    u16 state;
    u16 pad18;
    u16 blendSpeed;
} Unk80048D54_Anim;

s32 func_80048D54(void *obj) {
    Unk80048D54_Anim *a = obj;
    Unk80048D54_Seq *seq = (Unk80048D54_Seq *)D_800B66AC[a->seq].p;
    s16 ret = 0;
    s32 t;

    if (a->state == 2) {
        a->blend += a->blendSpeed * D_800B56A2;
        if (a->blend >= 0x1000) {
            a->state = 0;
            a->blend = 0x1000;
        }
    }
    t = a->speed * D_800B56A2 + a->frame;
    if (a->flags & 1) {
        if (a->speed == 0) {
            ret = -1;
        } else if (t + seq->step * 2 >= seq->len) {
            a->speed = 0;
            ret = -1;
        }
    }
    if (t >= seq->len) {
        ret = -1;
        t -= seq->len;
    }
    if (t < 0) {
        t += seq->len;
    }
    a->frame = t;
    return ret;
}

s32 func_80048E50(s16 a, s16 b) {
    return (a + b - 0x100) >> 6;
}

INCLUDE_ASM("asm/dh3/nonmatchings/gfx/anim", func_80048E70);

INCLUDE_RODATA("asm/dh3/nonmatchings/gfx/anim", jtbl_80086D10);
