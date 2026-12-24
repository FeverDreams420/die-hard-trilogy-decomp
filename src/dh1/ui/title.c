#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/gun.h"
#include "dh1/menu.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/exe_load.h"
#include "dh1/engine/movie.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/cheat.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern char D_8007B574[];
extern u8 D_80087A88[];
extern u8 D_80087B98[];
extern u16 D_8008A808[];
extern char D_800A2C10[];
extern SVECTOR D_800A2C18;
extern SVECTOR D_800A2C20;
extern SVECTOR D_800A2C28;
extern SVECTOR D_800A2C30;
extern s16 D_801C1EE4;
extern s16 D_801C1EE6;
extern s16 D_801C1EE8;
extern s16 D_801C1EEA;
extern s16 D_801C1EFA;
extern s16 D_801C1F02;
extern s16 D_801F97BC;
void func_800688DC(void);
void func_80068DD0(void);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/title", D_80087A88);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/title", D_80087B98);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/title", D_80087CA8);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/title", D_800896A8);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/title", D_8008A708);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/title", D_8008A808);
extern void drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void removeCurrentTask(void);
extern int lerp12(s32 a, s32 b, s32 t);
s16 func_8005543C(void *arg, s32 shadow);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/title", D_8007B574);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", D_800A2C0C);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", D_800A2C10);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", D_800A2C18);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", D_800A2C20);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", D_800A2C28);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", D_800A2C30);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", D_800A2C38);

typedef struct {
    u8 pad0[0x18];
    void *unk18;
    u8 pad1C[0x20];
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 pad46;
    s16 unk48;
} Unk800683E4;

void func_800680A4(void) {
    Unk800683E4 *data = (Unk800683E4 *)gCurTask->vals;
    u16 c = 0;
    s16 hold;
    s16 draw;
    s16 text;
    s16 on;
    POLY_F4 *p;
    s16 h;

    if (D_800A350C->unk178E != 0 && D_800A32AC[0] != 0) {
        D_800A350C->unk178E = 0;
    }
    hold = 0;
    draw = 0;
    on = -1;
    switch (data->unk3C) {
    case 0:
        if (D_800A34FC == 3) {
            data->unk3C++;
            data->unk40 = 0xFF;
            data->unk42 = 0;
            draw = on;
        }
        c = 0xFF;
        break;
    case 1:
        func_80052930(0, -1);
        c = 0xFF;
        draw = on;
        data->unk3C++;
        break;
    case 2:
        data->unk40 -= 8;
        draw = on;
        if (data->unk40 < 0) {
            data->unk40 = 0;
            data->unk3C++;
        }
        c = data->unk40;
        break;
    case 3:
        if (D_800A33EC != 0 || data->unk44 == 0) {
            D_800A30CC = 15;
            D_800A329C = on;
            if (D_800A303C != 0) {
                D_800A2FFC = on;
            }
            func_80052E18(3);
            data->unk3C++;
        } else {
            data->unk44--;
            hold = on;
        }
        break;
    }
    text = on;
    if (text) {
        drawText(160, 105, D_8007B574, 0xA28, 0x800, D_800A2A40, D_800A2A3C);
    }
    if (hold) {
        func_80055EEC(data, 0, 0, 0);
    }
    func_8005543C(data, 0);
    if (draw) {
        p = gNextPrim;
        h = D_800A33C4;
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
        setlen(p, 5);
        setcode(p, 0x2A);
        p->x0 = p->x2 = 0;
        p->y0 = p->y1 = 0;
        p->x1 = p->x3 = 320;
        p->y2 = p->y3 = h;
        addPrim(gCurOt + 0x9FE, p);
        p++;
        SetDrawMode((DR_MODE *)p, 1, 1, GetTPage(0, 2, 0, 0x100), NULL);
        addPrim(gCurOt + 0x9FE, (DR_MODE *)p);
        gNextPrim = (DR_MODE *)p + 1;
    }
}

