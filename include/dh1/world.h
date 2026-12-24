#ifndef DH1_WORLD_H
#define DH1_WORLD_H

/* Level geometry, grid and navigation data of DH1. */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/prim.h"

typedef struct {
    ModelFace *faces;
    void (*handler)(); /* updates and draws the level object in the cell */
    u8 distant;
    u8 pad9;
    s16 object; /* in gLevelObjects */
} GridCell;

typedef struct {
    s16 unk0; /* only written */
    u16 x;
    u16 z;
    u16 w;
    u16 h;
    u16 width; /* w and h in units */
    u16 depth;
    u16 heightsPerRow;
    u8 pad10[4];
    s32 nfaces;
    s32 nverts;
    GridCell *cells;
    void *faces;
    u8 pad24[4];
    void *verts;
} Grid;

typedef struct {
    s32 end;
    u8 pad4[0xDC24];
} FrameLimit;

/* A box that collides with walls and other boxes. x/y/z is the middle of its
 * floor; w and d are half sizes. push and hit add up over a frame. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[2];
    SVECTOR rot; /* only vy is used, and runs the other way from an actor's yaw */
    SVECTOR push;
    s32 w;
    s32 h;
    s32 d;
    u8 pad24[4];
    s16 passive; /* does not count as a hit on the other box */
    s16 damage; /* received; negative when stunned */
    s16 hit;
    s16 turn; /* added to rot.vy when pushed */
    s16 cell; /* map cell, from updateActorCell */
    s16 floor;
    s16 power; /* damage it does to what it touches */
    u8 attacker; /* slot of the last actor to damage it */
    u8 owner; /* slot of the actor it belongs to */
} Collider;

typedef struct {
    s16 id;
    s16 pad2;
    Collider *obj;
} ColliderEntry;

typedef struct {
    s16 count;
    s16 pad2;
    ColliderEntry entries[1];
} ColliderList;

typedef struct {
    s32 x;
    s32 z;
} PointXZ;

typedef struct {
    s16 x;
    s16 z;
    s16 dist;
    s16 links[4];
    s16 liftYaw;
    s16 liftModel;
    s16 liftY;
    s16 liftBusy;
    s16 type; /* 2 exit, 3 lift */
    s16 id; /* of an exit or a lift: gSpecialNodes */
    s16 mark;
    s16 from;
    s16 object; /* the lift's doors, in gLevelObjects */
} PathNode;

/* The look of a character: texture offsets for Anim. */
typedef struct {
    s16 headTex;
    s16 shirtTex;
    s16 legsTex;
    s16 shoesTex;
    s16 overlayTex;
    u16 bodyType;
} CharacterLook;

typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 padA;
    u8 u3, v3;
    u16 padE;
    u8 u4, v4;
    u16 tpage2;
    u8 u5, v5;
    u16 tpage1;
    u16 clut2;
    u16 pad1A;
    u16 cluts[8];
} TexInfo;

/* Progress of the task that loads a level (loadLevelStepTask). */
typedef struct {
    s16 step;
    s16 index;
    s16 unk4;
    s16 texIndex;
    s16 pageX;
    s16 pageY;
    s16 clutX;
    s16 clutY;
    s16 pages;
    s16 cluts;
    TexInfo *tex;
    u16 *texClut;
    u16 *palette;
    u8 *pixels;
    s16 *models;
    u16 *objects;
} LevelLoader;

typedef struct {
    void *p;
} TexBase;

/* One wall piece: its corners relative to the cell, and the code of the piece chained after it. */
typedef struct {
    s16 x0, z0, x1, z1;
    u16 next;
} PanelShape;

#endif /* DH1_WORLD_H */
