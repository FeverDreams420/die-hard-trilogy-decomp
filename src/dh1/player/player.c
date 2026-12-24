#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/engine/sound.h"
#include "dh1/gfx/model.h"
#include "dh1/level/bomb.h"
#include "dh1/level/collision.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/item.h"
#include "dh1/object/level_object.h"
#include "dh1/object/weapon.h"
#include "dh1/player/player.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/title.h"

void func_8005ABA8(PlayerObj *obj) {
    Unk80041178List *list;
    Unk800436E4_Probe *probe;
    s32 a;
    s16 floor;
    s16 ground;
    s16 landed;
    SVECTOR unused[3];
    char nl[2] = "\r\n";

    list = D_801F7D28->list;
    func_80039518((Unk80045EF4 *)obj);
    obj->x += obj->unk3C;
    obj->z += obj->unk44;
    obj->yaw += obj->turnRate;
    func_80031200((Unk80031200 *)obj);
    obj->unkC6 = -1;
    obj->unkC8 = 0;
    obj->unkBC = 0;
    probe = (Unk800436E4_Probe *)&obj->probex;
    obj->probex = obj->x;
    obj->probey = obj->y;
    obj->probez = obj->z;
    func_80042570(probe);
    func_80041C48(probe);
    if (obj->unkC0 != 0) {
        obj->x += obj->unkA4;
        obj->z += obj->unkA8;
    }
    obj->unkC0 = 0;
    if (obj->unk114.unk3E == 0) {
        list->entries[list->count].id = gCurTask->id;
        list->entries[list->count].obj = (Unk80041178 *)probe;
        list->count++;
    }
    obj->unk9E = -obj->yaw;
    ground = func_8005D780(obj);
    floor = obj->unkC6;
    func_80023E80(obj, &a, &a);
    if (floor == -1) {
        floor = ground;
    } else if (floor < ground) {
        floor = ground;
    }
    if (obj->state != 4) {
        if (floor + 0x80 < obj->y) {
            obj->state = 8;
            obj->anim.unk14 = 0;
        }
        if (obj->unkA6 > 0) {
            obj->y += obj->unkA6;
        }
        if (obj->state != 8 && floor < obj->y) {
            obj->y = floor;
        }
    } else if (obj->unkA6 < 0 && obj->unkA6 > -0x100) {
        obj->x = obj->prevx;
        obj->y = obj->prevy;
        obj->y = obj->y + obj->unkA6 - 10;
        obj->z = obj->prevz;
        obj->unk4C = 0;
        obj->unk50 = 0;
        obj->unk2E = -0x18;
        obj->state = 8;
        obj->probex = obj->x;
        obj->probey = obj->y;
        obj->probez = obj->z;
    }
    obj->y += obj->unk2E;
    if (obj->state == 8) {
        landed = 0;
        if (obj->y <= floor) {
            if (floor > ground) {
                if (obj->y < ground) {
                    floor = ground;
                }
                landed = -1;
            } else if (floor - obj->y < 0x100) {
                landed = -1;
            }
            if (landed == -1) {
                obj->unkB0 = 0x380;
                obj->state = 0;
                if (obj->unk50 < 0) {
                    setAnim(&obj->anim, D_8007C570[obj->weapon], 0, -200, 3);
                } else if (obj->unk50 > 0) {
                    setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 200, 3);
                } else {
                    setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0, 3);
                    obj->state = 0xC;
                }
                obj->unk2E = 0;
                obj->y = floor;
                obj->unk4C = 0;
            }
        }
        if (landed == 0) {
            if (D_801C1EF2 != 0) {
                obj->unk2E = stepTowards(obj->unk2E, -0x100, 8);
            } else {
                obj->unk2E = stepTowards(obj->unk2E, -0x100, 0x18);
            }
        }
    }
    if (obj->state != 4 && obj->state != 8 && obj->y < floor + 0x80) {
        obj->y = floor;
    }
    obj->unkA4 = 0;
    obj->unkA6 = 0;
    obj->unkA8 = 0;
    obj->unkC0 = 0;
    if (obj->y < 0) {
        obj->y = func_80023E80(obj, &a, &a);
        if (obj->state == 8) {
            obj->state = 0;
            if (obj->unk50 < 0) {
                setAnim(&obj->anim, D_8007C570[obj->weapon], 0, -200, 3);
            } else if (obj->unk50 > 0) {
                setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 200, 3);
            } else {
                setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0, 3);
                obj->state = 0xC;
            }
            obj->unk2E = 0;
            obj->y = floor;
            obj->unk4C = 0;
        }
    }
    obj->prevx = obj->x;
    obj->prevy = obj->y;
    obj->prevz = obj->z;
}

