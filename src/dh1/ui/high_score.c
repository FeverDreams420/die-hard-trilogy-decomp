#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh1/menu.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/name_entry.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/results.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern char D_8007B48C[];
extern VECTOR D_8007B49C;
extern SVECTOR D_80085370[];
extern RECT D_800A2BBC;
extern s16 D_800A30E4;
void func_80061988();
extern void *D_800A3154;

#ifdef NON_MATCHING
s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
#endif

extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/high_score", D_8007B48C);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/high_score", D_8007B49C);

s16 func_80060C3C(ScoreTable *t, u32 score, char *name) {
    ScoreEntry *e;
    s16 ret = 0;
    s16 prev = -1;
    s16 n = 9;
    s16 cur = t->head;
    s16 i;

    do {
        e = &t->e[cur];
        if (e->score < score) {
            if (name == NULL) {
                return -1;
            }
            strcpy(t->e[t->free].name, name);
            t->e[t->free].score = score;
            t->last = t->free;
            if (prev == -1) {
                t->head = t->free;
                t->e[t->free].next = cur;
            } else {
                t->e[prev].next = t->free;
                t->e[t->free].next = cur;
            }
            ret = -1;
            break;
        }
        prev = cur;
        cur = e->next;
    } while (n--);
    cur = t->head;
    for (i = 0; i < 9; i++) {
        cur = t->e[cur].next;
    }
    t->free = cur;
    return ret;
}

void func_80060DCC(ScoreTable *t, s16 time) {
    s16 *tbl;
    u8 top[3];
    u8 bottom[3];
    s16 n;
    s16 i;
    s16 y0;
    s16 rank;
    s32 h;
    s32 sy;
    ScoreEntry *e;
    s32 score;
    s32 sy2;
    s16 cur;
    s16 a, b;
    s16 y;

    tbl = D_800854C0;
    i = 0;
    rank = 1;
    y0 = lerp12(0x38, 0x10E, time);
    h = (s16)lerp12(0x400, 0x1FA0, time);
    sy = (h * 0x800) >> 12;
    // FAKE: runs once; the extra loop level only sets the register order (y, cur, t)
    while (1) {
        cur = t->head;
        n = 0;
        sy2 = sy;
    loop:
        a = i * 17 + D_800A30DC;
        b = (i + 1) * 17 + D_800A30DC;
        top[0] = ((tbl[(a * 16) & 0xFF0] * 127) >> 12) + 127;
        top[1] = ((tbl[(a * 19) & 0xFFF] * 127) >> 12) + 127;
        top[2] = ((tbl[(a * 6) & 0xFFE] * 127) >> 12) + 127;
        bottom[0] = ((tbl[(b * 16) & 0xFF0] * 127) >> 12) + 127;
        bottom[1] = ((tbl[(b * 19) & 0xFFF] * 127) >> 12) + 127;
        bottom[2] = ((tbl[(b * 6) & 0xFFE] * 127) >> 12) + 127;
        y = y0 + ((h * i << 6) >> 12);
        func_800547B0(0x23, y + 8, rank, 0x753, sy, (int)top, (int)bottom);
        e = &t->e[cur];
        score = e->score;
        func_800546EC(0x5C, y + 8, score, 0x3F7, sy, (int)top, (int)bottom, 8);
        rank++;
        if (cur == t->last && (D_800A30DC & 8)) {
            drawText(0xDA, y + 10, e->name, 0x800, sy, D_800A2A30, D_800A2A30);
        } else {
            drawText(0xDA, y + 10, t->e[cur].name, 0x800, sy2, top, bottom);
        }
        i++;
        cur = t->e[cur].next;
        if (++n < 10)
            goto loop;
        break;
    }
}

/* Task data of the high-score screen. */
typedef struct {
    s16 camAngle;
    s16 camHeight;
    s16 slide;
    s16 targetHeight;
    s16 pad8;
    s16 targetTimer;
    s16 camSpeed;
    s16 settled;
    s16 walkersLeft;
    s16 walkerTimer;
    s16 timeout;
} HighScoreScreen;

