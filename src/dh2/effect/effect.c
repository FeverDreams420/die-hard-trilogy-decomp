#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/unk_801F7548.h"
#include "dh2/vec.h"
#include "dh2/effect/effect.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/game_3DE84.h"
#include "dh2/ui/menu.h"
#include "dh2/ui/text.h"

extern s16 D_800BD994[];
extern s16 D_80169F98[];
s16 func_8002470C(s16 a, s16 b);
s16 func_80024790(s32 v, s32 lim);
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
INCLUDE_ASM("asm/dh2/nonmatchings/effect/effect", func_80032F7C);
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
