#ifndef DH1_OBJECT_H
#define DH1_OBJECT_H

/* Game objects of DH1: characters (Actor), level objects (LevelObject) and
 * what each kind of them keeps in its own part. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/vec.h"
#include "dh1/world.h"

/* The slots of gActions, and what a character does while one is active. */
enum { ACTION_FORWARD = 1, ACTION_LEFT = 3, ACTION_RIGHT = 4, ACTION_FIRE = 5, ACTION_JUMP = 6, ACTION_BACKWARD = 15 };

typedef struct {
    s32 action;
    void (*func)();
} Control;

/* Animation state and look of one animated character. The last part picks its
 * body: texture offsets for each body part, filled from a gLooks entry. */
typedef struct {
    u16 prevId;
    u16 id;
    s16 unk4; /* only cleared, and copied */
    s16 speed;
    u32 prevTime;
    u32 time;
    u32 blend;
    u16 flags; /* 1: hold the last frame */
    u16 blendState;
    s16 nextFrame;
    u16 blendStep;
    u16 headTurn;
    u16 noBlend; /* the next setAnim cuts instead of blending */
    u16 headTex;
    u16 shirtTex;
    u16 legsTex;
    u16 shoesTex;
    u16 overlayTex;
    s16 unk2A; /* only set to 3500, here and in DH3 */
    u8 limbWidth;
    u8 bodyType;
    s16 unk2E; /* only cleared, with the look */
} Anim;

struct Actor;

/* A model at a place, as drawModel draws it. */
typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    VECTOR scale;
    u8 *data;
} ModelInst;

/* The marker drawn over an enemy that aims at the player, and its close-up view. */
typedef struct {
    struct Actor *target; /* the enemy */
    struct Actor *victim;
    u8 pad8[4];
    s16 timer;
    s16 active;
    u8 r, g, b;
    u8 pad13;
    s16 x;
    s16 y;
    s16 dx;
    s16 dy;
    s16 size;
    s16 slot; /* in gAimSlots */
} AimMarker;

/* Below: what an actor is doing. Each kind of actor uses Actor.plan its own way,
 * starting from the eight values in its spawn record. Events are indexes into
 * gEvents. */

/* A dead actor. */
typedef struct {
    u8 pad0[2];
    u8 spinTimer; /* the cheat that sends bodies up spinning */
} DeadPlan;

/* Kinds 7, 9 and 11: walks along a route or wanders. */
typedef struct {
    s16 route; /* wandering: nonzero stands still until it notices the player */
    s16 cur;
    s16 dir;
    s16 endMode; /* 0 turns back, 1 starts over, 2 takes on nextPlan */
    u8 pad8[2];
    s16 nextPlan;
    s16 wait;
    s16 nextArg;
    u8 pad10[2];
    s16 count;
    u8 path[0x28];
} PatrolPlan;

/* Kinds 8 and 18: stands and looks around. */
typedef struct {
    s16 heading;
    s16 event; /* set by its death */
    u8 pad4[0xC];
    s16 angle; /* of the last noise */
    s16 state;
    s16 target; /* kind 18: the hostage it aims at, in gHostages */
} LookoutPlan;

/* Kind 3: a lookout that starts to wander when timer runs out. */
typedef struct {
    s16 timer;
    u8 pad2[0xE];
    s16 angle;
    s16 state;
    u8 pad14[0x2A];
    s16 heading;
} SentryPlan;

/* Kind 2: goes for the player until timer runs out. */
typedef struct {
    s16 timer;
    s16 unk2; /* only cleared; wanderInitTask reads a heading here */
    s16 waiting; /* stands still until it notices the player */
} HuntPlan;

/* Kinds 1 and 4: a captor and its hostage, or a hostage alone. */
typedef struct {
    s16 route; /* -1 for none */
    s16 look; /* captor: index of its hostage in gLooks; hostage alone: pose */
    s16 event; /* hostage: set when freed; captor: frames until it shoots */
    s16 betrays; /* captor: event set by its hostage; hostage: nonzero turns on the player */
    s16 shoutTimer; /* captor: route its hostage takes once freed */
    u8 padA[2];
    s16 leaves; /* leaves the level at the end of its route */
    s16 slot; /* in gHostages */
    struct Task *partner;
    s16 count;
    s16 state;
    u8 path[0x20];
    s16 freed;
    s16 killed;
    s16 color; /* on the radar */
    s16 stop; /* waits for its partner to catch up */
} CaptivePlan;

/* Kinds 6, 12 and 15 to 17: a boss. */
typedef struct {
    u16 route;
    s16 unk2; /* only cleared */
    s16 unk4; /* only set to 30 */
    u8 pad6[8];
    s16 wait;
    s16 state; /* 0 travels, 1 closes in, 2 attacks, 3 turns to a noise */
    s16 absent; /* bodyguards that are not in place */
    s16 lost; /* bodyguards killed since the last frame */
    s16 guards;
    s16 orders; /* 1 wander, 2 and 5 go for the player, 3 follow path */
    s16 count;
    s16 regroupTime;
    s16 baseOrders;
    s16 lossOrders; /* what to do when a bodyguard is killed */
    u8 path[0x1E];
} BossPlan;