void func_80061174(void) {
    HighScoreScreen *d = (HighScoreScreen *)gCurTask->vals;
    RECT unused = D_800A2BBC;
    u8 *p = D_800A350C->players[D_800A350C->currentPlayer].scores;
    s16 y;
    s32 dy;
    s32 x;

    if (d->walkerTimer-- < 0 && d->walkersLeft != 0) {
        func_80061988();
        d->walkerTimer = 2;
        d->walkersLeft--;
    }
    drawText(0xA0, 0x22, D_8007B48C, 0x753, 0x578, D_800A2A54, D_800A2A3C);
    func_80060DCC(p, d->slide);
    d->slide = stepTowards(d->slide, 0, 0x40);
    func_80062F8C(d->camAngle, d->camHeight);
    y = d->camHeight;
    d->camHeight = y + d->camSpeed;
    x = (u16)d->camAngle + 1;
    dy = y - d->camHeight;
    dy >>= 1;
    x += ABS(dy);
    d->camAngle = x;
    if (d->camHeight < 0xC8) {
        d->camHeight = 0xC8;
    }
    if (d->camHeight > d->targetHeight && d->camSpeed >= -0x3F) {
        d->camSpeed--;
    }
    if (d->camHeight < d->targetHeight && d->camSpeed < 0x40) {
        d->camSpeed++;
    }
    if (d->camSpeed == 0 && d->settled == 0) {
        d->settled = -1;
        d->targetHeight = d->camHeight;
    }
    if (d->targetTimer-- < 0) {
        d->targetTimer = randRange(60) + 30;
        d->targetHeight = randRange(3048) + 200;
        d->settled = 0;
    }
    func_800627B8();
    func_8005F92C();
    if (D_800A3114 != 0 && ((gPadPressed[0] & 0x800) || d->timeout-- < 0)) {
        D_800A3114 = 0;
        D_800A2F54 = 6;
        if (D_800A329C != 0) {
            if (gPadPressed[0] & 0x800) {
                D_800A350C->attractMode = 0;
            }
            if (D_800A350C->attractMode != 0) {
                func_80052E18(9);
            } else {
                func_80052E18(7);
            }
        } else if (D_800A319C != 0 && D_800A350C->players[D_800A350C->currentPlayer].percent2 == 100
                   && D_800A350C->players[D_800A350C->currentPlayer].percent3 == D_800A350C->players[D_800A350C->currentPlayer].percent2) {
            func_80052E18(11);
        } else {
            func_80052E18(7);
        }
        func_80050738(D_800A339C);
        D_800A30E4 = -1;
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/high_score", D_800A2BBC);

typedef struct {
    SVECTOR rot;
    u8 pad8[0x16C];
} ScoreWalkerModel;

typedef struct {
    SVECTOR pos;
    u8 pad8[0x24];
    ScoreWalkerModel model;
    Anim anim;
    SVECTOR spin;
    SVECTOR pad1D8;
    SVECTOR carryOffset;
    SVECTOR step;
    u8 pad1F0[0xC];
    struct Task *carrier;
    s32 carrierId;
} ScoreWalker;

void func_80061524(ScoreWalker *obj, s32 unused) {
    obj->step.vx = 0;
    obj->step.vy = 0;
    obj->step.vz = 0x20;
    obj->spin.vx = 0;
    obj->spin.vy = 0;
    obj->spin.vz = 0;
}

void func_80061544(ScoreWalker *obj) {
    s16 id = randRange(0x2E);

    changeAnim(&obj->anim, id, 0, 0xF6, 0x10);
    func_80061524(obj, 0);
    obj->spin.vx = 0;
    obj->spin.vz = 0;
}

void func_800615A0(ScoreWalker *obj) {
    D_800A34B4.vx = 0;
    D_800A34B4.vz = 0;
    D_800A34B4.vy = randRange(0x1000);
    D_800A3544.vx = 0;
    D_800A3544.vz = 0xAF0;
    D_800A3544.vy = 0;
    func_80043E14(&D_800A34B4, &D_800A3544, &D_800A2F04, (SVECTOR *)obj);
    obj->model.rot.vx = 0;
    obj->model.rot.vz = 0;
    obj->model.rot.vy = D_800A34B4.vy + 0x800;
    obj->carrier = 0;
    func_80024D00(&obj->anim);
    setAnim(&obj->anim, 0, 0, 0xF6, 0x10);
    setAnim(&obj->anim, 0, 0, 0xF6, 0x10);
    func_80024B28(&obj->anim, (s16)randRange(D_800A324C));
    func_80061544(obj);
}

void func_800616AC(ScoreWalker *obj) {
    VECTOR tmp;
    s16 saved;
    ScoreWalker *src;

    obj->model.rot.vx += obj->spin.vx;
    obj->model.rot.vy += obj->spin.vy;
    obj->model.rot.vz += obj->spin.vz;
    saved = obj->step.vz;
    if (saved > 0) {
        if (obj->anim.blendState == 0) {
            obj->step.vz = func_80031C58(&obj->anim);
        }
        func_80043E14(&obj->model.rot, &obj->step, (SVECTOR *)obj, (SVECTOR *)obj);
    } else {
        func_80023C7C(&obj->model.rot, &D_801FB868);
        ApplyMatrix(&D_801FB868, &obj->step, &tmp);
        obj->pos.vx += tmp.vx * 3;
        obj->pos.vy += tmp.vy * 3;
        obj->pos.vz += tmp.vz * 3;
    }
    obj->step.vz = saved;
    if (obj->carrier != NULL) {
        if (obj->carrierId == obj->carrier->id) {
            src = (ScoreWalker *)obj->carrier->vals;
            obj->pos.vx = src->pos.vx;
            obj->pos.vy = src->pos.vy;
            obj->pos.vz = src->pos.vz;
            obj->model.rot.vx = src->model.rot.vx;
            obj->model.rot.vy = src->model.rot.vy;
            obj->model.rot.vz = src->model.rot.vz;
            func_80043E14(&obj->model.rot, &obj->carryOffset, (SVECTOR *)obj, (SVECTOR *)obj);
        } else {
            obj->carrier = NULL;
            obj->carrierId = -1;
        }
    }
}

extern void func_80061544(ScoreWalker *obj);
extern void func_800615A0(ScoreWalker *obj);
extern void func_800616AC(ScoreWalker *obj);

void func_80061844(void) {
    ScoreWalker *obj = (ScoreWalker *)gCurTask->vals;
    s16 fade = 0xFFF;
    s16 dist = distanceXZ(&obj->pos, &D_800A2F04);
    s16 n;
    u32 *ot;

    if (dist > 0x9F0) {
        fade = 0x1000 - (dist - 0x9F0) * 16;
        if (fade < 0) {
            fade = 0;
        }
    }
    n = func_8002501C(obj, &obj->model, fade, 0, &obj->anim);
    if (D_800A326C > 8 && n >= 8) {
        ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
        }
    }
    func_800616AC(obj);
    if (advanceAnim(&obj->anim) != 0) {
        func_80061544(obj);
    }
    if (dist > 0xAF1) {
        func_800615A0(obj);
    }
}

void func_80061988(void) {
    struct Task *task;

    task = createTask(func_80061844, 3, 0x298);
    if (task != NULL) {
        func_800615A0((ScoreWalker *)task->vals);
    }
}

void func_800619C8(void) {
    HighScoreScreen *d = (HighScoreScreen *)gCurTask->vals;

    d->slide = 0x1000;
    d->targetTimer = 30;
    d->targetHeight = 1488;
    d->camSpeed = 0;
    d->timeout = 300;
    d->walkersLeft = 20;
    d->walkerTimer = 30;
    func_80061174();
    gCurTask->func = func_80061174;
}

int func_80061A30(short i) {
    return *D_800A353C[i].p - 1;
}

s16 func_80061A58(SVECTOR *pos) {
    s16 dx = pos->vx - D_800A3554;
    s16 dz = pos->vz - D_800A3558;
    s16 dist = SquareRoot0(dx * dx + dz * dz);

    if (dist > 3000) {
        dist = 3000;
    }
    return 0x1000 - dist;
}

/* A character under one letter of the name entry, dropping in or walking off. */
typedef struct {
    Anim anim;
    SVECTOR pos;
    SVECTOR rot;
    s16 speed;
    s16 letter;
    s16 height;
    s16 dist;
    s16 angle;
    s16 delay;
} LetterMan;

/* volatile here but not in name_entry.c: each form is needed to match
 * (docs/tu-map.md). */
extern struct Task *volatile D_801F7D74;

void func_80061AF0(void) {
    LetterMan *p = (LetterMan *)gCurTask->vals;
    s16 fade = func_80061A58(&p->pos);
    NameEntry *owner;
    SVECTOR pos;
    s16 n;
    u32 *ot;

    if (D_801F7D74 != NULL) {
        owner = (NameEntry *)D_801F7D74->vals;
        if (p->delay != 0) {
            p->delay--;
            return;
        }
        pos.vx = p->pos.vx;
        pos.vy = p->pos.vy;
        pos.vz = p->pos.vz;
        pos.vy += p->height;
        SetRotMatrix(&D_801C0B64);
        SetTransMatrix(&D_801C0B64);
        n = func_8002501C(&pos, &p->rot, fade, 0, &p->anim);
        if (D_800A326C > 8 && n >= 8) {
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        func_800620A8(&pos, p->letter + 0x41, -0x200, D_800A3344, 0);
        p->height += p->speed;
        p->speed -= 8;
        if (p->height >= 0) {
            return;
        }
        owner->taken[p->letter] = 0;
    }
    removeCurrentTask();
}

void func_80061C90(s16 arg0, s16 arg1) {
    LetterMan *p;
    s16 n;
    struct Task *task = createTask(func_80061AF0, 1, 0x4C);

    if (task != NULL) {
        p = (LetterMan *)task->vals;
        n = arg0;
        if (arg0 <= 0 || arg0 >= D_800A324C) {
            n = randRange(D_800A324C - 1) + 1;
        }
        func_80024D00(&p->anim);
        setAnim(&p->anim, 0x16, 0, 0xF6, 8);
        setAnim(&p->anim, 0x16, 0, 0xF6, 8);
        func_80024B28(&p->anim, n);
        p->delay = arg1;
        p->speed = -0x30;
        p->letter = arg0;
        p->height = gCameraPos.vy + 0x80;
        D_800A34B4.vz = 0x780;
        D_800A34B4.vy = 0;
        D_800A34B4.vx = 0;
        p->rot.vx = 0;
        p->rot.vz = 0;
        p->rot.vy = -arg0 * 0x9D;
        func_80043E14(&p->rot, &D_800A34B4, &D_800A2F04, &p->pos);
        SetRotMatrix(&D_801C0B64);
        SetTransMatrix(&D_801C0B64);
    }
}

void func_80061E20(void) {
    LetterMan *obj = (LetterMan *)gCurTask->vals;
    SVECTOR pos;
    u32 *ot;
    s16 vis;

    obj->dist -= 0x20;
    if (obj->dist < -0x1068) {
        removeCurrentTask();
        return;
    }
    D_800A34B4.vz = obj->dist;
    D_800A34B4.vy = 0;
    D_800A34B4.vx = 0;
    D_800A3544.vx = 0;
    D_800A3544.vz = 0;
    D_800A3544.vy = obj->angle;
    func_80043E14(&D_800A3544, &D_800A34B4, &D_800A2F04, &pos);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    D_800A3544.vy += 0x800;
    func_80024B28((Anim *)obj, obj->letter % D_800A324C);
    vis = func_8002501C(&pos, &D_800A3544, 0xFFF, 0, &obj->anim);
    if (D_800A326C > 8 && vis >= 8) {
        ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
        }
    }
    func_800620A8(&pos, obj->letter + 0x41, 0x400, D_800A3344, 0);
    advanceAnim(&obj->anim);
}

void func_80061FF4(s32 arg0, s16 arg1, s16 arg2) {
    struct Task *task;
    LetterMan *obj;

    task = createTask(func_80061E20, 1, 0x4C);
    if (task != NULL) {
        obj = (LetterMan *)task->vals;
        func_80024D00(&obj->anim);
        setAnim(&obj->anim, 4, 0, 0xF6, 8);
        setAnim(&obj->anim, 4, 0, 0xF6, 8);
        obj->dist = arg1;
        obj->angle = arg2;
        obj->letter = arg0 - 0x41;
    }
}

typedef struct {
    SVECTOR *v[4];
    u8 pad10[2];
    s16 tri;
} GlyphFace;

typedef struct {
    u8 pad0[0xC];
    u16 count;
    u8 padE[6];
    GlyphFace faces[1];
} GlyphMesh;

void func_800620A8(pos, arg1, arg2, arg3, arg4)
SVECTOR *pos;
s16 arg1;
s32 arg2;
u16 arg3;
s16 arg4;

{
    SVECTOR unused[5];
    SVECTOR ang;
    VECTOR a;
    VECTOR b;
    VECTOR c;
    u8 grad[8][4];
    VECTOR scale = D_8007B49C;
    GlyphMesh *mesh;
    GlyphFace *f;
    PackedG3 *g3;
    PackedG4 *p;
    u8 *from;
    u8 *to;
    u32 *ot;
    s32 t;
    s32 z;
    s16 id;
    s16 k;

    func_80023C7C(&D_800A30AC, &D_801FB868);
    ApplyMatrix(&D_801FB868, (SVECTOR *)((u8 *)D_800A351C + 0x38), &a);
    ApplyMatrix(&D_801FB868, (SVECTOR *)((u8 *)D_800A351C + 0x58), &b);
    c.vx = pos->vx + ((a.vx + b.vx) >> 1);
    c.vy = pos->vy + ((a.vy + b.vy) >> 1);
    c.vz = pos->vz + ((a.vz + b.vz) >> 1);
    D_800A349C.vx = c.vx - gCameraPos.vx;
    D_800A349C.vy = c.vy - gCameraPos.vy;
    D_800A349C.vz = c.vz - gCameraPos.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    func_80028F00(&a, &b, &ang);
    ang.vy = 0xC00 - ang.vy;
    func_80023660(&ang, &D_801FB868);
    ScaleMatrix(&D_801FB868, &scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    if (RotNclip3(&D_80085370[0], &D_80085370[1], &D_80085370[2], (s32 *)&D_800A34B4, (s32 *)&D_800A34B4,
                  (s32 *)&D_800A34B4, (s32 *)&D_800A2EFC, (s32 *)&D_800A2EFC, &D_800A3394) <= 0) {
        to = D_800A2A30;
        from = D_800A2A50;
    } else {
        to = D_800A2A40;
        from = D_800A2A44;
    }
    if (arg4 != 0) {
        to = D_800A2A48;
        from = D_800A2A30;
    }
    k = 7;
    do {
        t = k * 0x249;
        grad[k][0] = lerp12(from[0], to[0], t);
        grad[k][1] = lerp12(from[1], to[1], t);
        grad[k][2] = lerp12(from[2], to[2], t);
    } while (k-- != 0);
    z = RotTransPers(&D_800A2A10, (s32 *)&D_800A34B4, &D_800A2EFC, &D_800A3394);
    D_800A326C = z;
    if (z < (s16)arg3) {
        D_800A326C = z - 0x60;
    } else {
        D_800A326C = z + 0x80;
    }
    D_800A326C >>= 1;
    if (D_800A326C >= 8 && (u16)(id = arg1 - 0x37) < 0x24) {
        mesh = getPackEntry(D_80080F24, id);
        arg1 = mesh->count;
        f = mesh->faces;
        while (arg1-- != 0) {
            if (f->tri != 0) {
                g3 = gNextPrim;
                RotTransPers3(f->v[2], f->v[1], f->v[0], &g3->xy0, &g3->xy1, &g3->xy2, (s32 *)&D_800A2EFC, &D_800A3394);
                if (!(D_800A3394 & 0xFFFE0000)) {
                    *(u32 *)&g3->r0 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&g3->r1 = *(u32 *)grad[f->v[1]->pad];
                    *(u32 *)&g3->r2 = *(u32 *)grad[f->v[0]->pad];
                    SetPolyG3(g3);
                    ot = &gCurOt[D_800A326C];
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        AddPrim(ot, g3++);
                    }
                    gNextPrim = g3;
                }
            } else {
                p = gNextPrim;
                RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800A2EFC, &D_800A3394);
                if (!(D_800A3394 & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[3]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    *(u32 *)&p->r3 = *(u32 *)grad[f->v[1]->pad];
                    SetPolyG4(p);
                    ot = &gCurOt[D_800A326C];
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        AddPrim(ot, p++);
                    }
                    gNextPrim = p;
                }
            }
            f++;
        }
    }
}