void func_800683E4(void) {
    Unk800683E4 *data;

    if (D_800A2F0C != 13) {
        removeTasksByFlags(15);
    }
    D_800A30CC = 1;
    D_800A329C = 0;
    data = (Unk800683E4 *)createTask(func_800680A4, 1, 0x4C)->data;
    if (D_800A350C->players[D_800A350C->unk1780].unk4) {
        data->unk18 = D_80087B98;
    } else {
        data->unk18 = D_80087A88;
    }
    func_80054FEC(data);
    D_801F97BC = 0;
    data->unk44 = 600;
    if (D_800A2F0C == 13) {
        D_800A34FC = 0;
        data->unk3C = 0;
        if (gFrameIndex) {
            data->unk48 = 10;
        } else {
            data->unk48 = 11;
        }
    } else {
        data->unk3C = 2;
        data->unk48 = 2;
        data->unk40 = 0xFF;
        func_80052930(0, -1);
        if (!D_800A34BC) {
            data->unk44 = 0;
        }
    }
    D_800A2F0C = 12;
    data->unk3E = 0;
    D_801D2068.unk2E.lives = 0;
}

typedef struct {
    u8 pad0[0x3C];
    s16 state;
} Unk80068540;

void func_80068540(void) {
    Unk80068540 *d = (Unk80068540 *)gCurTask->vals;

    D_800A315C = -1;
    D_800A2EF0 = 0;
    D_800A2F14 = 0;
    d->state = 5;
    if (D_800A307C == 0) {
        if (D_800A303C != 0) {
            D_800A2FFC = -1;
        }
        func_80052E18(3);
    } else {
        D_800A307C = 0;
        func_80052E18(4);
        D_800A33F4 = D_800A307C - 1;
    }
    D_800A30CC = 15;
    func_80068DD0();
}

void func_800685FC(void) {
    struct Player *p = &D_800A350C->players[D_800A350C->unk1780];

    D_800A315C = 0;
    ((Unk80068540 *)gCurTask->vals)->state = 5;
    switch (D_800A307C) {
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        D_800A2EF0 = -1;
        D_800A2F14 = -1;
        break;
    default:
        D_800A2EF0 = 0;
        D_800A2F14 = 0;
        break;
    }
    if (D_800A307C == p->unk4) {
        if (D_800A303C != 0) {
            D_800A2FFC = -1;
        }
        func_80052E18(3);
    } else {
        D_800A307C = p->unk4;
        func_80052E18(4);
        D_800A33F4 = D_800A307C - 1;
    }
    D_801D2068.score = p->unk8 + ((p->unkA & 0xFFF) << 16);
    D_801D2068.unk8[0] = 0;
    D_801D2068.unk8[1] = 0;
    D_801D2068.unk8[2] = 0;
    D_801D2068.unk8[3] = 0;
    D_801D2068.unk2E.unkC = 12;
    D_801D2068.unk2E.unk8 = p->unk6 & 7;
    if (D_801D2068.unk2E.unk8 == 1) {
        D_801D2068.unk2E.unkA = 15;
    } else {
        D_801D2068.unk2E.unkA = 30;
    }
    D_801D2068.unk2E.unk0 = p->unk7 & 7;
    D_801D2068.unk2E.lives = p->unk3 & 7;
    D_801D2068.unk2E.unk10 = p->unk3 >> 3;
    D_801D2068.unk2E.unk12 = p->unk6 >> 3;
    D_801D2068.unk2E.unk14 = p->unk7 >> 3;
    D_800A2F2C = p->unk294;
    D_800A2F74 = p->unk296;
    D_801D2068.unk2E.unkA = p->unk298;
    D_800A30CC = 15;
    if (p->unkA & 0x8000) {
        D_801D2068.unk2E.lives += 8;
    }
    if (p->unkA & 0x4000) {
        D_801D2068.unk2E.unk10 += 0x20;
    }
    if (p->unkA & 0x2000) {
        D_801D2068.unk2E.unk12 += 0x20;
    }
    if (p->unkA & 0x1000) {
        D_801D2068.unk2E.unk14 += 0x20;
    }
    func_80068DD0();
}

