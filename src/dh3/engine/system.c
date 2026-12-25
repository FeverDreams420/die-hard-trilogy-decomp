#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh3/engine/exe_load.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/ui/text.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8[0x10];
} Entry18;

s16 func_80074910(s32);
extern void StopPAD(void);
void func_80072A40(s16 mask);
void *func_80071BB0(void *data, s16 i);
extern s32 GetRCnt(s32 spec);
void func_80073158(void);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/system", D_80086FA0);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/system", D_80086FC4);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/system", D_80086FD8);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/system", D_80086FEC);

Entry18 *D_800B5A40 = (Entry18 *)0x80010000;

extern Entry18 *D_800B5A40;

s32 func_80071B54(s32 i) {
    return D_800B5A40[(s16)i].unk4;
}

s32 func_80071B7C(s32 a, s32 b, s32 t) {
    return (a * (0x1000 - t) + t * b) >> 12;
}

typedef struct {
    s32 offset;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} PackEntry;

typedef struct {
    s32 count;
    PackEntry entries[1];
} Pack;

void *func_80071BB0(void *data, s16 i) {
    Pack *pack = data;
    return (u8 *)pack + pack->entries[i].offset;
}

u32 func_80071BC8(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unk4;
}

s32 func_80071BE0(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unk8;
}

s32 func_80071BF8(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unkC;
}

extern s16 D_800B64AC;

s32 func_80071C10(void) {
    u8 param[16];

    param[0] = 5;
    CdControlB(0xE, param, 0);
    D_800B64AC = CdGetToc(D_801DAA90);
    return -1;
}

extern volatile s16 D_800B5DA4;

void func_80071C58(void) {
    D_800B5DA4 = 20;
}

extern char D_80086FA0[];

void func_80071C6C(void) {
    printf(D_80086FA0);
    ResetGraph(3);
    PadStop();
    StopPAD();
    ResetCallback();
    func_8007B120();
    func_80072E08();
    func_80078304(1);
}

extern volatile s16 D_800B65F4;
extern u32 D_800B639C;
extern s16 D_800B5DCC;
extern volatile s16 D_800B6524;
extern volatile s16 D_800B5FBC;
extern void *D_800B6174;
extern Entry18 *D_800B6584;

void func_80071C6C(void);

extern char D_80086FC4[];
extern char D_80086FD8[];
extern char D_80086FEC[];

void func_80071C58(void);

void func_80071CCC(void) {
    u8 unused[8];
    u8 result[8];
    s16 status;

    if (D_800B6524 != 0) {
        status = CdSync(1, result);
        printf(D_80086FC4, result[0]);
        printf(D_80086FD8, status);
        if (status == 5) {
            D_800B639C = 601;
        } else if (status == 2) {
            ResetCallback();
            CdReadCallback(func_80071C58);
            CdRead(((u32)D_800B5A40[D_800B5FBC].unk4 + 0x7FF) >> 11, D_800B6174, 0x80);
            D_800B6524 = 0;
        }
    }
    if (D_800B5DA4 != 0) {
        D_800B5DA4--;
        if (D_800B5DA4 == 0) {
            func_80072E08();
            D_800B5DCC = 0;
            D_800B604C->func = D_800B657C;
            return;
        }
    }
    if (++D_800B639C >= 601) {
        printf(D_80086FEC);
        D_800B65F4++;
        if (D_800B65F4 >= 4) {
            func_80071C6C();
        }
        D_800B639C = 0;
        D_800B5DA4 = 0;
        ResetCallback();
        CdReadCallback(0);
        if (D_800B5D64 != 0) {
            D_800B6524 = 100;
            D_800B5D64 = 0;
        } else {
            D_800B6524 = 30;
        }
        D_800B6584 = &D_800B5A40[D_800B5FBC];
        func_80077E44();
        CdControl(0x15, (unsigned char *)D_800B6584, 0);
    }
}

void func_80071F48(buf, track)
void *buf;
s16 track;
{
    D_800B6164 = -1;
    D_800B65F4 = 0;
    D_800B639C = 0;
    D_800B5DA4 = 0;
    D_800B5DCC = -1;
    ResetCallback();
    if (D_800B5D64 != 0) {
        D_800B6524 = 100;
        D_800B5D64 = 0;
    } else {
        D_800B6524 = 30;
    }
    D_800B5FBC = track;
    D_800B6174 = buf;
    if (D_800B5A40[track].unk4 == 0) {
        func_80071C6C();
    }
    D_800B6584 = &D_800B5A40[track];
    CdControl(0x15, (unsigned char *)&D_800B5A40[track], 0);
}

extern struct {
    s16 count[3];
    s16 size[3];
    s16 total;
    s16 unkE;
    s32 left;
} D_801DA42C;

extern u8 D_801CA2C8[];
extern u8 *D_801F7AAC[];
extern u8 *D_801F7CAC[];
extern u8 *D_801F7EAC[];
extern u8 D_801F792C[];
extern u8 D_801F79AC[];
extern u8 D_801F7A2C[];

extern struct {
    s16 free[3];
    s16 pad6;
    u8 used[3][0x80];
    u8 *ptr[3][0x80];
} D_801F7924;