/* Kind 10: a bodyguard, which keeps its place around a boss. */
typedef struct {
    u8 pad0[2];
    s16 state;
    s16 stuckLimit;
    s16 maxSpeed;
    u8 pad8[2];
    s16 stuckCount;
    s16 restTimer;
    u8 padE[2];
    struct Actor *leader;
    s16 radius;
    s16 angle;
    s16 dead;
    s16 nearest; /* the one closest to the player */
    s16 away;
    s16 needsPlace; /* not in gGuards yet */
} GuardPlan;

/* The player. */
typedef struct {
    u8 deathTimer;
    u8 pad1;
    s16 safeTimer; /* no damage while it runs */
    s16 hurtVoice; /* the next hit plays the voice line */
    s16 footstep;
    s16 throwVoiceCount;
    s16 canReload;
    s16 reloadTimer;
    s16 reloading;
    u8 pad10[0x2E];
    s16 blinkTimer; /* after losing a life: blinks, enemies ignore it */
} PlayerPlan;

/* Every character: the player, enemies, hostages and bosses. Also used for
 * things that are spawned with them. */
typedef struct Actor {
    SVECTOR pos;
    SVECTOR prevPos;
    SVECTOR rot;
    SVECTOR rotVel; /* only cleared */
    SVECTOR targetRot;
    s16 kind;
    u8 pad2A[2];
    s16 state;
    s16 fallSpeed;
    s16 airTime;
    s16 throwTimer;
    s16 throwYaw;
    u8 pad36[2];
    Control *controls;
    VECTOR vel; /* localVel turned by rot */
    SVECTOR localVel;
    AimMarker *marker;
    s16 markerZoom;
    s16 swayX;
    s16 swayY;
    s16 swayXStep;
    s16 swayYStep;
    s16 slot; /* in gActors */
    Anim anim;
    Collider box;
    s16 snapYaw;
    s16 turnRate;
    u8 padD0[2];
    s16 pathSpeed;
    s16 pathPos; /* 0 at fromNode, 0x1000 at toNode */
    s16 fromNode;
    s16 toNode;
    s16 stuckTime;
    s16 goalNode;
    s16 offsetX;
    s16 offsetZ;
    s16 lookTimer;
    s16 seesPlayer;
    s16 routeIndex;
    s16 stuckCount;
    s16 pathTimer; /* no new path is made while it runs */
    s16 burst;
    s16 shotFired;
    s16 fireDelay;
    s16 health;
    s16 weapon;
    s16 ammo;
    s16 grenades[3];
    s16 grenadeType;
    s16 armour;
    s16 drop; /* item it leaves when it dies */
    s16 headYaw;
    s16 headTarget;
    s16 headTimer;
    s16 sightAngle;
    s16 hearRange;
    s16 noticeTimer;
    s16 aimBlend;
    s16 startYaw;
    union {
        s16 args[8];
        u8 bytes[16];
        DeadPlan dead;
        PatrolPlan patrol;
        LookoutPlan lookout;
        SentryPlan sentry;
        HuntPlan hunt;
        CaptivePlan captive;
        BossPlan boss;
        GuardPlan guard;
        PlayerPlan player;
        ModelInst model;
    } plan;
    s16 hidden; /* was not drawn in the last frame */
    s16 fired;
    s16 stunTimer;
    s16 female;
    s16 clearShot; /* no other enemy in the way */
    s16 waiting; /* only written: -1 for a hostage until the player reaches it */
    s16 stuckLimit;
    s16 lastNode;
} Actor;

/* Below: what a level object keeps between its position and its box, by type. */

/* Types 0 to 0x2F: a wall panel, drawn as one quad. */
typedef struct {
    SVECTOR *v[4];
    s16 tex; /* offset from gTexInfo */
    s16 clut; /* in the high byte */
    SVECTOR corner[4];
    s16 paired; /* the next object is its other half */
    s16 strength; /* 0 breaks at the first hit, 1 after 15, others never */
} WallPanel;

/* The sliding doors of a lift. */
typedef struct {
    u8 pad0[2];
    s16 side;
    u8 pad4[4];
    s16 bothSides; /* has a second pair of doors behind */
    u16 width; /* how far they are closed: 0 to 0x1F */
    SVECTOR corner[8];
    s16 passable; /* the frame no longer blocks */
} LiftDoors;

/* A door that swings when pushed. The second set of values is its start. */
typedef struct {
    s16 state; /* 1 swings, 5 stays open */
    s16 dir;
    s16 angle;
    s16 yaw; /* only cleared */
    s16 startState;
    s16 startDir;
    s16 startAngle;
    s16 startYaw;
    SVECTOR *v[4];
    u8 pad20[4];
    SVECTOR corner[4];
} SwingDoor;

/* Blows up in three stages, each after enough damage. */
typedef struct {
    SVECTOR *v[4];
    u8 pad10[4];
    SVECTOR part[4];
    u8 pad34[0x10];
    s16 timer;
    s16 damage;
    s16 state;
    s16 type;
} Explosive;