void func_80062700(u8 *rgb, s16 x, s16 z) {
    s32 dx = (x - D_800A3554) >> 3;
    s32 dz = (z - D_800A3558) >> 3;
    s32 dist = SquareRoot0(dx * dx + dz * dz);
    s32 c;

    if (dist > 250) {
        dist = 250;
    }
    c = ((255 - dist) * 3800) >> 12;
    rgb[0] = c;
    rgb[1] = c;
    rgb[2] = 255 - dist;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 uv0;
    u8 r1, g1, b1, p1;
    s32 xy1;
    s32 uv1;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s32 xy3;
    u16 uv3;
    u16 pad3;
} FloorPrim;

typedef struct {
    u8 pad0[0x2C];
    s32 uv0;
    u8 pad30[4];
    u16 uv2;
    u8 pad36[2];
    u16 uv3;
    u8 pad3A[6];
    s32 uv1;
} FloorTex;

void func_800627B8(void) {
    SVECTOR v[4];
    FloorPrim *p;
    FloorPrim *q;
    FloorPrim *t;
    u32 *ot;
    s32 cx;
    s32 cz;
    s16 i;
    s16 j;
    s16 x0;
    s16 x1;
    s16 z0;
    s16 z1;

    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    p = gNextPrim;
    cx = (D_800A3554 / 640) * 640;
    cz = (D_800A3558 / 640) * 640;
    for (i = -6; i < 5; i++) {
        x0 = cx + i * 640;
        v[0].vx = x0;
        x1 = cx + (i + 1) * 640;
        v[1].vx = x1;
        v[2].vx = x0;
        v[3].vx = x1;
        q = p;
        for (j = -6; j < 5; j++) {
            z0 = cz + j * 640;
            v[0].vz = z0;
            v[1].vz = z0;
            z1 = cz + (j + 1) * 640;
            v[2].vz = z1;
            v[3].vz = z1;
            RotTransPers4(&v[0], &v[1], &v[2], &v[3], &p->xy0, &p->xy1, &p->xy2, &p->xy3, &D_800A2EFC, &D_800A3394);
            SetPolyGT4((POLY_GT4 *)p);
            SetShadeTex(p, 0);
            func_80062700(&p->r0, v[0].vx, v[0].vz);
            func_80062700(&p->r1, v[1].vx, v[1].vz);
            func_80062700(&p->r2, v[2].vx, v[2].vz);
            func_80062700(&p->r3, v[3].vx, v[3].vz);
            q->uv0 = ((FloorTex *)D_800A3154)->uv0;
            q->uv1 = ((FloorTex *)D_800A3154)->uv1;
            q->uv2 = ((FloorTex *)D_800A3154)->uv2;
            *(s16 *)&q->uv3 = ((FloorTex *)D_800A3154)->uv3;
            ot = gCurOt + 0x9FD;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                t = q;
                q++;
                p++;
                AddPrim(ot, t);
            }
        }
    }
    gNextPrim = p;
}

INCLUDE_DATA("asm/dh1/nonmatchings/ui/high_score", D_80085370);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/high_score", D_80085388);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/high_score", D_80085398);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/high_score", D_8008539C);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/high_score", D_800854C0);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/high_score", D_800874C0);