extern struct Task D_800B6D18[];
extern struct Task *D_800B623C;
extern s32 D_800B5D9C;
extern s32 D_800B84F4;

void func_80072040(void) {
    s32 left;
    u8 *p;
    s16 i;

    D_801DA42C.count[0] = 0x20;
    D_801DA42C.count[1] = 0x20;
    D_801DA42C.count[2] = 0x10;
    D_801DA42C.size[0] = 0x400;
    D_801DA42C.size[1] = 0x200;
    D_801DA42C.size[2] = 0x100;
    D_801DA42C.unkE = 0x20;
    left = 0x10000;
    p = D_801CA2C8;
    for (i = 0; i < D_801DA42C.count[0]; i++) {
        if (left - D_801DA42C.size[0] < 0) {
            D_801DA42C.count[0] = i;
            break;
        }
        D_801F7AAC[i] = p;
        D_801F792C[i] = 0;
        p += D_801DA42C.size[0];
        left -= D_801DA42C.size[0];
    }
    if (left > 0) {
        for (i = 0; i < D_801DA42C.count[1]; i++) {
            if (left - D_801DA42C.size[1] < 0) {
                D_801DA42C.count[1] = i;
                break;
            }
            D_801F7CAC[i] = p;
            D_801F79AC[i] = 0;
            p += D_801DA42C.size[1];
            left -= D_801DA42C.size[1];
        }
    } else {
        D_801DA42C.count[1] = 0;
    }
    if (left > 0) {
        for (i = 0; ; i++) {
            if (left - D_801DA42C.size[2] < 0) {
                D_801DA42C.count[2] = i;
                break;
            }
            D_801F7EAC[i] = p;
            D_801F7A2C[i] = 0;
            p += D_801DA42C.size[2];
            left -= D_801DA42C.size[2];
        }
        D_801DA42C.count[2] = i;
    } else {
        D_801DA42C.count[2] = 0;
    }
    D_801DA42C.left = left;
    D_800B5D9C = 0;
    D_800B604C = D_800B6D18;
    D_800B6D18[0].pool = 0;
    D_800B6D18[0].slot = 0;
    D_801F792C[0] = 0xFF;
    D_800B623C = &D_800B6D18[1];
    D_800B6D18[0].next = D_800B6D18;
    D_800B6D18[0].prev = D_800B6D18;
    D_801DA42C.total = D_801DA42C.count[0] + D_801DA42C.count[1] + D_801DA42C.count[2];
    D_801F7924.free[0] = D_801DA42C.count[0];
    D_801F7924.free[1] = D_801DA42C.count[1];
    D_801F7924.free[2] = D_801DA42C.count[2];
    D_800B6D18[0].vals = D_801F7AAC[0];
    D_801F7924.free[0] = D_801DA42C.count[0] - 1;
    for (i = 1; i < 0x80; i++) {
        D_800B6D18[i].next = &D_800B6D18[i + 1];
        D_801F80AC[i] = NULL;
    }
    D_800B84F4 = 0;
}

extern struct Task D_801F8874;
extern void (*D_800B6054)();

extern s16 func_8007374C(s16 size, struct Task *t);

struct Task *func_80072374(void (*fn)(), s16 size) {
    struct Task *t;

    if (D_800B623C == NULL) {
        return NULL;
    }
    D_800B6054 = fn;
    D_801F8874.flags = 1;
    if (func_8007374C(size, &D_801F8874) == 0) {
        return NULL;
    }
    t = D_800B623C;
    t->vals = D_801F8874.vals;
    D_800B623C = t->next;
    t->pool = D_801F8874.pool;
    t->slot = D_801F8874.slot;
    t->func = fn;
    t->saved = fn;
    D_800B604C->next->prev = t;
    t->next = D_800B604C->next;
    D_800B604C->next = t;
    t->prev = D_800B604C;
    t->args[0] = D_800B5EFC[0];
    t->args[1] = D_800B5EFC[1];
    t->args[2] = D_800B5EFC[2];
    t->id = D_800B5D9C++;
    t->r = 0xFF;
    t->g = 0xFF;
    t->b = 0xFF;
    t->flags = 1;
    t->cleanup = NULL;
    t->unk2C = 0;
    t->r = 200;
    t->g = 200;
    t->b = 200;
    return t;
}

extern void *D_800B65EC;

Unk8003BA6C_Task *func_800724C4(void (*fn)(), s16 flags, s16 size) {
    struct Task *t;
    s16 f;

    if (D_800B623C == NULL) {
        return NULL;
    }
    D_800B6054 = fn;
    GET_RA(D_800B65EC); // caller address store, see GET_RA in common.h
    D_801F8874.flags = f = flags | 1;
    if (func_8007374C(size, &D_801F8874) == 0) {
        return NULL;
    }
    t = D_800B623C;
    t->vals = D_801F8874.vals;
    D_800B623C = t->next;
    t->pool = D_801F8874.pool;
    t->slot = D_801F8874.slot;
    t->flags = f;
    t->func = fn;
    t->saved = fn;
    D_800B604C->next->prev = t;
    t->next = D_800B604C->next;
    D_800B604C->next = t;
    t->prev = D_800B604C;
    t->args[0] = D_800B5EFC[0];
    t->args[1] = D_800B5EFC[1];
    t->args[2] = D_800B5EFC[2];
    t->id = D_800B5D9C++;
    t->r = 0xFF;
    t->g = 0xFF;
    t->b = 0xFF;
    t->cleanup = NULL;
    t->unk2C = 0;
    t->r = 200;
    t->g = 200;
    t->b = 200;
    return (Unk8003BA6C_Task *)t;
}

