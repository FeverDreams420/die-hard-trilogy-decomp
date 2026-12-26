#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_6B424.h"
#include "dh3/gfx/transform.h"

s32 func_80074910(s32);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_6B424", D_800B59E4);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_6B424", D_800B59EC);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_6B424", D_800B59F4);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_6B424", D_800B59FC);

void func_8006B424(void) {
}

void func_8006B42C(void) {
}

void func_8006B434(void) {
}

void func_8006B43C(void) {
}

void func_8006B444(void) {
}

void func_8006B44C(void) {
}

void func_8006B454(void) {
}

void func_8006B45C(void) {
}

void func_8006B464(void) {
}

void func_8006B46C(void) {
}

void func_8006B474(void) {
}

void func_8006B47C(void) {
}

void func_8006B484(void) {
}

void func_8006B48C(s16 id, s32 *box) {
    u8 *m = (u8 *)D_801FAB28[id];
    Unk8005D3DC *q;
    SVECTOR *v;
    s32 t;

    if (m == NULL) {
        D_800B5EFC[0] = id;
        func_80072374(func_8006B47C, 0);
        return;
    }
    box[0] = 0;
    box[1] = 0;
    box[2] = 0;
    for (q = (Unk8005D3DC *)(m + 8); q->unk14 != 0; q++) {
        if ((q->flags & 0x7F) == 0xC || (q->flags & 0x7F) == 0xD) {
            continue;
        }
        v = q->v[0];
        if (v->pad != 0) {
            t = v->vx < 0 ? -v->vx : v->vx;
            if (box[0] < t) {
                box[0] = t;
            }
            t = v->vz < 0 ? -v->vz : v->vz;
            if (box[2] < t) {
                box[2] = t;
            }
            t = v->vy < 0 ? -v->vy : v->vy;
            if (box[1] < t) {
                box[1] = t;
            }
        }
        v = q->v[2];
        if (v->pad != 0) {
            t = v->vx < 0 ? -v->vx : v->vx;
            if (box[0] < t) {
                box[0] = t;
            }
            t = v->vz < 0 ? -v->vz : v->vz;
            if (box[2] < t) {
                box[2] = t;
            }
            t = v->vy < 0 ? -v->vy : v->vy;
            if (box[1] < t) {
                box[1] = t;
            }
        }
    }
    box[0] = (box[0] + 1) << 12;
    box[2] = (box[2] + 1) << 12;
    box[1] = (box[1] + 1) << 12;
}

typedef struct {
    s32 uv0;
    s32 uv1;
    u16 uv2;
    u16 uv3;
    s32 uv1b;
    s32 uv1c;
    s32 pad14[5];
} Unk8006B670_Tex;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 padC;
    SVECTOR v[32];
    s16 size[32];
    s16 shrink[32];
    u8 life[32];
    u8 ang[32];
    s16 stop;
    s16 timer;
    struct Task *parent;
    s32 parentId;
    s16 next;
} Unk8006B670;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
} Unk8006B670_Parent;

extern s16 D_800B605C;
extern s16 D_800B61DC;
extern s16 D_800B66F4;
extern s32 D_800B61CC;
extern s16 D_80094174[];

