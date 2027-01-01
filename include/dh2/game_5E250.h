#ifndef DH2_GAME_5E250_H
#define DH2_GAME_5E250_H

/* Shared by src/dh2/game_5E250.c. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"

typedef struct {
    char name[8];
    s32 chan;
} McPort;

/* First 0x200 bytes of a save: what the memory card screen shows. */
typedef struct {
    char magic[2];
    u8 type;
    u8 blocks;
    char title[64];
    u8 pad44[28];
    u8 clut[32];
    u8 icon[3][128];
} SaveFile;

extern long gCardEvIoe;
extern long gCardEvError;
extern long gCardEvTimeout;
extern long gCardEvNew;
extern long gHwCardEvIoe;
extern long gHwCardEvError;
extern long gHwCardEvTimeout;
extern long gHwCardEvNew;
extern char *gCardStatusTexts[];
extern char *gCardErrorTexts[];
extern McPort gCardPorts[2];
extern SaveFile gCardFileHeader;
extern u8 gCardClut[];
extern u8 gCardIcon2[];
extern u8 gCardIcon3[];
extern u8 gCardIcon1[];
extern SVECTOR gSmokeShotOffset;

extern void createPlume(WeaponTarget *p);
s32 loadCardFile(char *name, u8 *dst, s16 slot);
void createBullet(SVECTOR *pos, SVECTOR *vel, struct Task *owner, s32 arg3, s16 arg4, s16 arg5, struct Task *arg6);
void createExplosiveShot(SVECTOR *pos, SVECTOR *rot, struct Task *owner, s32 a3, s16 a4);
void createShotgunBlast(Point3 *pos);
s32 isFirePressed(void);
void plumeTask();
void actorShellTask(void);
void explosiveShotTask();

#endif /* DH2_GAME_5E250_H */