struct Task *func_80072624(void (*fn)(), s16 size) {
    struct Task *anchor = D_801F80AC[0];
    struct Task *t;

    if (D_800B623C == NULL) {
        return NULL;
    }
    D_800B6054 = fn;
    D_801F8874.flags = 1;
    if (func_8007374C(size, &D_801F8874) == 0) {
        return NULL;
    }
    t = D_800B623C;
    t->vals = D_801F8874.vals;
    D_800B623C = t->next;
    t->pool = D_801F8874.pool;
    t->slot = D_801F8874.slot;
    t->flags = 1;
    t->func = fn;
    t->saved = fn;
    anchor->next->prev = t;
    t->next = anchor->next;
    anchor->next = t;
    t->prev = anchor;
    t->args[0] = D_800B5EFC[0];
    t->args[1] = D_800B5EFC[1];
    t->args[2] = D_800B5EFC[2];
    t->id = D_800B5D9C++;
    t->cleanup = NULL;
    t->unk2C = 0;
    t->r = 200;
    t->g = 200;
    t->b = 200;
    return t;
}

struct Task *func_80072768(struct Task *parent, void (*fn)(), s16 size) {
    struct Task *t;

    if (D_800B623C == NULL) {
        return NULL;
    }
    D_800B6054 = fn;
    D_801F8874.flags = 1;
    if (func_8007374C(size, &D_801F8874) == 0) {
        return NULL;
    }
    t = D_800B623C;
    t->vals = D_801F8874.vals;
    D_800B623C = t->next;
    t->pool = D_801F8874.pool;
    t->slot = D_801F8874.slot;
    t->func = fn;
    t->saved = fn;
    parent->next->prev = t;
    t->next = parent->next;
    parent->next = t;
    t->prev = parent;
    t->args[0] = D_800B5EFC[0];
    t->args[1] = D_800B5EFC[1];
    t->args[2] = D_800B5EFC[2];
    t->id = D_800B5D9C++;
    t->flags = 1;
    t->unk2C = 0;
    t->cleanup = NULL;
    t->r = 200;
    t->g = 200;
    t->b = 200;
    return t;
}

void func_800728A4(void) {
    struct Task *t;
    struct Task *next;
    s16 i;

    switch (D_800B604C->pool) {
    case -1:
        break;
    case 0:
    case 1:
        D_801F792C[D_800B604C->slot] = 0;
        D_801F7924.free[0]++;
        break;
    case 2:
        D_801F79AC[D_800B604C->slot] = 0;
        D_801F7924.free[1]++;
        break;
    case 3:
        D_801F7A2C[D_800B604C->slot] = 0;
        D_801F7924.free[2]++;
        break;
    }
    D_800B604C->pool = 0xFF;
    D_800B604C->slot = 0xFF;
    D_800B604C->vals = NULL;
    D_800B604C->id = -1;
    i = 0x7F;
    do {
        if (D_801F80AC[i] == D_800B604C) {
            D_801F80AC[i] = NULL;
            break;
        }
    } while (i--);
    t = D_800B604C;
    t->prev->next = t->next;
    t->next->prev = t->prev;
    next = D_800B623C;
    D_800B623C = t;
    t->next = next;
    D_800B604C = t->prev;
}

INCLUDE_DATA("asm/dh3/nonmatchings/engine/system", D_80094174);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/system", D_80096174);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/system", D_800971D4);

void func_80072A40(s16 mask) {
    struct Task *cur = D_800B604C;

    GET_RA(D_800B65EC); // caller address store, see GET_RA in common.h
    for (D_800B604C = cur->next; D_800B604C != cur; D_800B604C = D_800B604C->next) {
        if (mask & D_800B604C->flags) {
            if (D_800B604C->cleanup != NULL) {
                D_800B604C->cleanup();
            }
            func_800728A4();
        }
    }
}

extern s16 D_801DA432[3];

extern void func_80072C70(struct Task *task);

s16 func_80072AF4(s16 size) {
    struct Task *cur = D_800B604C;
    struct Task *t;

    if (D_801DA432[2] >= size) {
        for (t = cur->next; t != cur; t = t->next) {
            if ((t->flags & 0x10) && t->pool == 3) {
                func_80072C70(t);
                return -1;
            }
        }
    }
    if (D_801DA432[1] >= size) {
        for (t = cur->next; t != cur; t = t->next) {
            if ((t->flags & 0x10) && t->pool == 2) {
                func_80072C70(t);
                return -1;
            }
        }
    }
    if (D_801DA432[0] >= size) {
        for (t = cur->next; t != cur; t = t->next) {
            if ((t->flags & 0x10) && t->pool == 1) {
                func_80072C70(t);
                return -1;
            }
        }
    }
    return 0;
}