void func_8006B670(void) {
    Unk8006B670 *p = (Unk8006B670 *)D_800B604C->vals;
    POLY_FT4 *prim = D_800B63AC;
    s16 done = -1;
    s16 draw = -1;
    Unk8006B670_Parent *q;
    VECTOR pos;
    s16 i;
    s16 j;
    s16 n;
    s16 c;
    s16 r;
    s16 a;
    s16 b;
    s32 z;

    if (D_800B61DC != 0) {
        D_800B605C = 0;
        D_801FA648.vx = 0;
        D_801FA648.vz = 0;
        func_800728A4();
        return;
    }
    if (p->timer > 0) {
        p->timer = func_8002881C(p->timer, 0, D_800B56A2);
    }
    if (p->parent->id != p->parentId || p->timer == 0) {
        p->stop = done;
    }
    if (p->parent == D_801F80B0[3] && *(s16 *)((u8 *)D_800B659C + 0x196) == 0) {
        draw = 0;
    }
    if (p->stop == 0) {
        q = (Unk8006B670_Parent *)p->parent->vals;
        D_801FA648.vx = q->pos.vx;
        D_801FA648.vy = q->pos.vy;
        D_801FA648.vz = q->pos.vz;
        D_800B605C = 0x400;
        D_800B66F4 = 2;
    }
    i = 2;
    do {
        if (p->stop == 0) {
            n = p->next;
            D_800B6594.vy = func_80074910(200);
            D_800B6594.vx = func_80074910(100) - 50;
            D_800B6594.vz = func_80074910(250) - 300;
            func_80028310(&q->rot, &D_800B6594, &q->pos, &pos);
            p->v[n].vx = pos.vx - p->x;
            p->v[n].vy = pos.vy - p->y;
            p->v[n].vz = pos.vz - p->z;
            p->life[n] = 8;
            r = func_80074910(32) + 48;
            p->size[n] = r;
            p->shrink[n] = r / 12;
            p->next = (p->next + 1) % 32;
            done = 0;
        }
    } while (i--);
    PushMatrix();
    D_800B6574.vx = p->x - D_801981F4.vx;
    D_800B6574.vy = p->y - D_801981F4.vy;
    D_800B6574.vz = p->z - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    if ((u8 *)D_800B63AC - D_800B6334 > 0xD2FFU) {
        draw = 0;
    }
    if (draw != 0) {
        j = 31;
        do {
            if (p->life[j] != 0) {
                p->life[j]--;
                p->size[j] -= p->shrink[j];
                p->ang[j] += 0x80;
                done = 0;
                if (p->life[j] >= 5) {
                    c = (13 - p->life[j]) * 60;
                } else {
                    c = p->life[j] * 30;
                }
                z = D_800B61CC = RotTransPers(&p->v[j], (s32 *)&prim->x0, &D_800B5CFC, &D_800B642C);
                if (!(D_800B642C & ~0x1FFF) && z > 100 && z < 6000) {
                    *(u32 *)&prim->u0 = ((Unk8006B670_Tex *)D_8018CDD4)[629].uv0;
                    *(u32 *)&prim->u1 = ((Unk8006B670_Tex *)D_8018CDD4)[629].uv1c;
                    *(u16 *)&prim->u2 = ((Unk8006B670_Tex *)D_8018CDD4)[629].uv2;
                    *(u16 *)&prim->u3 = ((Unk8006B670_Tex *)D_8018CDD4)[629].uv3;
                    r = (p->size[j] << 8) / z;
                    a = r * D_80094174[p->ang[j]] >> 12;
                    b = r * D_80094174[p->ang[j] | 0x400] >> 12;
                    prim->x1 = a + prim->x0;
                    prim->y1 = prim->y0 + b / 2;
                    prim->x2 = prim->x0 - a;
                    prim->y2 = prim->y0 - b / 2;
                    prim->y3 = prim->y0 - a / 2;
                    prim->y0 = prim->y0 + a / 2;
                    prim->x3 = b + prim->x0;
                    prim->x0 = prim->x0 - b;
                    SetPolyFT4(prim);
                    SetShadeTex(prim, 0);
                    SetSemiTrans(prim, 1);
                    prim->r0 = c;
                    prim->g0 = c;
                    prim->b0 = c;
                    AddPrim(D_800B62CC + ((D_800B61CC - 100) >> 3), prim++);
                }
            }
        } while (j--);
        D_800B63AC = prim;
    }
    PopMatrix();
    if (done != 0) {
        func_800728A4();
    }
}

typedef struct {
    u8 pad0[0x10];
    s32 x;
    s32 y;
    s32 z;
} Unk8006CB7CParent;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[0x184];
    u8 unk190[16];
    u8 pad1A0[0x10];
    u8 unk1B0[16];
    u8 pad1C0[0x10];
    s16 unk1D0;
    s16 unk1D2;
    struct Task *parent;
    s32 parentId;
    s16 unk1DC;
} Unk8006BCF8;

void func_8006B670(void);

