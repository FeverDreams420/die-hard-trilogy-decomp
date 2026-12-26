#include "common.h"
#include "psyq/libgpu.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_4C828.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_6E984.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

void updateMapView(void);
s16 randRange(s32);
extern char *getText(char *);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void removeTasksByFlags(s16 mask);

void respawnPlayer(void) {
    gTrafficCount = 0;
    gRoadTrafficCount = 0;
    gCitizenCount = 0;
    removeTasksByFlags(0x20);
    resetCarList();
    initVoices();
    initSpawners();
    placePlayer();
    updateViewMatrix();
    updateMapView();
}

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
} Unk8006E9EC_Face;

typedef struct {
    Unk8006E9EC_Face *faces;
    s32 unk4;
    s32 unk8;
} Unk8006E9EC_Cell;

extern Unk800B62C4 *gCurMapBlock;
void createShards(VECTOR *a, VECTOR *b, VECTOR *c, VECTOR *d, s32 col, SVECTOR *e, s32 f);

void shatterCellFace(VECTOR *pos, SVECTOR *ofs) {
    Unk8006E9EC_Cell *cell;
    Unk8006E9EC_Face *f;
    VECTOR a;
    VECTOR b;
    VECTOR c;
    VECTOR d;
    s32 x = pos->vx >> 9;
    s32 z = pos->vz >> 9;
    s16 n;

    gCurMapBlock = &gMapBlocks[(((u32)x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
    cell = &((Unk8006E9EC_Cell *)gCurMapBlock->block)[(z & 7) * 8 + (x & 7)];
    if (gCurMapBlock->pad7 == 0) {
        return;
    }
    f = cell->faces;
    if (f == NULL) {
        return;
    }
    n = 0;
    do {
        n++;
    } while (!(f++->flags & 0x80));
    if (n < 2) {
        return;
    }
    n = randRange(n);
    f = &cell->faces[n];
    a.vx = f->v[0]->vx + (pos->vx & ~0xFFF);
    a.vy = f->v[0]->vy + (pos->vy & ~0xFFF);
    a.vz = f->v[0]->vz + (pos->vz & ~0xFFF);
    b.vx = f->v[1]->vx + (pos->vx & ~0xFFF);
    b.vy = f->v[1]->vy + (pos->vy & ~0xFFF);
    b.vz = f->v[1]->vz + (pos->vz & ~0xFFF);
    c.vx = f->v[2]->vx + (pos->vx & ~0xFFF);
    c.vy = f->v[2]->vy + (pos->vy & ~0xFFF);
    c.vz = f->v[2]->vz + (pos->vz & ~0xFFF);
    d.vx = f->v[3]->vx + (pos->vx & ~0xFFF);
    d.vy = f->v[3]->vy + (pos->vy & ~0xFFF);
    d.vz = f->v[3]->vz + (pos->vz & ~0xFFF);
    createShards(&a, &b, &c, &d, f->tex, ofs, -0x10);
}

void drawFlash(s16 shade) {
    TILE *t = gNextPrim;
    POLY_FT3 *f;

    if (shade > 255) {
        shade = 255;
    }
    if (shade < 0) {
        shade = 0;
    }
    t->x0 = 0;
    t->y0 = 0;
    t->w = 320;
    t->h = gScreenHeight;
    SetTile(t);
    SetSemiTrans(t, 1);
    SetShadeTex(t, 0);
    t->r0 = shade;
    t->g0 = shade;
    t->b0 = shade;
    AddPrim(gCurOt + 4, t++);
    f = (POLY_FT3 *)t;
    SetPolyFT3(f);
    f->y0 = 0;
    f->y1 = 0;
    f->y2 = 0;
    f->tpage = gTexInfo[0].tpage1;
    AddPrim(gCurOt + 4, f);
    gNextPrim = f + 1;
}

typedef struct {
    u8 pad0[0xF8];
    s16 flash;
} Unk8006ED28;

void drawFlash(s16);

void flashTask(void) {
    Unk8006ED28 *obj = (Unk8006ED28 *)gCurTask->vals;

    gBlastWaveRadius = 0;
    drawFlash(obj->flash);
    obj->flash -= 8;
    if (obj->flash < 0) {
        removeCurrentTask();
    }
}

typedef struct {
    SVECTOR lo[10];
    SVECTOR hi[10];
    u8 flicker[10];
    u8 frames[10];
    s16 angles[10];
    s16 waveAngle[10];
    s16 waveSpeed[10];
    s16 radius;
    s16 height;
    s16 targetHeight;
    s16 index;
    s16 flash;
    s16 swayAngle;
    s16 swaySpeed;
} Unk8006ED8C;

extern s16 gSinTable[];
extern s32 gOtz;
void shatterCellFace(VECTOR *pos, SVECTOR *ofs);

void fireWallTask(void) {
    Unk8006ED8C *p = (Unk8006ED8C *)gCurTask->vals;
    s16 flag = gLoadedLevel == 12;
    POLY_GT4 *prim = gNextPrim;
    SVECTOR rot;
    SVECTOR vec;
    s16 i;
    s16 y;
    s16 d;
    s16 k;
    s16 r;

    gBlastFling.vx = 0;
    gBlastFling.vy = 0x20;
    gBlastFling.vz = -0x40;
    vec.vx = 0;
    vec.vy = 0;
    vec.vz = p->radius - 2000;
    if (p->index == 0) {
        if (p->radius > 2000) {
            gBlastWaveRadius = p->radius - 2000;
        } else {
            gBlastWaveRadius = 0;
        }
        rot.vy = -gCameraRotY;
        rot.vx = gCameraRot.vx;
        rot.vz = gCameraRot.vz;
        transformPoint(&rot, &gBlastFling, &gZeroVec, &gBlastFling);
        if (vec.vz > 0 && vec.vz < 0x2000 && gIsSubway == 0) {
            k = 2;
            do {
                r = randRange(5) + 5;
                rot.vx = 0;
                rot.vz = 0;
                rot.vy = r * 160 - gCameraRotY - 800;
                rotMatrixXYZ(&rot, &gTempMatrix);
                ApplyMatrix(&gTempMatrix, &vec, &gTempVec);
                gTempVec2.vx = gCameraPos.vx + gTempVec.vx;
                gTempVec2.vy = gCameraPos.vy + gTempVec.vy;
                gTempVec2.vz = gCameraPos.vz + gTempVec.vz;
                shatterCellFace(&gTempVec2, &gBlastFling);
            } while (k--);
        }
    }
    i = 9;
    do {
        p->flicker[i] = randRange(0xFF);
        p->swayAngle += p->swaySpeed;
        y = gSinTable[p->swayAngle & 0xFFF] >> 6;
        rot.vx = 0;
        rot.vz = 0;
        rot.vy = y + (-gCameraRotY + p->angles[i]);
        rotMatrixXYZ(&rot, &gTempMatrix);
        vec.vz = p->radius + 0x1000;
        ApplyMatrix(&gTempMatrix, &vec, &gTempVec);
        (i + p->hi)->vx = gTempVec.vx;
        (i + p->hi)->vy = gTempVec.vy;
        (i + p->hi)->vz = gTempVec.vz;
        p->lo[i].vx = gTempVec.vx;
        p->lo[i].vy = gTempVec.vy;
        p->lo[i].vz = gTempVec.vz;
        gTempVec.vx += gCameraPos.vx;
        gTempVec.vz += gCameraPos.vz;
        if (gLoadedLevel == 12) {
            y = -0x100 - gCameraPos.vy;
        } else {
            y = getGroundHeight(&gTempVec) - gCameraPos.vy;
        }
        p->lo[i].vy = stepTowards(p->lo[i].vy, y, gFrameStep << 6);
        if (p->lo[i].vy > p->hi[i].vy) {
            p->lo[i].vy = 0;
        }
        if (p->height != 0) {
            p->waveAngle[i] += p->waveSpeed[i];
            p->hi[i].vy = ((gSinTable[p->waveAngle[i] & 0xFFF] + 0x1000) >> 3) + p->height;
        } else {
            p->hi[i].vy = 0x20;
        }
    } while (i--);
    if ((u32)((u8 *)gNextPrim - gPrimStart) <= 0xD5F7) {
        TransMatrix(&gTempMatrix, &gZeroVec32);
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gTempMatrix);
        gOtz = RotTransPers(&p->hi[i], (s32 *)&gTempPos, &gGteP, &gGteFlag) >> 3;
        i = 8;
        do {
            RotTransPers4(&p->hi[i], &p->hi[i + 1], &p->lo[i], &p->lo[i + 1], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, (s32 *)&prim->x3, &gGteP, &gGteFlag);
            if ((gGteFlag & ~0x1FFF) || gOtz <= 0) {
                continue;
            }
            if (prim->y0 < -0x80) {
                prim->y0 = -0x80;
            }
            if (prim->y1 < -0x80) {
                prim->y1 = -0x80;
            }
            if (prim->y3 > 320) {
                prim->y3 = 320;
            }
            if (prim->y2 > 320) {
                prim->y2 = 320;
            }
            SetPolyGT4(prim);
            switch (p->index) {
            case 0:
                prim->r0 = 0;
                prim->g0 = 0;
                prim->b0 = 0;
                prim->r1 = 0;
                prim->g1 = 0;
                prim->b1 = 0;
                if (flag) {
                    prim->r2 = 0;
                    prim->g2 = 0x3C;
                    prim->b2 = p->flicker[i];
                    prim->r3 = 0;
                    prim->g3 = 0x3C;
                    prim->b3 = p->flicker[i + 1];
                } else {
                    prim->r2 = 0x82;
                    prim->g2 = 0x82;
                    prim->b2 = 0x82;
                    prim->r3 = 0x82;
                    prim->g3 = 0x82;
                    prim->b3 = 0x82;
                }
                break;
            case 1:
                prim->r0 = 0;
                prim->g0 = 0;
                prim->b0 = 0;
                prim->r1 = 0;
                prim->g1 = 0;
                prim->b1 = 0;
                if (flag) {
                    prim->r2 = 0;
                    prim->g2 = 0;
                    prim->b2 = 0x78;
                    prim->r3 = 0;
                    prim->g3 = 0;
                    prim->b3 = 0x78;
                } else {
                    prim->r2 = 0x78;
                    prim->g2 = 0x78;
                    prim->b2 = 0x78;
                    prim->r3 = 0x78;
                    prim->g3 = 0x78;
                    prim->b3 = 0x78;
                }
                break;
            case 2:
                if (flag) {
                    prim->r0 = 0x10;
                    prim->g0 = 0x10;
                    prim->b0 = 0x28;
                    prim->r1 = 0x10;
                    prim->g1 = 0x10;
                    prim->b1 = 0x28;
                    prim->r2 = 0x20;
                    prim->g2 = (p->flicker[i] >> 1) + 0x20;
                    prim->b2 = 0x40;
                    prim->r3 = 0x20;
                    prim->g3 = (p->flicker[i + 1] >> 1) + 0x20;
                    prim->b3 = 0x40;
                } else {
                    prim->r0 = 0x20;
                    prim->g0 = 0x20;
                    prim->b0 = 0x20;
                    prim->r1 = 0x20;
                    prim->g1 = 0x20;
                    prim->b1 = 0x20;
                    prim->r2 = 0x78;
                    prim->g2 = 0x78;
                    prim->b2 = 0x78;
                    prim->r3 = 0x78;
                    prim->g3 = 0x78;
                    prim->b3 = 0x78;
                }
                break;
            case 3:
                if (flag) {
                    prim->r0 = 0;
                    prim->g0 = 0x1E;
                    prim->b0 = (p->flicker[i] >> 1) + 0x20;
                    prim->r1 = 0;
                    prim->g1 = 0x1E;
                    prim->b1 = (p->flicker[i + 1] >> 1) + 0x20;
                    prim->r2 = 0;
                    prim->g2 = 0;
                    prim->b2 = (p->flicker[i] >> 1) + 0x32;
                    prim->r3 = 0;
                    prim->g3 = 0;
                    prim->b3 = (p->flicker[i + 1] >> 1) + 0x32;
                } else {
                    prim->r0 = 0x78;
                    prim->g0 = 0x78;
                    prim->b0 = 0x78;
                    prim->r1 = 0x78;
                    prim->g1 = 0x78;
                    prim->b1 = 0x78;
                    prim->r2 = 0xFF;
                    prim->g2 = 0xFF;
                    prim->b2 = 0xFF;
                    prim->r3 = 0xFF;
                    prim->g3 = 0xFF;
                    prim->b3 = 0xFF;
                }
                break;
            }
            if (flag) {
                if (p->index != 3) {
                    SetSemiTrans(prim, 1);
                }
                *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[577].u0;
                *(u32 *)&prim->u1 = *(u32 *)&gTexInfo[577].u1c;
                *(u16 *)&prim->u2 = *(u16 *)&gTexInfo[577].u2;
                *(u16 *)&prim->u3 = *(u16 *)&gTexInfo[577].u3;
            } else {
                SetSemiTrans(prim, 1);
                *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[611].u0;
                *(u32 *)&prim->u1 = *(u32 *)&gTexInfo[611].u1c;
                *(u16 *)&prim->u2 = *(u16 *)&gTexInfo[611].u2;
                *(u16 *)&prim->u3 = *(u16 *)&gTexInfo[611].u3;
            }
            prim->code &= 0xFE;
            AddPrim(gCurOt + gOtz, prim++);
        } while (i--);
        gNextPrim = prim;
    }
    d = 0x3100 - p->radius;
    if (d > 0) {
        if (d > 0x3000) {
            d = 0x3000;
        }
        gScreenShake = d * 0x3FFF / 0x3000;
    }
    p->radius -= gFrameStep * 100;
    p->height = stepTowards(p->height, p->targetHeight, gFrameStep * 24);
    if (p->index == 0) {
        if (p->radius < 0x100) {
            respawnPlayer();
            drawFlash(0xFF);
            p->flash = 0xFF;
            gCurTask->func = flashTask;
        } else if (p->radius < 0x8E8) {
            drawFlash(0xFF - (p->radius - 0x100) * 255 / 0x7E8);
        }
    } else if (p->radius < 0x800) {
        gScreenShake = 0;
        removeCurrentTask();
    }
}

typedef struct {
    u8 pad0[0xAA];
    u8 frames[10];
    s16 angles[10];
    s16 waveAngle[10];
    s16 waveSpeed[10];
    s16 radius;
    s16 height;
    s16 targetHeight;
    s16 index;
    s16 flash;
    s16 swayAngle;
    s16 swaySpeed;
} Unk8006F7DC;

void fireWallTask(void);

s16 createFireWall(s32 a, s32 b, s32 c) {
    struct Task *t = createPlainTask(fireWallTask, 0xFE);
    Unk8006F7DC *p;
    s16 i;
    s16 r;
    s16 v;

    if (t == NULL) {
        return 0;
    }
    t->flags = 3;
    p = (Unk8006F7DC *)t->vals;
    p->radius = b;
    p->height = 0;
    p->targetHeight = a;
    p->index = c;
    p->swayAngle = randRange(0x1000);
    p->swaySpeed = randRange(0x10) - 8;
    i = 9;
    do {
        p->frames[i] = randRange(0x10);
        p->angles[i] = i * 160 - 800;
        r = randRange(0x50);
        v = p->angles[i] - 40;
        r += v;
        p->angles[i] = r;
        p->waveAngle[i] = randRange(0x1000);
        p->waveSpeed[i] = randRange(0x200) + 100;
    } while (i--);
    return -1;
}

extern s16 gDebugTextY;

void printDebugText(char *text) {
    if (gDebugView != 0) {
        drawText(160, gDebugTextY, text, 0x400, 0x200, gColorWhite, gColorRed);
        gDebugTextY += 20;
    }
}

void printDebugNumber(s32 value) {
    if (gDebugView != 0) {
        drawNumber(160, gDebugTextY, value, 0x400, 0x200, gColorWhite, gColorRed);
        gDebugTextY += 20;
    }
}

void func_8006F9E4(void) {
}

extern s16 gDemoTimer;

void resetDemoTimer(void) {
    gDemoTimer = 270;
}

extern char gTextDieHardTrilogy[];
extern char gTextPressStartToPlay[];
extern u8 D_800B56E0[];

void drawDemoText(void) {
    if (--gDemoTimer < 0) {
        nextView();
        gDemoTimer = randRange(90) + 60;
    }
    if (gFrameCount & 0x100) {
        gTextOt = 0;
        drawText(0xA0, 0x78, getText(gTextDieHardTrilogy), 0x600, 0x5E8, D_800B56E0, gColorDarkRed);
    } else {
        gTextOt = 0;
        drawText(0xA0, 0x5A, getText(gTextDieHard), 0x400, 0x200, gColorDarkRed, D_800B56E0);
        gTextOt = 0;
        drawText(0xA0, 0x78, getText(gTextWithAVengeance), 0x600, 0x5E8, D_800B56E0, gColorDarkRed);
    }
    gPadMapped[0] |= gMaskL2;
    if (gFrameCount & 0x10) {
        drawText(0xA0, 0xD3, getText(gTextPressStartToPlay), 0x400, 0x200, gColorRed, gColorWhite);
    }
}