void func_8005B0F0(PlayerObj *obj) {
    if (obj->turnRate > -0x20) {
        obj->turnRate = stepTowards(obj->turnRate, -0x20, 8);
    } else {
        obj->turnRate = stepTowards(obj->turnRate, -0x40, 2);
    }
}

void func_8005B144(PlayerObj *obj) {
    if (obj->turnRate < 0x20) {
        obj->turnRate = stepTowards(obj->turnRate, 0x20, 8);
    } else {
        obj->turnRate = stepTowards(obj->turnRate, 0x40, 2);
    }
}

void func_8005B198(PlayerObj *obj) {
    obj->turnRate = stepTowards(obj->turnRate, 0, 0x10);
}

void func_8005B1CC(PlayerObj *obj) {
    obj->anim.speed = stepTowards(obj->anim.speed, 200, 24);
    obj->unk50 = func_80031C58(&obj->anim) << 1;
}

void func_8005B210(PlayerObj *obj) {
    obj->anim.speed = stepTowards(obj->anim.speed, -200, 24);
    obj->unk50 = func_80031C58(&obj->anim);
}

void func_8005B250(PlayerObj *obj) {
    Unk8005B554_114 *p = &obj->unk114;

    if (obj->anim.speed != 0) {
        obj->anim.speed = stepTowards(obj->anim.speed, 0, 24);
    }
    obj->unk50 = func_80031C58(&obj->anim);
    if (obj->unk4C > 0) {
        obj->unk4C -= 8;
        if (obj->unk4C < 0) {
            obj->unk4C = 0;
        }
    } else if (obj->unk4C < 0) {
        obj->unk4C += 8;
        if (obj->unk4C > 0) {
            obj->unk4C = 0;
        }
    }
    if (obj->anim.speed == 0 && (p->unkC != 0 || obj->fireDelay == 0)) {
        setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0, 8);
        obj->state = 12;
    }
}

void func_8005B34C(PlayerObj *obj) {
    if (obj->state == 9) {
        return;
    }
    if (obj->state == 0) {
        if (D_800A32AC[0] & 0x1000) {
            obj->unk50 = 100;
        } else if (D_800A32AC[0] & 0x4000) {
            obj->unk50 = -50;
        } else {
            obj->unk50 = 0;
        }
    }
    obj->state = 4;
    obj->unk2E = 200;
    if (obj->unk50 == 0) {
        setAnim(&obj->anim, 0x13, 0, 0xB8, 1);
    } else {
        setAnim(&obj->anim, 0x12, ((u16 *)D_800A353C[18].p)[10], 0xB8, 8);
    }
}

void func_8005B428(PlayerObj *obj) {
    obj->state = 1;
    setAnim(&obj->anim, D_8007C590[obj->weapon], 0, -350, 3);
    obj->unk4C = 0x30;
    obj->unk50 = 0;
}

void func_8005B488(PlayerObj *obj) {
    obj->state = 2;
    setAnim(&obj->anim, D_8007C590[obj->weapon], 0, 350, 3);
    obj->unk4C = -0x30;
    obj->unk50 = 0;
}

void func_8005B4E8(PlayerObj *obj) {
    D_800A2E84 = 0;
    obj->state = 5;
    setAnim(&obj->anim, 0x14, 2000, 500, 3);
    obj->unk4C = 0x60;
    obj->unk50 = 0;
    obj->unkB0 = 0x1C0;
    obj->anim.unk14 |= 1;
}

void func_8005B554(PlayerObj *obj) {
    D_800A2E84 = 0;
    obj->state = 6;
    setAnim(&obj->anim, 0x15, 2000, 500, 3);
    obj->unk4C = -0x60;
    obj->unk50 = 0;
    obj->unkB0 = 0x1C0;
    obj->anim.unk14 |= 1;
}

void func_8005B5C0(PlayerObj *obj) {
    s32 params[6];

    if (obj->grenades[obj->unkFE] != 0) {
        obj->state = 7;
        obj->unk32 = 0x18;
        obj->unk4C = 0;
        obj->unk50 = 0;
        obj->unk34 = obj->yaw;
        setAnim(&obj->anim, 0x16, 0x800, 0xA4, 4);
        if (obj->unk114.unk8 == 0 || --obj->unk114.unk8 == 0) {
            params[0] = 0x30;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF6;
            func_8004FB78(params);
            obj->unk114.unk8 = randRange(3) + 3;
        }
    }
}