void func_8006BCF8(struct Task *parent, s32 arg1) {
    struct Task *t;
    Unk8006BCF8 *p;
    Unk8006CB7CParent *q;
    s16 i;

    t = func_80072768(parent, func_8006B670, 0x1E0);
    i = 15;
    if (t != NULL) {
        p = (Unk8006BCF8 *)t->vals;
        p->parent = parent;
        p->parentId = parent->id;
        p->unk1D2 = arg1;
        t->flags = 0x31;
        do {
            p->unk190[i] = 0;
            p->unk1B0[i] = func_80074910(0x1000);
        } while (i--);
        p->unk1D0 = 0;
        p->unk1DC = 0;
        q = (Unk8006CB7CParent *)parent->vals;
        p->x = q->x;
        p->y = q->y;
        p->z = q->z;
    }
}

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 padC;
    u16 tex;
    u8 pad12[0x12];
    SVECTOR a[16][2];
    SVECTOR b[16][2];
    s16 cur;
    s16 life[16];
    s16 stop;
    s16 timer;
    s16 pad24A;
    s16 yoff;
    u8 speed;
    u8 pad24F[3];
    u8 vel[16][2];
    u8 pad272[2];
    struct Task *parent;
    s32 parentId;
} Unk8006BDD0;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
} Unk8006BDD0_Parent;

extern s16 D_800B61DC;
extern s32 D_800B61CC;
extern SVECTOR D_800B59E4;
extern SVECTOR D_800B59EC;
extern SVECTOR D_800B59F4;
extern SVECTOR D_800B59FC;

void func_8006BDD0(void) {
    Unk8006BDD0 *p = (Unk8006BDD0 *)D_800B604C->vals;
    POLY_FT4 *prim = D_800B63AC;
    VECTOR pos;
    s16 next;
    s16 done = -1;
    u16 tex = p->tex * 40;
    Unk8006BDD0_Parent *q = (Unk8006BDD0_Parent *)p->parent->vals;
    u8 *t;
    s16 cur;
    s16 i;
    s16 j;
    s16 c;
    s32 z;

    if ((u8 *)prim - D_800B6334 > 0xD2FFU || D_800B61DC != 0) {
        func_800728A4();
        return;
    }
    if (p->timer > 0) {
        p->timer--;
    }
    if (p->parent->id != p->parentId || p->timer == 0) {
        p->stop = done;
    }
    cur = p->cur;
    if (p->stop == 0) {
        func_80028310(&q->rot, &D_800B59E4, &q->pos, &pos);
        p->b[cur][0].vx = pos.vx - p->x;
        p->b[cur][0].vy = pos.vy - p->y;
        p->b[cur][0].vz = pos.vz - p->z;
        func_80028310(&q->rot, &D_800B59F4, &q->pos, &pos);
        p->a[cur][0].vx = pos.vx - p->x;
        p->a[cur][0].vy = pos.vy - p->y + p->yoff;
        p->a[cur][0].vz = pos.vz - p->z;
        func_80028310(&q->rot, &D_800B59EC, &q->pos, &pos);
        p->b[cur][1].vx = pos.vx - p->x;
        p->b[cur][1].vy = pos.vy - p->y;
        p->b[cur][1].vz = pos.vz - p->z;
        func_80028310(&q->rot, &D_800B59FC, &q->pos, &pos);
        p->a[cur][1].vx = pos.vx - p->x;
        p->a[cur][1].vy = pos.vy - p->y + p->yoff;
        p->a[cur][1].vz = pos.vz - p->z;
        p->life[cur] = 14;
        p->vel[cur][0] = p->speed + func_80074910(16);
        p->vel[cur][1] = p->speed + func_80074910(16);
        p->cur = (p->cur + 1) % 16;
        done = 0;
    }
    PushMatrix();
    D_800B6574.vx = p->x - D_801981F4.vx;
    D_800B6574.vy = p->y - D_801981F4.vy;
    D_800B6574.vz = p->z - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    i = 15;
    do {
        p->a[i][0].vy += p->vel[i][0];
        p->a[i][1].vy += p->vel[i][1];
    } while (i--);
    i = 15;
    do {
        next = (cur + 15) % 16;
        if (p->life[cur] != 0 && p->life[next] != 0) {
            j = 1;
            done = 0;
            do {
                p->life[cur]--;
                c = (p->life[cur] << 7) / 14;
                z = D_800B61CC = RotTransPers4(&p->a[next][j], &p->a[cur][j], &p->b[next][j], &p->b[cur][j], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, (s32 *)&prim->x3, &D_800B5CFC, &D_800B642C);
                if (!(D_800B642C & ~0x1FFF) && z > 0x40 && z < 0x1770) {
                    t = (u8 *)D_8018CDD4 + tex;
                    *(u32 *)&prim->u0 = ((u32 *)t)[0];
                    *(u32 *)&prim->u1 = ((u32 *)t)[4];
                    *(u16 *)&prim->u2 = ((u16 *)t)[4];
                    *(u16 *)&prim->u3 = ((u16 *)t)[5];
                    SetPolyFT4(prim);
                    SetShadeTex(prim, 0);
                    SetSemiTrans(prim, 1);
                    prim->r0 = c;
                    prim->g0 = c;
                    prim->b0 = c;
                    AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim++);
                }
            } while (j--);
        }
        cur = next;
    } while (i--);
    D_800B63AC = prim;
    PopMatrix();
    if (done != 0) {
        func_800728A4();
    }
}

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 padC;
    u16 tex;
    u8 pad12[2];
    VECTOR last;
    SVECTOR a[16][2];
    SVECTOR b[16][2];
    s16 cur;
    s16 life[16];
    s16 stop;
    s16 timer;
    u8 pad24A[6];
    s16 idle;
    u8 pad252[0x22];
    struct Task *parent;
    s32 parentId;
} Unk8006C3E8;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
} Unk8006C3E8_Parent;