void func_80072C70(struct Task *task) {
    struct Task *saved = D_800B604C;
    s16 i;

    if (task->cleanup != NULL) {
        task->cleanup();
    }
    i = 0x7F;
    do {
        if (D_801F80AC[i] == task) {
            D_801F80AC[i] = NULL;
            break;
        }
    } while (i-- != 0);
    D_800B604C = task;
    func_800728A4();
    D_800B604C = saved;
}

extern void func_80072040(void);
extern void func_80073138(void);

extern s16 D_800B5F3C;
extern s16 D_800B5E3C;
extern s32 D_800B651C;
extern u16 D_800B5F14;
extern struct Task *D_800B6214;

void func_80072D08(void) {
    func_80072040();
    D_800B5F3C = 0;
    D_800B5E3C = 0;
    D_800B604C->func = func_80073138;
    while (D_800B5D0C != 10) {
        D_800B651C++;
        D_800B5F14++;
        D_800B604C->func();
        D_800B6214 = D_800B604C;
        D_800B604C = D_800B604C->next;
    }
}

void func_80072DC8(struct Task *task) {
    struct Task *saved = D_800B604C;

    D_800B604C = task;
    task->func();
    D_800B604C = saved;
}

void func_80072E08(void) {
    DrawSync(0);
    func_8007F2B4();
    FlushCache();
    func_8007F53C();
}

void func_80072E40(void) {
    func_80084EA8(D_800B5E5C, D_800B5E64 + D_800B6364);
}

extern s16 D_800B629C;
extern s16 D_800B5E14;

void func_80072E78(void) {
    RECT r;

    CdControlB(8, NULL, NULL);
    PadStop();
    func_80072E08();
    D_800B629C = 0;
    D_800B60F4 = 0;
    D_800B5E14 = 0;
    ResetGraph(0);
    SetGraphDebug(0);
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    InitGeom();
    if (D_800B6614->unk178A != 0) {
        D_800B5E64 = 0x78;
    } else {
        D_800B5E64 = 0x80;
    }
    D_800B5E5C = 0xA0;
    func_80072E40();
    D_800B644C = 0x200;
    func_80084D78(0x200);
    r.x = 0;
    r.y = 0;
    r.w = 0x3FF;
    r.h = 0x100;
    ClearImage(&r, 0, 0, 0);
    D_800B5D0C = 0;
    VSync(0);
    SetDispMask(1);
}

extern void func_8007F59C(s32 mode);

extern s16 D_800B62FC;
extern s16 D_800B6314;
extern s16 D_800B63CC;

extern void func_800783A4(void);

void func_80072F8C(void) {
    u8 unused[0x78];
    RECT rect;
    u8 unused2[0x28];

    func_800783A4();
    ResetGraph(0);
    D_800B6394 = 0;
    D_800B62FC = 0;
    D_800B658C = 0;
    ResetCallback();
    func_80072E08();
    D_800B629C = 0;
    D_800B60F4 = 0;
    D_800B5E14 = 0;
    D_800B6614 = (Unk800B6614 *)0x80011000;
    D_800B6314 = 0;
    CdInit();
    CdSetDebug(0);
    func_80071C10();
    SetGraphDebug(0);
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    InitGeom();
    if (D_800B6614->unk178A != 0) {
        D_800B5E5C = 0xA0;
        D_800B5E64 = 0x78;
        func_8007F59C(0);
    } else {
        D_800B5E5C = 0xA0;
        D_800B5E64 = 0x80;
        func_8007F59C(1);
    }
    func_80072E40();
    D_800B644C = 0x200;
    func_80084D78(0x200);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x3FF;
    rect.h = 0x100;
    ClearImage(&rect, 0, 0, 0);
    func_800754D4((Unk800754D4 *)D_8009B5BC, 0);
    func_800757C4();
    D_800B5D0C = 0;
    VSync(0);
    SetDispMask(1);
    func_80072D08();
    func_80078304(D_800B63CC);
}

extern s16 D_800B5FAC;

extern void func_80073384(void);

void func_80073138(void) {
    D_800B5FAC = 0;
    D_800B604C->func = func_80073384;
}

typedef struct {
    DISPENV disp[2];
    DRAWENV draw[2];
    u32 *prim[2];
    u32 *ot[2];
    s16 id;
} Unk80074138;

void func_80073580(void);
void func_8007370C(void);
extern DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);