void func_8005B6AC(PlayerObj *obj) {
    Unk8005B554_114 *st = &obj->unk114;
    s32 params[6];
    SVECTOR unused;
    s16 fired;
    s16 aim;

    fired = 0;
    if (obj->fireDelay != 0) {
        obj->fireDelay--;
    }
    if (obj->unk114.unkC != 0) {
        return;
    }
    aim = 0;
    if (D_800A3534 != NULL) {
        func_80028E14((Vec3s *)obj, D_800A3534, (Vec3s *)&D_800A34B4);
        aim = D_800A34B4.vx;
        if (ABS(D_800A34B4.vx) > 0x180) {
            aim = 0;
        }
    }
    switch (obj->weapon) {
    case 1:
        if (obj->fireDelay != 0) {
            if (!(*D_800A32AC & 0x40)) {
                obj->fireDelay = 0;
            }
            if (obj->fireDelay > 10) {
                obj->fireDelay = 10;
            }
        } else if (*D_800A32AC & 0x40) {
            params[0] = 6;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 0x800);
            func_800369FC((Unk800369FC *)obj, 1, 0, 0, aim);
            fired = -1;
            obj->fireDelay = 10;
            obj->unk114.unk42 = -1;
            if (--obj->ammo == 0) {
                st->unkA = 0;
                st->unkC = 10;
                st->unkE = -1;
            }
        }
        break;
    case 2:
        if (obj->fireDelay == 0) {
            if (*D_800A32AC & 0x40) {
                params[0] = 7;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                func_8004FB78(params);
                func_80056ADC((SVECTOR *)obj, 0xA00);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                fired = -1;
                obj->unk114.unk42 = -1;
                obj->fireDelay = 0x1E;
                if (--obj->ammo != 0) {
                    st->unkA = 0;
                    st->unkC = 10;
                    st->unkE = -1;
                }
            }
        } else if (!(*D_800A32AC & 0x40)) {
            obj->fireDelay = 0;
        }
        break;
    case 3:
        if (obj->fireDelay == 0 && (*D_800A32AC & 0x40)) {
            params[0] = 8;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 0xA00);
            func_800369FC((Unk800369FC *)obj, 1, 0, 0, aim);
            fired = -1;
            obj->unk114.unk42 = -1;
            obj->fireDelay = 2;
            if (--obj->ammo == 0 && st->unkA != 0) {
                st->unkA = 0;
                st->unkC = 10;
                st->unkE = -1;
            }
        }
        break;
    case 4:
        if (obj->fireDelay == 0 && (*D_800A32AC & 0x40)) {
            params[0] = 9;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 0xC00);
            func_800369FC((Unk800369FC *)obj, 2, 0, 0, aim);
            fired = -1;
            obj->unk114.unk42 = -1;
            obj->fireDelay = 3;
            if (--obj->ammo == 0 && st->unkA != 0) {
                st->unkA = 0;
                st->unkC = 10;
                st->unkE = -1;
            }
        }
        break;
    case 5:
        if (obj->fireDelay != 0) {
            if (!(*D_800A32AC & 0x40)) {
                obj->fireDelay = 0;
            }
        } else if (*D_800A32AC & 0x40) {
            params[0] = 7;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 0xC00);
            func_800369FC((Unk800369FC *)obj, 10, 0, -1, aim);
            fired = -1;
            obj->unk114.unk42 = -1;
            obj->fireDelay = 0x1E;
            if (--obj->ammo != 0) {
                st->unkA = 0;
                st->unkC = 10;
                st->unkE = -1;
            }
        }
        break;
    case 6:
        if (obj->fireDelay == 0 && (*D_800A32AC & 0x40)) {
            params[0] = 10;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 0xE00);
            func_800369FC((Unk800369FC *)obj, 3, 0, 0, aim);
            fired = -1;
            obj->unk114.unk42 = -1;
            obj->fireDelay = 4;
            if (--obj->ammo == 0 && st->unkA != 0) {
                st->unkA = 0;
                st->unkC = 10;
                st->unkE = -1;
            }
        }
        break;
    }
    if (fired != 0 && obj->weapon != 1 && obj->ammo <= 0 && st->unkC == 0) {
        func_80051778(1, -1);
        obj->weapon = 1;
        obj->ammo = 0xF;
        st->unkA = 0;
        st->unkC = 10;
        st->unkE = -1;
    }
    if (D_801C1EF8 != 0) {
        obj->ammo = 999;
    }
    if (*gPadPressed & 0x80) {
        func_8005B5C0(obj);
    }
}