extern s32 D_800B61CC;
extern SVECTOR D_800B59E4;
extern SVECTOR D_800B59EC;
extern SVECTOR D_800B59F4;
extern SVECTOR D_800B59FC;

void func_8006C3E8(void) {
    Unk8006C3E8 *p = (Unk8006C3E8 *)D_800B604C->vals;
    POLY_FT4 *prim = D_800B63AC;
    Unk8006C3E8_Parent *q = (Unk8006C3E8_Parent *)p->parent->vals;
    VECTOR pos;
    s16 i;
    s16 next;
    s16 done = -1;
    s16 cur;
    s16 j;
    s16 x;
    s16 z;
    s32 otz;
    u16 flags;
    u16 *tex;
    POLY_GT4 *gt;

    if ((u8 *)prim - D_800B6334 > 0xD2FFU) {
        func_800728A4();
        return;
    }
    if (p->timer > 0) {
        p->timer--;
    }
    if (p->parent->id != p->parentId || p->timer == 0) {
        p->stop = done;
    }
    cur = p->cur;
    if (p->stop == 0) {
        func_80028310(&q->rot, &D_800B59E4, &q->pos, &pos);
        p->b[cur][0].vx = pos.vx - p->x;
        p->b[cur][0].vz = pos.vz - p->z;
        p->b[cur][0].vy = func_80028BF0(&pos) - p->y;
        func_80028310(&q->rot, &D_800B59F4, &q->pos, &pos);
        p->a[cur][0].vx = pos.vx - p->x;
        p->a[cur][0].vz = pos.vz - p->z;
        p->a[cur][0].vy = func_80028BF0(&pos) - p->y;
        func_80028310(&q->rot, &D_800B59EC, &q->pos, &pos);
        p->b[cur][1].vx = pos.vx - p->x;
        p->b[cur][1].vz = pos.vz - p->z;
        p->b[cur][1].vy = func_80028BF0(&pos) - p->y;
        func_80028310(&q->rot, &D_800B59FC, &q->pos, &pos);
        p->a[cur][1].vx = pos.vx - p->x;
        p->a[cur][1].vz = pos.vz - p->z;
        p->a[cur][1].vy = func_80028BF0(&pos) - p->y;
        if (D_800B66DC == 9 || D_800B66DC == 3) {
            x = p->b[cur][1].vx;
            z = p->b[cur][1].vz;
            flags = (D_800B62C4[((x >> 12) & 0x3F) + ((z >> 6) & 0x1FC0)].block->cells + (((x & 0xFFF) >> 8) + ((z & 0xFFF) >> 8) * 16))->unk8;
            if ((flags & 0xF000) != 0xD000) {
                p->stop = -1;
            }
        }
        p->life[cur] = 56;
        otz = func_80028A48(&pos, &p->last);
        done = 0;
        if (otz > 0x40) {
            p->cur++;
            p->last.vx = pos.vx;
            p->last.vy = pos.vy;
            p->last.vz = pos.vz;
            p->life[p->cur + 1] = 0;
            if (p->cur == 14) {
                p->stop = -1;
            }
        }
    }
    PushMatrix();
    D_800B6574.vx = p->x - D_801981F4.vx;
    D_800B6574.vy = p->y - D_801981F4.vy;
    D_800B6574.vz = p->z - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    i = 15;
    do {
        next = (cur + 15) % 16;
        if (p->life[cur] != 0 && p->life[next] != 0) {
            j = 1;
            do {
                if (cur == 1 || cur == 13) {
                    gt = (POLY_GT4 *)prim;
                    otz = RotTransPers4(&p->a[next][j], &p->a[cur][j], &p->b[next][j], &p->b[cur][j], (s32 *)&gt->x0, (s32 *)&gt->x1, (s32 *)&gt->x2, (s32 *)&gt->x3, &D_800B5CFC, &D_800B642C);
                    D_800B61CC = otz;
                    if (!(D_800B642C & ~0x1FFF) && otz > 0x40 && otz < 0x1770) {
                        tex = (u16 *)((u8 *)D_8018CDD4 + p->tex);
                        *(u32 *)&gt->u0 = ((u32 *)tex)[0];
                        *(u32 *)&gt->u1 = ((u32 *)tex)[3];
                        *(u16 *)&gt->u2 = tex[4];
                        *(u16 *)&gt->u3 = tex[5];
                        done = 0;
                        SetPolyGT4(gt);
                        if (cur == 1) {
                            gt->r0 = 0;
                            gt->g0 = 0;
                            gt->b0 = 0;
                            gt->r2 = 0;
                            gt->g2 = 0;
                            gt->b2 = 0;
                            gt->r1 = 0x80;
                            gt->g1 = 0x80;
                            gt->b1 = 0x80;
                            gt->r3 = 0x80;
                            gt->g3 = 0x80;
                            gt->b3 = 0x80;
                        } else {
                            gt->r0 = 0x80;
                            gt->g0 = 0x80;
                            gt->b0 = 0x80;
                            gt->r2 = 0x80;
                            gt->g2 = 0x80;
                            gt->b2 = 0x80;
                            gt->r1 = 0;
                            gt->g1 = 0;
                            gt->b1 = 0;
                            gt->r3 = 0;
                            gt->g3 = 0;
                            gt->b3 = 0;
                        }
                        SetSemiTrans(gt, 1);
                        SetShadeTex(gt, 0);
                        AddPrim(D_800B62CC + 0x3F9, gt++);
                        prim = (POLY_FT4 *)gt;
                    }
                } else {
                    otz = RotTransPers4(&p->a[next][j], &p->a[cur][j], &p->b[next][j], &p->b[cur][j], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, (s32 *)&prim->x3, &D_800B5CFC, &D_800B642C);
                    D_800B61CC = otz;
                    if (!(D_800B642C & ~0x1FFF) && otz > 0x40 && otz < 0x1770) {
                        tex = (u16 *)((u8 *)D_8018CDD4 + p->tex);
                        *(u32 *)&prim->u0 = ((u32 *)tex)[0];
                        *(u32 *)&prim->u1 = ((u32 *)tex)[3];
                        *(u16 *)&prim->u2 = tex[4];
                        *(u16 *)&prim->u3 = tex[5];
                        done = 0;
                        SetPolyFT4(prim);
                        SetShadeTex(prim, 1);
                        SetSemiTrans(prim, 1);
                        AddPrim(D_800B62CC + 0x3F9, prim++);
                    }
                }
            } while (j--);
        }
        cur = next;
    } while (i--);
    D_800B63AC = prim;
    PopMatrix();
    if (done != 0) {
        if (p->idle++ >= 31) {
            func_800728A4();
        }
    } else {
        p->idle = 0;
    }
}

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[4];
    s16 unk10;
    s16 pad12;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u8 pad20[0x204];
    s16 unk224;
    s16 unk226[16];
    s16 unk246;
    s16 unk248;
    s16 pad24A;
    s16 unk24C;
    s16 unk24E;
    s16 unk250;
    u8 pad252[0x22];
    struct Task *parent;
    s32 parentId;
} Unk8006CB7C;