void func_80073158(void) {
    struct Task *t;
    Unk80074138 *db;

    t = func_80073D98(func_80073580, 5);
    D_801F8100 = (void *)t;
    db = *(Unk80074138 **)((u8 *)t + 0x1C);
    db->prim[0] = (u32 *)D_801DAC20;
    db->prim[1] = (u32 *)D_801E8C20;
    if (D_800B6614->unk178A != 0) {
        SetDefDispEnv(&db->disp[0], 0, 0, 0x13A, 0xF0);
        SetDefDrawEnv(&db->draw[0], 0x140, 0, 0x140, 0xF0);
        SetDefDispEnv(&db->disp[1], 0x140, 0, 0x13A, 0xF0);
        SetDefDrawEnv(&db->draw[1], 0, 0, 0x140, 0xF0);
        db->disp[0].screen.y = 0;
        db->disp[1].screen.y = 0;
        db->disp[0].screen.h = 0xF0;
        db->disp[1].screen.h = 0xF0;
    } else {
        SetDefDrawEnv(&db->draw[0], 0x140, 0, 0x140, 0x100);
        SetDefDrawEnv(&db->draw[1], 0, 0, 0x140, 0x100);
        SetDefDispEnv(&db->disp[1], 0x140, 0, 0x13A, 0x100);
        SetDefDispEnv(&db->disp[0], 0, 0, 0x13A, 0x100);
        db->disp[0].screen.y = 0x12;
        db->disp[1].screen.y = 0x12;
        db->disp[0].screen.h = 0x100;
        db->disp[1].screen.h = 0x100;
    }
    db->draw[0].isbg = 0xFF;
    db->draw[1].isbg = 0xFF;
    db->id = 1;
    db->ot[0] = (u32 *)((Unk8003BA6C_Task *)func_800724C4(func_8007370C, 5, 0x400))->data;
    db->ot[1] = (u32 *)((Unk8003BA6C_Task *)func_800724C4(func_8007370C, 5, 0x400))->data;
    ClearOTagR(db->ot[0], 0xFA);
    ClearOTagR(db->ot[1], 0xFA);
    D_800B62CC = db->ot[0];
    D_800B6334 = D_800B63AC = db->prim[0];
    func_80072DC8((struct Task *)D_801F8100);
}

void func_80073348(void) {
    if (D_800B5D4C == 1) {
        D_800B5D4C = 2;
        func_800728A4();
    }
}

extern void func_80072E78(void);
extern void func_80073714(void);
extern void InitPAD(u8 *bufA, s32 lenA, u8 *bufB, s32 lenB);

extern u8 *D_800B5EBC;
extern u8 *D_800B5EC0;
extern s16 D_800B633C;
extern s16 D_800B6634;
extern s16 D_800B5D8C;
extern s16 D_800B64DC;
extern u32 D_80096174[];
extern u32 D_800971D4[][8];

void func_80073384(void) {
    RECT rect;
    s16 table[7] = {0x24, 0x48, 0x64, 0xB4, 0xD8, 0xFC, 0x120};
    s16 i;

    i = 0;
    func_80072040();
    func_80072E78();
    D_800B5D4C = 0;
    VSync(0);
    DrawSync(0);
    SetDispMask(0);
    ResetGraph(1);
    StopPAD();
    InitPAD((u8 *)0x80012F00, 0x60, (u8 *)0x80012F80, 0x60);
    D_800B5EBC = (u8 *)0x80012F00;
    D_800B5EC0 = (u8 *)0x80012F80;
    StartPAD();
    D_800B633C = 0;
    D_800B6634 = 0;
    D_800B5D8C = 0;
    func_80075308();
    DrawSync(0);
    VSync(0);
    LoadTPage(D_80096174, 0, 0, 0x280, 0, 0x100, 0x100);
    do {
        DrawSync(0);
        VSync(0);
        LoadClut(D_800971D4[i], 0x2C0, i);
        i++;
    } while (i < 7);
    DrawSync(0);
    VSync(0);
    VSync(0);
    SetDispMask(1);
    D_800B64DC = 0;
    D_800B636C = 0x140;
    D_800B645C = 0x100;
    func_80073D98(func_80075270, 4);
    func_80073158();
    D_800B604C->func = func_80073714;
}

void func_80074244(void);

void func_80073580(void) {
    Unk80074138 *db = (Unk80074138 *)D_800B604C->vals;
    s16 n = 20;

    DrawOTag(db->ot[db->id] + 0xF9);
    while (DrawSync(1) != 0) {
        VSync(0);
        if (n-- == 0) {
            D_800B5D0C = 9;
            return;
        }
    }
    func_80074244();
    func_80073F2C();
    D_800B5F64++;
    PutDispEnv(&db->disp[db->id]);
    ClearOTagR(db->ot[db->id], 0xFA);
    D_800B62CC = db->ot[db->id];
    D_800B6334 = D_800B63AC = db->prim[db->id];
    PutDrawEnv(&db->draw[db->id]);
    db->id ^= 1;
    D_800B5EC4 = db->draw[db->id].ofs[0];
}

void func_8007370C(void) {
}

extern void func_8001E470(void);

void func_80073714(void) {
    if (D_800B5FAC != -1) {
        D_800B62F4 = 1;
        D_800B604C->func = func_8001E470;
    }
}