void func_8005BD54(PlayerObj *obj) {
    u16 *e = (u16 *)D_800A353C[obj->anim.id].p;
    s32 params[6];

    switch (obj->unk114.unk6) {
    case 0:
        if (e[10] < obj->anim.time) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = -0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 1);
            obj->unk114.unk6 = 1;
        }
        break;
    case 1:
        if (obj->anim.time < e[10]) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = 0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 1);
            obj->unk114.unk6 = 0;
        }
        break;
    }
    func_8005B6AC(obj);
    if (obj->state == 7) {
        return;
    }
    if (gPadPressed[0] & 0x10) {
        func_8005B34C(obj);
    } else if (D_800A32AC[0] & 2) {
        func_8005B554(obj);
    } else if (D_800A32AC[0] & 1) {
        func_8005B4E8(obj);
    } else if (!(D_800A32AC[0] & 4) && (D_800A32AC[0] & 8)) {
        func_8005B488(obj);
    } else if (!(D_800A32AC[0] & 4)) {
        setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0, 8);
        obj->state = 12;
        obj->unk4C = 0;
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
}

void func_8005BFCC(PlayerObj *obj) {
    u16 *e = (u16 *)D_800A353C[obj->anim.id].p;
    s32 params[6];

    switch (obj->unk114.unk6) {
    case 0:
        if (e[10] < obj->anim.time) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = -0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 1);
            obj->unk114.unk6 = 1;
        }
        break;
    case 1:
        if (obj->anim.time < e[10]) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = 0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 1);
            obj->unk114.unk6 = 0;
        }
        break;
    }
    func_8005B6AC(obj);
    if (obj->state == 7) {
        return;
    }
    if (gPadPressed[0] & 0x10) {
        func_8005B34C(obj);
    } else if (D_800A32AC[0] & 1) {
        func_8005B4E8(obj);
    } else if (D_800A32AC[0] & 2) {
        func_8005B554(obj);
    } else if (!(D_800A32AC[0] & 8) && (D_800A32AC[0] & 4)) {
        func_8005B428(obj);
    } else if (!(D_800A32AC[0] & 8)) {
        setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0, 8);
        obj->state = 12;
        obj->unk4C = 0;
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
}

void func_8005C244(PlayerObj *obj) {
    if (D_800A2E84 != 0) {
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 0, 0);
        obj->state = 0;
        obj->unk4C = 0;
        obj->unkB0 = 0x380;
        obj->anim.unk14 &= ~1;
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else {
        func_8005B198(obj);
    }
}

void func_8005C2E8(PlayerObj *obj) {
    if (D_800A2E84 != 0) {
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 0, 0);
        obj->state = 0;
        obj->unk4C = 0;
        obj->unkB0 = 0x380;
        obj->anim.unk14 &= ~1;
    }
    if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
}

void func_8005C38C(PlayerObj *obj) {
    u16 *e = (u16 *)D_800A353C[obj->anim.id].p;
    s32 params[6];

    switch (obj->unk114.unk6) {
    case 0:
        if (e[10] < obj->anim.time) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = -0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 1);
            obj->unk114.unk6 = 1;
        }
        break;
    case 1:
        if (obj->anim.time < e[10]) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = 0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 1);
            obj->unk114.unk6 = 0;
        }
        break;
    }
    func_8005B6AC(obj);
    if (obj->state == 7) {
        return;
    }
    if (gPadPressed[0] & 0x10) {
        func_8005B34C(obj);
    } else if (D_800A32AC[0] & 1) {
        func_8005B4E8(obj);
    } else if (D_800A32AC[0] & 2) {
        func_8005B554(obj);
    } else if (D_800A32AC[0] & 0x1000) {
        func_8005B1CC(obj);
        D_800A311C = 0x80;
    } else if (D_800A32AC[0] & 0x4000) {
        func_8005B210(obj);
        D_800A311C = -0x40;
    } else if (!(D_800A32AC[0] & 8) && (D_800A32AC[0] & 4)) {
        func_8005B428(obj);
    } else if (!(D_800A32AC[0] & 4) && (D_800A32AC[0] & 8)) {
        func_8005B488(obj);
    } else {
        func_8005B250(obj);
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
}