/* A second model whose faces fall off one at a time when hit. */
typedef struct {
    u8 *model;
    s16 used[10];
    s16 count;
    s16 timer; /* no face falls while it runs */
    s16 shake;
    s16 hasFaces;
    s16 left;
} ShedFaces;

/* A lamp and its glow. */
typedef struct {
    s16 phase;
    s16 flicker;
    u8 pad4[2];
    s16 size;
    u8 r, g, b;
    u8 padB;
    s16 state; /* 0 hangs still, 1 swings, 2 stops, 999 glows without swinging */
    s16 swingX;
    s16 swingZ;
} Lamp;

/* A table that tips over when hit. */
typedef struct {
    s16 homeX;
    u8 pad2[2];
    s16 homeZ;
    u8 pad6[2];
    s16 tippedX;
    u8 padA[2];
    s16 tippedZ;
    u8 padE[2];
    s16 progress; /* 0x1000 when it lies on its side */
    s16 dir;
    s16 state; /* 0 stands, 1 falls, 2 lies */
    s16 speed;
    s16 homeY;
    s16 tilt;
    s16 bounces;
    s16 wrecked;
    s16 model;
} Table;

typedef struct {
    s16 item;
    s16 model;
    s16 event; /* index into gPickupEvents, 0 for none */
} Pickup;

/* An object placed in the level: the entries of gLevelObjects. */
typedef struct LevelObject {
    SVECTOR pos;
    SVECTOR rot;
    VECTOR scale;
    u8 *model;
    s16 col;
    s16 row;
    u16 type; /* type in the high byte, variant in the low one */
    s16 active;
    union {
        WallPanel panel;
        LiftDoors lift;
        SwingDoor door;
        Explosive explosive;
        ShedFaces shed;
        Lamp lamp;
        Table table;
        Pickup pickup;
        s16 spin;
        s16 timer;
        u8 bytes[0x50];
    } part;
    Collider box;
} LevelObject;

/* A character to spawn, in gSpawnRecords. */
typedef struct {
    u8 kind;
    u8 look; /* in gLooks */
    u8 armour; /* in steps of 5 */
    u8 weapon; /* plus one */
    u8 drop;
    u8 pathSpeed;
    u8 health; /* minus one */
    u8 pad7[2];
    u8 aimBlend; /* index into gAimBlends */
    u8 grenadeType; /* plus one */
    u8 grenades;
    s16 args[8]; /* for Actor.plan */
} SpawnRecord;

/* Spawns a group of characters once its condition holds: gSpawnTriggers. */
typedef struct {
    s16 type; /* the condition; 0x40 waits for room, 0x80 is done */
    u16 arg;
    s16 node;
    s16 entry; /* 1 and 2: by lift, from below and from above */
    s16 once;
    s16 reset;
    s16 dir;
    s16 formation;
    s16 ids[8]; /* in gSpawnRecords, -1 for none */
} SpawnTrigger;

/* A group on its way into the level, with its lift if it takes one. */
typedef struct {
    SVECTOR center;
    SVECTOR pos[8];
    SVECTOR rot[8];
    s16 ids[8];
    s16 count;
    u8 pad9A[2];
    s16 node;
    s16 floorY;
    s16 state; /* 0 lift arrives, 1 opens, 2 waits, 3 closes, 4 leaves */
    s16 height; /* of the lift over floorY; also counts frames */
    s16 model;
    u8 padA6[2];
    LiftDoors *doors;
    LevelObject body[2]; /* the lift and what it carries */
    s16 unk214; /* only cleared */
    s16 unk216; /* only cleared */
    s16 speed;
    s16 startHeight;
    s16 isExit;
    s16 radius; /* of the rings that mark an exit */
    s32 voice;
} SpawnGroup;

/* The last ten bodies left lying in the level. */
typedef struct {
    SVECTOR pos[10];
    s16 yaw[10];
    s16 headTex[10];
    s16 shirtTex[10];
    s16 legsTex[10];
    s16 shoesTex[10];
    s16 overlayTex[10];
    s16 bodyType[10];
    s16 serial[10]; /* the lowest is replaced first */
    u8 animId[10];
    u8 active[10];
    s16 unk104; /* only cleared */
    s16 nextSerial;
} BodyList;

/* Noises that enemies can hear. */
typedef struct {
    SVECTOR pos[20];
    s16 loudness[20];
    s16 timer[20];
    s16 count;
} NoiseList;

/* Something in flight, or one cell of a blast: gShots. */
typedef struct {
    SVECTOR pos;
    SVECTOR vel; /* blast: vx and vz are the cell's place in it */
    s16 timer;
    s16 active;
    s16 yaw;
    s16 owner; /* slot in gActors */
    s16 kind; /* 0 bullet, 1 blast, 2 explodes on impact */
    s16 damage;
} Shot;

typedef struct {
    s16 v[4];
} PairOffsets;

typedef struct {
    u8 code[16];
    void (*func)(s16 arg);
    s16 arg;
} CheatCode;

typedef struct {
    u8 *model;
} ModelRef;

#endif /* DH1_OBJECT_H */