extern void func_8006BDD0(void);

void func_8006CB7C(struct Task *parent, s32 arg1) {
    struct Task *t;
    Unk8006CB7C *p;
    Unk8006CB7CParent *q;
    s16 i;

    t = func_80072768(parent, func_8006BDD0, 0x27C);
    if (t != NULL) {
        p = (Unk8006CB7C *)t->vals;
        t->flags = 0x31;
        p->parent = parent;
        p->parentId = parent->id;
        p->unk248 = arg1;
        i = 15;
        do {
            p->unk226[i] = 0;
        } while (i--);
        p->unk246 = 0;
        p->unk224 = 0;
        p->unk10 = 0x263;
        p->unk24C = 0;
        p->unk24E = 8;
        q = (Unk8006CB7CParent *)parent->vals;
        p->x = q->x;
        p->y = q->y;
        p->z = q->z;
    }
}

void func_8006CC48(struct Task *parent, s32 arg1) {
    struct Task *t;
    Unk8006CB7C *p;
    Unk8006CB7CParent *q;
    s16 i;

    t = func_80072768(parent, func_8006BDD0, 0x27C);
    if (t != NULL) {
        p = (Unk8006CB7C *)t->vals;
        t->flags = 0x31;
        p->parent = parent;
        p->parentId = parent->id;
        p->unk248 = arg1;
        i = 15;
        do {
            p->unk226[i] = 0;
        } while (i--);
        p->unk246 = 0;
        p->unk224 = 0;
        p->unk10 = 0x242;
        p->unk24C = 0x20;
        p->unk24E = 0x10;
        q = (Unk8006CB7CParent *)parent->vals;
        p->x = q->x;
        p->y = q->y;
        p->z = q->z;
    }
}