void func_8005C658(PlayerObj *obj) {
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
    obj->unk2E = stepTowards(obj->unk2E, -500, 24);
    if (obj->unk2E <= 0) {
        obj->state = 8;
    }
}

void func_8005C6F0(PlayerObj *obj) {
    s16 y = obj->unkC6;
    s16 h;
    s32 tmp;

    h = func_80023E80(obj, &tmp, &tmp);
    if (y == -1) {
        y = h;
    } else if (y < h) {
        y = h;
    }
    if (y >= obj->y) {
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 200, 3);
        obj->state = 0;
        obj->unk2E = 0;
        obj->y = y;
        obj->unk4C = 0;
    } else {
        obj->unk2E = stepTowards(obj->unk2E, -500, 24);
    }
    obj->unkC6 = -1;
}

void func_8005C7C4(PlayerObj *obj) {
    int *info = D_800A353C[obj->anim.id].p;

    obj->yaw = obj->unk34;
    if (obj->unk32 != 0) {
        if (obj->anim.time >= ((u16 *)info)[10]) {
            func_80036FAC(obj, obj->unkFE);
            obj->grenades[obj->unkFE]--;
            if (obj->grenades[obj->unkFE] == 0) {
                func_8005C8D0(obj);
            }
            obj->unk32 = 0;
        }
    } else if (obj->anim.speed + obj->anim.time >= info[0]) {
        obj->yaw = obj->unk34;
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 0, 0);
        obj->state = 0;
    }
}

void func_8005C8D0(PlayerObj *p) {
    if (++p->unkFE >= 3) {
        p->unkFE = 0;
    }
    switch (p->unkFE) {
        case 1:
            if (p->grenades[1] == 0) {
                if (p->grenades[2] != 0) {
                    p->unkFE = 2;
                } else {
                    p->unkFE = 0;
                }
            }
            break;
        case 2:
            if (p->grenades[2] == 0) {
                p->unkFE = 0;
            }
            break;
    }
    func_80051778(p->unkFE, 0);
}

void func_8005C978(PlayerObj *obj) {
    Unk8005B554_114 *p = &obj->unk114;

    if (obj->anim.time > 0x400) {
        if (obj->unk50 != 0) {
            setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 0, 0);
            obj->state = 0;
        } else {
            setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0, 0);
            obj->state = 12;
        }
        obj->unk4C = 0;
        obj->anim.unk14 &= ~1;
        p->unk2 = 20;
    }
    func_8005B198(obj);
}

void func_8005CA3C(PlayerObj *obj) {
}

void func_8005CA44(PlayerObj *obj) {
    if (D_800A2E84 != 0) {
        obj->anim.time = obj->anim.prevTime;
        obj->state = 11;
        obj->anim.speed = 0;
        obj->unk114.unk0 = 60;
        D_801F7D50.unk0 = NULL;
    }
    obj->anim.prevTime = obj->anim.time;
    func_8005B198(obj);
}

void func_8005CA98(PlayerObj *obj) {
    if (obj->unk114.unk0 != 0) {
        obj->unk114.unk0--;
    } else {
        D_800A32CC = -1;
        func_80050738(D_800A339C);
        func_80052E18(4);
        obj->unk114.unk0 = 0xFF;
    }
}

void func_8005CB00(PlayerObj *obj) {
    Unk8005B554_114 *p = &obj->unk114;

    if (gPadPressed[0] & 0x80) {
        func_8005B5C0(obj);
        return;
    }
    if (gPadPressed[0] & 0x10) {
        func_8005B34C(obj);
    } else if (D_800A32AC[0] & 1) {
        func_8005B4E8(obj);
    } else if (D_800A32AC[0] & 2) {
        func_8005B554(obj);
    } else if (D_800A32AC[0] & 0x1000) {
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 24, 8);
        obj->state = 0;
    } else if (D_800A32AC[0] & 0x4000) {
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, -24, 8);
        obj->state = 0;
    } else if (!(D_800A32AC[0] & 8) && (D_800A32AC[0] & 4)) {
        func_8005B428(obj);
    } else if (!(D_800A32AC[0] & 4) && (D_800A32AC[0] & 8)) {
        func_8005B488(obj);
    } else if ((D_800A32AC[0] & 0x40) && p->unkC == 0) {
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 0, 0);
        obj->state = 0;
        obj->fireDelay = 0;
        func_8005B6AC(obj);
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
        return;
    }
    if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
        return;
    }
    func_8005B198(obj);
}