s16 func_8007374C(s16 size, struct Task *t) {
    s16 i;
    s16 freed = 0;

    do {
        if (size == 0) {
            t->vals = NULL;
            t->pool = 0xFF;
            t->slot = 0xFF;
            return -1;
        }
        if (D_801DA42C.size[2] >= size && D_801F7924.free[2] != 0) {
            for (i = 0; i < D_801DA42C.count[2]; i++) {
                if (D_801F7924.used[2][i] == 0) {
                    D_801F7924.used[2][i] = 0xFF;
                    D_801F7924.free[2]--;
                    t->vals = D_801F7924.ptr[2][i];
                    t->pool = 3;
                    t->slot = i;
                    return -1;
                }
            }
        }
        if (D_801DA42C.size[1] >= size && D_801F7924.free[1] != 0) {
            for (i = 0; i < D_801DA42C.count[1]; i++) {
                if (D_801F7924.used[1][i] == 0) {
                    D_801F7924.used[1][i] = 0xFF;
                    D_801F7924.free[1]--;
                    t->vals = D_801F7924.ptr[1][i];
                    t->pool = 2;
                    t->slot = i;
                    return -1;
                }
            }
        }
        if (D_801DA42C.size[0] >= size && D_801F7924.free[0] != 0) {
            for (i = D_801DA42C.count[0] - 1; i > 0; i--) {
                if (D_801F7924.used[0][i] == 0) {
                    D_801F7924.used[0][i] = 0xFF;
                    D_801F7924.free[0]--;
                    t->vals = D_801F7924.ptr[0][i];
                    t->pool = 1;
                    t->slot = i;
                    return -1;
                }
            }
        }
        if (D_800B604C->flags & 0x10) {
            return 0;
        }
        if (!(t->flags & 0x10)) {
            freed = func_80072AF4(size);
            if (freed == 0) {
                break;
            }
            D_800B5F3C++;
        }
    } while (freed);
    D_800B5E3C++;
    return 0;
}

void func_80073AA0(void) {
    s32 left;
    u8 *p;
    s16 i;

    if (D_801DA42C.count[0] < D_801DA42C.unkE) {
        D_801DA42C.count[0] = D_801DA42C.unkE + 1;
    }
    if (D_801DA42C.size[0] & 3) {
        D_801DA42C.size[0] = (D_801DA42C.size[0] + 3) & ~3;
    }
    if (D_801DA42C.size[1] & 3) {
        D_801DA42C.size[1] = (D_801DA42C.size[1] + 3) & ~3;
    }
    if (D_801DA42C.size[2] & 3) {
        D_801DA42C.size[2] = (D_801DA42C.size[2] + 3) & ~3;
    }
    left = 0x10000;
    p = D_801CA2C8;
    left -= D_801DA42C.size[0] * D_801DA42C.unkE;
    p += D_801DA42C.size[0] * D_801DA42C.unkE;
    for (i = 0; i < D_801DA42C.count[0]; i++) {
        if (i >= D_801DA42C.unkE) {
            if (left - D_801DA42C.size[0] < 0) {
                D_801DA42C.count[0] = i;
                break;
            }
            D_801F7AAC[i] = p;
            D_801F792C[i] = 0;
            p += D_801DA42C.size[0];
            left -= D_801DA42C.size[0];
        }
    }
    if (left > 0) {
        for (i = 0; i < D_801DA42C.count[1]; i++) {
            if (left - D_801DA42C.size[1] < 0) {
                D_801DA42C.count[1] = i;
                break;
            }
            D_801F7CAC[i] = p;
            D_801F79AC[i] = 0;
            p += D_801DA42C.size[1];
            left -= D_801DA42C.size[1];
        }
    } else {
        D_801DA42C.count[1] = 0;
    }
    if (left > 0) {
        for (i = 0; ; i++) {
            if (left - D_801DA42C.size[2] < 0) {
                D_801DA42C.count[2] = i;
                break;
            }
            D_801F7EAC[i] = p;
            D_801F7A2C[i] = 0;
            p += D_801DA42C.size[2];
            left -= D_801DA42C.size[2];
        }
        D_801DA42C.count[2] = i;
    } else {
        D_801DA42C.count[2] = 0;
    }
    D_801DA42C.left = left;
    D_801DA42C.total = D_801DA42C.count[0] + D_801DA42C.count[1] + D_801DA42C.count[2];
    D_801F7924.free[2] = D_801DA42C.count[2];
    D_801F7924.free[1] = D_801DA42C.count[1];
    D_801F7924.free[0] = D_801DA42C.count[0] - D_801F7924.free[0];
}

struct Task *func_80073D98(void (*fn)(), s16 flags) {
    struct Task *t;
    struct Task *next;
    s16 found;
    s16 i;

    if (D_800B623C == NULL) {
        return NULL;
    }
    t = D_800B623C;
    if (D_801F7924.free[0] == 0) {
        return NULL;
    }
    found = 0;
    for (i = 1; i < D_801DA42C.unkE; i++) {
        if (D_801F792C[i] == 0) {
            D_801F792C[i] = 0xFF;
            D_801F7924.free[0]--;
            t->vals = D_801F7924.ptr[0][i];
            t->pool = 0;
            t->slot = i;
            found = -1;
            break;
        }
    }
    if (found == 0) {
        return NULL;
    }
    next = D_800B623C->next;
    t->func = fn;
    t->saved = fn;
    D_800B604C->next->prev = t;
    t->next = D_800B604C->next;
    D_800B604C->next = t;
    t->prev = D_800B604C;
    t->args[0] = D_800B5EFC[0];
    t->args[1] = D_800B5EFC[1];
    t->args[2] = D_800B5EFC[2];
    D_800B623C = next;
    t->id = D_800B5D9C++;
    t->r = 0xFF;
    t->g = 0xFF;
    t->b = 0xFF;
    t->flags = flags;
    t->cleanup = NULL;
    return t;
}