typedef struct {
    u8 pad0[0x3C];
    s16 timer;
} Unk800688DC;

void func_800688B4(void) {
    ((Unk800688DC *)gCurTask->vals)->timer = 5;
    gCurTask->func = func_800688DC;
}

void func_800688DC(void) {
    s16 *timer = &((Unk800688DC *)gCurTask->vals)->timer;

    if (*timer != 0) {
        (*timer)--;
        drawText(160, D_800A33C4 >> 1, D_800A2C10, 0x800, 0x400, D_800A2A30, D_800A2A48);
    } else {
        if (D_800A34BC != 0) {
            func_80052DB8();
        }
        closeVblankEvent();
        DrawSync(0);
        VSync(0);
        StopPAD();
        func_80076F04();
        flushICache();
        func_8006B188(1);
    }
}

extern void (*D_8008008C[])(Unk800584A4 *, s32, s32);

void func_800689BC(void) {
    Unk8003BFA8_Entry *e = (Unk8003BFA8_Entry *)D_800A3474;
    Unk800584A4 *p;
    s16 v;
    s32 hi;
    s32 lo;
    s16 i;

    for (i = 0; i < D_800A2F6C; e++, i++) {
        if ((e->used &= 0x3F) == 0 && e->timer != 1) {
            e->timer /= 30;
        }
    }
    for (i = 0; i < D_800A31DC; i++) {
        D_800A3084[i].unkE[0] = 0;
        D_800A3084[i].unkE[1] = 0;
        D_800A3084[i].unkE[2] = 0;
        D_800A3084[i].unkE[3] = 0;
    }
    func_80058788();
    for (i = 0; i < D_800A3074; i++) {
        p = &D_800A3564[i];
        v = p->unk28;
        if (v != -1) {
            hi = (v >> 8) & 0xFF;
            lo = v & 0xFF;
            if (hi >= 0x30) {
                D_8008008C[hi](p, hi, lo);
            }
            D_800A3564[i].unk2A = -1;
            D_800A3564[i].unkA6 = 0;
        }
    }
}

void func_80068BA4(void) {
    s32 *timer = (s32 *)gCurTask->vals;

    if (*timer != 0) {
        (*timer)--;
        drawText(160, D_800A33C4 >> 1, D_800A2C10, 0x800, 0x400, D_800A2A30, D_800A2A48);
    } else {
        if (D_800A34BC != 0) {
            func_80052DB8();
        }
        closeVblankEvent();
        DrawSync(0);
        VSync(0);
        StopPAD();
        func_80076F04();
        flushICache();
        func_8006B188(1);
    }
}

void func_80068C80(void) {
    Unk8003BA6C_Task *task;

    removeTasksByFlags(15);
    task = createTask(func_80068BA4, 1, 4);
    if (task != NULL) {
        *(s32 *)task->data = 0x11;
    }
}

void func_80068CC8(void) {
    s32 *timer = (s32 *)gCurTask->vals;

    if (*timer != 0) {
        (*timer)--;
        drawText(160, D_800A33C4 >> 1, D_800A2C10, 0x800, 0x400, D_800A2A30, D_800A2A48);
    } else {
        closeVblankEvent();
        DrawSync(0);
        VSync(0);
        StopPAD();
        func_80076F04();
        flushICache();
        func_8006B188(5);
    }
}

void func_80068D88(void) {
    Unk8003BA6C_Task *task;

    removeTasksByFlags(15);
    task = createTask(func_80068CC8, 1, 4);
    if (task != NULL) {
        *(s32 *)task->data = 0x11;
    }
}