void func_8006C3E8(void);

void func_8006CD18(struct Task *parent, s32 arg1) {
    struct Task *t;
    Unk8006CB7C *p;
    Unk8006CB7CParent *q;
    s16 i;

    if (D_800B66DC != 4 && D_800B66DC != 10) {
        t = func_80072768(parent, func_8006C3E8, 0x27C);
        if (t != NULL) {
            p = (Unk8006CB7C *)t->vals;
            t->flags = 0x31;
            p->parent = parent;
            p->parentId = parent->id;
            p->unk248 = arg1;
            i = 15;
            do {
                p->unk226[i] = 0;
            } while (i--);
            p->unk246 = 0;
            p->unk224 = 0;
            p->unk250 = 0;
            p->unk10 = 0x28;
            q = (Unk8006CB7CParent *)parent->vals;
            p->x = q->x;
            p->y = q->y;
            p->z = q->z;
            p->unk18 = p->y;
            p->unk14 = p->x;
            p->unk1C = p->z;
        }
    }
}

void func_8006CE0C(struct Task *parent, s32 arg1) {
    struct Task *t;
    Unk8006CB7C *p;
    Unk8006CB7CParent *q;
    s16 i;

    t = func_80072768(parent, func_8006C3E8, 0x27C);
    if (t != NULL) {
        p = (Unk8006CB7C *)t->vals;
        t->flags = 0x31;
        p->parent = parent;
        p->parentId = parent->id;
        p->unk248 = arg1;
        i = 15;
        do {
            p->unk226[i] = 0;
        } while (i--);
        p->unk246 = 0;
        p->unk224 = 0;
        p->unk250 = 0;
        p->unk10 = 0x5528;
        q = (Unk8006CB7CParent *)parent->vals;
        p->x = q->x;
        p->y = q->y;
        p->z = q->z;
        p->unk18 = p->y;
        p->unk14 = p->x;
        p->unk1C = p->z;
    }
}

typedef struct {
    s32 uv0;
    s32 uv1;
    u16 uv2;
    u16 uv3;
    s32 uv1b;
    s32 uv1c;
    s32 pad14[5];
} Unk8006CEE4_Tex;

typedef struct {
    s16 r[4][20];
    s16 ang[4][20];
    u8 dir[4][20];
    u8 y2[20];
    u8 y3[20];
    u8 dy2[20];
    u8 dy3[20];
    u8 pad1E0[0x2A];
    s16 frame;
    s16 lap;
    s16 lapFrames;
} Unk8006CEE4;

typedef struct {
    u8 pad0[0x196];
    s16 unk196;
    u8 pad198[0x12];
    s16 unk1AA;
} Unk8006CEE4_Car;

extern s16 D_800B5E6C;
extern s16 D_800B5E7C;
extern s16 D_800B60EC;
extern s16 D_80094174[];