typedef struct {
    s32 x;
    s32 y;
} GunSum;

extern volatile s32 D_800B63B4[];
extern volatile s32 D_800B65B4[];
extern volatile s32 D_800B5F7C[];
extern volatile s32 D_800B60DC[];
extern volatile s32 D_800B6224[];
extern DVECTOR D_801F7520[];
extern DVECTOR D_801F7530[];
extern DVECTOR D_8018CB40[];
extern GunSum D_8018CB50;
extern s16 D_800B634C;
extern s16 D_800B5DC4;
extern s16 D_800B5D8C;
u16 func_80077DD0(u16 bits, s16 idx);

void func_80073F2C(void) {
    s16 i = 2;

    while (i--) {
        volatile s32 *press = D_800B5F7C;
        s16 *mode = &D_800B5DC4;
        DVECTOR *pos = &D_801F7520[1];
        GunSum *sum = &D_8018CB50;

        D_800B6284[i] = press[i];
        D_800B63B4[i] = D_800B60DC[i];
        if (mode[i] == 3) {
            D_800B65B4[i] = D_800B63B4[i];
            ((volatile s32 *)D_800B64FC)[i] = D_800B6284[i];
        } else {
            D_800B65B4[i] = func_80077DD0(D_800B63B4[i], D_800B634C);
            ((volatile s32 *)D_800B64FC)[i] = func_80077DD0(D_800B6284[i], D_800B634C);
        }
        press[i] = 0;
        D_800B60DC[i] = 0;
        if (mode[i] == 2) {
            u16 x;
            u16 y;

            x = D_801F7530[i].vx;
            y = D_801F7530[i].vy;
            D_801F7530[i].vx = 0;
            D_801F7530[i].vy = 0;
            D_8018CB40[i].vx = x;
            D_8018CB40[i].vy = y;
        } else if (mode[i] == 4) {
            s32 x;
            s32 y;

            if (D_800B5D8C != 0) {
                x = sum->x / D_800B5D8C;
                y = sum->y / D_800B5D8C;
                sum->x = 0;
                sum->y = 0;
                D_800B5D8C = 0;
                D_800B6634 = -1;
                pos->vx = x;
                pos->vy = y;
            } else {
                D_800B6634 = 0;
            }
        }
    }
    if ((&D_800B5DC4)[0] == 0) {
        (&D_800B5DC4)[1] = 0;
        D_800B6224[1] = 0;
        ((volatile s32 *)D_800B64FC)[1] = 0;
        D_800B65B4[1] = 0;
        D_800B6284[1] = 0;
        ((volatile s32 *)&D_800B5FC4)[1] = 0;
        D_800B63B4[1] = 0;
    }
}

typedef struct {
    u8 status;
    u8 id;
    u16 buttons;
    u8 unk4;
    u8 count;
    struct {
        u16 y;
        u16 x;
    } pos[1];
} GunPacket;

typedef struct {
    u8 b[4];
} Unk800B5A44;

extern Unk800B5A44 D_800B5A44;
extern s16 D_800B5DC4;
extern volatile s32 D_800B6224[];
extern volatile s32 D_800B603C[];
extern volatile s32 D_800B5F7C[];
extern volatile s32 D_800B60DC[];
extern DVECTOR D_801F7520[];
extern DVECTOR D_801F7530[];
extern s16 D_800B6644;
extern s16 D_800B633C;
extern u16 D_8009730E;
extern u16 D_80097300;
extern u16 D_80097314;
extern s16 D_800B634C;
u16 func_80077DD0(u16 bits, s16 idx);

