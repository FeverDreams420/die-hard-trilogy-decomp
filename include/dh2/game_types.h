#ifndef DH2_GAME_TYPES_H
#define DH2_GAME_TYPES_H

/* Types that several game files use. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"

typedef struct {
    u8 c[4];
} Color4;

typedef struct {
    s16 debugMode;
    s16 infiniteHealth;
    s16 aimStep;
    s16 aimScale;
    s16 unk8;
    s16 padSpeed;
    s16 randomSizes;
    s16 altBodies;
    s16 altHeads;
    s16 crosshairColor;
    s16 unk14;
} Unk800B6F00;

typedef struct {
    u8 pad0[0x38];
    SVECTOR handPos;
    u8 pad40[0x20];
    SVECTOR headPos;
    SVECTOR unk68;
} Unk800B7398;

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s32 time;
    s32 unkC;
    s16 route;
    s16 waits;
    s16 path;
    s16 used;
    s16 done;
    s16 angle;
} Unk800462F0_Obj;

typedef struct {
    SVECTOR v[16];
    SVECTOR rots[16];
    s32 length;
    u8 pad104[4];
    s16 used[16];
    s16 unk128[16];
    s32 dists[16];
    s16 speeds[16];
    s16 kind;
    u8 pad1AA[2];
} Unk800462F0_Mesh;

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk8003BA6C_Data;

typedef struct {
    u8 pad[0x1C];
    Unk8003BA6C_Data *data;
    u8 pad20[8];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
} Unk8003BA6C_Task;

typedef struct {
    u8 maps[8][0x2F0];
    s16 currentPlayer;
    s16 textStyle;
    s16 musicVolume;
    s16 soundVolume;
    s16 gore;
    s16 usRelease;
    s16 mono;
    s16 attractMode;
} Unk800B7370;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 pad12;
    s32 drawFunc;
    s32 unk18;
} Unk80020030_Prim;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 clut;
} Unk8002B728_Face;

typedef struct {
    u8 pad0[0x16];
    s16 boxY;
    u8 pad18[2];
    s16 boxH;
    u8 pad1C[0x10];
    SVECTOR box;
    u8 pad34[8];
    s16 model;
} Unk80031C00;

typedef struct {
    s32 unk0;
    u8 pad4[8];
} Unk800BD644;

typedef struct {
    int *p;
    int pad[3];
} Entry16;

typedef struct {
    s16 prevId;
    s16 id;
    s16 unk4;
    u8 pad6[2];
    s32 prevTime;
    s32 time;
    s32 blend;
    u8 flags;
    u8 unk15;
    s16 blendState;
    u8 pad18[2];
    s16 blendStep;
    u16 noBlend;
    s16 headTex;
    s16 shirtTex;
    s16 legsTex;
    s16 shoesTex;
    s16 overlayTex;
    s16 height;
    u8 limbWidth;
    u8 bodyType;
} Unk80035384;

typedef struct {
    s16 slide;
    s16 alpha;
    s16 clipY;
    u16 ammo;
    u8 pad8[2];
    s16 hudY;
    u8 padC[0x10];
    s16 reloads;
    s16 slotState;
    s16 holdState;
    s16 reloading;
    s16 weapon;
    s16 fireTimer;
    s16 damage;
    s16 fireMode;
    s16 nextWeapon;
    s16 nextFireMode;
} Unk8005A018;

typedef struct {
    SVECTOR *v[4];
} Unk8004D4A0;

typedef struct {
    u8 pad0[0x12];
    u16 type;
} Unk80048064;

typedef struct {
    s16 pan;
    s16 pitchExtra;
    s16 volume;
    s16 pitch;
    s16 sound;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 panStep;
    s16 volumeStep;
    s16 pitchStep;
    s16 unk16;
    struct Task *task;
    s32 id;
    s16 fadeTime;
    s16 unk22;
    s16 fadeStep;
} Unk8015EB3C;

typedef struct {
    u8 pad0[4];
    s16 count;
    u8 pad6[2];
    Unk80020030_Prim prims[1];
} Unk8005D608;

typedef struct {
    u8 pad0[0x1D4];
    u16 spinX;
    u16 spinY;
    u16 spinZ;
    u8 pad1DA[0x12];
    u16 velX;
    u16 velY;
    u16 velZ;
} Unk8004FBEC;

typedef struct {
    SVECTOR pos;
    u8 pad8[0x2C];
    SVECTOR rot;
    u8 pad3C[0x16C];
    u8 anim[0x16];
    u16 unk1BE;
    u8 pad1C0[0x14];
    SVECTOR spin;
    u8 pad1DC[0x10];
    SVECTOR vel;
} Unk80053404;

typedef struct {
    u8 pad0[0x34];
    u8 rot[8];
    u8 pad3C[2];
    u8 isModel;
    u8 isPerson;
    u8 pad40[0x168];
    u8 anim[0x62];
    s16 step;
    s16 stepTime;
    u8 pad20E[8];
    s16 state;
    u8 pad218[0x36];
    s16 onScreen;
    u8 pad250[0x2F];
    u8 visibility;
    u8 keepOffscreen;
    u8 unk281;
    u8 pad282[7];
    u8 gunHand;
    u8 pad28A;
    u8 drawShadow;
    u8 pad28C[6];
    u8 noDraw;
    u8 pad293[3];
    u16 offscreenTime;
    u8 pad298[6];
    s16 brightness;
} Unk80054100;

typedef struct {
    u8 pad0[8];
    s16 time;
} Unk80058DC4;

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
} Unk800705A0_Src;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 size[32];
    s16 rotA[32];
    s16 life[32];
    s16 velX[32];
    s16 velY[32];
    s16 velZ[32];
    s16 rotB[32];
    s16 spin[32];
    s16 time;
    s16 pad20A;
    s16 blastSize;
    s16 isBlast;
} Unk80061F6C_Data;

typedef struct {
    u8 pad0[8];
    s32 offset;
    u8 padC[0x2C];
} Unk8006704C_Entry;

typedef struct {
    s32 count;
    s32 size;
    Unk8006704C_Entry entries[1];
} Unk8006704C;

typedef struct {
    u8 pad0[0x1C];
    void *page;
    s16 flash[7];
    s16 selected[7];
    s16 cursor;
    s16 pad3E;
    s16 zoom;
    s16 pad42;
    s16 unk44;
} Unk8006C64C;

#endif /* DH2_GAME_TYPES_H */