void func_8006CEE4(void) {
    Unk8006CEE4 *p = (Unk8006CEE4 *)D_800B604C->vals;
    POLY_FT4 *prim = D_800B63AC;
    s16 i;
    s16 n;
    u8 dir;

    if ((u8 *)prim - D_800B6334 > 0xD4DFU || ((Unk8006CEE4_Car *)D_800B659C)->unk1AA != 0 || ((Unk8006CEE4_Car *)D_800B659C)->unk196 != 0) {
        func_800728A4();
        return;
    }
    p->frame++;
    D_800B60EC++;
    n = func_80071B7C(0, 20, D_800B6614->unk1788);
    i = p->frame * 4;
    if (n < i) {
        i = n;
    }
    while (i--) {
        dir = p->dir[0][i];
        if (D_800B5E6C > p->ang[0][i] ? dir != 1 : dir != 0) {
            p->ang[0][i] = D_800B5E6C;
        }
        dir = p->dir[1][i];
        if (D_800B5E6C > p->ang[1][i] ? dir != 1 : dir != 0) {
            p->ang[1][i] = D_800B5E6C;
        }
        dir = p->dir[2][i];
        if (D_800B5E6C > p->ang[2][i] ? dir != 1 : dir != 0) {
            p->ang[2][i] = D_800B5E6C;
        }
        dir = p->dir[3][i];
        if (D_800B5E6C > p->ang[3][i] ? dir != 1 : dir != 0) {
            p->ang[3][i] = D_800B5E6C;
        }
        prim->x0 = (D_80094174[p->ang[0][i]] * p->r[0][i] >> 12) + 160;
        prim->y0 = (D_80094174[(p->ang[0][i] + 0x400) & 0xFFF] * p->r[0][i] >> 12) + 255;
        prim->x1 = (D_80094174[p->ang[1][i]] * p->r[1][i] >> 12) + 160;
        prim->y1 = (D_80094174[(p->ang[1][i] + 0x400) & 0xFFF] * p->r[1][i] >> 12) + 255;
        prim->x2 = (D_80094174[p->ang[2][i]] * p->r[2][i] >> 12) + 160;
        prim->y2 = (D_80094174[(p->ang[2][i] + 0x400) & 0xFFF] * p->r[2][i] >> 12) + (p->y2[i] + 255);
        prim->x3 = (D_80094174[p->ang[3][i]] * p->r[3][i] >> 12) + 160;
        prim->y3 = (D_80094174[(p->ang[3][i] + 0x400) & 0xFFF] * p->r[3][i] >> 12) + (p->y3[i] + 255);
        *(u32 *)&prim->u0 = ((Unk8006CEE4_Tex *)D_8018CDD4)[545].uv0;
        *(u32 *)&prim->u1 = ((Unk8006CEE4_Tex *)D_8018CDD4)[545].uv1b;
        *(u16 *)&prim->u2 = ((Unk8006CEE4_Tex *)D_8018CDD4)[545].uv2;
        *(u16 *)&prim->u3 = ((Unk8006CEE4_Tex *)D_8018CDD4)[545].uv3;
        SetPolyFT4(prim);
        SetSemiTrans(prim, 1);
        SetShadeTex(prim, 0);
        prim->r0 = 0x40;
        prim->g0 = 0x40;
        prim->b0 = 0x40;
        AddPrim(D_800B62CC + 3, prim++);
        p->y2[i] += p->dy2[i];
        p->y3[i] += p->dy3[i];
    }
    D_800B63AC = prim;
    if (p->lap != D_800B5E7C) {
        p->lapFrames++;
        p->lap = D_800B5E7C;
        if (p->lapFrames == 2) {
            func_800728A4();
        }
    }
}

typedef struct {
    s16 x0[20];
    s16 x1[20];
    s16 x2[20];
    s16 x3[20];
    s16 y0[20];
    s16 y1[20];
    s16 y2[20];
    s16 y3[20];
    u8 a0[20];
    u8 a1[20];
    u8 a2[20];
    u8 a3[20];
    u8 b0[20];
    u8 b1[20];
    u8 c0[20];
    u8 c1[20];
    s16 unk1E0[20];
    u8 pad208[2];
    s16 unk20A;
    s16 unk20C;
    s16 unk20E;
} Unk8006D474;

extern s16 D_800B5E6C;
extern s16 D_800B5E7C;