void func_80074244(void) {
    Unk800B5A44 unused = D_800B5A44;
    s16 i = 2;
    s16 n;
    u32 x;
    u32 y;
    s32 dx;
    GunPacket *gun;

    while (i--) {
        s16 *mode = &D_800B5DC4;

        if ((&D_800B5EBC)[i][0] != 0) {
            D_800B6224[i] = 0;
            ((volatile s32 *)&D_800B5FC4)[i] = 0;
            mode[i] = 0;
        } else if ((&D_800B5EBC)[i][1] == 0x31) {
            if (D_800B6644 == 3) {
                D_800B6224[i] = 0;
                ((volatile s32 *)&D_800B5FC4)[i] = 0;
            } else {
                if (mode[i] != 4) {
                    D_800B633C = 1;
                    mode[i] = 4;
                    D_800B6314 = -1;
                } else {
                    gun = (GunPacket *)(&D_800B5EBC)[i];
                    D_800B603C[i] = ((volatile s32 *)&D_800B5FC4)[i];
                    ((volatile s32 *)&D_800B5FC4)[i] = (u16)~gun->buttons;
                    D_800B5F7C[i] |= ~D_800B603C[i] & ((volatile s32 *)&D_800B5FC4)[i];
                    D_800B60DC[i] |= ~((volatile s32 *)&D_800B5FC4)[i] & D_800B603C[i];
                    D_800B6224[i] = ((volatile s32 *)&D_800B5FC4)[i];
                    if (gun->count != 0) {
                        x = 0;
                        y = 0;
                        n = gun->count;
                        while (n--) {
                            x += gun->pos[n].x;
                            y += gun->pos[n].y;
                        }
                        x /= gun->count;
                        y /= gun->count;
                        x -= 140;
                        x = (x << 9) / 1650;
                        if (D_800B6614->unk178A != 0) {
                            y -= 16;
                        } else {
                            y -= 54;
                        }
                        D_8018CB50.x += x;
                        D_8018CB50.y += y;
                        D_800B5D8C++;
                    }
                }
            }
        } else if ((&D_800B5EBC)[i][1] == 0x41) {
            if (mode[i] != 1) {
                D_800B6314 = -1;
                D_80097314 = D_8009730E + D_80097300;
            }
            D_800B603C[i] = ((volatile s32 *)&D_800B5FC4)[i];
            ((volatile s32 *)&D_800B5FC4)[i] = ((&D_800B5EBC)[i][3] + ((&D_800B5EBC)[i][2] << 8)) ^ 0xFFFF;
            D_800B5F7C[i] |= ~D_800B603C[i] & ((volatile s32 *)&D_800B5FC4)[i];
            D_800B60DC[i] |= ~((volatile s32 *)&D_800B5FC4)[i] & D_800B603C[i];
            mode[i] = 1;
            D_800B6224[i] = func_80077DD0(((volatile s32 *)&D_800B5FC4)[i], D_800B634C);
        } else if ((&D_800B5EBC)[i][1] == 0x12) {
            if (D_800B6644 == 3) {
                D_800B6224[i] = 0;
                ((volatile s32 *)&D_800B5FC4)[i] = 0;
            } else {
                if (mode[i] != 2) {
                    D_800B633C = 2;
                    D_801F7520[i].vx = 0x100;
                    D_801F7520[i].vy = 0x78;
                    D_800B6314 = -1;
                }
                mode[i] = 2;
                D_800B603C[i] = ((volatile s32 *)&D_800B5FC4)[i];
                ((volatile s32 *)&D_800B5FC4)[i] = (u8)~(&D_800B5EBC)[i][3];
                D_800B5F7C[i] |= ~D_800B603C[i] & ((volatile s32 *)&D_800B5FC4)[i];
                D_800B60DC[i] |= ~((volatile s32 *)&D_800B5FC4)[i] & D_800B603C[i];
                D_800B6224[i] = ((volatile s32 *)&D_800B5FC4)[i];
                dx = (s8)(&D_800B5EBC)[i][4];
                D_801F7530[i].vx += dx;
                D_801F7520[i].vx += dx;
                dx = (s8)(&D_800B5EBC)[i][5];
                D_801F7530[i].vy += dx;
                D_801F7520[i].vy += dx;
            }
        } else if ((&D_800B5EBC)[i][1] == 0x23) {
            if (D_800B6644 == 2) {
                D_800B6224[i] = 0;
                ((volatile s32 *)&D_800B5FC4)[i] = 0;
            } else {
                if (mode[i] != 3) {
                    D_800B6314 = -1;
                }
                D_800B603C[i] = ((volatile s32 *)&D_800B5FC4)[i];
                ((volatile s32 *)&D_800B5FC4)[i] = ((&D_800B5EBC)[i][3] + ((&D_800B5EBC)[i][2] << 8)) ^ 0xFFFF;
                D_800B5F7C[i] |= ~D_800B603C[i] & ((volatile s32 *)&D_800B5FC4)[i];
                D_800B60DC[i] |= ~((volatile s32 *)&D_800B5FC4)[i] & D_800B603C[i];
                D_800B6224[i] = ((volatile s32 *)&D_800B5FC4)[i];
                mode[i] = 3;
                D_801F7520[0].vx = D_801F7530[0].vx = (&D_800B5EBC)[i][4];
                D_801F7520[1].vx = D_801F7530[1].vx = (&D_800B5EBC)[i][5];
                D_801F7520[2].vx = D_801F7530[2].vx = (&D_800B5EBC)[i][6];
            }
        } else {
            D_800B6224[i] = 0;
            ((volatile s32 *)&D_800B5FC4)[i] = 0;
            mode[i] = 0;
        }
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/system", D_800B5A44);

s16 func_80074910(s32 range) {
    s32 r;

    r = D_800B5F0C = GetRCnt(0xF2000000) * 39 + (s16)range + D_800B5F64 + D_800B5F0C;
    if ((s16)range == 0) {
        return 0;
    }
    if (r < 0) {
        r = -r;
    }
    return (s16)(r % (s16)range);
}

MATRIX *func_800749C0(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_80094174[ax & 0xFFF];
    sy = D_80094174[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_80094174[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_80094174[(az + 0x400) & 0xFFF];
    sz = D_80094174[az & 0xFFF];
    cx = D_80094174[(ax + 0x400) & 0xFFF];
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

void func_80074BF0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_800749C0(rot, &D_801FA428);
    ApplyMatrix(&D_801FA428, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}