void func_80068DD0(void) {
    D_801C1ED4[0] = 0;
    D_801C1ED6 = 0;
    D_801C1ED8 = 0;
    D_801C1EDA = 0;
    D_801C1EDC = 0;
    D_801C1EDE = 0;
    D_801C1EE4 = 0;
    D_801C1EE6 = 0;
    D_801C1EE8 = 0;
    D_801C1EEA = 0;
    D_801C1EEC = 0;
    D_801C1EEE = 0;
    D_801C1EF2 = 0;
    D_801C1EF4 = 0;
    D_801C1EF6 = 0;
    D_801C1EF8 = 0;
    D_801C1EFA = 0;
    D_801C1EFC = 0;
    D_801C1EFE = 0;
    D_801C1F00 = 0;
    D_801C1F02 = 0;
}

MATRIX *func_80068E80(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800854C0[ax & 0xFFF];
    sy = D_800854C0[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800854C0[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800854C0[(az + 0x400) & 0xFFF];
    sz = D_800854C0[az & 0xFFF];
    cx = D_800854C0[(ax + 0x400) & 0xFFF];
    m->m[0][0] = -((cy * cz + (s16)(sxsy >> 12) * sz) >> 12);
    m->m[0][1] = -((-cx * sz) >> 12);
    m->m[0][2] = -((-sy * cz + (s16)(sxcy >> 12) * sz) >> 12);
    m->m[1][0] = -((cy * sz - (s16)(sxsy >> 12) * cz) >> 12);
    m->m[1][1] = -((cx * cz) >> 12);
    m->m[1][2] = -((-sy * sz - (s16)(sxcy >> 12) * cz) >> 12);
    m->m[2][1] = sx;
    m->m[2][0] = (u32)(cx * sy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

void func_80069098(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80068E80(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_8006912C(void) {
    D_800A349C.vx = -gCameraPos.vx;
    D_800A349C.vy = -gCameraPos.vy;
    D_800A349C.vz = -gCameraPos.vz;
    func_80068E80(&gCameraRot, &D_801C0B64);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    func_80070C9C(&D_801C0B64, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

typedef struct {
    s16 clipX;
    u8 pad[0xDC26];
} Unk800A8094;
extern Unk800A8094 D_800A8094[];

void func_800691F0(s16 top, s32 bottom) {
    DR_AREA *prim = gNextPrim;
    RECT r;
    u32 *ot;

    r.x = D_800A8094[(s16)(gFrameIndex ^ 1)].clipX;
    r.y = top;
    r.w = 320;
    r.h = bottom - top;
    SetDrawArea(prim, &r);
    ot = gCurOt + 0x9FE;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, prim++);
    }
    gNextPrim = prim;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[6];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk800692B4;

void func_800692B4(void) {
    Unk800692B4 *d = (Unk800692B4 *)gCurTask->vals;
    Unk800692B4_Arg arg;

    func_80070FDC(0x200);
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    if (d->unk10 < 0x1000) {
        d->unk10 += 0x100;
        func_8004C19C(0x1000 - d->unk10);
    }
    if (d->unkC > 0) {
        d->unkC -= 0x400;
        func_80054990(D_80087CA8, &arg);
    } else {
        D_800A2F44 = 3;
        removeCurrentTask();
    }
    func_80070FDC(0x100);
}

void func_8006937C(void) {
    Unk800692B4 *d = (Unk800692B4 *)gCurTask->vals;
    SVECTOR rot = D_800A2C18;
    SVECTOR v = D_800A2C20;
    SVECTOR base = D_800A2C28;
    Unk800692B4_Arg arg;
    SVECTOR unused;
    SVECTOR end = D_800A2C30;

    func_80070FDC(0x200);
    gCameraRot.vz = 0;
    gCameraRot.vy = d->unk2;
    gCameraRot.vx = 0;
    v.vz = -1000;
    v.vy = -40;
    v.vx = 0;
    func_80069098(&gCameraRot, &v, &base, &gCameraPos);
    func_8006912C();
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    func_80054990(D_80087CA8, &arg);
    d->unk10 -= 0x200;
    func_8004C19C(0x1000 - d->unk10);
    if (d->unk10 < 0) {
        D_800A2F44 = 2;
        gCurTask->func = func_800692B4;
        func_80070FDC(0x100);
    }
    func_80070FDC(0x100);
}

typedef struct {
    u8 r, g, b, cd;
} CVECTOR;
extern CVECTOR D_800A2C38;

void func_80069520(void) {
    Unk800692B4 *d = (Unk800692B4 *)gCurTask->vals;
    SVECTOR rot = D_800A2C18;
    SVECTOR v = D_800A2C20;
    SVECTOR base = D_800A2C28;
    Unk800692B4_Arg arg;
    SVECTOR unused;
    SVECTOR end = D_800A2C30;
    CVECTOR col = D_800A2C38;
    s16 t;

    func_80070FDC(0x200);
    gCameraRot.vz = 0;
    gCameraRot.vy = d->unk2;
    gCameraRot.vx = 0;
    t = d->unkA;
    v.vz = lerp12(-1200, -800, t);
    v.vy = lerp12(-120, -40, t);
    v.vz = -2000;
    v.vy = -50;
    v.vx = 0;
    if (d->unkE != 0) {
        d->unkE--;
    } else if (d->unkA < 0x1000) {
        d->unkA += 0x40;
    }
    func_80069098(&gCameraRot, &v, &base, &gCameraPos);
    func_8006912C();
    if (D_800A2F44 == 1) {
        d->unk10 = 0x1000;
        gCurTask->func = func_8006937C;
    }
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    func_80054990(D_80087CA8, &arg);
    func_80070FDC(0x100);
}

typedef struct {
    u8 pad[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk80069728Vals;

typedef struct {
    char str[8];
} Unk80069728Name;

void func_80069728(void) {
    Unk80069728Vals *v = (Unk80069728Vals *)gCurTask->vals;
    Unk80069728Name name = { "d" };

    v->unkC = 0x7210;
    v->unkA = 0;
    v->unkE = 10;
    v->unk10 = 0;
    func_8004C97C((s16 *)name.str);
    func_8004C97C((s16 *)name.str);
    func_8004C97C((s16 *)name.str);
    gCurTask->func = func_80069520;
}

typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 pad0;
    u8 u3, v3;
    u16 pad1;
    u8 unk10[0x10];
    u8 u4, v4;
    u16 tpage2;
    u8 u5, v5;
    u16 tpage3;
    u8 unk28[0x14];
} Unk801C0964;
extern Unk801C0964 D_801C0964[8];

void func_800697C0(void) {
    u16 *clut = D_8008A808;
    s16 i;

    for (i = 0; i < 8; i++) {
        s16 u = (i & 7) << 5;
        s16 v = ((i >> 3) & 7) << 5;

        D_801C0964[i].u0 = u;
        D_801C0964[i].v0 = v;
        D_801C0964[i].u1 = u + 0x1F;
        D_801C0964[i].v1 = v;
        D_801C0964[i].u4 = u + 0x1F;
        D_801C0964[i].v4 = v;
        D_801C0964[i].u5 = u + 0x1F;
        D_801C0964[i].v5 = v;
        D_801C0964[i].u2 = u;
        D_801C0964[i].v2 = v | 0x1F;
        D_801C0964[i].u3 = u + 0x1F;
        D_801C0964[i].v3 = v | 0x1F;
        D_801C0964[i].tpage = GetTPage(0, 0, 0x2C0, 0);
        D_801C0964[i].tpage2 = GetTPage(0, 2, 0x2C0, 0);
        D_801C0964[i].tpage3 = GetTPage(0, 1, 0x2C0, 0);
        D_801C0964[i].clut = GetClut(0x300, *clut++);
    }
}