void func_8006CEE4(void);

void func_8006D474(void) {
    struct Task *t;
    Unk8006D474 *p;
    s16 i;
    s16 r;
    s16 k;
    s32 x;
    s32 y;

    if ((s16)func_80074910(4) != 0) {
        func_8006723C();
    }
    if (D_800B6614->unk1788 != 0) {
        t = func_80072768(D_801F80B0[3], func_8006CEE4, 0x210);
        D_800B61EC = 2;
        if (t != NULL) {
            t->flags = 0x11;
            p = (Unk8006D474 *)t->vals;
            i = 19;
            do {
                r = func_80074910(0x1000);
                x = func_80071B7C(0x3C, 0x12C, r);
                y = func_80074910(0x800) + 0x400;
                k = func_80071B7C(0x2F8, 0x80, r);
                p->x0[i] = x + (s16)(func_80074910(0x20) + 0x10);
                p->x1[i] = x + (s16)(func_80074910(0x20) + 0x10);
                p->x2[i] = x - (s16)(func_80074910(0x20) + 0x10);
                p->x3[i] = x - (s16)(func_80074910(0x20) + 0x10);
                p->y0[i] = y - func_80074910(k) - 0x20;
                p->y1[i] = y + func_80074910(k) + 0x20;
                p->y2[i] = y - func_80074910(k) - 0x40;
                p->y3[i] = y + func_80074910(k) + 0x40;
                p->a1[i] = p->a0[i] = D_800B5E6C > p->y0[i];
                p->a2[i] = p->a0[i];
                p->a3[i] = p->a0[i];
                p->c0[i] = func_80074910(5);
                p->c1[i] = func_80074910(5);
                p->b0[i] = 0;
                p->b1[i] = 0;
                p->unk1E0[i] = 0;
            } while (i--);
            p->unk20E = 0;
            p->unk20A = 0;
            p->unk20C = D_800B5E7C;
        }
    }
}

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 uv3;
} Unk8006D6A4_Tex;

extern s16 D_800B60EC;
extern s16 D_800B5ECC;
extern Unk8006D6A4_Tex D_80192324;

void func_8006D6A4(void) {
    POLY_FT4 *p;
    SVECTOR unused;
    s32 c, s, cx, sy, x, y;
    s32 a;

    if ((u8 *)D_800B63AC - D_800B6334 > 0xD7D7U) {
        return;
    }
    if (D_800B60EC == 0 && (D_800B5E6C == 0xC00 || D_800B5E6C == 0x400)) {
        return;
    }
    if (D_800B60EC >= 4) {
        D_800B5ECC = 0x5A;
    }
    if (D_800B5E7C > 0) {
        D_800B5E6C += D_800B5ECC * D_800B56A2;
        if (D_800B5E6C > 0xC00) {
            D_800B5E7C = -1;
            D_800B5E6C = 0xC00;
            D_800B5ECC = 0x3C;
        }
    } else {
        D_800B5E6C -= D_800B5ECC * D_800B56A2;
        if (D_800B5E6C < 0x400) {
            D_800B5E7C = 1;
            D_800B5E6C = 0x400;
            D_800B5ECC = 0x3C;
        }
    }
    p = (POLY_FT4 *)D_800B5E0C;
    a = D_800B5E6C * 2;
    c = D_80094174[(D_800B5E6C + 0x400) & 0xFFF];
    s = *(s16 *)((u8 *)D_80094174 + a);
    *(u32 *)&p->u0 = D_80192324.uv0;
    cx = (c * 8) >> 12;
    x = ((s * 0xF0) >> 12) + 160;
    p->x0 = cx + x;
    y = ((c * 0xF0) >> 12) + 255;
    sy = (s * 8) >> 12;
    p->y0 = y - sy;
    p->x1 = x - cx;
    p->y1 = sy + y;
    p->x2 = cx + 160;
    p->y2 = 255 - sy;
    p->x3 = 160 - cx;
    p->y3 = sy + 255;
    *(u32 *)&p->u1 = D_80192324.uv1;
    *(u16 *)&p->u2 = D_80192324.uv2;
    *(u16 *)&p->u3 = D_80192324.uv3;
    D_800B5E0C = (PackedFT4 *)(p + 1);
    AddPrim(D_800B62CC + 3, p);
    D_800B60EC = 0;
}
