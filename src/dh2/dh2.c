#include "common.h"
#include "psyq/libspu.h"
#include "task.h"

extern struct Task *D_800B6DE0;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef struct {
    u8 r, g, b, cd;
} CVECTOR;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk800B6F00;

extern void (*volatile D_800B7350)(void);

typedef struct {
    u8 pad0[0x38];
    SVECTOR unk38;
    u8 pad40[0x20];
    SVECTOR unk60;
    SVECTOR unk68;
} Unk800B7398;

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s32 unk8;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
} Unk800462F0_Obj;

typedef struct {
    SVECTOR v[16];
    SVECTOR unk80[16];
    s32 unk100;
    u8 pad104[4];
    s16 unk108[16];
    s16 unk128[16];
    s32 unk148[16];
    s16 unk188[16];
    s16 unk1A8;
    u8 pad1AA[2];
} Unk800462F0_Mesh;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk8002A35C;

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

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B621C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6230);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6238);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6240);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6250);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6258);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B625C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6260);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6268);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B626C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6278);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6280);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6288);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6290);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6294);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6298);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62A0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62A8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62B0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62B8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62C0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62C8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62DC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62E4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62EC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62F4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62FC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6304);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B630C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6314);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B631C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6324);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B632C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6334);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B633C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6344);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B634C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6354);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B635C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6364);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B636C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6374);

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8[0x10];
} Entry18;

typedef struct {
    s16 x, y, w, h;
} RECT;

typedef struct {
    u32 tag;
    u32 code[15];
} DR_ENV;

typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    DR_ENV dr_env;
} DRAWENV;

typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0;
    u8 pad1;
} DISPENV;

typedef struct {
    char text[32];
    u8 r, g, b, pad;
    s32 time;
    s16 unk28;
    s16 unk2A;
} CreditLine;

extern int ClearImage(RECT *rect, u8 r, u8 g, u8 b);
s32 func_80025570(s32 value, s32 target, s32 step);
void func_80071FDC(void);
void func_800720E4(void);

void func_8006C638(s32 arg0, s32 arg1);

typedef struct {
    u8 maps[8][0x2F0];
    s16 unk1780;
    s16 unk1782;
    s16 unk1784;
    s16 unk1786;
    s16 unk1788;
    s16 unk178A;
    s16 unk178C;
    s16 unk178E;
} Unk800B7370;

extern void SetGraphDebug(int level);
void func_80066474(void);
void func_80070C98(void);
void func_8003D6D4(void);
void func_80025E38(void);
void func_80031B9C(void);
void func_80023AC0(void);
extern s16 D_800B6FD8;
extern s16 D_800B63DC;
extern s16 D_800B6E68;
extern s16 D_800B6D38;
extern u16 D_800B6C30;
extern s16 D_800B6C68;
extern Unk800B7370 *D_800B7370;
extern Unk800B6F00 *D_800B6F00;
extern s16 D_800B6AA0;
extern s16 D_800B6CE0;
extern s32 D_800B6CC8;
extern s32 D_800B6D08;
extern s32 D_800B6A6C;
extern s32 D_800B6C48;
extern s16 D_800B72A0;
extern s16 D_800B6AD8;
extern s16 D_800B7238;
extern s16 D_800B7430;
extern s16 D_800B7260;
extern s16 D_800B7110;

extern void func_8007FD1C(void);
extern void func_8007FFB4(void);
extern long OpenEvent(unsigned long desc, long spec, long mode, long (*func)());
extern long EnableEvent(long event);
extern long D_800B6ED0;
extern s32 D_800B6CC8;
extern s16 D_800B639E;
extern s16 D_800B63DC;
long func_80024314();

extern s16 D_800B63DC;
extern long D_800B6ED0;
extern long CloseEvent(long event);
extern void func_8007FD1C(void);
extern void func_8007FFB4(void);

extern void SetFogNear(s32 a, s32 h);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX D_80169F78;
extern SVECTOR D_800B6E90;
extern SVECTOR D_800B6E00;
extern SVECTOR D_800B6F28;
extern SVECTOR D_800B6F50;
extern s16 D_800B70D0;

extern SVECTOR D_800B6E90;
extern SVECTOR D_800B6E00;
extern SVECTOR D_800B6F28;
extern SVECTOR D_800B6F50;

extern MATRIX D_80169F78;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s16 D_800B70D0;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 pad12;
    s32 unk14;
    s32 unk18;
} Unk80020030_Prim;

extern void *D_800B7140;
extern u8 *D_800B70A8;
extern SVECTOR D_800B6E00;
extern SVECTOR D_800B72C0;
extern MATRIX D_80169F78;
extern VECTOR D_801C9980;
extern s32 D_800B63A8;
extern MATRIX D_801F9644;
extern Unk8002A35C D_800B67D0;
extern s32 D_800B6A90;
extern s32 D_800B7198;
extern s32 D_800B6F30;
extern void PushMatrix(void);
extern void PopMatrix(void);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
extern MATRIX *func_8002702C(SVECTOR *r, MATRIX *m);
extern MATRIX *func_80027444(SVECTOR *r, MATRIX *m);
extern MATRIX *func_80085EA0(MATRIX *m, VECTOR *v);
extern void func_80030E08(Unk80020030_Prim *p);

extern s32 D_801F9A5C[];
extern s32 *D_800B71F0;
u32 func_80072780(void *data, s16 i);
s32 func_80072798(void *data, s16 i);
void *func_80072768(void *data, s16 i);
s32 *func_80031FBC();
void func_80031FB4();
void func_80031F90();

extern s32 D_801F9A5C[];
extern s32 *D_800B71F0;
s32 func_80024F60(s32 size);
u32 func_80072780(void *data, s16 i);

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    void *unk8;
} Unk80020444;

extern u8 D_801F9664[];
extern s32 *D_800B71F0;
extern Unk800B7398 *D_800B7398;
s32 func_80024F60(s32 size);
extern s32 D_801F9A5C[];

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
} Unk80020560;

extern SVECTOR D_800B6E00;
extern SVECTOR D_800B6E90;
extern SVECTOR D_800B6C28;
void func_8007583C(void);

extern SVECTOR D_800B6E90;
extern SVECTOR D_800B6E00;
extern SVECTOR D_800B72C0;
extern MATRIX D_80169F78;
extern VECTOR D_801C9980;
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *func_80027444(SVECTOR *r, MATRIX *m);
extern void func_80024C98(MATRIX *m);
extern MATRIX *func_80085EA0(MATRIX *m, VECTOR *v);

extern SVECTOR D_800B6C28;
extern SVECTOR D_800B72C0;
extern SVECTOR D_800B6E90;
extern MATRIX D_80169F78;
extern VECTOR D_801C9980;
MATRIX *func_80027674(SVECTOR *rot, MATRIX *m);
extern MATRIX *func_80027444(SVECTOR *r, MATRIX *m);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern MATRIX *func_80085EA0(MATRIX *m, VECTOR *v);
extern void func_80024C98(MATRIX *m);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);

void func_8002069C(void);

typedef struct {
    u8 pad0[0x74];
    s16 unk74;
    s16 unk76;
} Unk8002087C;

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800880E0);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800880F4);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088100);

extern SVECTOR D_800B7158;

extern SVECTOR D_800B6ED8;

typedef struct {
    u8 pad0[0x16C];
    s32 unk16C;
} Unk80021780;

extern struct Task *volatile D_801F7544;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk800219ECPos;

typedef struct {
    u8 pad0[0x162];
    Unk800219ECPos unk162;
    u8 pad168[4];
    s32 unk16C;
} Unk800219EC;

typedef struct {
    u8 pad0[0x188];
    s16 unk188;
    s16 unk18A;
    s16 unk18C;
    s16 unk18E;
} Unk80021E10;

extern s16 D_800B639E;

extern s16 D_800B6AA0;
extern s16 D_800B6C90;
extern Unk8002A35C D_800B67D0;
extern SVECTOR D_800B7158;
extern SVECTOR D_800B6ED8;
s32 func_800754C8(s32);

typedef struct {
    u8 pad0[0x10];
    u8 unk10[0x134];
    s32 unk144;
    s16 unk148;
    s16 unk14A;
    u8 pad14C[8];
    s32 unk154;
    u8 pad158[8];
    s16 unk160;
    u8 pad162[0xE];
    s16 unk170;
    s16 unk172;
    s16 unk174;
    s16 pad176;
    s16 unk178;
    s16 unk17A;
    u8 pad17C[8];
    s16 unk184;
    s16 unk186;
    s16 unk188;
    u8 pad18A[6];
    s16 unk190;
} Unk8002225C;

extern s16 D_800B72E0;
extern s32 *D_800B7088;

extern s16 D_800B6FD8;
void func_8001EB30(void);

extern s16 D_800B70B8;
extern s16 D_800B6B70;
extern s16 D_800B6CB0;
extern u8 *D_800B6C40;
extern u8 *D_800B6C44;

extern volatile s32 D_800B725C;
extern u16 D_8009B47C;
extern s32 D_800B7258[];
extern s16 D_800B6C60[3];
extern s16 D_800B6390;
extern s16 D_800BD994[];
extern s16 D_80169F98[];
extern u8 D_80169FDC;
struct Task *func_80072F2C(void (*fn)(), s16 size);
void func_80033730(s16 *angle, s16 *speed);
void func_80072044(void);
void func_80072484(void);
void func_80070CFC(void);
void func_80070D90(void);
void func_80072094(void);
void func_800725EC(void);
void func_800645A8(void);
void func_8003DBC4(void);
void func_800665E4(void);
void func_80071F20(void);
void func_80023858(void);
void func_80024124(void);
extern s32 DrawSync(s32 mode);

/* defined in map.c */
void func_8001E890(void);
void func_8001EA84(void);
void func_8001EB30(void);
void func_8001EC38(void);
s32 func_80020030(Unk80020030_Prim *p, SVECTOR *pos, SVECTOR *ang);
void func_80020560(s32 arg0);
void func_80020634(void);
void func_8002069C(void);
void func_800223BC(void);
void func_80022B58(void);
void func_8002318C(void);

extern s16 D_800B7430;
extern struct Task *D_801F759C;
extern struct Task *D_801F75A0;
struct Task *func_80072F2C(void (*fn)(), s16 size);
void func_8006E740(void);
void func_800469A8(void);
void func_8006FDB8(void);
void func_80046498(void);

void func_800234D8(void) {
    D_801F759C = func_80072F2C(func_8006E740, 0x4C);
    if (D_800B7430 == 5 || D_800B7430 == 6) {
        func_80072F2C(func_800469A8, 0);
    }
    if (D_800B7430 == 7) {
        func_80072F2C(func_8006FDB8, 0x164);
        func_80072F2C(func_8006FDB8, 0x164);
        func_80072F2C(func_8006FDB8, 0x164);
        func_80072F2C(func_8006FDB8, 0x164);
    }
    D_801F75A0 = func_80072F2C(func_80046498, 0x28);
}

void func_8003DBC4(void);
void func_80022CA8(void);
void func_800665E4(void);
void func_80023858(void);
void func_80024124(void);
void func_800643F0(void);
void func_80071F20(void);
void func_80071FDC(void);
void func_800720E4(void);
void func_8002318C(void);
void func_8003D1F8(s16 arg);
extern s32 DrawSync(s32 mode);
extern int VSync(int mode);
extern s16 D_800B6B08;
extern s16 D_800B6D38;
extern s16 D_800B7040;
extern s16 D_800B7260;

void func_8002359C(void) {
    func_8003DBC4();
    DrawSync(0);
    func_80022CA8();
    func_80024314();
    func_80024314();
    func_800665E4();
    if (D_800B6AA0 == 9) {
        func_80023858();
    } else if (D_800B6B08 == 6 && D_800B6D38 == 0) {
        D_800B7040 = 0;
        DrawSync(0);
        VSync(0);
        func_8001EA84();
        func_80024124();
        func_80072F2C(func_800643F0, 0x58);
        func_8001EA84();
        if (D_800B6AA0 == 2) {
            func_80071F20();
            func_80071FDC();
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_800720E4;
            }
        } else {
            func_8003D1F8(D_800B7260);
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_8002318C;
            }
        }
    }
}

extern s16 D_800B6FC0;
int SetDispMask(int mask);

void func_8002370C(void) {
    if (D_800B6FC0 != 0 && --D_800B6FC0 == 0) {
        SetDispMask(1);
    }
}

extern s16 D_800B6FC0;
int SetDispMask(int mask);

void func_80023754(s32 mask) {
    VSync(0);
    SetDispMask(0);
    D_800B6FC0 = mask;
}

extern s16 D_800B6AF8;
extern s16 D_800B6AA0;
extern s16 D_800B70B8;
extern void func_800789FC(void);
extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern int VSync(int mode);
void func_800739C0(void);
void func_80071EEC(void);
void func_80022B58(void);
void func_80071FDC(void);
void func_800720E4(void);

void func_8002378C(void) {
    s16 i;

    if (D_800B6AF8 == 2) {
        D_800B6AA0 = 2;
        i = 19;
        func_800789FC();
        CdControlB(8, 0, 0);
        do {
            VSync(0);
        } while (i--);
        func_800739C0();
        func_80071EEC();
        D_800B70B8 = 2;
        func_80022B58();
        func_80071FDC();
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_800720E4;
        }
    }
}

extern s16 D_800B72E0;
extern s16 D_800B6AF8;
extern s16 D_800B6AA0;
extern s32 DrawSync(s32 mode);
extern void StopPAD(void);
extern s16 D_800B6D38;
void func_8003D7BC(void);
void func_80023754(s32 mask);
void func_800735F8(s16 mask);
void func_80073D10(void);
void func_80023920(void);

void func_80023858(void) {
    D_800B6DE0->unk14 = 0;
    if (D_800B72E0 == 0) {
        func_8003D7BC();
        D_800B6AF8 = 1;
        D_800B6D38 = 0;
        D_800B6AA0 = 2;
        func_80023754(2);
        DrawSync(0);
        func_8001EB30();
        StopPAD();
        func_800735F8(1);
        func_80073D10();
    }
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80023920;
    }
    func_80023920();
}

extern SVECTOR D_800B621C;
extern s32 D_800B6CC8;
extern s32 D_800B6D08;
extern s16 D_800B72E0;
extern s16 D_800B72A0;
extern u8 D_800B63E0[];
extern u8 D_800B63F4[];
extern void func_8007870C(void);
extern char *func_80078980(char *);
extern void func_80076478(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void func_800246A8(s16 arg0);
void func_8002370C(void);
void func_800223BC(void);

void func_80023920(void) {
    SVECTOR unused = D_800B621C;

    D_800B6DE0->unk14++;
    func_800246A8(0x140);
    D_800B6CC8++;
    D_800B6D08++;
    func_8002370C();
    if (D_800B6DE0->unk14 >= 5) {
        if (D_800B72E0 != 0) {
            func_8007870C();
        }
        func_800223BC();
        if (D_800B72A0 == 4) {
            func_80078EBC(5);
        } else {
            func_80078EBC(1);
        }
    } else {
        func_80076478(0xA0, 0x78, func_80078980("LOADING"), 0x800, 0x400, D_800B63E0, D_800B63F4);
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6384);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6390);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6394);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63A0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63A8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63AC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63B0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63B4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63B8);

extern s16 D_800B6B08;
extern s16 D_800B6AF8;
void func_8002378C(void);

void func_80023A68(void) {
    struct Task *t;

    if (D_800B6B08 == 6) {
        D_800B6AF8 = 1;
        t = D_800B6DE0;
        if (t->func == D_800B7350) {
            TRAP();
        } else {
            t->func = func_8002378C;
        }
    }
}

void func_8003DAC4(void);

void func_80023AC0(void) {
    struct Task *t;

    func_80072F2C(func_8003DAC4, 0x10);
    t = D_800B6DE0;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_80023A68;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80023B20);

extern s16 D_800B7260;
extern s16 D_800B6A64;
extern s16 D_800B6C10;
extern s16 D_800B6430;
void func_80023E40(void);
void func_80023B20(void);

void func_80023DA0(void) {
    D_800B6B08 = 7;
    D_800B6A64 = 0;
    D_800B6C10 = 0;
    D_800B6430 = -1;
    D_800B7430 = D_800B7260;
    func_80023E40();
    func_80072F2C(func_8003DAC4, 0x10);
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80023B20;
    }
}

typedef struct {
    u32 ot[0x400];
    u32 ot2[7];
    u8 *prim;
    u8 data[0x17704];
} FrameBuf;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    s32 xy2;
    u16 uv2;
    u16 pad1;
    s32 xy3;
    u16 uv3;
    u16 pad2;
} Unk8002B728_Prim;

extern s16 D_800B63B4;
extern s16 D_800B63B6;
extern s16 D_800B63B8;
extern s16 D_800B63BA;
extern s16 D_800B73C8;
extern s16 D_800B6B20;
extern s16 D_800B6B58;
extern s16 D_800B6B60;
extern s16 D_800B7208;
extern s16 D_800B7150;
extern s32 D_800B63A0;
extern s16 D_800BD974[];
extern s16 D_800B73C0;
extern FrameBuf D_8016A2F8[2];
extern u8 D_801DA35C[];
extern u8 D_801E835C[];
extern u32 *D_800B7018;
extern u32 *D_800B7060;
extern u32 *ClearOTagR(u32 *ot, s32 n);
extern Unk8002B728_Prim *D_800B6B90;
extern u8 *D_800B6B28;
extern struct Task *D_801F7540[];
extern void func_800862A0(s32 a);
int ResetGraph(int mode);
void func_80022460(void);
void func_800226B0(void);

void func_80023E40(void) {
    s16 i;

    D_800B63B4 = 0;
    D_800B63B6 = 0;
    D_800B63B8 = 0;
    D_800B73C8 = 20;
    VSync(0);
    DrawSync(0);
    D_800B73C8 = 21;
    D_800B6B20 = 0;
    D_800B73C8 = 22;
    func_8001EB30();
    ResetGraph(3);
    D_800B73C8 = 23;
    func_800735F8(1);
    D_800B73C8 = 24;
    D_800B6B58 = 0x4000;
    D_800B6B60 = 0;
    D_800B73C8 = 25;
    func_80022460();
    D_800B73C8 = 26;
    D_800B7208 = 0;
    D_800B7150 = 0;
    D_800B6CC8 = 1;
    D_800B63A0 = 1;
    D_800B639E = 1;
    D_800B63BA = 0;
    *(volatile s32 *)D_800B7258 = 0;
    D_800B725C = 0;
    i = 7;
    do {
        D_800BD974[i] = 0;
    } while (i--);
    D_800B73C0 = 0;
    D_8016A2F8[0].prim = D_801DA35C;
    D_8016A2F8[1].prim = D_801E835C;
    func_800226B0();
    D_800B7018 = D_8016A2F8[(D_800B73C0 + 1) & 1].ot;
    D_800B7060 = D_8016A2F8[(D_800B73C0 + 1) & 1].ot2;
    ClearOTagR(D_800B7018, 0x400);
    ClearOTagR(D_800B7060, 5);
    D_800B7018 = D_8016A2F8[D_800B73C0].ot;
    D_800B7060 = D_8016A2F8[D_800B73C0].ot2;
    ClearOTagR(D_800B7018, 0x400);
    ClearOTagR(D_800B7060, 5);
    D_800B6B90 = (Unk8002B728_Prim *)D_8016A2F8[D_800B73C0].data;
    D_800B6B28 = (u8 *)D_800B6B90;
    D_800B70A8 = D_800B7140 = D_8016A2F8[D_800B73C0].prim;
    func_800862A0(0x100);
    D_800B639E = 1;
    D_801F7540[0] = D_800B6DE0;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63C0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63C4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63C8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63CC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63DC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63E0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63E4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63E8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63EC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63F0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63F4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B63F8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6400);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6404);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6418);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B641C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6420);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6424);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B642C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6430);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6434);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6438);

void func_800645F8(void);
void func_8002359C(void);
void func_8002318C(void);

void func_80024124(void) {
    struct Task *t;

    func_80023E40();
    if (D_800B7260 != D_800B7430) {
        t = func_80072F2C(func_8003DAC4, 0x10);
        if (t != NULL) {
            D_800B6B08 = 7;
            t->flags = 0;
            D_800B7430 = D_800B7260;
            func_80072F2C(func_800645F8, 0x3FF);
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_8002359C;
            }
        }
    } else if (D_800B6D38 == 2) {
        func_800735F8(1);
        if (func_80072F2C(func_800645F8, 0x3FF) != NULL) {
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_8002359C;
            }
        }
    } else {
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8002318C;
        }
    }
}

typedef struct {
    u8 disp[0x14];
    u8 draw[0x5C];
} Unk801D9A20;

extern volatile u16 D_800B7400;
extern Unk801D9A20 D_801D9A20[];
extern volatile s16 D_800B6F80;
extern volatile s16 D_800B6F10;
extern void PutDispEnv(void *env);

void func_80024274(void) {
    PutDispEnv(&D_801D9A20[(s16)D_800B7400]);
    D_800B6F80 = D_800B7400;
    D_800B6F10 = 0;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;

extern TILE D_800934EC;
extern s32 DrawSync(s32 mode);
extern void SetTile(TILE *p);
extern void DrawPrim(void *p);

void func_800242D4(void) {
    DrawSync(-1);
    SetTile(&D_800934EC);
    DrawPrim(&D_800934EC);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80024314);

extern s32 D_800B7198;
extern s32 D_800B6F30;

s32 func_80024664(s16 n) {
    if (D_800B7198 & 0xFFFFE000) {
        return -1;
    }
    if (D_800B6F30 < n) {
        return -1;
    }
    if (D_800B6F30 > 6000) {
        return -1;
    }
    return 0;
}

extern Unk800B7370 *D_800B7370;
extern s16 D_800B70E8;
extern s16 D_800B71C8;

void func_800246A8(s16 arg0) {
    D_800B70E8 = arg0;
    if (D_800B7370->unk178A == 0) {
        D_800B71C8 = 0x100;
    } else {
        D_800B71C8 = 0xF0;
    }
}

s32 func_800246DC(u8 *p, s32 n) {
    s32 sum = 0;

    while (n--) {
        sum += *p++;
    }
    return sum;
}

extern s16 D_800B639E;
extern int func_80072734(s32 a, s32 b, s32 t);

s16 func_8002470C(s16 a, s16 b) {
    s16 t = D_800B639E * 682;

    if (D_800B639E < 3) {
        return a;
    }
    if (t > 0x1000) {
        t = 0x1000;
    }
    return func_80072734(a, b, t);
}

s16 func_80024790(s32 v, s32 lim) {
    s32 m = ABS(v);

    lim = ABS(lim);
    if (m < lim) {
        return v;
    }
    if (v < 0) {
        return -lim;
    }
    return lim;
}

extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern MATRIX D_801F9644;
extern MATRIX *func_8002702C(SVECTOR *r, MATRIX *m);

void func_800247D0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_8002702C(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern MATRIX D_80169F78;
extern VECTOR D_801F6C7C;
extern s32 D_800B7198;
s32 func_80025B40(s32 x);

u8 func_80024864(v)
SVECTOR *v;
{
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    RotTrans(v, &D_801F6C7C, &D_800B7198);
    if (D_801F6C7C.vz < 0x100) {
        return 1;
    }
    if (D_801F6C7C.vz > 0x3000) {
        return 3;
    }
    if (D_801F6C7C.vz < func_80025B40(D_801F6C7C.vx)) {
        return 2;
    }
    return 6;
}

void func_80024914(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *out) {
    s32 ax, ay, az;
    s32 cx, cy, cz;
    s32 nx, ny, nz;
    s32 len;

    ax = (a->vx - b->vx) >> 2;
    ay = (a->vy - b->vy) >> 2;
    az = (a->vz - b->vz) >> 2;
    cx = (c->vx - b->vx) >> 2;
    cy = (c->vy - b->vy) >> 2;
    cz = (c->vz - b->vz) >> 2;
    nx = ay * cz - az * cy;
    ny = az * cx - ax * cz;
    nz = ax * cy - ay * cx;
    len = nx * nx + ny * ny + nz * nz;
    if (len > 0) {
        len = SquareRoot0(len);
    } else {
        len = 0;
    }
    if (len != 0) {
        out->vx = (nx << 12) / len;
        out->vy = (ny << 12) / len;
        out->vz = (nz << 12) / len;
    } else {
        out->vx = 0x1000;
        out->vy = 0;
        out->vz = 0;
    }
}

extern s32 *D_800B71F0;

void func_80024AF8(s32 *src, u32 size) {
    u32 n = (size + 15) >> 4;
    s32 *dst = D_800B71F0;

    while (n-- != 0) {
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    }
    D_800B71F0 = (s32 *)func_80024F60((s32)dst);
}

extern Unk8002A35C D_800B67D0;
s32 func_80025254(Unk8002A35C *a, Unk8002A35C *b);
s32 func_80077398(Unk8002A35C *a, Unk8002A35C *b);

void func_80024B8C(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out) {
    Unk8002A35C d;

    out->y = -func_80025254(from, to);
    d.z = func_80077398(from, to);
    d.x = to->y - from->y;
    out->x = func_80025254(&D_800B67D0, &d) - 0x800;
    out->z = 0;
}

extern VECTOR D_801F7848;
extern VECTOR D_80093A3C;
s32 func_800253D0(VECTOR *a, VECTOR *b);

void func_80024C0C(VECTOR *from, VECTOR *to, SVECTOR *rot) {
    rot->vy = -func_800253D0(from, to);
    D_801F7848.vx = to->vy - from->vy;
    D_801F7848.vz = func_800257F4(from, to);
    rot->vx = func_800253D0(&D_80093A3C, &D_801F7848) - 0x800;
    rot->vz = 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80024C98);

void func_80024DE4(MATRIX *m, s16 scale) {
    m->m[2][0] = (m->m[2][0] * scale) >> 12;
    m->m[2][1] = (m->m[2][1] * scale) >> 12;
    m->m[2][2] = (m->m[2][2] * scale) >> 12;
}

typedef struct {
    s16 x, y, z;
    s16 rx, ry, rz;
} Unk80024E40;

void func_80024E40(Unk80024E40 *p) {
    p->x = p->x * 2;
    p->y = p->y * 2;
    p->z = p->z * 2;
    p->rx = p->rx * 381 >> 9;
    p->ry = p->ry * 381 >> 9;
    p->rz = p->rz * 381 >> 9;
}

void func_80024EBC(s16 *p) {
    p[3] = (p[3] * 0x800) >> 12;
    p[4] = (p[4] * 0x800) >> 12;
    p[5] = (p[5] * 0x800) >> 12;
    p[0] = (p[0] * 0x800) >> 12;
    p[1] = (p[1] * 0x800) >> 12;
    p[2] = (p[2] * 0x800) >> 12;
}

s32 func_80024F08(s32 a, s32 b, s32 t) {
    s32 d = (b - a) << 20 >> 20;

    return a + (t * d >> 12);
}

s32 func_80024F30(s32 a, s32 b) {
    if (b < a) {
        return b;
    }
    return a;
}

s32 func_80024F4C(s32 base, s32 size) {
    return (base + size + 3) & ~3;
}

s32 func_80024F60(s32 size) {
    return (size + 3) & ~3;
}

extern MATRIX *func_80027898(SVECTOR *r, MATRIX *m);

void func_80024F70(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80027898(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern MATRIX *func_80026E04(SVECTOR *r, MATRIX *m);

void func_80025004(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80026E04(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80025098(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out) {
    VECTOR tmp;

    func_80027898(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_8002512C(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out) {
    VECTOR tmp;

    func_8002702C(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern MATRIX *func_80027444(SVECTOR *r, MATRIX *m);

void func_800251C0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80027444(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern s32 SquareRoot0(s32 a);
extern s32 func_80025B40(s32 x);
extern s16 D_8009F164[];

s32 func_80025254(Unk8002A35C *a, Unk8002A35C *b) {
    s32 dx = a->x - b->x;
    s32 dz = a->z - b->z;
    s32 adx = func_80025B40(dx);
    s32 adz = func_80025B40(dz);
    s32 dist;
    s32 s;
    s32 c;
    s32 ang;

    dist = (SquareRoot0((adx * adx + adz * adz) >> 4) + 2) << 2;
    if (dist < 2) {
        return -1;
    }
    s = (adx << 10) / dist;
    c = (adz << 10) / dist;
    if (s >= 0x400) {
        s = 0x3FF;
    }
    if (c >= 0x400) {
        c = 0x3FF;
    }
    if (s >= 0x2D5) {
        ang = 0x400 - D_8009F164[c];
    } else {
        ang = D_8009F164[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return (s16)(0x1000 - ang);
}

extern s16 D_8009F164[];
s32 func_80025B40(s32 x);

s32 func_800253D0(VECTOR *a, VECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 dz = a->vz - b->vz;
    s32 adx = func_80025B40(dx);
    s32 adz = func_80025B40(dz);
    s32 dist;
    s32 s;
    s32 c;
    s32 ang;

    if (adx > 0x8000 || adz > 0x8000) {
        adx >>= 8;
        adz >>= 8;
    }
    dist = (SquareRoot0((adx * adx + adz * adz) >> 4) + 2) << 2;
    if (dist < 2) {
        return -1;
    }
    s = (adx << 10) / dist;
    c = (adz << 10) / dist;
    if (s >= 0x400) {
        s = 0x3FF;
    }
    if (c >= 0x400) {
        c = 0x3FF;
    }
    if (s >= 0x2D5) {
        ang = 0x400 - D_8009F164[c];
    } else {
        ang = D_8009F164[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return (s16)(0x1000 - ang);
}

s32 func_80025570(s32 value, s32 target, s32 step) {
    s32 d = value - target;

    if (d == 0) {
        return value;
    }
    if (d < 0) {
        if (-d < step) {
            return target;
        }
        return value + step;
    }
    if (d < step) {
        return target;
    }
    return value - step;
}

s32 func_800255BC(s32 value, s32 target, s32 step) {
    s32 d = (value - target) << 20 >> 20;

    if (func_80025B40(d) <= (s16)step) {
        return target & 0xFFF;
    }
    if (d < 0) {
        return (value + step) & 0xFFF;
    }
    return (value - step) & 0xFFF;
}

s32 func_80025634(SVECTOR *a, SVECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 dy = a->vy - b->vy;
    s32 dz = a->vz - b->vz;

    return SquareRoot0(dx * dx + dy * dy + dz * dz);
}

extern s32 func_80025B40(s32 x);

s32 func_800256A4(VECTOR *a, VECTOR *b) {
    s32 dx = (a->vx - b->vx) >> 4;
    s32 dy = (a->vy - b->vy) >> 4;
    s32 dz = (a->vz - b->vz) >> 4;

    if (func_80025B40(dx) <= 0x4000 && func_80025B40(dz) <= 0x4000) {
        return SquareRoot0(dx * dx + dy * dy + dz * dz) << 4;
    }
    return 0xFFFF;
}

s32 func_8002576C(SVECTOR *a, SVECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 dz = a->vz - b->vz;

    if ((dx < 0 ? -dx : dx) > 0x400 || (dz < 0 ? -dz : dz) > 0x400) {
        return 0xFFFF;
    }
    return SquareRoot0(dx * dx + dz * dz);
}

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} Vec32;

extern s32 SquareRoot0(s32 a);

s32 func_800257F4(Vec32 *a, Vec32 *b) {
    s32 dx = a->vx - b->vx;
    s32 dz;
    s32 sum;

    dx = (dx < 0) ? -dx : dx;
    sum = dx * dx;
    dz = a->vz - b->vz;
    dz = (dz < 0) ? -dz : dz;
    return SquareRoot0(sum + dz * dz);
}

extern s32 SquareRoot0(s32);

void func_80025860(SVECTOR *v) {
    s16 x = v->vx;
    s16 y = v->vy;
    s16 z = v->vz;
    s32 len = SquareRoot0(x * x + y * y + z * z);

    if (len != 0) {
        v->vx = (x << 12) / len;
        v->vy = (y << 12) / len;
        v->vz = (z << 12) / len;
    } else {
        v->vx = 0;
        v->vy = 0x1000;
        v->vz = 0;
    }
}

s32 func_80025998(SVECTOR *v) {
    return SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
}

s32 func_800259F8(VECTOR *v) {
    return SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
}

s16 func_80025A58(s16 cur, s16 target) {
    s16 s;

    target -= cur;
    s = target & 0xFFF;
    if (s > 0x800) {
        s = 0x1000 - s;
    }
    if (s != 0) {
        s >>= 3;
        if (s == 0) {
            s = 1;
        }
        if (target & 0x800) {
            return cur - s;
        }
        return cur + s;
    }
    return cur;
}

s32 func_80025B40(s32 x);

s16 func_80025AC0(s16 cur, s16 target) {
    s16 d = target - cur;

    if (d == 0) {
        return target;
    }
    if (func_80025B40(d) < 8) {
        if (d < 0) {
            d = -8;
        } else {
            d = 8;
        }
    }
    return (cur + (d >> 3));
}

s32 func_80025B40(s32 x) {
    if (x < 0) {
        x = -x;
    }
    return x;
}

s32 func_80025B58(VECTOR *p, VECTOR *a, VECTOR *b) {
    s32 dot;
    s32 len;

    dot = ((p->vz - b->vz) * (p->vz - a->vz) - (p->vx - b->vx) * (a->vx - p->vx) + 0x800) >> 12;
    len = ((p->vx - a->vx) * (p->vx - a->vx) + (p->vz - a->vz) * (p->vz - a->vz) + 0x800) >> 12;
    if (len + 0x800 < dot) {
        return -1;
    }
    if (dot < -0x800 || len == 0) {
        return -1;
    }
    return (dot << 12) / len;
}

s32 func_80025C30(VECTOR *a, VECTOR *b, VECTOR *p) {
    s32 ax = a->vx;
    s32 az = a->vz;
    s32 bx = b->vx;
    s32 bz = b->vz;
    s32 dz = az - p->vz;
    s32 ux = bx - ax;
    s32 dx = ax - p->vx;
    s32 dist = func_80025B40(dz * ux - dx * (bz - az)) >> 16;
    s32 vz = az - bz;
    s32 dot = (dz * vz - dx * ux + 0x800) >> 12;
    s32 vx = ax - bx;

    if (((vx * vx + vz * vz + 0x800) >> 12) + 0x800 < dot) {
        return -1;
    }
    if (dot < -0x800) {
        return -1;
    }
    return dist;
}

extern int func_80072734(s32 a, s32 b, s32 t);

void func_80025D44(s16 *a, s16 *b, s16 t, s16 *out) {
    out[0] = func_80072734(a[0], b[0], t);
    out[1] = func_80072734(a[1], b[1], t);
    out[2] = func_80072734(a[2], b[2], t);
}

void func_80025DC8(u8 *a, u8 *b, s16 t, u8 *out) {
    out[0] = func_80072734(a[0], b[0], t);
    out[1] = func_80072734(a[1], b[1], t);
}

extern u8 D_801F635C[];

void func_80025E38(void) {
    s16 i, j, t;

    i = 7;
    do {
        j = 0xFF;
        do {
            t = j - 20;
            if (t < 0) {
                t = 0;
            }
            t += i;
            if (t > 7) {
                t = 7;
            }
            D_801F635C[i * 256 + j] = t + 0x16;
        } while (j--);
    } while (i--);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80025EC4);

typedef struct {
    u8 u0;
    u8 v0;
    u16 clut;
    u8 u1;
    u8 v1;
    u16 tpage0;
    u8 u2;
    u8 v2;
    u16 unkA;
    u8 u3;
    u8 v3;
    u16 unkE;
    u8 pad10[0x10];
    u8 u1b;
    u8 v1b;
    u16 tpage2;
    u8 u1c;
    u8 v1c;
    u16 tpage1;
    u16 clut2;
    u8 cx;
    u8 cy;
    u8 pad2C[0x10];
} Unk8015EB78;

extern Unk8015EB78 D_8015EB78[];

void func_8002625C(void) {
    Unk8015EB78 *t;
    s16 k;
    u16 i;
    u16 j;
    u16 x;
    u16 y;
    u16 u;
    u16 v;

    t = D_8015EB78;
    i = 0x2FF;
    do {
        u = (i & 7) << 5;
        v = ((i >> 3) & 7) << 5;
        D_8015EB78[i].u0 = u;
        D_8015EB78[i].v0 = v;
        D_8015EB78[i].u1 = u + 31;
        D_8015EB78[i].v1 = v;
        D_8015EB78[i].u2 = u;
        D_8015EB78[i].v2 = v + 31;
        D_8015EB78[i].u3 = u + 31;
        D_8015EB78[i].v3 = v + 31;
    } while (i--);

    for (k = 0; k < 12; k++) {
        x = (11 - k) * 0x40 + 0x400;
        if (x >= 0x400) {
            x -= 0x400;
            y = 0x100;
        } else {
            y = 0;
        }
        for (j = 0; j < 64; j++) {
            t->clut = GetClut(t->cx << 4, t->cy | 0x100);
            t->tpage0 = GetTPage(0, 0, x, y);
            t->tpage2 = GetTPage(0, 2, x, y);
            t->tpage1 = GetTPage(0, 1, x, y);
            t->u1b = t->u1c = t->u1;
            t->v1b = t->v1c = t->v1;
            t++;
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80026464);

extern void DpqColor(CVECTOR *v0, long p, CVECTOR *v1);

extern unsigned short D_801F9DCC[];

void func_800267F0(u16 *src, s16 depth) {
    u16 *dst = D_801F9DCC;
    CVECTOR c;
    u16 i;
    s32 stp;
    u16 l;

    SetFarColor(0, 0, 0);
    for (i = 0; i < 16; i++) {
        if (*src == 0) {
            stp = 0;
            c.r = 0;
            c.g = 0;
            c.b = 0;
            src++;
        } else {
            stp = 0x8000;
            c.r = (*src & 0x1F) << 3;
            c.g = (*src >> 2) & 0xF8;
            c.b = (*src >> 7) & 0xF8;
            src++;
            l = SquareRoot0(c.r * c.r + c.g * c.g + c.b * c.b);
            c.r = (l * 39) >> 7;
            c.g = (u32)(l * 5) >> 4;
            c.b = l >> 1;
            DpqColor(&c, depth, &c);
        }
        *dst++ = stp | (((c.r >> 3) + ((c.g >> 3) << 5) + ((c.b >> 3) << 10)) & 0x7FFF);
    }
}

u8 func_80026988(u8 c, s16 k) {
    s16 v = ((c - 0x80) * k >> 12) + 0x80;

    if (v < 0) {
        return 0;
    }
    if (v < 0x100) {
        return v;
    }
    return 0xFF;
}

extern unsigned short D_801F9DCC[];
extern void SetFarColor(long rfc, long gfc, long bfc);
extern unsigned short D_801F9DCC[];

void func_800267F0(unsigned short *src, s16 t);

void func_800269D8(unsigned short *src, s16 t, u8 r, u8 g, u8 b, s16 flag) {
    unsigned short *dst;
    u8 col[3];
    unsigned short i;
    int semi;
    unsigned short stp;

    SetFarColor(r, g, b);
    dst = D_801F9DCC;
    if (flag) {
        func_800267F0(src, t);
        return;
    }
    i = 0;
    semi = 0;
    for (; i < 16; i++) {
        stp = 0;
        if (*src == 0) {
            col[0] = 0;
            col[1] = 0;
            col[2] = 0;
            src++;
        } else {
            if (semi) {
                stp = (i < 4) << 15;
            } else {
                stp = 0x8000;
            }
            col[0] = (*src & 0x1F) << 3;
            col[1] = ((*src >> 5) & 0x1F) << 3;
            col[2] = ((*src >> 10) & 0x1F) << 3;
            src++;
            col[0] = func_80072734(col[0], 0, t);
            col[1] = func_80072734(col[1], 0, t);
            col[2] = func_80072734(col[2], 0, t);
        }
        *dst++ = stp | (((col[0] >> 3) + ((col[1] >> 3) << 5) + ((col[2] >> 3) << 10)) & 0x7FFF);
    }
}

extern unsigned short D_801F9DCC[16];

void func_80026B68(unsigned short *src) {
    unsigned short *dst = D_801F9DCC;
    unsigned short i;
    int unused[2];

    for (i = 0; i < 16; i++) {
        if (*src == 0) {
            *dst = 0;
        } else {
            *dst = 0xFFFF;
        }
        dst++;
        src++;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80026BB8);

extern s16 D_800982E4[];

MATRIX *func_80026E04(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    s16 cxsy, sxsy;

    cx = D_800982E4[(-(u16)r->vx + 0x400) & 0xFFF];
    sy = D_800982E4[-(u16)r->vy & 0xFFF];
    sx = D_800982E4[-(u16)r->vx & 0xFFF];
    cxsy = (cx * sy) >> 12;
    sxsy = (sx * sy) >> 12;
    cy = D_800982E4[(-(u16)r->vy + 0x400) & 0xFFF];
    cz = D_800982E4[(-(u16)r->vz + 0x400) & 0xFFF];
    sz = D_800982E4[-(u16)r->vz & 0xFFF];
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-cx * sz - sxsy * cz) >> 12;
    m->m[0][2] = (u32)(sx * sz - cxsy * cz) >> 12;
    m->m[1][0] = (u32)(cy * sz) >> 12;
    m->m[1][1] = (u32)(cx * cz - sxsy * sz) >> 12;
    m->m[1][2] = (u32)(-sx * cz - cxsy * sz) >> 12;
    m->m[2][0] = sy;
    m->m[2][1] = (u32)(sx * cy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

MATRIX *func_8002702C(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    u16 ax, ay, az;
    s32 cxsy, cxcy, sxsy, sxcy;

    ax = r->vx;
    ay = r->vy;
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
    sy = D_800982E4[ay & 0xFFF];
    cxsy = cx * sy;
    cy = D_800982E4[(ay + 0x400) & 0xFFF];
    cxcy = cx * cy;
    sx = D_800982E4[ax & 0xFFF];
    sxsy = sx * sy;
    sxcy = sx * cy;
    az = r->vz;
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-(s16)(cxcy >> 12) * sz - sxsy) >> 12;
    m->m[0][2] = (u32)((s16)(sxcy >> 12) * sz - cxsy) >> 12;
    m->m[1][0] = sz;
    m->m[1][1] = (u32)(cx * cz) >> 12;
    m->m[1][2] = (u32)(-sx * cz) >> 12;
    m->m[2][0] = (u32)(sy * cz) >> 12;
    m->m[2][1] = (u32)(-(s16)(cxsy >> 12) * sz + sxcy) >> 12;
    m->m[2][2] = (u32)((s16)(sxsy >> 12) * sz + cxcy) >> 12;
    return m;
}

MATRIX *func_80027230(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    u16 ax, ay, az;
    s32 cxsy, cxcy, sxsy, sxcy;

    ax = r->vx;
    ay = r->vy;
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
    sy = D_800982E4[-ay & 0xFFF];
    cxsy = cx * sy;
    cy = D_800982E4[(-ay + 0x400) & 0xFFF];
    cxcy = cx * cy;
    sx = D_800982E4[ax & 0xFFF];
    sxsy = sx * sy;
    sxcy = sx * cy;
    az = r->vz;
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
    m->m[0][0] = -(cy * cz >> 12);
    m->m[0][1] = -((-(s16)(cxcy >> 12) * sz - sxsy) >> 12);
    m->m[0][2] = -(((s16)(sxcy >> 12) * sz - cxsy) >> 12);
    m->m[1][0] = sz;
    m->m[1][1] = (u32)(cx * cz) >> 12;
    m->m[1][2] = (u32)(-sx * cz) >> 12;
    m->m[2][0] = (u32)(sy * cz) >> 12;
    m->m[2][1] = (u32)(-(s16)(cxsy >> 12) * sz + sxcy) >> 12;
    m->m[2][2] = (u32)((s16)(sxsy >> 12) * sz + cxcy) >> 12;
    return m;
}

MATRIX *func_80027444(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800982E4[ax & 0xFFF];
    sy = D_800982E4[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800982E4[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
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

MATRIX *func_80027674(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800982E4[ax & 0xFFF];
    sy = D_800982E4[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800982E4[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
    m->m[0][0] = (u32)(cy * cz + (s16)(sxsy >> 12) * sz) >> 12;
    m->m[0][1] = (u32)(-cx * sz) >> 12;
    m->m[0][2] = (u32)(-sy * cz + (s16)(sxcy >> 12) * sz) >> 12;
    m->m[1][0] = -((cy * sz - (s16)(sxsy >> 12) * cz) >> 12);
    m->m[1][1] = -((cx * cz) >> 12);
    m->m[1][2] = -((-sy * sz - (s16)(sxcy >> 12) * cz) >> 12);
    m->m[2][1] = sx;
    m->m[2][0] = (u32)(cx * sy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

MATRIX *func_80027898(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, sy, sz;
    s32 cy, cz;
    u16 ax, ay, az;
    s32 cxsy, sxsy;

    ax = r->vx;
    ay = r->vy;
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
    sy = D_800982E4[ay & 0xFFF];
    cxsy = cx * sy;
    sx = D_800982E4[ax & 0xFFF];
    sxsy = sx * sy;
    az = r->vz;
    cy = D_800982E4[(ay + 0x400) & 0xFFF];
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
    m->m[0][2] = -sy;
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-cy * sz) >> 12;
    m->m[1][0] = (u32)(cx * sz - (s16)(sxsy >> 12) * cz) >> 12;
    m->m[1][1] = (u32)((s16)(sxsy >> 12) * sz + cx * cz) >> 12;
    m->m[1][2] = (u32)(-sx * cy) >> 12;
    m->m[2][0] = (u32)((s16)(cxsy >> 12) * cz + sx * sz) >> 12;
    m->m[2][1] = (u32)(sx * cz - (s16)(cxsy >> 12) * sz) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80027AB4);

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 clut;
} Unk8002B728_Face;

extern Unk8002B728_Prim *D_800B6B90;
extern s32 D_800B6A90;
extern s32 D_800B6F30;
extern s32 D_800B7198;

extern s32 RotNclip4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *otz, s32 *flag);
extern void SetPolyFT4(void *p);
extern void SetShadeTex(void *p, s32 tge);
extern void SetSemiTrans(void *p, s32 abe);
extern void AddPrim(void *ot, void *p);
extern void *D_800B7140;
extern u32 *D_800B7018;
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);

Unk8002B728_Face *func_80027F18(u8 n, Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
            prim = D_800B6B90;
            tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[6];
            D_800B6B90 = prim + 1;
            prim->clut = tex[(f->clut >> 8) + 22];
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk8002B728_Face *func_80028068(u8 n, Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B6B90->xy2, &D_800B6B90->xy3, &D_800B6B90->xy1, &D_800B6B90->xy0, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
            prim = D_800B6B90;
            tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[6];
            D_800B6B90 = prim + 1;
            prim->clut = tex[(f->clut >> 8) + 22];
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk8002B728_Face *func_800281B8(u8 n, Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    while (n--) {
        D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
        f++;
    }
    return f;
}

void func_800282F4(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    s32 xy2;
    u16 uv2;
    u16 pad1;
} Unk8002BA84_Prim;

extern s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);
extern void SetPolyFT3(void *p);

extern s32 RotNclip3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *otz, s32 *flag);

extern u8 *D_800B70A8;

extern s32 D_800B6DA0;
extern s32 D_800B6DA8;
extern s32 D_800B6DB0;
extern void func_80085190(s32 *sz0, s32 *sz1, s32 *sz2);

void func_80028408(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    Unk8002BA84_Prim *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        D_800B6F30 = (D_800B6DA0 >> 2) - 0x80;
        if (D_800B6F30 > 0) {
            prim++;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
            D_800B7140 = prim;
        }
    }
}

void func_800285C8(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    Unk8002BA84_Prim *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF)) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        D_800B6F30 = (D_800B6DA0 >> 2) - 0x80;
        if (D_800B6F30 >= 0x80 && D_800B6F30 < 0x1771) {
            prim++;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
            D_800B7140 = prim;
        }
    }
}

extern s32 D_800B6DB8;
extern void func_800851B0(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);

void func_800287A8(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = (D_800B6DA0 >> 2) - 0x80;
        if (D_800B6F30 > 0) {
            D_800B6B90 = prim + 1;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80028978);

void func_80028CF0(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x80 && D_800B6F30 < 0x1771) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[6];
        prim->tpage = tex[3];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_80028E40(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B6B90->xy2, &D_800B6B90->xy3, &D_800B6B90->xy1, &D_800B6B90->xy0, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[6];
        prim->tpage = tex[3];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_80028F60(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    D_800B6B90 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80029064);

void func_80029334(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim = D_800B7140;
    Unk8002B728_Prim *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD75F) {
        return;
    }
    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF)) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = D_800B6DA0 >> 2;
        if (D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            prim++;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
            D_800B7140 = prim;
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80029558);

void func_80029868(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    D_800B6B90 = prim + 1;
    AddPrim(D_800B7018 + 0x300, prim);
}

void func_80029960(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        D_800B6B90 = prim + 1;
        AddPrim(D_800B7018 + 0x300, prim);
    }
}

void func_80029A6C(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    D_800B6B90 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
}

void func_80029B70(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    D_800B6B90 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
}

void func_80029C74(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    D_800B6B90 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;

extern u8 D_800B73E0;

void func_80029D84(Unk8002B728_Face *f) {
    POLY_FT4 *prim;
    u16 *tex;
    u8 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        prim = (POLY_FT4 *)D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        v = prim->v1 | D_800B73E0;
        prim->v1 = v;
        prim->v0 = v;
        prim->v3 = v + 0x1F;
        prim->v2 = v + 0x1F;
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = D_800B6DA0 >> 2;
        if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        }
    }
}

void func_80029F98(Unk8002B728_Face *f) {
    POLY_FT4 *prim;
    u16 *tex;
    u8 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        prim = (POLY_FT4 *)D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        v = prim->v1 | D_800B73E0;
        prim->v1 = v;
        prim->v0 = v;
        prim->v3 = v + 0x1F;
        prim->v2 = v + 0x1F;
        if (D_800B6DA8 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = (D_800B6DA0 >> 2) + 0x80;
        if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        }
    }
}

void func_8002A1B0(Unk8002B728_Face *f) {
    POLY_FT4 *prim;
    u16 *tex;
    u8 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        prim = (POLY_FT4 *)D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        v = prim->v1 | (0x1F - D_800B73E0);
        prim->v1 = v;
        prim->v0 = v;
        prim->v3 = v + 0x1F;
        prim->v2 = v + 0x1F;
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = D_800B6DA0 >> 2;
        if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8002A3CC);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8002A86C);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8002ACD0);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8002B188);

void func_8002B61C(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B7018 + ((D_800B6F30 + 64) >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002B728(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim = D_800B7140;
    Unk8002B728_Prim *q = D_800B6B90;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &q->xy0, &q->xy1, &q->xy3, &q->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        D_800B7140 = prim;
    }
}

void func_8002B86C(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002B974(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        D_800B7140 = prim;
    }
}

void func_8002BA84(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002BB98(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        D_800B7140 = prim;
    }
}

void func_8002BCB4(void) {
}

extern s16 D_800B6E20;
extern s16 D_800BD974[];

void func_8002BCBC(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF)) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex + D_800B6E20);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_8002BDF4(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex + D_800BD974[f->tex & 7]);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8002BF28);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8002C2E8);

extern u8 D_801F635C[];

Unk8002B728_Face *func_8002C6A8(u8 n, Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
            prim = D_800B6B90;
            tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[6];
            prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
            D_800B6B90 = prim + 1;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk8002B728_Face *func_8002C810(u8 n, Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    while (n--) {
        D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        D_800B6B90 = prim + 1;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        f++;
    }
    return f;
}

void func_8002C964(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        D_800B6B90 = prim + 1;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_8002CA94(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[6];
        prim->tpage = tex[3];
        prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        D_800B6B90 = prim + 1;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_8002CBCC(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    D_800B6B90 = prim + 1;
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
}

void func_8002CCE8(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    D_800B6B90 = prim + 1;
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
}

void func_8002CE08(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    D_800B6B90 = prim + 1;
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
}

void func_8002CF34(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    Unk8002BA84_Prim *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
        D_800B7140 = prim;
    }
}

void func_8002D08C(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    Unk8002BA84_Prim *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    prim++;
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
    D_800B7140 = prim;
}

void func_8002D1D0(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    Unk8002BA84_Prim *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    prim++;
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), start);
    D_800B7140 = prim;
}

extern void RotTrans(SVECTOR *v, VECTOR *out, s32 *flag);
s16 func_8003BE74(Unk8002B728_Prim *p);

void func_8002D318(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    func_8002EDC4((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}

void func_8002D5AC(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    Unk8002BA84_Prim *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_8002D920(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    Unk8002BA84_Prim *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) <= 0) {
        return;
    }
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_8002DCA0(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    func_8002EDC4((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}

void func_8002DF34(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    Unk8002BA84_Prim *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s32 xy3;
    u16 uv3;
    u16 pad3;
} Unk8002E2A8_Prim;

extern void SetPolyGT4(void *p);

void func_8002E2A8(Unk8002B728_Face *f) {
    Unk8002E2A8_Prim *prim = D_800B7140;
    Unk8002E2A8_Prim *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7CB) {
        return;
    }
    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    prim->uv2 = tex[4];
    prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    prim->r0 = 0;
    prim->g0 = 0;
    prim->b0 = 0;
    prim->r1 = 0;
    prim->g1 = 0;
    prim->b1 = 0;
    prim->r2 = 0x80;
    prim->g2 = 0x80;
    prim->b2 = 0x80;
    prim->r3 = 0x80;
    prim->g3 = 0x80;
    prim->b3 = 0x80;
    SetPolyGT4(prim);
    prim++;
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
    D_800B7140 = prim;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u16 uv1;
    u16 tpage;
    s16 x2, y2;
    u16 uv2;
    u16 pad1;
} Unk8002F510_Prim;

void func_8002E434(Unk8002B728_Face *f) {
    Unk8002F510_Prim *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
        if (D_800B6F30 < 0) {
            D_800B6F30 = 0;
        }
    } else {
        if (prim->y0 > 0x154) {
            prim->y0 = 0x154;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x154) {
            prim->y1 = 0x154;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x154) {
            prim->y2 = 0x154;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0xc8) {
            prim->x0 = -0xc8;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0xc8) {
            prim->x1 = -0xc8;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0xc8) {
            prim->x2 = -0xc8;
        }
    }
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002E75C(Unk8002B728_Face *f) {
    Unk8002F510_Prim *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B6F30, &D_800B7198) <= 0) {
        return;
    }
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
        if (D_800B6F30 < 0) {
            D_800B6F30 = 0;
        }
    } else {
        if (prim->y0 > 0x154) {
            prim->y0 = 0x154;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x154) {
            prim->y1 = 0x154;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x154) {
            prim->y2 = 0x154;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0xc8) {
            prim->x0 = -0xc8;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0xc8) {
            prim->x1 = -0xc8;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0xc8) {
            prim->x2 = -0xc8;
        }
    }
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002EA90(Unk8002B728_Face *f) {
    Unk8002F510_Prim *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
        if (D_800B6F30 < 0) {
            D_800B6F30 = 0;
        }
    } else {
        if (prim->y0 > 0x154) {
            prim->y0 = 0x154;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x154) {
            prim->y1 = 0x154;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x154) {
            prim->y2 = 0x154;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0xc8) {
            prim->x0 = -0xc8;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0xc8) {
            prim->x1 = -0xc8;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0xc8) {
            prim->x2 = -0xc8;
        }
    }
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    D_800B6F30 += 0x40;
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002EDC4(POLY_FT4 *p, POLY_FT4 *q) {
    *(u32 *)&q->u0 = *(u32 *)&p->u0;
    *(u32 *)&q->u1 = *(u32 *)&p->u1;
    *(u16 *)&q->u3 = *(u16 *)&p->u3;
    *(u32 *)&q->x0 = *(u32 *)&p->x0;
    *(u32 *)&q->x3 = *(u32 *)&p->x3;
    *(u32 *)&q->x1 = *(u32 *)&p->x2;
    q->x2 = p->x2 = (p->x0 + p->x1 + p->x2 + p->x3) >> 2;
    q->y2 = p->y2 = (p->y0 + p->y1 + p->y2 + p->y3) >> 2;
    *(u16 *)&q->u1 = *(u16 *)&p->u2;
    q->u2 = p->u2 = (p->u0 + p->u1 + p->u2 + p->u3) >> 2;
    q->v2 = p->v2 = (p->v0 + p->v1 + p->v2 + p->v3) >> 2;
}

void func_8002EEBC(POLY_FT4 *p, POLY_FT4 *q) {
    *(u32 *)&q->u2 = *(u32 *)&p->u2;
    *(u32 *)&q->u3 = *(u32 *)&p->u3;
    q->clut = p->clut;
    q->tpage = p->tpage;
    *(u32 *)&q->x2 = *(u32 *)&p->x2;
    *(u32 *)&q->x3 = *(u32 *)&p->x3;
    q->x0 = p->x2 = (p->x0 + p->x2 + 1) >> 1;
    q->y0 = p->y2 = (p->y0 + p->y2 + 1) >> 1;
    q->x1 = p->x3 = (p->x1 + p->x3 + 1) >> 1;
    q->y1 = p->y3 = (p->y1 + p->y3 + 1) >> 1;
    q->u0 = p->u2 = (p->u0 + p->u2) >> 1;
    q->v0 = p->v2 = (p->v0 + p->v2) >> 1;
    q->u1 = p->u3 = (p->u1 + p->u3) >> 1;
    q->v1 = p->v3 = (p->v1 + p->v3) >> 1;
}

void func_8002EFF8(POLY_FT4 *p, POLY_FT4 *q) {
    *(u32 *)&q->u1 = *(u32 *)&p->u1;
    *(u32 *)&q->u3 = *(u32 *)&p->u3;
    q->clut = p->clut;
    q->tpage = p->tpage;
    *(u32 *)&q->x1 = *(u32 *)&p->x1;
    *(u32 *)&q->x3 = *(u32 *)&p->x3;
    q->x0 = p->x1 = (p->x0 + p->x1 + 1) >> 1;
    q->y0 = p->y1 = (p->y0 + p->y1 + 1) >> 1;
    q->x2 = p->x3 = (p->x3 + p->x2 + 1) >> 1;
    q->y2 = p->y3 = (p->y3 + p->y2 + 1) >> 1;
    q->u0 = p->u1 = (p->u0 + p->u1 + 1) >> 1;
    q->v0 = p->v1 = (p->v0 + p->v1 + 1) >> 1;
    q->u2 = p->u3 = (p->u3 + p->u2 + 1) >> 1;
    q->v2 = p->v3 = (p->v3 + p->v2 + 1) >> 1;
}

extern s16 D_800B70E8;
extern s16 D_800B71C8;

void func_8002F144(s16 *out, VECTOR *v) {
    s32 x, y;

    if (v->vz < 16) {
        x = D_800B70E8 / 2 + v->vx * 16;
        y = D_800B71C8 / 2 + v->vy * 16;
        if (x > 800) {
            x = 800;
        }
        if (x < -300) {
            x = -300;
        }
        if (y > 511) {
            y = 511;
        }
        if (y < -250) {
            y = -250;
        }
        out[0] = x;
        out[1] = y;
    }
}

void func_8002F1E4(Unk8002B728_Face *f) {
    Unk8002F510_Prim *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
    } else {
        if (prim->y0 > 0x1ff) {
            prim->y0 = 0x1ff;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x1ff) {
            prim->y1 = 0x1ff;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x1ff) {
            prim->y2 = 0x1ff;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0x12c) {
            prim->x0 = -0x12c;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0x12c) {
            prim->x1 = -0x12c;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0x12c) {
            prim->x2 = -0x12c;
        }
    }
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002F510(Unk8002B728_Face *f) {
    Unk8002F510_Prim *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B6F30, &D_800B7198) <= 0) {
        return;
    }
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
    } else {
        if (prim->y0 > 0x1ff) {
            prim->y0 = 0x1ff;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x1ff) {
            prim->y1 = 0x1ff;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x1ff) {
            prim->y2 = 0x1ff;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0x12c) {
            prim->x0 = -0x12c;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0x12c) {
            prim->x1 = -0x12c;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0x12c) {
            prim->x2 = -0x12c;
        }
    }
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002F834(Unk8002B728_Face *f) {
    Unk8002F510_Prim *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
    } else {
        if (prim->y0 > 0x1ff) {
            prim->y0 = 0x1ff;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x1ff) {
            prim->y1 = 0x1ff;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x1ff) {
            prim->y2 = 0x1ff;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0x12c) {
            prim->x0 = -0x12c;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0x12c) {
            prim->x1 = -0x12c;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0x12c) {
            prim->x2 = -0x12c;
        }
    }
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002FB58(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    func_8002EDC4((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}

void func_8002FDCC(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    Unk8002BA84_Prim *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

s32 func_80086B40(s32 xy0, s32 xy1, s32 xy2);

void func_80030120(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    Unk8002BA84_Prim *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = v0.vz >> 2;
    }
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    if (func_80086B40(D_800B6B90->xy0, D_800B6B90->xy1, D_800B6B90->xy3) < 0) {
        return;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_800304A4(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    Unk8002BA84_Prim *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = v0.vz >> 2;
    }
    if (func_80086B40(D_800B6B90->xy0, D_800B6B90->xy1, D_800B6B90->xy3) < 0) {
        return;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_80030834(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[3], &v0, &D_800B7198);
        RotTrans(f->v[2], &v1, &D_800B7198);
        RotTrans(f->v[1], &v2, &D_800B7198);
        RotTrans(f->v[0], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 22];
    func_8002EDC4((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}

void func_80030AB4(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    Unk8002BA84_Prim *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[3], &v0, &D_800B7198);
        RotTrans(f->v[2], &v1, &D_800B7198);
        RotTrans(f->v[1], &v2, &D_800B7198);
        RotTrans(f->v[0], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

extern s32 D_800B6DA0;
extern s32 D_800B6DA8;
extern s32 D_800B6DB0;

void func_80030E08(Unk80020030_Prim *f) {
    Unk8002B728_Prim *prim = D_800B7140;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x40 && (u8 *)D_800B7140 - D_800B70A8 <= 0xD7D7) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        if (D_800B6DA8 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = D_800B6DA0 >> 2;
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        D_800B7140 = prim;
    }
}

void func_8003101C(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        if (D_800B6F30 > 0x40) {
            D_800B6B90 = prim + 1;
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim);
        }
    }
}

void func_80031138(Unk8002B728_Face *f) {
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&D_800B6B90->uv0 = *(u32 *)tex;
        *(u32 *)&D_800B6B90->uv1 = *(u32 *)(tex + 18);
        D_800B6B90->uv2 = tex[4];
        D_800B6B90->uv3 = tex[6];
        SetPolyFT4(D_800B6B90);
        SetShadeTex(D_800B6B90, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), D_800B6B90++);
        }
    }
}

void func_80031290(Unk8002B728_Face *f) {
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        D_800B6B90->uv1 = tex[0];
        D_800B6B90->uv0 = tex[2];
        D_800B6B90->uv3 = tex[4];
        D_800B6B90->uv2 = tex[6];
        D_800B6B90->tpage = tex[3];
        D_800B6B90->clut = tex[1];
        SetPolyFT4(D_800B6B90);
        SetShadeTex(D_800B6B90, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), D_800B6B90++);
        }
    }
}

void func_80031400(Unk8002B728_Face *f) {
    Unk8002B728_Prim *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        if (D_800B6F30 > 0x40) {
            D_800B6B90 = prim + 1;
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim);
        }
    }
}

void func_8003151C(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        D_800B6F30 = (D_800B6DA0 + D_800B6DA8 + D_800B6DB0) / 12;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim++);
        }
        D_800B7140 = prim;
    }
}

void func_800316B0(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        D_800B6F30 = (D_800B6DA0 + D_800B6DA8 + D_800B6DB0) / 12;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim++);
        }
        D_800B7140 = prim;
    }
}

void func_80031858(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        D_800B6F30 = (D_800B6DA0 + D_800B6DA8 + D_800B6DB0) / 12;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim++);
        }
        D_800B7140 = prim;
    }
}

void func_800319EC(Unk8002B728_Face *f) {
    Unk8002BA84_Prim *prim = D_800B7140;
    u16 *tex;

    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        D_800B6F30 = (D_800B6DA0 + D_800B6DA8 + D_800B6DB0) / 12;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim++);
        }
        D_800B7140 = prim;
    }
}

void func_80031B94(void) {
}

extern s16 D_800B7260;

void func_80031B9C(void) {
    if (D_800B7370->unk178E != 0) {
        D_800B7260 = 0;
    } else {
        D_800B7260 = D_800B7370->maps[D_800B7370->unk1780][0xE];
    }
}

typedef struct {
    SVECTOR *verts;
    s16 count;
} Unk80031C00_Model;

typedef struct {
    u8 pad0[0x16];
    s16 unk16;
    u8 pad18[2];
    s16 unk1A;
    u8 pad1C[0x10];
    SVECTOR box;
    u8 pad34[8];
    s16 unk3C;
} Unk80031C00;

extern s32 func_80025B40(s32 x);

void func_80031C00(Unk80031C00 *o) {
    s16 top = -0x4000;
    s16 bottom = 0x4000;
    SVECTOR *box = &o->box;
    Unk80031C00_Model *m;
    SVECTOR *v;
    s32 n;

    if (o->unk3C == -1) {
        box->vx = 0;
        box->vy = 0;
        box->vz = 0;
        return;
    }
    m = (Unk80031C00_Model *)D_801F9A5C[o->unk3C];
    box->vx = 0;
    box->vy = 0;
    box->vz = 0;
    if (m == NULL) {
        return;
    }
    v = m->verts;
    n = m->count;
    while (--n != -1) {
        if (func_80025B40(v->vx) > box->vx) {
            box->vx = v->vx;
        }
        if (top < v->vy) {
            top = v->vy;
        }
        if (v->vy < bottom) {
            bottom = v->vy;
        }
        if (func_80025B40(v->vz) > box->vz) {
            box->vz = v->vz;
        }
        v++;
    }
    box->vy = bottom;
    box->pad = top;
    box->vx = ((box->vx * 6560) >> 12) + 50;
    box->vz += 50;
    o->unk1A = top - bottom + 100;
    o->unk16 = -top - 50;
}

typedef struct {
    Unk8002A35C *v[4];
    u16 tex;
    u16 flags;
} Unk80031DA8_Face;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 dist;
} Unk80031DA8_Vert;

void func_80031DA8(Unk80031DA8_Face *f) {
    SVECTOR c;

    f = (Unk80031DA8_Face *)((u8 *)f + 8);
    do {
        ((Unk80031DA8_Vert *)f->v[0])->dist = func_80025254(f->v[0], &D_800B67D0);
        ((Unk80031DA8_Vert *)f->v[1])->dist = func_80025254(f->v[1], &D_800B67D0);
        ((Unk80031DA8_Vert *)f->v[2])->dist = func_80025254(f->v[2], &D_800B67D0);
        if (f->v[3] != (Unk8002A35C *)-1) {
            ((Unk80031DA8_Vert *)f->v[3])->dist = func_80025254(f->v[3], &D_800B67D0);
            c.vx = (f->v[0]->x + f->v[1]->x + f->v[2]->x + f->v[3]->x) >> 2;
            c.vz = (f->v[0]->z + f->v[1]->z + f->v[2]->z + f->v[3]->z) >> 2;
        } else {
            c.vx = (f->v[0]->x + f->v[1]->x + f->v[2]->x) / 3;
            c.vz = (f->v[0]->z + f->v[1]->z + f->v[2]->z) / 3;
        }
    } while (!(f++->flags & 0x80));
}

void func_80031F90(void) {
    u8 unused[16];
}

extern s32 D_800BDB04[];
extern s32 *D_800B71F0;

void func_80031F9C(void) {
    D_800B71F0 = D_800BDB04;
}

void func_80031FB4(void) {
}

typedef struct {
    s32 v[4];
    u16 tex;
    u16 flags;
} ModelSrcFace;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    s32 unk14;
    s32 unk18;
} ModelFace;

typedef struct {
    SVECTOR *verts;
    s16 nvert;
    s16 nface;
    ModelFace faces[1];
} Model;

extern s32 D_80093E08[];

s32 *func_80031FBC(s32 *src, ModelFace *f, s32 tex) {
    Model *dst;
    ModelSrcFace *sf;
    s32 n;
    s32 nv;
    s32 i;
    SVECTOR *verts;
    SVECTOR *sv;
    s16 minx, minz, maxx, maxz;

    dst = (Model *)f;
    f = dst->faces;
    n = src[3];
    nv = src[4];
    src += 5;
    sf = (ModelSrcFace *)src;
    verts = (SVECTOR *)(&f[n] + 1);
    dst->verts = verts;
    dst->nvert = nv;
    dst->nface = n;
    while (n-- != 0) {
        f->v[0] = &verts[sf->v[0]];
        f->v[1] = &verts[sf->v[1]];
        f->v[2] = &verts[sf->v[2]];
        if (sf->v[3] != -1) {
            f->v[3] = &verts[sf->v[3]];
        } else {
            f->v[3] = (SVECTOR *)sf->v[3];
        }
        f->flags = sf->flags;
        f->tex = tex + (sf->tex & 0x3F);
        f->tex *= 60;
        f->unk14 = D_80093E08[sf->flags & 0x1F];
        f++;
        sf++;
    }
    f->unk14 = 0;
    f->unk18 = 0;
    sv = (SVECTOR *)sf;
    minx = 0;
    minz = 0;
    maxx = 0;
    maxz = 0;
    i = nv;
    while (i-- != 0) {
        *verts = *sv;
        if (sv->vx < minx) {
            minx = sv->vx;
        }
        if (sv->vz < minz) {
            minz = sv->vz;
        }
        if (maxx < sv->vx) {
            maxx = sv->vx;
        }
        if (maxz < sv->vz) {
            maxz = sv->vz;
        }
        verts++;
        sv++;
    }
    return (s32 *)func_80024F60((s32)verts);
}


INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800321A8);

SVECTOR *func_8003239C(s32 *src, s32 *dst) {
    Model *m;
    ModelSrcFace *f;
    ModelSrcFace *sf;
    SVECTOR *verts;
    SVECTOR *sv;
    SVECTOR *a;
    SVECTOR *b;
    s32 n;
    s32 nv;
    s32 i;
    s32 k;
    s32 dx, dy, dz;

    n = src[3];
    nv = src[4];
    m = (Model *)dst;
    dst += 2;
    src += 5;
    verts = (SVECTOR *)((ModelSrcFace *)dst + n);
    sv = (SVECTOR *)((ModelSrcFace *)src + n);
    i = nv;
    while (i-- != 0) {
        *verts++ = *sv++;
    }
    f = (ModelSrcFace *)dst;
    sf = (ModelSrcFace *)src;
    verts = (SVECTOR *)(f + n);
    m->verts = verts;
    m->nvert = nv;
    m->nface = n;
    while (n-- != 0) {
        *f = *sf;
        k = f->v[0];
        a = &verts[k];
        k = f->v[2];
        b = &verts[k];
        dx = b->vx - a->vx;
        dy = b->vy - a->vy;
        dz = b->vz - a->vz;
        b->vx = SquareRoot0(dx * dx + dy * dy + dz * dz);
        k = f->v[0];
        f->v[0] = k * 8 + (s32)D_800B7398;
        k = f->v[1];
        f->v[1] = k * 8 + (s32)D_800B7398;
        k = f->v[2];
        f->v[2] = k * 8 + (s32)D_800B7398;
        f++;
        sf++;
    }
    return verts + nv;
}

void func_80032584(s16 n, s32 *a) {
    s32 t;

    while (n-- != 0) {
        if (a[3] != -1) {
            t = a[0];
            a[0] = a[1];
            a[1] = a[2];
            a[2] = a[3];
            a[3] = t;
        } else {
            t = a[0];
            a[0] = a[1];
            a[1] = a[2];
            a[2] = t;
        }
    }
}

void func_800325FC(SVECTOR **v) {
    s16 mid = (v[0]->vy + v[1]->vy + v[2]->vy + v[3]->vy) >> 2;

    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    func_80032584(1, (s32 *)v);
    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    func_80032584(1, (s32 *)v);
    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    func_80032584(1, (s32 *)v);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800326FC);

extern u16 D_800BD632;
extern u16 D_800BD634;

void func_80032BAC(SVECTOR **v, SVECTOR *out) {
    s16 ox;
    s16 oz;

    ox = D_800BD632 << 8;
    oz = D_800BD634 << 8;
    if (v[3] == (SVECTOR *)-1) {
        out->vx = (v[0]->vx + v[1]->vx + v[2]->vx) / 3;
        out->vz = (v[0]->vz + v[1]->vz + v[2]->vz) / 3;
    } else {
        out->vx = (v[0]->vx + v[1]->vx + v[2]->vx + v[3]->vx) >> 2;
        out->vz = (v[0]->vz + v[1]->vz + v[2]->vz + v[3]->vx) >> 2;
    }
    out->vx = (out->vx + ox + 0x100) >> 9;
    out->vz = (out->vz + oz + 0x100) >> 9;
}

typedef struct {
    s32 unk0;
    u8 pad4[8];
} Unk800BD644;

extern u16 D_800BD632;
extern u16 D_800BD634;
extern Unk800BD644 *D_800BD644;

s32 func_80032D24(s32 key, Unk800BD644 *skip) {
    Unk800BD644 *p = D_800BD644;
    s16 n = D_800BD632 * D_800BD634;

    while (n--) {
        if (skip != p && key == p->unk0) {
            return -1;
        }
        p++;
    }
    return 0;
}

void func_80032D94(void) {
    u8 unused[32];
}

typedef struct {
    u8 pad0[6];
    s16 unk6;
} Unk80032DA0_Sub;

typedef struct {
    u8 pad0[4];
    Unk80032DA0_Sub *unk4;
    u8 pad8[4];
    Unk80032DA0_Sub *unkC;
} Unk80032DA0;

void func_80032DA0(Unk80032DA0 *obj) {
    if (obj->unk4->unk6 != 0x80 || obj->unkC->unk6 != 0x80) {
        func_80032584(1, (s32 *)obj);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk80032DF4;

s32 func_800754C8(s32);

void func_80032DF4(s32 a) {
    Unk80032DF4 *p = (Unk80032DF4 *)a;

    if (a != -1 && p->unk6 == p->unk2) {
        s16 r = func_800754C8(0x20);
        s16 v = p->unk2 - 0x10;

        r += v;
        p->unk2 = r;
    }
}

void func_80032DF4(s32);

void func_80032E50(s32 *p) {
    if (p != NULL) {
        func_80032DF4(p[0]);
        func_80032DF4(p[1]);
        func_80032DF4(p[2]);
        func_80032DF4(p[3]);
    }
}

s16 func_80032EA8(s16 v, s16 lim) {
    if (v > lim) {
        return lim;
    }
    if (v < -lim) {
        return -lim;
    }
    return v;
}

s16 func_80032EEC(s32 v, s16 dir, s32 step) {
    if (dir == 0) {
        return v;
    }
    if (dir > 0) {
        return v - step;
    }
    return v + step;
}

s16 func_80032F1C(s16 v, s16 a, s16 b) {
    if (a > 0) {
        return v;
    }
    return v + func_80024790((a * b) >> 12, 0x64);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80032F7C);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 unk8;
    s16 unkA[12];
    s16 unk22[12];
    s16 unk3A[12];
    s16 unk52[12];
    s16 unk6A[12];
    s16 unk82[12];
    s16 unk9A[12];
    s16 padB2[2];
    s16 unkB6;
} Unk80033518;

typedef struct {
    u8 pad0[0x24E];
    s16 unk24E;
    s16 unk250;
    s16 unk252;
} Unk80033518_S;

extern s32 D_800B6434;
extern struct Task *volatile D_801F7548;
void func_80032F7C(void);
void func_800658EC(s16 id);
void func_80065C10(s16 arg);
extern int func_80072734(s32 a, s32 b, s32 t);

void func_80033518(SVECTOR *v) {
    Unk80033518_S *s;
    struct Task *t;
    Unk80033518 *p;
    s16 i;
    s16 r;

    if ((u32)D_801F7548 < 8) {
        return;
    }
    s = (Unk80033518_S *)D_801F7548->vals;
    t = func_8007307C(func_80032F7C, 0x10, 0xB8);
    if (t == NULL) {
        return;
    }
    p = (Unk80033518 *)t->vals;
    D_800B6434 = 0x3FFF;
    func_800658EC(0x3E);
    func_80065C10(0x3F);
    p->x = v->vx;
    p->y = v->vy;
    p->z = v->vz;
    i = 11;
    do {
        r = func_800754C8(0x1000);
        p->unkA[i] = func_800754C8(0x40) + 0x40;
        p->unk22[i] = func_80072734(0x2000, 0x3000, r);
        p->unk9A[i] = func_80072734(3, 12, r);
        p->unk52[i] = func_800754C8(0x1000);
        p->unk6A[i] = func_800754C8(16) - 8;
        p->unk3A[i] = func_80072734(0x40, 0xC0, r);
        p->unk82[i] = func_80072734(0x40, 0x10, r);
    } while (i--);
    p->unkB6 = 0x2BC;
    p->unk8 = 0xFF;
    s->unk24E = func_800754C8(0x30) - 0x18;
    s->unk250 = func_800754C8(0x30) - 0x18;
    s->unk252 = func_800754C8(0x30) - 0x18;
}

extern s16 D_800BD994[];
extern s16 D_80169F98[];

void func_800336C0(void) {
    s16 i = 15;

    do {
        D_800BD994[i] = func_800754C8(0xB4);
        D_80169F98[i] = 0;
    } while (i--);
}

void func_80033730(s16 *angle, s16 *speed) {
    s16 i = 15;
    s16 n;

    while (1) {
        *angle += *speed;
        if (*angle > 0) {
            (*speed)--;
            if (*angle > 180) {
                *angle = 180;
            }
        } else {
            (*speed)++;
        }
        angle++;
        speed++;
        n = i--;
        if (n == 0) break;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0xA];
    SVECTOR v[8];
    u8 pad50[4];
    s16 unk54[8];
    s16 unk64[8];
    s16 unk74[8];
    u8 pad84[2];
    s16 unk86;
} Unk80033D4C;

extern VECTOR D_801F6C7C;
extern s16 D_800B71C0;
extern u32 *D_800B7018;
extern u32 D_8015ED94;
extern u32 D_8015EDB4;
extern u16 D_8015ED9C;
extern u16 D_8015EDA0;
extern void SetPolyFT4(void *p);
extern void SetShadeTex(void *p, s32 tge);
extern void SetSemiTrans(void *p, s32 abe);
extern void RotTrans(SVECTOR *v, VECTOR *out, s32 *flag);
extern void func_8007345C(void);

void func_800337B4(void) {
    Unk80033D4C *p;
    s32 z;
    POLY_FT4 *prim;
    s16 sxy[2];
    s32 t;
    s32 dx;
    s32 dz;
    s32 r;
    s16 c;
    s16 i;

    p = (Unk80033D4C *)D_800B6DE0->vals;
    prim = D_800B7140;

    dx = p->x - D_800B6E00.vx;
    dz = p->z - D_800B6E00.vz;
    if ((u8 *)prim - D_800B70A8 > 0xD6BF) {
        func_8007345C();
        return;
    }
    PushMatrix();
    D_800B72C0.vx = dx;
    D_800B72C0.vy = p->y - D_800B6E00.vy;
    D_800B72C0.vz = dz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    SetRotMatrix(&D_80169F78);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    RotTrans((SVECTOR *)&D_800B67D0, &D_801F6C7C, &D_800B7198);
    if (D_801F6C7C.vz < 0x20) {
        PopMatrix();
        func_8007345C();
        return;
    }
    i = 8;
    while (i--) {
        if (p->unk54[i] < 0x80) {
            p->v[i].vy += 2 + (p->unk54[i] >> 4);
            z = RotTransPers(&p->v[i], (s32 *)sxy, &D_800B6A90, &D_800B7198) * 4;
            if (z > 0x50 && (u16)(sxy[1] + 0x1F) < 0x11F) {
                r = ((p->unk54[i] + 0x40) * D_800B71C0) / z;
                if (r < 0x10) {
                    prim->x0 = sxy[0] - r;
                    prim->y0 = sxy[1] - r;
                    prim->x1 = sxy[0] + r;
                    prim->y1 = sxy[1] - r;
                    prim->x3 = sxy[0] + r;
                    prim->y3 = sxy[1] + r;
                    prim->x2 = sxy[0] - r;
                    prim->y2 = sxy[1] + r;
                } else {
                    prim->x0 = sxy[0] - r + (p->unk64[(i & 7) + 0] >> 5);
                    prim->y0 = sxy[1] - r + (p->unk64[(i & 7) + 1] >> 5);
                    prim->x1 = sxy[0] + r + (p->unk64[(i & 7) + 2] >> 5);
                    prim->y1 = sxy[1] - r + (p->unk64[(i & 7) + 3] >> 5);
                    prim->x3 = sxy[0] + r + (p->unk64[(i & 7) + 4] >> 5);
                    prim->y3 = sxy[1] + r + (p->unk64[(i & 7) + 5] >> 5);
                    prim->x2 = sxy[0] - r + (p->unk64[(i & 7) + 6] >> 5);
                    prim->y2 = sxy[1] + r + (p->unk64[(i & 7) + 7] >> 5);
                }
                *(u32 *)&prim->u0 = D_8015ED94;
                *(u32 *)&prim->u1 = D_8015EDB4;
                *(u16 *)&prim->u2 = D_8015ED9C;
                *(u16 *)&prim->u3 = D_8015EDA0;
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                t = p->unk54[i];
                if (t < 0x10) {
                    c = t * 8;
                } else {
                    t = 0x80 - t;
                    if (t < 0x10) {
                        c = t * 8;
                    } else {
                        c = 0x80;
                    }
                }
                if (c > 0x80) {
                    c = 0x80;
                }
                SetShadeTex(prim, 0);
                c >>= 1;
                prim->r0 = c;
                prim->g0 = c;
                prim->b0 = c;
                SetSemiTrans(prim, 1);
                if (z > 0x100) {
                    AddPrim(D_800B7018 + ((z - 0x100) >> 5), prim++);
                }
            }
            p->unk54[i]++;
        }
    }
    D_800B7140 = prim;
    func_80033730(p->unk64, p->unk74);
    z = (s16)func_800754C8(8);
    if (p->unk86 != 0) {
        p->unk86--;
    } else if (p->unk54[z] == 0x80) {
        p->unk86 = 0x10;
        p->unk54[z] = 0;
        p->v[z].vx = func_800754C8(0x40) - 0x20;
        p->v[z].vy = func_800754C8(0x40) - 0x20;
        p->v[z].vz = func_800754C8(0x40) - 0x20;
    }
    PopMatrix();
}

void func_80033D4C(Unk8002A35C *pos) {
    struct Task *t = (struct Task *)func_8007307C(func_800337B4, 0x10, 0x8C);
    Unk80033D4C *p;
    s16 i;

    if (t != NULL) {
        i = 15;
        p = (Unk80033D4C *)t->vals;
        p->x = pos->x;
        p->y = pos->y;
        p->z = pos->z;
        do {
            p->unk64[i] = func_800754C8(0xB4);
            p->unk74[i] = 0;
        } while (i--);
        i = 7;
        do {
            p->unk54[i] = 0x80;
            p->v[i].vx = func_800754C8(0x40) - 0x20;
            p->v[i].vz = func_800754C8(0x40) - 0x20;
            p->v[i].vy = i * 16;
        } while (i--);
        p->unk86 = 0;
    }
}

extern u32 D_8015EEFC[];
extern void SetPolyFT4(void *p);
extern void SetShadeTex(void *p, s32 tge);
extern void SetSemiTrans(void *p, s32 abe);
extern u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
extern void func_8007345C(void);

void func_80033E54(void) {
    s16 *s = (s16 *)D_800B6DE0->vals;
    POLY_FT4 *p = D_800B7140;
    u32 *uv = D_8015EEFC;
    s16 c;

    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 320;
    p->y1 = 0;
    p->x3 = 320;
    p->y3 = 240;
    p->x2 = 0;
    p->y2 = 240;
    *(u32 *)&p->u0 = *uv++;
    *(u32 *)&p->u1 = *uv++;
    *(u32 *)&p->u2 = *uv++;
    *(u32 *)&p->u3 = *uv++;
    p->tpage = GetTPage(0, 1, 320, 0);
    SetPolyFT4(p);
    SetShadeTex(p, 0);
    c = s[0];
    p->r0 = c;
    p->g0 = c;
    p->b0 = c;
    SetSemiTrans(p, 1);
    AddPrim(D_800B7018 + 16, p);
    c = s[0] - 4;
    D_800B7140 = p + 1;
    s[0] = c;
    if (c < 0x20) {
        func_8007345C();
    }
}

void func_80033F74(void) {
    POLY_FT4 *p = D_800B7140;
    s16 *s = (s16 *)D_800B6DE0->vals;
    s16 i;
    s16 z;
    u32 *uv;
    s16 c;

    for (i = 0; i < 0x800; i += 0x100) {
        p->x0 = 0;
        p->y0 = 0;
        p->x1 = 320;
        p->y1 = 0;
        p->x3 = 320;
        p->y3 = 240;
        p->x2 = 0;
        p->y2 = 240;
        uv = D_8015EEFC;
        *(u32 *)&p->u0 = *uv++;
        *(u32 *)&p->u1 = *uv++;
        *(u32 *)&p->u2 = *uv++;
        *(u32 *)&p->u3 = *uv++;
        p->tpage = GetTPage(0, 1, 320, 0);
        SetPolyFT4(p);
        SetShadeTex(p, 0);
        z = (u8)s[0] >> 2;
        if (i != 0) {
            p->r0 = z;
            p->g0 = z;
            p->b0 = z;
        } else {
            p->r0 = 0xFF;
            p->g0 = 0xFF;
            p->b0 = 0xFF;
        }
        SetSemiTrans(p, 1);
        z = 0x1000 - (i + ((u8)s[0] << 5));
        if (z < 16) {
            z = 16;
        }
        AddPrim(D_800B7018 + z, p++);
    }
    c = s[0] + 4;
    D_800B7140 = p;
    s[0] = c;
    if (c > 0x80) {
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80033E54;
        }
    }
}

void func_80033F74(void);

void func_80034154(void) {
    struct Task *t = D_800B6DE0;

    *(s16 *)t->vals = 0x20;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_80033F74;
    }
}

typedef struct {
    int *p;
    int pad[3];
} Entry16;

extern Entry16 *D_800B73F0;

// NON_MATCHING: registers only: the original keeps prev (anim + offset after the join in loop 3) in a0, ours in v0; same as DH1 func_80024240, 4 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800341A4);
#else
typedef struct {
    SVECTOR v[27];
} Unk800341A4_Frame;

typedef struct {
    s32 unk0;
    s32 count;
    u8 pad8[0x10];
    Unk800341A4_Frame frames[1];
} Unk800341A4;

typedef struct {
    s16 unk0;
    s16 pad2[8];
} Unk80096108;

extern Unk80096108 D_80096108[];
extern SVECTOR D_800B73F8;
extern SVECTOR D_800B7408;
extern SVECTOR D_800B72E8;
extern VECTOR D_801F6C7C;

void func_800341A4(s16 id) {
    Unk800341A4 *anim = (Unk800341A4 *)D_800B73F0[id].p;
    Unk800341A4_Frame *f;
    Unk800341A4_Frame *prev;
    s32 dz;
    s32 dx;
    s16 acc;
    s16 n;
    s16 j;
    s32 d;

    dx = 0;
    dz = 0;
    acc = 0;
    if (D_80096108[id].unk0 == 0) {
        n = anim->count;
        while (n--) {
            f = &anim->frames[n];
            dx += f->v[20].vx - f->v[14].vx;
            dz += f->v[20].vz - f->v[14].vz;
        }
        D_800B73F8.vx = dx / anim->count;
        D_800B73F8.vz = dz / anim->count;
        D_800B7408.vx = 0;
        D_800B7408.vz = 0;
    } else {
        D_800B73F8.vx = anim->frames[0].v[20].vx - anim->frames[0].v[14].vx;
        D_800B73F8.vz = anim->frames[0].v[20].vz - anim->frames[0].v[14].vz;
        D_800B7408.vx = 0;
        D_800B7408.vz = 0;
    }
    D_800B72E8.vy = 0x400 - func_80025254((Unk8002A35C *)&D_800B73F8, (Unk8002A35C *)&D_800B7408);
    D_800B72E8.vx = 0;
    D_800B72E8.vz = 0;
    func_80027898(&D_800B72E8, &D_801F9644);
    n = anim->count;
    while (n--) {
        f = &anim->frames[n];
        anim->frames[n].v[26].vx = 0;
        j = 25;
        do {
            ApplyMatrix(&D_801F9644, &f->v[j], &D_801F6C7C);
            f->v[j].vx = D_801F6C7C.vx;
            f->v[j].vy = D_801F6C7C.vy;
            f->v[j].vz = D_801F6C7C.vz;
        } while (j--);
        anim->frames[n].v[26].vy = func_80025254((Unk8002A35C *)&f->v[4], (Unk8002A35C *)&f->v[8]) + 0x400;
    }
    for (n = 0; n < anim->count; n++) {
        f = &anim->frames[n];
        if (n != 0) {
            prev = &anim->frames[n - 1];
        } else {
            prev = &anim->frames[anim->count - 1];
        }
        d = prev->v[19].vz - f->v[19].vz;
        dx = prev->v[25].vz - f->v[25].vz;
        if (dx < d) {
            d = dx;
        }
        acc += d;
        anim->frames[n].v[26].vz = acc;
    }
}
#endif

void func_8003456C(SVECTOR *a, SVECTOR *b, SVECTOR *out) {
    out->vx = a->vx + b->vx;
    out->vy = a->vy + b->vy;
    out->vz = a->vz + b->vz;
}

typedef struct {
    u8 pad[0x20];
    SVECTOR pt[8];
    u8 pad60[0x78];
} Unk800345AC_Ent;

typedef struct {
    u8 pad[4];
    u16 count;
    u8 pad6[0x12];
    Unk800345AC_Ent ent[1];
} Unk800345AC_Obj;

void func_800345AC(s16 id) {
    Unk800345AC_Obj *obj = (Unk800345AC_Obj *)D_800B73F0[id].p;
    SVECTOR d;
    s16 n = obj->count;

    while (n--) {
        SVECTOR *pt = obj->ent[n].pt;

        func_80025D44((s16 *)&pt[0], (s16 *)&pt[1], 0x800, (s16 *)&d);
        func_80025D44((s16 *)&pt[0], (s16 *)&d, 0x200, (s16 *)&pt[0]);
        func_80025D44((s16 *)&pt[1], (s16 *)&d, 0x200, (s16 *)&pt[1]);
        func_80025D44((s16 *)&pt[2], (s16 *)&pt[3], 0x800, (s16 *)&d);
        func_80025D44((s16 *)&pt[2], (s16 *)&d, 0x200, (s16 *)&pt[2]);
        func_80025D44((s16 *)&pt[4], (s16 *)&pt[5], 0x800, (s16 *)&d);
        func_80025D44((s16 *)&pt[4], (s16 *)&d, 0x200, (s16 *)&pt[4]);
        func_80025D44((s16 *)&pt[5], (s16 *)&d, 0x200, (s16 *)&pt[5]);
        func_80025D44((s16 *)&pt[6], (s16 *)&pt[7], 0x800, (s16 *)&d);
        func_80025D44((s16 *)&pt[6], (s16 *)&d, 0x200, (s16 *)&pt[6]);
        func_80025D44((s16 *)&pt[0], (s16 *)&pt[4], 0x400, (s16 *)&d);
        d.vx = pt[0].vx - d.vx;
        d.vy = pt[0].vy - d.vy;
        d.vz = pt[0].vz - d.vz;
        func_8003456C(&d, &pt[0], &pt[0]);
        func_8003456C(&d, &pt[1], &pt[1]);
        func_8003456C(&d, &pt[2], &pt[2]);
        func_8003456C(&d, &pt[3], &pt[3]);
        d.vx = -d.vx;
        d.vy = -d.vy;
        d.vz = -d.vz;
        func_8003456C(&d, &pt[4], &pt[4]);
        func_8003456C(&d, &pt[5], &pt[5]);
        func_8003456C(&d, &pt[6], &pt[6]);
        func_8003456C(&d, &pt[7], &pt[7]);
        func_80025D44((s16 *)&pt[2], (s16 *)&pt[3], 0x800, (s16 *)&d);
        func_80025D44((s16 *)&pt[2], (s16 *)&d, 0x400, (s16 *)&pt[2]);
        func_80025D44((s16 *)&pt[3], (s16 *)&d, 0x400, (s16 *)&pt[3]);
        func_80025D44((s16 *)&pt[6], (s16 *)&pt[7], 0x800, (s16 *)&d);
        func_80025D44((s16 *)&pt[6], (s16 *)&d, 0x400, (s16 *)&pt[6]);
        func_80025D44((s16 *)&pt[7], (s16 *)&d, 0x400, (s16 *)&pt[7]);
    }
}

extern Unk800B7398 *D_800B7398;

typedef struct {
    s32 v0;
    s32 v1;
    s32 v2;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
} Unk800348D4;

void func_800348D4(Unk800348D4 *f) {
    s16 i = 0;

    while (f[i].v0 != -1) {
        f[i].v0 = f[i].v0 * 8 + (s32)D_800B7398;
        f[i].v1 = f[i].v1 * 8 + (s32)D_800B7398;
        f[i].v2 = f[i].v2 * 8 + (s32)D_800B7398;
        f[i].unk12 = f[i].unk12 * 60;
        f[i].unk14 = f[i].unk14 * 60;
        f[i].unkC = f[i].unkC * 375 >> 8;
        f[i].unkE = f[i].unkE * 375 >> 8;
        f[i].unk10 = f[i].unk10 * 375 >> 8;
        f[i].unk16 = f[i].unk16;
        f[i].unk18 = f[i].unk18;
        f[i].unk1A = f[i].unk1A;
        i++;
    }
}

extern s16 D_800B6E68;
extern u8 D_801F9664[];
extern Unk800348D4 D_80093EC0[];
extern Unk800348D4 D_8009402C[];
extern Unk800348D4 D_80094470[];
extern Unk800348D4 D_80094198[];
extern Unk800348D4 D_80094304[];
extern Unk800348D4 D_8009487C[];
extern Unk800348D4 D_80094710[];
extern Unk800348D4 D_800945DC[];
extern Unk800348D4 D_800949E8[];
extern s32 D_8019B140[];
extern s32 D_800B7288;
extern s32 *D_800B7038;
void func_80034BA0(void);

void func_80034A18(void) {
    s32 base;
    s32 n;
    Entry16 *e;

    if (D_800B6E68 == 0) {
        D_800B6E68 = -1;
        D_800B7398 = (Unk800B7398 *)func_80024F60((s32)D_801F9664);
        func_800348D4(D_80093EC0);
        func_800348D4(D_8009402C);
        func_800348D4(D_80094470);
        func_800348D4(D_80094198);
        func_800348D4(D_80094304);
        func_800348D4(D_8009487C);
        func_800348D4(D_80094710);
        func_800348D4(D_800945DC);
        func_800348D4(D_800949E8);
        n = D_8019B140[0];
        D_800B73F0 = (Entry16 *)&D_8019B140[1];
        base = (s32)D_8019B140;
        while (n--) {
            e = D_800B73F0++;
            e->p = (int *)(base + (s32)e->p);
        }
        D_800B73F0 = (Entry16 *)&D_8019B140[1];
        D_800B7288 = 0;
        D_800B7038 = (s32 *)D_8019B140[0];
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80034BA0;
        }
    }
}

extern s32 D_800B7288;
extern s32 *D_800B7038;
extern void *D_800B6BC8;
extern void (*D_800B72C8)(void);
void func_800341A4(s16 id);
void func_800345AC(s16 id);
void func_80072B00(void *, s32);
void func_80072884(void);
void func_8003CF4C(void);

typedef struct {
    s16 unk0;
} Unk80034BA0;

void func_80034BA0(void) {
    s16 i = 9;
    Unk80034BA0 *p = (Unk80034BA0 *)D_800B6DE0->vals;

    do {
        func_800341A4(D_800B7288);
        func_800345AC(D_800B7288);
        if (++D_800B7288 == (s32)D_800B7038) {
            p->unk0 = 0;
            func_80072B00(D_800B6BC8, D_800B7430 + 0x2D);
            D_800B72C8 = func_8003CF4C;
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_80072884;
            }
            return;
        }
    } while (i--);
}

void func_80034C88(SVECTOR *pos, SVECTOR *vel, s32 count, s32 scale) {
    s32 unused;
    s32 i;

    for (i = 0; i < count; i++) {
        pos[i].vx += (vel[i].vx * scale) >> 12;
        pos[i].vy += (vel[i].vy * scale) >> 12;
        pos[i].vz += (vel[i].vz * scale) >> 12;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 unk14;
    u8 unk15;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 unk2A;
} Unk80034D1C;

void func_80034D1C(Unk80034D1C *src, Unk80034D1C *dst) {
    dst->unk0 = src->unk0;
    dst->unk2 = src->unk2;
    dst->unk4 = src->unk4;
    dst->unk6 = src->unk6;
    dst->unk8 = src->unk8;
    dst->unkC = src->unkC;
    dst->unk10 = src->unk10;
    dst->unk14 = src->unk14;
    dst->unk16 = src->unk16;
    dst->unk18 = src->unk18;
    dst->unk1A = src->unk1A;
    dst->unk1E = src->unk1E;
    dst->unk20 = src->unk20;
    dst->unk22 = src->unk22;
    dst->unk24 = src->unk24;
    dst->unk26 = src->unk26;
    dst->unk2A = src->unk2A;
    dst->unk15 = src->unk15;
}

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 padB[0xF];
} Unk80096CB0;

typedef struct {
    u8 pad0[0x15];
    u8 unk15;
    u8 pad16[8];
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    u8 pad28[3];
    u8 unk2B;
} Unk80034DF4;

extern Unk80096CB0 D_80096CB0[];
extern s16 D_80093A4C[];
extern s16 D_800B6438;

void func_80034DF4(void *anim, s16 arg) {
    Unk80034DF4 *p = anim;
    s16 i;
    int v;
    int j;

    if (D_800B7370->unk1788 < 0x400) {
        i = arg % 21;
    } else {
        i = arg % 24;
    }
    p->unk2B = D_80096CB0[i].unkA;
    if (D_80096CB0[i].unk0 != 0) {
        p->unk1E = D_80096CB0[i].unk0 * 60;
    } else {
        j = (D_800B6438 + 1) % 6;
        v = D_80093A4C[j];
        D_800B6438 = j;
        p->unk1E = v * 60;
    }
    p->unk20 = D_80096CB0[i].unk2 * 60;
    p->unk22 = D_80096CB0[i].unk4 * 60;
    p->unk24 = D_80096CB0[i].unk6 * 60;
    p->unk26 = D_80096CB0[i].unk8 * 60;
    p->unk15 = 0;
}

void func_80034FD8(void *anim, s16 arg) {
    Unk80034DF4 *p = anim;
    s16 i;
    int v;

    if (D_800B7370->unk1788 < 0x400) {
        i = arg % 21;
    } else {
        i = arg % 24;
    }
    p->unk2B = D_80096CB0[i].unkA;
    if (D_80096CB0[i].unk0 == 0) {
        p->unk1E = D_80093A4C[i % 6] * 60;
    } else {
        p->unk1E = D_80096CB0[i].unk0 * 60;
    }
    p->unk20 = D_80096CB0[i].unk2 * 60;
    p->unk22 = D_80096CB0[i].unk4 * 60;
    p->unk24 = D_80096CB0[i].unk6 * 60;
    p->unk26 = D_80096CB0[i].unk8 * 60;
    p->unk15 = 0;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[2];
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 unk14;
    u8 unk15;
    s16 unk16;
    u8 pad18[2];
    s16 unk1A;
    u16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 unk2A;
    u8 unk2B;
} Unk80035384;

void func_800351A4(Unk80035384 *obj) {
    s16 r = func_800754C8(0x12);

    if (D_80096CB0[r].unk0 != 0) {
        obj->unk1E = D_80096CB0[r].unk0 * 60;
    } else {
        D_800B6438 = (D_800B6438 + 1) % 6;
        obj->unk1E = D_80093A4C[D_800B6438] * 60;
    }
    obj->unk20 = D_80096CB0[(s16)func_800754C8(0x15)].unk2 * 60;
    r = func_800754C8(0x12);
    obj->unk2B = D_80096CB0[r].unkA;
    obj->unk22 = D_80096CB0[r].unk4 * 60;
    obj->unk26 = D_80096CB0[r].unk8 * 60;
    obj->unk24 = D_80096CB0[(s16)func_800754C8(0x15)].unk6 * 60;
    obj->unk15 = 0;
}

void func_800351A4(Unk80035384 *obj);

void func_80035384(Unk80035384 *obj) {
    obj->unk14 = 0;
    obj->unk16 = 0;
    obj->unkC = 0;
    obj->unk8 = 0;
    obj->unk10 = 0;
    obj->unk1A = obj->unk28 = 0x1000;
    obj->unk0 = obj->unk2 = 0;
    obj->unk4 = 0;
    obj->unk2A = 0x40;
    obj->unk1C = 0xFFFF;
    func_800351A4(obj);
}

s32 func_800754C8(s32);

int func_800353DC(int i) {
    return (s16)func_800754C8(*D_800B73F0[(s16)i].p);
}

int func_80035420(short i) {
    return *D_800B73F0[i].p - 1;
}

typedef struct {
    u16 prevId;
    u16 id;
    u8 pad4[2];
    u16 unk6;
    u32 prevTime;
    u32 time;
    u32 unk10;
    u8 unk14;
    u8 unk15;
    u16 unk16;
    u8 pad18[2];
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
} Anim;

void func_80035448(anim, id, time, arg3, blend)
Anim *anim;
s16 id;
s16 time;
s16 arg3;
s16 blend;
{
    if (anim->unk1C != 0) {
        blend = 0;
        anim->unk1C = 0;
    }
    anim->prevId = anim->id;
    anim->prevTime = anim->time;
    if (time != -1) {
        anim->time = time;
    }
    anim->time = anim->time / D_800B73F0[id].p[2] * D_800B73F0[id].p[2];
    anim->id = id;
    anim->unk6 = arg3;
    if (blend != 0) {
        anim->unk16 = 1;
        anim->unk1A = 0x1000 / blend;
    } else {
        anim->unk16 = 0;
    }
}

void func_8003553C(Anim *anim, u16 id, s16 time, s16 arg3, s16 blend) {
    if (anim->id != id) {
        func_80035448(anim, id, time, arg3, blend);
    }
}

typedef struct {
    SVECTOR v[27];
} AnimFrame;

typedef struct {
    s32 len;
    s32 count;
    s32 step;
    s32 scale;
    s32 unk10;
    s32 unk14;
    AnimFrame frames[1];
} AnimInfo;

extern s16 D_800B639E;

s16 func_80035584(Anim *anim) {
    AnimInfo *info = (AnimInfo *)D_800B73F0[anim->id].p;
    s16 t;
    s16 frame;
    s16 from;
    s16 to;
    s16 a;
    s16 wrap;

    t = anim->time % info->len;
    frame = t / info->step;
    D_800B6A90 = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    a = func_80072734(from, to, D_800B6A90);
    t = anim->time + anim->unk6 * D_800B639E;
    if (t > info->len) {
        wrap = info->frames[info->count - 1].v[26].vz;
        t = t - info->len;
    } else {
        wrap = 0;
    }
    frame = t / info->step;
    D_800B6A90 = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    return a - (wrap + func_80072734(from, to, D_800B6A90));
}

typedef struct {
    u8 pad0[0x208];
    s16 unk208;
} Unk8003580C_Vals;

extern s16 D_800B641C;

s16 func_8003580C(Anim *a) {
    AnimInfo *info;
    s16 ret = 0;
    u16 spd;
    s32 t;

    if (a->id >= 0x58) {
        D_800B641C = ((Unk8003580C_Vals *)D_800B6DE0->vals)->unk208;
        a->id = 0x55;
        return 0;
    }
    info = (AnimInfo *)D_800B73F0[a->id].p;
    if (a->unk16 == 2) {
        a->unk10 += a->unk1A * D_800B639E;
        if (a->unk10 >= 0x1000) {
            a->unk16 = 0;
            a->unk10 = 0x1000;
        }
    }
    spd = a->unk6;
    t = spd * D_800B639E + a->time;
    if (a->unk14 & 1) {
        if (spd == 0) {
            ret = -1;
        } else if (t + info->step * 2 >= info->len) {
            a->unk6 = 0;
            ret = -1;
        }
    }
    if (t >= info->len) {
        ret = -1;
        t -= info->len;
    }
    if (t < 0) {
        t += info->len;
    }
    a->time = t;
    return ret;
}

s32 func_8003594C(s16 a, s16 b) {
    s32 m;

    if (a <= b) {
        m = b - 0x100;
    } else {
        m = a - 0x100;
    }
    return m >> 6;
}

typedef struct {
    u32 tag;
    u32 code;
    s32 xy0;
    s32 uv0;
    s32 xy1;
    s32 uv1;
    s32 xy2;
    s32 uv2;
    s32 xy3;
    s32 uv3;
} Unk80035974;

void func_80035974(s16 rot, Unk80035974 *p) {
    s32 xy[4];

    xy[0] = p->xy0;
    xy[1] = p->xy1;
    xy[3] = p->xy2;
    xy[2] = p->xy3;
    p->xy0 = xy[rot & 3];
    p->xy1 = xy[(rot + 1) & 3];
    p->xy3 = xy[(rot + 2) & 3];
    p->xy2 = xy[(rot + 3) & 3];
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80035A18);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", jtbl_80088110);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6444);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6448);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B645C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6460);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8003BE74);

extern s32 *D_800B6DF0;
extern s16 D_800B7430;
extern s32 D_800B63AC;
extern s16 D_800B6C10;
extern s16 D_800B6B08;
extern s32 func_8007270C(s32 n);
extern void func_8007345C(void);

void func_8003CC44(void) {
    D_800B6DF0 = D_800B71F0;
    D_800B71F0 = (s32 *)((u8 *)D_800B71F0 + func_8007270C(D_800B7430 + 0x35));
    D_800B63AC = 0;
    D_800B6C10 = 100;
    D_800B6B08 = 6;
    DrawSync(0);
    func_8007345C();
}

extern void *D_800B6BC8;
extern s32 *D_800B6AE8;
extern s32 D_800B7288;
extern s32 *D_800B7038;
extern s32 D_800B6A88;
extern s32 *D_800B71F0;
extern Unk800462F0_Mesh *D_800B71B8;
extern Unk800462F0_Obj *D_800B6E70;
extern u8 *D_800B7100;
s32 func_80024F4C(s32 base, s32 size);
s32 func_80024F60(s32 size);
void *func_80072768(void *data, s16 i);
u32 func_80072780(void *data, s16 i);
void func_8003D10C(void);

void func_8003CCC0(void) {
    D_800B71F0 = (s32 *)func_80024F60((s32)D_800B71F0);
    D_800B6AE8 = func_80072768(D_800B6BC8, 3);
    D_800B7288 = 0;
    D_800B7038 = D_800B71F0;
    func_80072780(D_800B6BC8, 3);
    D_800B6A88 = 0x6B80;
    D_800B71B8 = (Unk800462F0_Mesh *)D_800B7038;
    D_800B71F0 = (s32 *)func_80024F4C((s32)D_800B71F0, 0x6B80);
    D_800B6DE0->saved = D_800B6DE0->func;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8003D10C;
    }
}

void func_8003CD9C(void) {
    D_800B71F0 = (s32 *)func_80024F60((s32)D_800B71F0);
    D_800B6AE8 = func_80072768(D_800B6BC8, 4);
    D_800B7288 = 0;
    D_800B7038 = D_800B71F0;
    D_800B6A88 = func_80072780(D_800B6BC8, 4) + 0x80;
    D_800B7100 = (u8 *)D_800B71F0;
    D_800B71F0 = (s32 *)func_80024F4C((s32)D_800B71F0, D_800B6A88);
    D_800B6DE0->saved = D_800B6DE0->func;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8003D10C;
    }
}

void func_8003CE70(void) {
    D_800B71F0 = (s32 *)func_80024F60((s32)D_800B71F0);
    D_800B6AE8 = func_80072768(D_800B6BC8, 1);
    D_800B7288 = 0;
    D_800B7038 = D_800B71F0;
    D_800B6A88 = func_80072780(D_800B6BC8, 1) + 0x80;
    D_800B6E70 = (Unk800462F0_Obj *)D_800B71F0;
    D_800B71F0 = (s32 *)func_80024F4C((s32)D_800B71F0, D_800B6A88);
    D_800B6DE0->saved = D_800B6DE0->func;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8003D10C;
    }
}

void func_8003CF44(void) {
}

extern s16 D_800B73C8;
extern s32 *D_800B7328;

void func_8003CF4C(void) {
    s16 *p = (s16 *)D_800B6DE0->vals;

    D_800BD634 = 7;
    D_800BD632 = 10;
    switch (*p) {
    case 0:
        D_800B73C8 = 4;
        D_800B6C10 = 30;
        func_80026464();
        break;
    case 1:
        D_800B73C8 = 5;
        D_800B6C10 = 40;
        func_8003CCC0();
        break;
    case 2:
        D_800B73C8 = 6;
        func_8003CD9C();
        break;
    case 3:
        D_800B73C8 = 7;
        func_8003CE70();
        break;
    case 8:
        D_800B73C8 = 8;
        D_800B6C10 = 50;
        func_80020560((s32)func_80072768(D_800B6BC8, 8));
        break;
    case 9:
        D_800B73C8 = 9;
        D_800B6C10 = 75;
        D_800B7328 = D_800B71F0;
        func_80072B00(D_800B71F0, D_800B7430 + 0x35);
        D_800B72C8 = func_8003CC44;
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80072884;
        }
        return;
    }
    (*p)++;
}

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_8008817C);

void func_8003D10C(void) {
    s32 n = D_800B6A88 - D_800B7288;
    u16 count;

    if (n < 0x1000) {
        count = n >> 2;
    } else {
        count = 0x400;
    }
    while (count--) {
        *D_800B7038++ = *D_800B6AE8++;
    }
    D_800B7288 += 0x1000;
    if (D_800B7288 >= D_800B6A88) {
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = D_800B6DE0->saved;
        }
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    u8 pad8[2];
    s16 unkA;
    u8 padC[0x10];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
} Unk8005A018;

extern Unk8005A018 D_801F77E8[2];
extern s16 D_800B73D0;
extern s16 D_800B7220;
void func_8002625C(void);
void func_800326FC(s32 *p);
void func_80066474(void);
void func_800234D8(void);
void func_8004A8EC(Unk8005A018 *p);

void func_8003D1F8(s16 arg) {
    func_8002625C();
    if (D_800B73D0 == 0) {
        D_800B73D0 = -1;
        func_800326FC(D_800B6DF0);
        func_80020634();
    }
    func_80070CFC();
    if (D_801F77E8[0].unk22 != 0) {
        func_8004A8EC(&D_801F77E8[0]);
    }
    if (D_801F77E8[1].unk22 != 0) {
        func_8004A8EC(&D_801F77E8[1]);
    }
    D_800B7220 = arg;
    func_80066474();
    func_800234D8();
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8003D2B4);

extern s16 D_800B6C60[3];
extern s16 D_800B7188;
void func_8003D2B4(void);

void func_8003D51C(s16 arg0) {
    if (D_800B7188 == 0) {
        D_800B7188 = -1;
        D_800B6C60[0] = arg0;
        D_800B6C60[1] = 0;
        func_8007307C(func_8003D2B4, 0x10, 0);
    }
}

extern s32 D_800B6C48;

void func_8003D570(s32 n) {
    D_800B6C48 += n;
}

extern s32 D_800B6A6C;

void func_8003D590(s32 delta) {
    delta += D_800B6A6C;
    if (delta < 0) {
        D_800B6A6C = 0;
    } else {
        D_800B6A6C = delta;
    }
}

typedef struct {
    u8 c[4];
} Color4;

extern Color4 D_800B645C;
extern Color4 D_800B6460;
extern s32 D_800B6A6C;
extern s32 D_800B6C48;
void func_80076E28(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);

void func_8003D5C8(void) {
    Color4 top = D_800B645C;
    Color4 bottom = D_800B6460;
    s32 d;

    func_80076E28(D_800B70E8 >> 1, 0x1C, D_800B6A6C, 3000, 800, top.c, bottom.c, 10);
    if (D_800B6C48 != 0) {
        d = D_800B6C48 / 2;
        if (d == 0) {
            d = D_800B6C48 > 0 ? 1 : -1;
        }
        if (d + D_800B6A6C < 0) {
            D_800B6A6C = 0;
        } else {
            D_800B6A6C = d + D_800B6A6C;
        }
        D_800B6C48 -= d;
    }
}

extern Unk800B6F00 *D_800B6F00;
extern s16 D_800B641A;
extern s16 D_800B6418;
extern SVECTOR D_800B6F18;
extern SVECTOR D_800B6F20;
void func_8006C8E4(void *a, void *b, s16 c);

void func_8003D6D4(void) {
    D_800B641A = func_80072734(0x400, 0x1000, D_800B6F00->unk6);
    D_800B6418 = func_80072734(0x200, 0x960, D_800B6F00->unk4);
    func_8006C8E4(&D_800B6F18, &D_800B6F20, D_800B6F00->unk12);
}

void func_8003D750(void) {
    SpuCommonAttr attr;

    attr.mvol.left = 0x3FFF;
    attr.mvol.right = 0x3FFF;
    attr.cd.volume.left = func_80072734(0, 0x3FFF, D_800B7370->unk1784);
    attr.cd.volume.right = func_80072734(0, 0x3FFF, D_800B7370->unk1784);
    attr.mask = 0xC3;
    SpuSetCommonAttr(&attr);
}

void func_8003D7BC(void) {
    SpuCommonAttr attr;

    attr.mvol.left = 0;
    attr.mvol.right = 0;
    attr.cd.volume.left = 0;
    attr.cd.volume.right = 0;
    attr.mask = 0xC3;
    SpuSetCommonAttr(&attr);
}

void func_8003D7F4(void) {
    SpuCommonAttr attr;

    attr.cd.volume.left = 0;
    attr.cd.volume.right = 0;
    attr.mask = 0xC0;
    SpuSetCommonAttr(&attr);
}

void func_8003D824(void) {
    SpuCommonAttr attr;

    attr.mvol.left = 0x3FFF;
    attr.mvol.right = 0x3FFF;
    attr.mask = 0x3;
    SpuSetCommonAttr(&attr);
}

extern s16 D_800B73C8;
extern s16 D_800B6C10;
void func_80034A18(void);

void func_8003D858(void) {
    D_800B73C8 = 3;
    func_80034A18();
    D_800B6C10 = 0x19;
}

void func_8003D890(s16 n) {
    while (n--) {
        VSync(0);
    }
}

typedef struct {
    s16 unk0;
    u8 pad2[0xA];
    s16 unkC;
} Unk8003D8D4;

extern long SpuIsTransferCompleted(long flag);
void func_80066F18(void);
void func_80066ECC(s32 vol, s32 pan);
s32 func_8006704C();

void func_8003D8D4(void) {
    Unk8003D8D4 *p = (Unk8003D8D4 *)D_800B6DE0->vals;

    D_800B73C8 = 1;
    if (p->unk0 == 0) {
        func_80066474();
        func_80066F18();
        D_800B6C10 = 15;
        func_80066ECC(0x3FFF, 0);
        func_8006704C(0, D_800B71F0);
        p->unk0 = 1;
    } else if (SpuIsTransferCompleted(0)) {
        D_800B6C30 = 0xFFFF;
        p->unk0 = 0;
        D_800B73C8 = 2;
        if (D_800B6E68) {
            func_80072B00(D_800B6BC8, D_800B7430 + 0x2D);
            D_800B72C8 = func_8003CF4C;
        } else {
            func_80072B00(D_8019B140, 0x45);
            D_800B72C8 = func_8003D858;
        }
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80072884;
        }
    } else if (++p->unkC > 60) {
        D_800B6C30 = 0xFFFF;
        p->unk0 = 0;
        if (D_800B6E68) {
            func_80072B00(D_800B6BC8, D_800B7430 + 0x2D);
            D_800B72C8 = func_8003CF4C;
        } else {
            func_80072B00(D_8019B140, 0x45);
            D_800B72C8 = func_8003D858;
        }
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80072884;
        }
    }
}

extern s16 D_800B6C10;
extern s16 D_800B73D0;
extern s32 D_800B63AC;
extern s16 D_800B6B18;
extern s32 D_800BDB04[];
extern s32 D_800BDF04[];
extern u16 D_800B6C30;
void func_800336C0(void);
void func_8003D8D4(void);

typedef struct {
    s16 unk0;
    u8 pad2[0xA];
    s16 unkC;
} Unk8003DAC4;

void func_8003DAC4(void) {
    Unk8003DAC4 *p = (Unk8003DAC4 *)D_800B6DE0->vals;

    D_800B6C10 = 0;
    D_800B73D0 = 0;
    D_800B63AC = 0;
    D_800B6B18 = -1;
    D_800B6BC8 = (void *)func_80024F60((s32)D_800BDB04);
    D_800B71F0 = (s32 *)func_80024F60((s32)D_800BDF04);
    func_800336C0();
    func_80072B00(D_800B71F0, D_800B7430 + 0x3D);
    D_800B72C8 = func_8003D8D4;
    func_80066474();
    p->unk0 = 0;
    p->unkC = 0;
    D_800B6C30 = 0;
    D_800B73C8 = 0;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80072884;
    }
}

extern s16 D_800B7238;
extern s16 D_800B6EB0;
extern s16 D_800B6420;
extern s16 D_800B639E;
extern u8 D_800B69E0[8];
extern s32 D_800B6D80;
extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
s32 func_8003DC78(s16 track);

void func_8003DBC4(void) {
    if (D_800B7238 == 0) {
        D_800B6420 -= D_800B639E;
        if (D_800B6420-- < 0) {
            CdControlB(0x11, 0, D_800B69E0);
            D_800B6420 = 20;
            if ((u32)(D_800B69E0[5] * 90 + D_800B69E0[6]) >= D_800B6D80) {
                func_8003DC78(D_800B6EB0 - 2);
            }
        }
    }
}
extern u8 D_801DA1CC[][4];
extern s32 D_800B6D80;
extern s16 D_800B6C60[3];
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);

s32 func_8003DC78(s16 track) {
    u8 unused[56];
    s16 t;

    D_800B7238 = 0;
    D_800B6EB0 = t = track + 2;
    D_800B6D80 = D_801DA1CC[t + 1][1] + D_801DA1CC[t + 1][0] * 90 - 2;
    CdControlB(2, D_801DA1CC[t], 0);
    CdControlB(0xE, (unsigned char *)5, 0);
    CdControl(3, 0, 0);
    D_800B6C60[0] = track;
    D_800B6C60[1] = 30;
    return -1;
}

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern s16 D_800B7238;
extern int VSync(int mode);

void func_8003DD54(void) {
    u8 result[8];

    if (D_800B7238 != 2) {
        CdControlB(8, 0, result);
        VSync(0);
        D_800B7238 = 2;
    }
}

void func_8003DDA0(void) {
    u8 result[8];

    if (D_800B7238 == 1) {
        CdControlB(3, 0, result);
        D_800B7238 = 0;
    }
}

void func_8003DDE0(void) {
    u8 result[8];

    if (D_800B7238 == 0) {
        CdControlB(9, 0, result);
        D_800B7238 = 1;
    }
}

extern s16 D_800B7430;

void func_8003DE20(void) {
    func_8003DC78(D_800B7430);
    func_8003DE50(0x3FF);
}

typedef struct {
    u8 val0;
    u8 val1;
    u8 val2;
    u8 val3;
} CdlATV;
int CdMix(CdlATV *vol);

void func_8003DE50(void) {
    CdlATV atv;

    atv.val0 = 0xFF;
    atv.val2 = 0xFF;
    atv.val3 = 0;
    atv.val1 = 0;
    CdMix(&atv);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8003DE84);

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    u8 pad14[8];
} Unk8003E210_Face;

typedef struct {
    u8 pad0[6];
    s16 nfaces;
    Unk8003E210_Face faces[1];
} Unk8003E210_Model;

typedef struct {
    SVECTOR v[4];
} Unk8003E210_Piece;

typedef struct {
    Unk8003E210_Piece pieces[20];
    SVECTOR vel[20];
    u16 tex[20];
    s16 unk348;
    SVECTOR pos;
    SVECTOR rot;
    u8 pad35A[2];
    Unk8003E210_Model *model;
    s16 timer;
} Unk8003E210;

extern void func_8003DE84(void);
extern s32 D_801F9A5C[];
extern MATRIX D_801F9644;
extern MATRIX *func_8002702C(SVECTOR *r, MATRIX *m);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);
void func_80065E44(s16 id, void *pos);
void func_8003E6F4();

// NON_MATCHING: registers only: the idx*28 temporary in the face search shares s0 with the face pointer, 7 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8003E210);
#else
void func_8003E210(SVECTOR *pos, SVECTOR *rot, s16 model, s16 vx, s16 vy, s16 vz) {
    VECTOR out;
    SVECTOR dir;
    Unk8003BA6C_Task *t;
    Unk8003E210 *d;
    SVECTOR **v;
    s32 idx;
    Unk8003E210_Face *f;
    s16 i, k, sp;

    func_80065E44(0x3D, pos);
    func_80065E44(0x3F, pos);
    func_8002702C(rot, &D_801F9644);
    t = func_8007307C(func_8003DE84, 0x10, 0x364);
    if (t == NULL) {
        return;
    }
    i = 19;
    d = (Unk8003E210 *)t->data;
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    d->rot.vx = rot->vx;
    d->rot.vy = rot->vy;
    d->rot.vz = rot->vz;
    d->rot.vx = 0;
    d->rot.vy = 0;
    d->unk348 = -0x400;
    d->timer = 0;
    d->rot.vz = 0;
    d->model = (Unk8003E210_Model *)D_801F9A5C[model];
    do {
        do {
            idx = func_800754C8(d->model->nfaces);
        } while ((d->model->faces[(s16)idx].flags & 0x1F) >= 9 || (d->model->faces[(s16)idx].flags & 2) ||
                 d->model->faces[(s16)idx].v[3] == (SVECTOR *)-1);
        f = &d->model->faces[(s16)idx];
        func_8003E6F4(f, &dir);
        v = f->v;
        func_80025860(&dir);
        for (k = 0; k < 4; k++) {
            ApplyMatrix(&D_801F9644, *v++, &out);
            d->pieces[i].v[k].vx = out.vx + pos->vx;
            d->pieces[i].v[k].vy = out.vy + pos->vy;
            d->pieces[i].v[k].vz = out.vz + pos->vz;
        }
        d->tex[i] = d->model->faces[(s16)idx].tex;
        sp = func_800754C8(0x10) + 0x10;
        d->vel[i].vx = vx + ((dir.vx * sp) >> 12);
        d->vel[i].vy = vy + ((dir.vy * sp) >> 12);
        d->vel[i].vz = vz + ((dir.vz * sp) >> 12);
        k = 3;
        do {
            d->pieces[i].v[k].pad = d->vel[i].vy + func_800754C8(10);
        } while (k--);
    } while (i--);
}
#endif

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8003E550);

typedef struct {
    SVECTOR *v[4];
} Unk8004D4A0;

void func_8003E6F4(Unk8004D4A0 *f, SVECTOR *out) {
    if (f->v[3] != (SVECTOR *)-1) {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    } else {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx) / 3;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy) / 3;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz) / 3;
    }
}

void func_8003E8A4(SVECTOR *pos, s16 *sxy) {
    PushMatrix();
    D_800B72C0.vx = pos->vx - D_800B6E00.vx;
    D_800B72C0.vy = pos->vy - D_800B6E00.vy;
    D_800B72C0.vz = pos->vz - D_800B6E00.vz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    SetRotMatrix(&D_80169F78);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    D_800B6F30 = RotTransPers((SVECTOR *)&D_800B67D0, (s32 *)sxy, &D_800B6A90, &D_800B7198);
    PopMatrix();
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8003E9A4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6464);

void func_8003EA90(SVECTOR *obj, s16 value, u8 *col) {
    s16 pos[2];
    s16 v;

    func_8003E8A4(obj, pos);
    v = value < 0 ? -value : value;
    if (pos[0] < 0) {
        pos[0] = 0;
    }
    if (pos[0] > D_800B70E8 - 20) {
        pos[0] = D_800B70E8 - 20;
    }
    if (pos[1] < 0) {
        pos[1] = 0;
    }
    if (pos[1] > 200) {
        pos[1] = 200;
    }
    func_80076EF4(pos[0], pos[1], v, 1500, 500, col, col);
}

extern u16 D_800BD62E;
extern u16 D_800BD630;

Unk8002B728_Face *func_8003EB60(SVECTOR *p) {
    Unk8002B728_Face *best = NULL;
    s32 min = 0x8000;
    u16 x = D_800BD62E + (p->vx >> 9);
    u16 z = D_800BD630 + (p->vz >> 9);
    Unk8002B728_Face *f;
    Unk800BD644 *row;
    SVECTOR c;

    if (x < D_800BD632 && z < D_800BD634) {
        row = D_800BD644 + D_800BD632 * z;
        row += x;
        f = (Unk8002B728_Face *)row->unk0;
        if (f != NULL) {
            do {
                if (f->v[3] != (SVECTOR *)-1) {
                    func_8003E6F4((Unk8004D4A0 *)f, &c);
                    if (c.vy < min) {
                        min = c.vy;
                        best = f;
                    }
                }
            } while (!((f++)->clut & 0x80));
        }
    }
    if (min != 0x8000) {
        p->vy = min;
    }
    return best;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8003ECAC);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8003EE98);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8003F134);

typedef struct {
    u8 ft4[0x960][0x28];
    u8 pad17700[0x1024];
} Unk8016B318;

extern Unk8016B318 D_8016B318[];
extern s16 D_800B73C0;
extern u8 *D_800B7100;
void func_8005F604();

void func_8003F314(char *name, s16 from, s32 to) {
    Unk8016B318 *dst = &D_8016B318[(D_800B73C0 + 1) % 2];
    u8 *src;
    s32 size;

    DrawSync(0);
    src = D_800B7100 + from * 0xC0;
    size = (s16)(to - from + 1) * 0xC0;
    memcpy(dst, src, size);
    func_8005F604(name, dst, size, 0);
}

/* Double-buffered frame: ordering tables and primitive memory. */

extern FrameBuf D_8016A2F8[2];
extern u32 D_800B72F0;
extern void *memcpy(void *dst, const void *src, u32 n);
s32 func_8005FBB0(char *name, u8 *dst, s16 slot);

void func_8003F408(void *src, s16 first, s16 last) {
    u8 *buf = D_8016A2F8[(D_800B73C0 + 1) % 2].data;
    s32 n;

    DrawSync(0);
    n = last - first + 1;
    func_8005FBB0(src, buf, 0);
    if (D_800B72F0 < n * 192) {
        n = D_800B72F0 / 192;
    }
    memcpy(D_800B7100 + first * 192, buf, n * 192);
}

void func_8003F528(void *addr, s32 size, char *name) {
}

void func_8003F530(s32 n) {
    char a[] = "CAM0.DH2";
    char b[] = "PRO0.DH2";
    char c[] = "NME0.DH2";

    a[3] = n + '0';
    b[3] = n + '0';
    c[3] = n + '0';
    func_8003F528(D_800B71B8, 0x6B00, a);
    func_8003F528(D_800B7100, 0x6000, b);
    func_8003F528(D_800B6E70, 0x1C00, c);
}

void func_8003F624(s32 n) {
    char cam[] = "CAM0.DH2";
    char pro[] = "PRO0.DH2";
    char nme[] = "NME0.DH2";

    cam[3] = n + '0';
    pro[3] = n + '0';
    nme[3] = n + '0';
}

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800881B0);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800881C8);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800881D4);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800881E0);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800881EC);

typedef struct {
    u8 pad0[0x10];
    s16 x, y, z;
    u8 pad16[2];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
} Unk8003F6D0_Src;

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
} Unk8003F6D0_Cfg;

extern Unk800462F0_Obj *D_800B6E70;
extern struct Task *D_801F7550;
extern s16 D_800B63C6;
extern s16 D_800B63C8;
extern SVECTOR *D_800B73B8;

void func_8003F6D0(void) {
    Unk8003F6D0_Src *src = (Unk8003F6D0_Src *)D_800B6DE0->vals;
    Unk8003F6D0_Cfg *cfg = (Unk8003F6D0_Cfg *)D_801F7550->vals;
    SVECTOR *v;
    Unk800462F0_Obj *o;

    if (D_800B63C6 == 1) {
        v = &D_800B73B8[D_800B63C8];
        src->x = v->vx;
        src->y = v->vy;
        src->z = v->vz;
        src->unk18 = v[16].vx;
        src->unk1A = v[16].vy;
        src->unk1C = v[16].vz;
    }
    if (D_800B63C6 == 2) {
        o = &D_800B6E70[D_800B63C8];
        src->x = o->x;
        src->y = o->y;
        src->z = o->z;
        src->unk1A = o->unk1A;
        cfg->unkC = o->unk10;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8003F7D4);

typedef struct {
    u8 pad0[0x10];
    SVECTOR unk10;
} Unk8003FA60;

extern Unk800462F0_Mesh *D_800B71B8;
extern Unk800462F0_Obj *D_800B6E70;
extern s16 D_800B6CF0;
extern s16 D_800B63D0;
extern s16 D_800B63C6;
extern s16 D_800B63C8;
extern SVECTOR *D_800B73B8;

void func_8003FA60(void) {
    s32 best = 0x8000;
    s32 type = 0;
    s32 idx = 0;
    Unk8003FA60 *p = (Unk8003FA60 *)D_800B6DE0->vals;
    Unk800462F0_Mesh *m;
    Unk800462F0_Obj *o;
    s16 i;
    s16 j;
    s16 mi;
    s32 d;

    i = 0x3F;
    do {
        m = &D_800B71B8[i];
        for (j = 0; j < 15; j++) {
            if (m->unk108[j] == 0) {
                break;
            }
            d = func_8002576C(&m->v[j], &p->unk10);
            if (d < best) {
                best = d;
                type = 1;
                idx = j;
                mi = i;
            }
        }
    } while (i--);
    i = 0xFF;
    do {
        if (D_800B6CF0 == -1 || D_800B6E70[i].unk14 == D_800B6CF0) {
            o = &D_800B6E70[i];
            if (o->unk12 == D_800B63D0 && o->unk16 != 0) {
                d = func_8002576C((SVECTOR *)o, &p->unk10);
                if (d < best) {
                    best = d;
                    type = 2;
                    idx = i;
                }
            }
        }
    } while (i--);
    if (best != 0x8000) {
        D_800B63C6 = type;
        D_800B63C8 = idx;
        if (type == 1) {
            D_800B6CF0 = mi;
            D_800B73B8 = D_800B71B8[mi].v;
        }
    }
}

extern volatile s32 D_800B6FE8[];
extern s32 D_800B6D60;
extern u16 D_8009B468[];
extern u16 D_8009B464;
extern u16 D_8009B466;
extern u16 D_8009B46A;
extern u16 D_8009B46C;
extern s16 D_800B69E8;
extern s16 D_800B63C6;
extern s16 D_800B63C8;
extern s16 D_800B63D0;
extern s32 D_800B7368;

void func_8003FC9C(void) {
    s32 step;
    s32 max;

    if (D_8009B46C & D_800B6FE8[0]) {
        func_8003FA60();
        func_8003F6D0();
        if (D_800B63C6 == 2) {
            D_800B7368 = D_800B6E70[D_800B63C8].unk8;
        }
        D_800B69E8 = -1;
    }
    if (D_8009B46C & *(volatile s32 *)&D_800B6D60) {
        if (D_800B63D0 != 0) {
            step = 0x1D4C;
            max = 0x3A980;
        } else {
            step = D_800B71B8[D_800B6CF0].unk100 / 32;
            max = D_800B71B8[D_800B6CF0].unk100;
        }
        if (D_8009B46A & D_800B6FE8[0]) {
            D_800B7368 += step / 4;
        }
        if (D_8009B468[0] & D_800B6FE8[0]) {
            D_800B7368 -= step / 4;
        }
        if (D_8009B464 & *(volatile s32 *)&D_800B6D60) {
            D_800B7368 += step;
        }
        if (D_8009B466 & *(volatile s32 *)&D_800B6D60) {
            D_800B7368 -= step;
        }
        if (D_800B7368 < 0) {
            D_800B7368 = 0;
        }
        if (D_800B7368 >= max) {
            D_800B7368 = max - 1;
        }
        if (D_800B63C6 == 2) {
            D_800B6E70[D_800B63C8].unk8 = D_800B7368;
        }
    } else if (D_800B69E8 != 0) {
        D_800B69E8 = 0;
        D_800B63C6 = 0;
    }
}

void func_8003FF64(void) {
    SVECTOR v;
    s32 sum = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 15; i++) {
        ((Unk800462F0_Mesh *)D_800B73B8)->unk148[i] = sum;
        if (((Unk800462F0_Mesh *)D_800B73B8)->unk108[i + 1] == 0) {
            ((Unk800462F0_Mesh *)D_800B73B8)->unk100 = sum;
            break;
        }
        sum += func_80077398(&D_800B73B8[i], &D_800B73B8[i + 1]);
    }
    j = 255;
    do {
        if (D_800B6E70[j].unk14 == D_800B6CF0 && D_800B6E70[j].unk12 == 0 && sum < D_800B6E70[j].unk8) {
            D_800B6E70[j].unk8 = sum - 1;
        }
    } while (j--);
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;

extern SVECTOR D_800B7408;
extern void SetLineG2(LINE_G2 *p);
extern SVECTOR D_800B72E8;
extern SVECTOR D_800B73F8;

void func_80040054(s16 *pt, s16 angle) {
    SVECTOR a = {0x78, 0, -0x80, 0};
    SVECTOR b = {-0x78, 0, -0x80, 0};
    LINE_G2 *p;

    D_800B7408.vy = -angle;
    D_800B7408.vx = 0;
    D_800B7408.vz = 0;
    p = D_800B7140;
    func_80024F70(&D_800B7408, &a, (SVECTOR *)&D_800B67D0, &D_800B72E8);
    func_80024F70(&D_800B7408, &b, (SVECTOR *)&D_800B67D0, &D_800B73F8);
    p->x0 = pt[0] + D_800B72E8.vx;
    p->y0 = pt[1] + D_800B72E8.vz;
    p->x1 = pt[0];
    p->y1 = pt[1];
    p->r0 = 50;
    p->g0 = 100;
    p->b0 = 50;
    p->r1 = 100;
    p->g1 = 200;
    p->b1 = 100;
    SetLineG2(p);
    AddPrim(D_800B7018 + 0x11, p);
    p++;
    p->x0 = pt[0] + D_800B73F8.vx;
    p->y0 = pt[1] + D_800B73F8.vz;
    p->x1 = pt[0];
    p->y1 = pt[1];
    p->r0 = 50;
    p->g0 = 100;
    p->b0 = 50;
    p->r1 = 100;
    p->g1 = 200;
    p->b1 = 100;
    SetLineG2(p);
    AddPrim(D_800B7018 + 0x11, p++);
    D_800B7140 = p;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80040248);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6478);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6480);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6488);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6490);

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} LINE_F2;

extern SVECTOR D_800B6490;
extern void SetLineF2(LINE_F2 *p);

void func_800405E4(s16 *pos, u8 c) {
    SVECTOR unused = D_800B6490;
    LINE_F2 *l = D_800B7140;

    l->x0 = pos[0] - 4;
    l->y0 = pos[1] - 4;
    l->x1 = pos[0] + 4;
    l->y1 = pos[1] + 4;
    l->r0 = c;
    l->g0 = c;
    l->b0 = c;
    SetLineF2(l);
    AddPrim(D_800B7018 + 18, l);
    l++;
    l->x0 = pos[0] + 4;
    l->y0 = pos[1] - 4;
    l->x1 = pos[0] - 4;
    l->y1 = pos[1] + 4;
    l->r0 = c;
    l->g0 = c;
    l->b0 = c;
    SetLineF2(l);
    AddPrim(D_800B7018 + 18, l++);
    D_800B7140 = l;
}

void func_80040718(s16 *pos) {
    SVECTOR unused = D_800B6490;
    LINE_F2 *l = D_800B7140;

    l->x0 = pos[0] - 5;
    l->y0 = pos[1];
    l->x1 = pos[0] + 5;
    l->y1 = pos[1];
    l->r0 = 100;
    l->g0 = 100;
    l->b0 = 255;
    SetLineF2(l);
    AddPrim(D_800B7018 + 18, l);
    l++;
    l->x0 = pos[0];
    l->y0 = pos[1] - 5;
    l->x1 = pos[0];
    l->y1 = pos[1] + 5;
    l->r0 = 100;
    l->g0 = 100;
    l->b0 = 255;
    SetLineF2(l);
    AddPrim(D_800B7018 + 18, l++);
    D_800B7140 = l;
}

extern s16 D_800B63C6;
extern s16 D_800B7118;
extern s16 D_800B6CF0;
extern s32 D_800B6CC8;
void func_800408FC(s32 mode, s32 i);

void func_80040844(void) {
    s16 i;

    if (D_800B63C6 == 2 || D_800B7118 == 2) {
        func_800408FC(0, D_800B6CF0);
        return;
    }
    i = 0x3F;
    do {
        if (i == D_800B6CF0 && (D_800B6CC8 & 8)) {
            func_800408FC(0, i);
        } else {
            func_800408FC((i & 3) + 1, i);
        }
    } while (i--);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800408FC);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk80040BA4_Vals;

extern SVECTOR D_800B72E8;
extern SVECTOR D_800B73F8;
void func_8003E9A4();
void func_8003E550(SVECTOR *a, s32 b, s32 c, SVECTOR *d, SVECTOR *e);
void func_80040054();
void func_80040248();

void func_80040BA4(void) {
    Unk80040BA4_Vals *p;
    s16 sxy[4];
    s16 i;
    s16 r;

    p = (Unk80040BA4_Vals *)D_800B6DE0->vals;
    i = 0xFF;
    do {
        if (D_800B6E70[i].unk16 != 0 && D_800B6CF0 == D_800B6E70[i].unk14 && D_800B63D0 == D_800B6E70[i].unk12) {
            func_8003E8A4((SVECTOR *)&D_800B6E70[i], sxy);
            func_80040718(sxy);
            func_8003E9A4(&D_800B6E70[i], 0x100 - i);
        }
    } while (i--);
    if ((D_8009B46C & *(volatile s32 *)&D_800B6D60) && D_800B63D0 == 0) {
        func_8003E550(D_800B73B8, D_800B7368, 1, &D_800B72E8, &D_800B73F8);
        p->unk0 = D_800B72E8.vx;
        p->unk4 = D_800B72E8.vz;
        func_8003E8A4(&D_800B72E8, sxy);
        r = D_800B73F8.vy;
        func_80040054(sxy, r);
        func_80040248(sxy, r);
    }
}

s16 func_80040D2C(s32 n) {
    return (u16)D_800B639E * n;
}

typedef struct {
    SVECTOR *v[4];
} Unk80040D54;

void func_80040D54(Unk80040D54 *f, VECTOR *out) {
    if (f->v[3] != (SVECTOR *)-1) {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    } else {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx) / 3;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy) / 3;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz) / 3;
    }
}

extern s32 D_800B6FEC;
extern u16 D_8009B468[];
extern s16 D_800B7048[];

void func_80040F04(s32 i) {
    if (D_8009B468[1] & *(volatile s32 *)&D_800B6FEC) {
        if (++D_800B7048[i] == 0x100) {
            D_800B7048[i] = 0;
        }
    }
    if (D_8009B468[0] & *(volatile s32 *)&D_800B6FEC) {
        if (--D_800B7048[i] == -1) {
            D_800B7048[i] = 0xFF;
        }
    }
}

extern s16 D_800B6EC8;

void func_80040FB4(void) {
    if (D_8009B468[1] & *(volatile s32 *)&D_800B6FEC) {
        if (++D_800B6EC8 == 0x100) {
            D_800B6EC8 = 0;
        }
    }
    if (D_8009B468[0] & *(volatile s32 *)&D_800B6FEC) {
        if (--D_800B6EC8 == -1) {
            D_800B6EC8 = 0xFF;
        }
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
} Unk80041064_PolyF3;

extern void SetPolyF3(Unk80041064_PolyF3 *p);

void func_80041064(s16 x, s32 y, u8 r, u8 g, u8 b) {
    Unk80041064_PolyF3 *p = D_800B7140;

    p->y0 = y + 1;
    p->y1 = y + 4;
    p->y2 = y + 7;
    p->x0 = x;
    p->x1 = x + 7;
    p->x2 = x;
    SetPolyF3(p);
    p->r0 = r;
    p->g0 = g;
    p->b0 = b;
    AddPrim(D_800B7018 + 10, p++);
    D_800B7140 = p;
}

extern s32 D_800B6D60;
extern u16 D_8009B472;
extern s16 D_800B7118;
void func_80041064(s16, s32, u8, u8, u8);

void func_8004110C(void) {
    if (D_8009B472 & *(volatile s32 *)&D_800B6D60) {
        func_80041064(0x12, D_800B7118 * 8 + 0x18, 0xFF, 0, 0);
    }
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
} Unk80041168;

extern int FntPrint();
extern char D_800881C8[];
extern char D_800881D4[];
extern char D_800881E0[];
extern char D_800881EC[];
extern char D_80094C0C[][16];
extern struct Task *D_801F7550;
extern s16 D_800B6CF0;
extern u16 D_800B71A8;
extern s16 D_800B6CA0;

void func_80041168(void) {
    Unk80041168 *d = (Unk80041168 *)D_801F7550->vals;

    FntPrint("FREE\n");
    FntPrint(D_800881C8, D_800B6CF0);
    FntPrint(D_800881D4, d->unkC);
    FntPrint(D_800881E0, D_80094C0C[D_800B71A8]);
    FntPrint("CARD \n");
    FntPrint("GROUP\n");
    FntPrint(D_800881EC, D_800B6CA0);
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
} Unk80041228;
extern struct Task *D_801F7540[];

void func_80041228(void) {
    Unk80041228 *p = (Unk80041228 *)D_801F7540[4]->vals;

    if ((D_8009B464 & D_800B6FE8[0]) && D_800B7118 != 0) {
        D_800B7118--;
    }
    if ((D_8009B466 & D_800B6FE8[0]) && D_800B7118 != 6) {
        D_800B7118++;
    }
    if (D_8009B46A & D_800B6FE8[0]) {
        if (D_800B7118 == 6) {
            if (D_800B6CA0 < 0x80) {
                D_800B6CA0 += 4;
            }
        } else if (D_800B7118 == 1) {
            D_800B6CF0 = (D_800B6CF0 + 1) % 64;
            D_800B73B8 = D_800B71B8[D_800B6CF0].v;
        } else if (D_800B7118 == 2) {
            p->unkC = (p->unkC + 1) % 128;
        } else if (D_800B7118 == 3) {
            D_800B71A8 = (D_800B71A8 + 1) % 8;
        }
    }
    if (D_8009B468[0] & D_800B6FE8[0]) {
        if (D_800B7118 == 6) {
            if (D_800B6CA0 > 4) {
                D_800B6CA0 -= 4;
            }
        } else if (D_800B7118 == 1) {
            if (--D_800B6CF0 == -1) {
                D_800B6CF0 = 63;
            }
            D_800B73B8 = D_800B71B8[D_800B6CF0].v;
        } else if (D_800B7118 == 2) {
            if (--p->unkC == -1) {
                p->unkC = 127;
            }
        } else if (D_800B7118 == 3) {
            if (D_800B71A8 == 0) {
                D_800B71A8 = 8;
            }
            D_800B71A8--;
        }
    }
}

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x2];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
} Unk80041558_P;

typedef struct {
    u8 pad0[0x4];
    s16 unk4;
    u8 pad6[0x6];
    s16 unkC;
    u8 padE[0x4];
    s16 unk12;
    s16 unk14;
    u8 pad16[0x2];
    s16 unk18;
} Unk80041558_T;
extern struct Task *D_801F7540[];
extern u16 D_8009B46E;
extern s16 D_800B63CC;
extern s16 D_800B63CA;
extern s16 D_800B63C4;
void func_80041228(void);

void func_80041558(void) {
    Unk80041558_P *p = (Unk80041558_P *)D_800B6DE0->vals;
    Unk80041558_T *t = (Unk80041558_T *)D_801F7540[4]->vals;
    s32 held = D_8009B472 & *(volatile s32 *)&D_800B6D60;

    if ((D_8009B46E & D_800B6FE8[0]) && D_800B63CC == 0) {
        D_800B63D0 = D_800B63D0 == 0;
        return;
    }
    if (held) {
        func_80041228();
        func_80041168();
        D_800B63CA = 1;
        return;
    }
    if (D_800B63CA == 1) {
        if (D_800B7118 == 6) {
            D_800B63C6 = 0;
            D_800B7118 = 0;
            return;
        }
        if (D_800B7118 == 4) {
            t->unk14 = 1;
            t->unk18 = 0;
            t->unk12 = 0;
            t->unk4 = 5;
            D_800B63C6 = 0;
            D_800B7118 = 0;
            return;
        }
        if (D_800B7118 == 5) {
            t->unk14 = 2;
            t->unk18 = 0;
            t->unk12 = 0;
            t->unk4 = 7;
            D_800B63C6 = 0;
            D_800B7118 = 0;
            return;
        }
        if (D_800B7118 == 3) {
            D_800B7260 = D_800B71A8;
            D_800B72A0 = 3;
            D_800B63C6 = 0;
            return;
        }
        D_800B63C6 = D_800B7118;
        D_800B63C8 = 0;
        if (D_800B7118 == 1) {
            p->unk10 = D_800B73B8[0].vx;
            p->unk12 = D_800B73B8[0].vy;
            p->unk14 = D_800B73B8[0].vz;
            p->unk18 = D_800B73B8[16].vx;
            p->unk1A = D_800B73B8[16].vy;
            p->unk1C = D_800B73B8[16].vz;
        }
        D_800B63CA = 0;
        D_800B7118 = 0;
        D_800B63C4 = 0;
        if (D_800B63CC != 0) {
            D_800B63C6 = 0;
            D_800B63C8 = 0;
            D_800B63CC = 0;
        }
    }
    if (D_800B63C6 == 0) {
        FntPrint("X TO GRAB\n[] FOR MENU\nPATH %d\n", D_800B6CF0);
        return;
    }
    if (D_800B63CC != 0) {
        if (D_800B63C6 == 2) {
            FntPrint("HOLDING PROGRAM %d\n", t->unkC);
            FntPrint("LINKED TO PATH %d\n", D_800B6E70[D_800B63C8].unk14);
            D_800B6CF0 = D_800B6E70[D_800B63C8].unk14;
            D_800B73B8 = D_800B71B8[D_800B6CF0].v;
        }
    } else {
        FntPrint("X TO DROP\n[] TO CUT\n");
        if (D_800B63C6 == 2) {
            FntPrint("Program %d,\nPath %d\n", t->unkC, D_800B6CF0);
        }
    }
}

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088270);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_8008827C);

extern struct Task *D_801F7540[];
typedef struct {
    u8 pad0[0xC];
    s16 unkC;
} Unk800418C4_P;

typedef struct {
    u8 pad0[0x10];
    s16 x, y, z;
    u8 pad16[4];
    s16 unk1A;
} Unk800418C4_O;

void func_800418C4(void) {
    Unk800418C4_P *c = (Unk800418C4_P *)D_801F7540[4]->vals;
    Unk800418C4_O *o = (Unk800418C4_O *)D_800B6DE0->vals;
    s16 i = 0xFF;
    s16 t;

    do {
        if (D_800B6E70[i].unk16 == 0) {
            D_800B6E70[i].x = o->x;
            D_800B6E70[i].y = o->y;
            D_800B6E70[i].z = o->z;
            func_8003EB60(&D_800B6E70[i]);
            D_800B6E70[i].unk1A = o->unk1A;
            t = c->unkC;
            D_800B6E70[i].unk16 = -1;
            D_800B6E70[i].unk12 = D_800B63D0;
            D_800B6E70[i].unk14 = D_800B6CF0;
            D_800B6E70[i].unk8 = 0;
            D_800B6E70[i].unkC = 10;
            D_800B6E70[i].unk18 = 0;
            D_800B6E70[i].unk10 = t;
            return;
        }
    } while (i--);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800419C0);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80041DD8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B64B0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B64B8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B64C0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B64C8);

extern s16 D_800B63CC;

void func_80042548(void) {
    Unk8003F6D0_Src *src = (Unk8003F6D0_Src *)D_800B6DE0->vals;
    Unk8003F6D0_Cfg *cfg = (Unk8003F6D0_Cfg *)D_801F7550->vals;
    SVECTOR *v;
    Unk800462F0_Obj *o;

    if (D_800B63C6 == 1) {
        v = &D_800B73B8[D_800B63C8];
        v->vx = src->x;
        v->vy = src->y;
        v->vz = src->z;
        v[16].vx = src->unk18;
        v[16].vy = src->unk1A;
        v[16].vz = src->unk1C;
    }
    if (D_800B63C6 == 2 && D_800B63CC != 0) {
        o = &D_800B6E70[D_800B63C8];
        o->x = src->x;
        o->y = src->y;
        o->z = src->z;
        o->unk1A = src->unk1A;
        o->unk10 = cfg->unkC;
    }
}

extern struct Task *D_801F7550;
extern s16 D_800B6CE0;
extern s16 D_800B63C6;
extern s16 D_800B63CA;
extern s16 D_800B63D0;
extern s16 D_800B6EC8;
extern s16 D_800B7118;
void func_80066474(void);
void func_80042AD8(void);

typedef struct {
    u8 pad0[0x14];
    s16 unk14;
} Unk8004265C;

void func_8004265C(void) {
    Unk8004265C *p = (Unk8004265C *)D_801F7550->vals;

    if (D_800B6CE0 != 0) {
        D_800B6CE0 = 0;
        D_800B6F00->unk0 = 1;
        func_800735F8(0x12);
        func_80066474();
        p->unk14 = 0;
        D_800B63C6 = 0;
        D_800B63CA = 0;
        D_800B63D0 = 0;
        D_800B6EC8 = 0;
        D_800B7118 = 0;
        D_800B6AA0 = 1;
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80042AD8;
        }
    }
}

extern u16 D_8009B46A;
extern u16 D_8009B470;
extern u16 D_8009B46C;
extern u16 D_8009B474;
extern u16 D_8009B478;
extern s32 D_800B6D64;
extern s16 D_800B69F0;
extern void func_8003F624(s32 n);

void func_80042728(void) {
    u16 *key;

    if (*(s16 *)D_801F7550->vals == 0) {
        if (*(volatile s32 *)&D_800B6FEC & *(key = &D_8009B474)) {
            D_800B69F0 = 0;
        }
        if (*key & *(volatile s32 *)&D_800B6D64) {
            FntPrint("X TO SAVE %d\n", D_800B69F0);
            if (D_8009B470 & *(volatile s32 *)&D_800B6D64) {
                func_8003F530(D_800B69F0);
            }
        }
        if (D_8009B478 & *(volatile s32 *)&D_800B6D64) {
            FntPrint("A TO LOAD %d\n", D_800B69F0);
            if (D_8009B46C & *(volatile s32 *)&D_800B6D64) {
                func_8003F624(D_800B69F0);
            }
        }
        if (D_8009B46A & *(volatile s32 *)&D_800B6FEC) {
            D_800B69F0 = (D_800B69F0 + 1) % 9;
        }
        if (D_8009B468[0] & *(volatile s32 *)&D_800B6FEC) {
            D_800B69F0 = func_80025B40(D_800B69F0 - 1) % 9;
        }
    }
}



void func_80042908(idx, n)
s16 idx;
s16 n;
{
    Unk800462F0_Mesh *m;
    s16 k;

    m = &D_800B71B8[idx];
    if (n == 0) {
        k = 15;
        do {
            m->v[k].vx = 0;
            m->v[k].vy = 0;
            m->v[k].vz = 0;
            m->unk80[k].vx = 0;
            m->unk80[k].vy = 0;
            m->unk80[k].vz = 0;
            m->unk108[k] = 0;
            m->unk188[k] = 1;
            m->unk128[k] = 0;
        } while (k--);
        k = 255;
        do {
            if (D_800B6E70[k].unk14 == idx) {
                D_800B6E70[k].unk16 = 0;
            }
        } while (k--);
        m->unk1A8 = 0;
        return;
    }
    for (k = n; k < 15; k++) {
        m->v[k].vx = m->v[k + 1].vx;
        m->v[k].vy = m->v[k + 1].vy;
        m->v[k].vz = m->v[k + 1].vz;
        m->unk80[k].vx = m->unk80[k + 1].vx;
        m->unk80[k].vy = m->unk80[k + 1].vy;
        m->unk80[k].vz = m->unk80[k + 1].vz;
        m->unk108[k] = m->unk108[k + 1];
        m->unk188[k] = m->unk188[k + 1];
        m->unk128[k] = m->unk128[k + 1];
    }
    m->v[k].vx = 0;
    m->v[k].vy = 0;
    m->v[k].vz = 0;
    m->unk80[k].vx = 0;
    m->unk80[k].vy = 0;
    m->unk80[k].vz = 0;
    m->unk108[k] = 0;
    m->unk188[k] = 1;
    m->unk128[k] = 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80042AD8);

extern s16 D_800B6CF0;
extern s32 D_800B6FEC;
extern u16 D_8009B46E;
extern u16 D_8009B472;
extern char D_800968E8[][24];
extern int FntPrint();
extern void FntFlush();

void func_80043368(void) {
    FntPrint(D_800B63AC, "PATH %d\n\n", D_800B6CF0);
    FntPrint(D_800B63AC, "TYPE:\n%s\n", D_800968E8[((Unk800462F0_Mesh *)D_800B73B8)->unk1A8]);
    FntFlush(D_800B63AC);
    if (D_8009B46E & *(volatile s32 *)&D_800B6FEC) {
        ((Unk800462F0_Mesh *)D_800B73B8)->unk1A8 = (((Unk800462F0_Mesh *)D_800B73B8)->unk1A8 + 1) % 9;
    }
    if (D_8009B472 & *(volatile s32 *)&D_800B6FEC) {
        if (--((Unk800462F0_Mesh *)D_800B73B8)->unk1A8 < 0) {
            ((Unk800462F0_Mesh *)D_800B73B8)->unk1A8 = 8;
        }
    }
}

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800882C4);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800882D4);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800882E4);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800882F4);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088304);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088310);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_8008831C);

typedef struct {
    char name[0x10];
    char lines[10][18];
} Unk80095620;

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
} Unk800434A4_Vals;

extern Unk80095620 D_80095620[];
extern char D_800B64D0[];
extern char D_800B64D8[];
extern s16 D_800B6B40;

void func_800434A4(void) {
    Unk800434A4_Vals *v;
    s16 i;

    v = (Unk800434A4_Vals *)D_800B6DE0->vals;
    FntPrint(D_800B63AC, D_800B64D0, D_80095620[v->unkE].name);
    for (i = 0; D_80095620[v->unkE].lines[i][0] != 0; i++) {
        FntPrint(D_800B63AC, D_800B64D8, D_80095620[v->unkE].lines[i]);
    }
    D_800B6B40 = i - 2;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B64D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B64D8);

typedef struct {
    u8 pad0[0x80];
    s16 name[0x20];
} Unk800435FC;

extern u8 *D_800B7100;

void func_800435FC(s32 id, s16 row, s16 len) {
    s16 i;
    u16 ch;

    for (i = 0; i < len; i++) {
        ch = ((Unk800435FC *)D_800B7100)[row].name[i];
        if (((Unk800435FC *)D_800B7100)[row].name[i] == 0) {
            ((Unk800435FC *)D_800B7100)[row].name[i] = ' ';
            ch = ' ';
        }
        FntPrint(id, "%c", (u8)ch);
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800436BC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B64E0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B64E8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B64EC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B64F0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B64F4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B64F8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B64FC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6504);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6508);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6510);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6518);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6520);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6528);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B652C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6534);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B653C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6544);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B654C);

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xA];
    s16 unk10;
    u8 unk12;
    u8 pad13[3];
    s16 unk16;
    s16 unk18;
    u8 pad1A[2];
    s16 unk1C;
    s16 unk1E;
} Unk800446B8;

extern struct Task *D_800B6DE0;
extern s32 D_800B63AC;
extern char D_801F92B8[][16];
extern char *strcpy(char *, const char *);

void func_800446B8(void) {
    Unk800446B8 *p = (Unk800446B8 *)D_800B6DE0->vals;
    char name[8];

    strcpy(name, D_80094C0C[p->unk10]);
    name[4] = p->unk12 + '1';
    name[5] = '\0';
    FntPrint(D_800B63AC, "CARD \n\n");
    FntPrint(D_800B63AC, D_800881E0, D_801F92B8[p->unk16]);
    FntPrint(D_800B63AC, "SAVE %s\n", name);
    if (p->unk18 == 0) {
        FntPrint(D_800B63AC, "VERIFY %s\n", name);
    } else if (p->unk18 == 1) {
        FntPrint(D_800B63AC, "VERIFIED OK\n", name);
    } else if (p->unk18 == 2) {
        FntPrint(D_800B63AC, "VERIFY FAIL\n", name);
    }
    FntPrint(D_800B63AC, "UPDATE DIR\n");
    FntPrint(D_800B63AC, "DEL %s\n", D_801F92B8[p->unk16]);
    FntPrint(D_800B63AC, "EXIT\n");
    func_80041064(0xD, p->unk4 * 8 + 0x88, 0, 0xFF, 0);
}

void func_80044844(void) {
    Unk800446B8 *p = (Unk800446B8 *)D_800B6DE0->vals;
    char name[8];

    strcpy(name, "GROUP");
    name[5] = p->unk12 + 'A';
    name[6] = '\0';
    FntPrint(D_800B63AC, "GROUPS\n\n");
    FntPrint(D_800B63AC, D_800881E0, D_801F92B8[p->unk16]);
    FntPrint(D_800B63AC, "SAVE %s\n", name);
    if (p->unk18 == 0) {
        FntPrint(D_800B63AC, "VRFY %s\n", name);
    } else if (p->unk18 == 1) {
        FntPrint(D_800B63AC, "VERIFIED OK\n", name);
    } else if (p->unk18 == 2) {
        FntPrint(D_800B63AC, "VERIFY FAIL\n", name);
    }
    FntPrint(D_800B63AC, "UPDATE DIR\n");
    FntPrint(D_800B63AC, "DEL %s\n", D_801F92B8[p->unk16]);
    FntPrint(D_800B63AC, "G START %d\n", p->unk1C);
    FntPrint(D_800B63AC, "G END   %d\n", p->unk1E);
    FntPrint(D_800B63AC, "EXIT\n");
    func_80041064(0xD, p->unk4 * 8 + 0x88, 0, 0xFF, 0);
}

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_8008839C);

s16 D_800B656E = -1;
s16 D_800B6570 = 0;

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6572);

s16 D_800B6574 = 0;

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6576);
extern s32 D_800B63B0;
extern char D_8008839C[];
extern char D_800B64D8[];
extern char D_801F92B8[][16];

void func_80044A04(void) {
    s16 i;

    FntPrint(D_800B63B0, D_8008839C);
    for (i = 0; D_801F92B8[i][0] != 0; i++) {
        FntPrint(D_800B63B0, D_800B64D8, D_801F92B8[i]);
    }
}

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[4];
    s16 unkC;
    u8 padE[2];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
    s16 unk1C;
    s16 unk1E;
} Unk80044E08;

extern char D_80094C0C[][16];
extern char D_801F92B8[][16];
void func_80044AA0(void) {
    Unk80044E08 *p = (Unk80044E08 *)D_800B6DE0->vals;
    char name[8];

    strcpy(name, D_80094C0C[p->unk10]);
    name[4] = p->unk12 + '1';
    name[5] = '\0';
    func_800446B8();
    func_80044A04();
    FntFlush(D_800B63AC);
    FntFlush(D_800B63B0);
    if (D_8009B46A & D_800B6FE8[0]) {
        if (p->unk4 == 0 || p->unk4 == 4) {
            p->unk16++;
            if (D_801F92B8[p->unk16][0] == 0) {
                p->unk16--;
            }
        } else {
            p->unk12++;
            if (p->unk12 == 4) {
                p->unk10++;
                p->unk12 = 0;
                if (p->unk10 == 8) {
                    p->unk10 = 0;
                }
            }
        }
    }
    if (D_8009B468[0] & D_800B6FE8[0]) {
        if (p->unk4 == 0 || p->unk4 == 4) {
            if (p->unk16 != 0) {
                p->unk16--;
            }
        } else {
            p->unk12--;
            if (p->unk12 < 0) {
                p->unk10--;
                p->unk12 = 0;
                if (p->unk10 == -1) {
                    p->unk10 = 7;
                }
            }
        }
    }
    if (D_8009B466 & D_800B6FE8[0]) {
        if (p->unk4 < 5) {
            p->unk4++;
        }
    }
    if (D_8009B464 & D_800B6FE8[0]) {
        if (p->unk4 > 0) {
            p->unk4--;
        }
    }
    if (D_8009B470 & D_800B6FE8[0]) {
        switch (p->unk4) {
        case 0:
            if (D_801F92B8[p->unk16][0] != 0) {
                func_8003F134(D_801F92B8[p->unk16]);
                p->unk14 = 0;
            }
            break;
        case 1:
            p->unk16 = 0;
            func_8003EE98(name);
            func_8005F2D8(0);
            break;
        case 2:
            func_8003ECAC(name);
            break;
        case 3:
            p->unk16 = 0;
            func_8005F2D8(0);
            break;
        case 4:
            if (D_801F92B8[p->unk16][0] != 0) {
                func_8005F3B0(D_801F92B8[p->unk16], 0);
                func_8005F2D8(0);
            }
            break;
        case 5:
            p->unk14 = 0;
            break;
        }
    }
}


extern void FntFlush();
void func_800436BC(void);
void func_8003ECAC(char *name);
void func_8005F3B0(char *name, s16 n);
void func_8005F2D8(s16 port);
extern u16 D_8009B470;

void func_80044E08(void) {
    Unk80044E08 *p = (Unk80044E08 *)D_800B6DE0->vals;
    char name[8];

    strcpy(name, "GROUP");
    name[5] = p->unk12 + 'A';
    name[6] = '\0';
    func_80044844();
    if (p->unk4 != 5 && p->unk4 != 6) {
        func_80044A04();
    }
    if (p->unk4 == 5) {
        p->unk6 = 0;
        p->unkC = p->unk1C;
        func_800436BC();
    }
    if (p->unk4 == 6) {
        p->unk6 = 0;
        p->unkC = p->unk1E;
        func_800436BC();
    }
    FntFlush(D_800B63AC);
    FntFlush(D_800B63B0);
    if (D_8009B46A & D_800B6FE8[0]) {
        if (p->unk4 == 5) {
            if (p->unk1C < p->unk1E) {
                p->unk1C++;
            }
        } else if (p->unk4 == 6) {
            if (p->unk1E < 0x80) {
                p->unk1E++;
            }
        } else if (p->unk4 == 0 || p->unk4 == 3) {
            p->unk16++;
            if (D_801F92B8[p->unk16][0] == 0) {
                p->unk16--;
            }
        } else {
            p->unk12++;
            if (p->unk12 == 26) {
                p->unk12 = 0;
            }
        }
    }
    if (D_8009B468[0] & D_800B6FE8[0]) {
        if (p->unk4 == 5) {
            if (p->unk1C > 0) {
                p->unk1C--;
            }
        } else if (p->unk4 == 6) {
            if (p->unk1C < p->unk1E) {
                p->unk1E--;
            }
        } else if (p->unk4 == 0 || p->unk4 == 3) {
            if (p->unk16 != 0) {
                p->unk16--;
            }
        } else {
            p->unk12--;
            if (p->unk12 < 0) {
                p->unk12 = 25;
            }
        }
    }
    if (D_8009B466 & D_800B6FE8[0]) {
        if (p->unk4 < 7) {
            p->unk4++;
        }
    }
    if (D_8009B464 & D_800B6FE8[0]) {
        if (p->unk4 > 0) {
            p->unk4--;
        }
    }
    if (D_8009B470 & D_800B6FE8[0]) {
        switch (p->unk4) {
        case 0:
            func_8003F408(D_801F92B8[p->unk16], p->unk1C, p->unk1E);
            p->unk14 = 0;
            break;
        case 1:
            p->unk16 = 0;
            func_8003F314(name, p->unk1C, p->unk1E);
            func_8005F2D8(0);
            break;
        case 2:
            func_8003ECAC(name);
            break;
        case 3:
            p->unk16 = 0;
            func_8005F2D8(0);
            break;
        case 4:
            func_8005F3B0(D_801F92B8[p->unk16], 0);
            func_8005F2D8(0);
            break;
        case 7:
            p->unk14 = 0;
            break;
        }
    }
}


typedef struct {
    u16 r[32];
    u16 g[32];
    u16 b[32];
} Unk800451F4_Pal;

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
} Unk800451F4;

extern u8 *D_800B7100;
extern Unk800451F4_Pal D_800BD9B4;
extern Unk800451F4_Pal D_801F9BEC;
extern u8 D_800B63E4[];
extern u8 D_800B63E8[];
extern u16 D_8009B476;
extern s16 D_800B6570;
extern void func_80076478(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

s32 func_800451F4(void) {
    Unk800451F4 *d = (Unk800451F4 *)D_801F7550->vals;
    Unk800451F4_Pal *pal = (Unk800451F4_Pal *)(D_800B7100 + d->unkC * 192);
    s16 i;

    if (D_8009B476 & *(volatile s32 *)&D_800B6D64) {
        func_80076478(0x100, 0x50, "A TO COPY", 0x708, 0x1F4, D_800B63E8, D_800B63E4);
        if (D_800B656E == d->unkC) {
            func_80076478(0x100, 0x61, "X TO UNDO", 0x708, 0x1F4, D_800B63E8, D_800B63E4);
        } else {
            func_80076478(0x100, 0x61, "X TO PASTE", 0x708, 0x1F4, D_800B63E8, D_800B63E4);
        }
        if (D_8009B46C & *(volatile s32 *)&D_800B6FEC) {
            i = 31;
            do {
                D_800BD9B4.r[i] = pal->r[i];
                D_800BD9B4.g[i] = pal->g[i];
                D_800BD9B4.b[i] = pal->b[i];
            } while (i--);
            D_800B6570 = 0;
            return -1;
        }
        if (D_8009B470 & *(volatile s32 *)&D_800B6FEC) {
            i = 31;
            if (D_800B656E == d->unkC) {
                do {
                    pal->r[i] = D_801F9BEC.r[i];
                    pal->g[i] = D_801F9BEC.g[i];
                    pal->b[i] = D_801F9BEC.b[i];
                    D_800B656E = -1;
                } while (i--);
            } else {
                do {
                    D_801F9BEC.r[i] = pal->r[i];
                    D_801F9BEC.g[i] = pal->g[i];
                    D_801F9BEC.b[i] = pal->b[i];
                    pal->r[i] = D_800BD9B4.r[i];
                    pal->g[i] = D_800BD9B4.g[i];
                    pal->b[i] = D_800BD9B4.b[i];
                    D_800B656E = d->unkC;
                } while (i--);
            }
        }
        return -1;
    }
    return 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800454AC);

void func_800454AC(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Unk80046224;

void func_80046224(void) {
    struct Task *t = D_800B6DE0;
    Unk80046224 *p = (Unk80046224 *)t->vals;

    p->unkE = 0;
    p->unk0 = 0;
    p->unkC = 0;
    p->unk4 = 0;
    p->unk8 = 0;
    p->unk6 = 0;
    p->unkA = 0;
    p->unk2 = 1;
    p->unk10 = D_800B7430;
    p->unk12 = 0;
    p->unk14 = 0;
    p->unk16 = 0;
    p->unk1A = 0;
    p->unk1C = 0;
    p->unk1E = 10;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_800454AC;
    }
}

void func_80042908(s32 a, s32 b);

void func_800462B4(void) {
    s32 i;

    for (i = 0x20; i < 0x40; i++) {
        func_80042908(i, 0);
    }
}

extern Unk800462F0_Mesh *D_800B71B8;

void func_800462F0(s32 dx, s32 dy, s32 dz) {
    s32 i, j;

    for (i = 255; i != -1; i--) {
        D_800B6E70[i].x = dx + D_800B6E70[i].x;
        D_800B6E70[i].y = dy + D_800B6E70[i].y;
        D_800B6E70[i].z = dz + D_800B6E70[i].z;
    }
    for (i = 63; i != -1; i--) {
        for (j = 15; j != -1; j--) {
            D_800B71B8[i].v[j].vx = dx + D_800B71B8[i].v[j].vx;
            D_800B71B8[i].v[j].vy = dy + D_800B71B8[i].v[j].vy;
            D_800B71B8[i].v[j].vz = dz + D_800B71B8[i].v[j].vz;
        }
    }
}

extern Unk800462F0_Mesh *D_800B71B8;
extern Unk800462F0_Obj *D_800B6E70;

void func_80046394(void) {
    s32 i, j;
    s32 scale = 0x1800;

    for (i = 0xFF; i != -1; i--) {
        D_800B6E70[i].x = (D_800B6E70[i].x * scale) >> 12;
        D_800B6E70[i].y = (D_800B6E70[i].y * scale) >> 12;
        D_800B6E70[i].z = (D_800B6E70[i].z * scale) >> 12;
    }
    for (i = 63; i != -1; i--) {
        for (j = 15; j != -1; j--) {
            D_800B71B8[i].v[j].vx = (D_800B71B8[i].v[j].vx * scale) >> 12;
            D_800B71B8[i].v[j].vy = (D_800B71B8[i].v[j].vy * scale) >> 12;
            D_800B71B8[i].v[j].vz = (D_800B71B8[i].v[j].vz * scale) >> 12;
        }
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 pad1E[8];
    s16 unk26;
} Unk80046498;

extern s16 D_800B71C0;
extern u8 D_8009348C[];
extern u8 *D_800B61FC;
extern volatile s16 D_800B73D8;
extern s16 D_800B6E98;
extern s16 D_800B6B88;
extern s16 D_800B70F0;
extern s16 D_800B6DF8;
extern s16 D_800B63D0;
extern s32 D_800B7368;
extern s16 D_800B6EC8;
extern s16 D_800B7118;
extern s16 D_800B6CA0;
extern u16 D_800B71A8;
extern s16 D_800B7048[];
extern struct Task *D_801F7540[];
extern s16 D_800B6CF0;
extern SVECTOR *D_800B73B8;
extern volatile u8 D_801F9A56;
extern struct Task *volatile D_801F7548;
extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);
void func_80046224(void);
void func_80042AD8(void);
void func_8004D31C(void);
void func_8004265C(void);

void func_80046498(void) {
    Unk80046498 *p;

    D_800B71C0 = 0x100;
    D_800B61FC = D_8009348C;
    D_800B73D8 = 0;
    D_800B6E98 = 0;
    D_800B6B88 = 0;
    D_800B70F0 = 0;
    D_800B6DF8 = 0;
    D_800B63D0 = 0;
    D_800B7368 = 0;
    D_800B6EC8 = 0;
    D_800B7118 = 0;
    D_800B6CA0 = 0x40;
    D_800B71A8 = 0;
    p = (Unk80046498 *)D_800B6DE0->vals;
    D_800B7048[0] = 0;
    D_800B7048[1] = 1;
    p->unk0 = 0;
    p->unk4 = 0;
    p->unk2 = 0x1000;
    p->unk12 = 0;
    p->unk10 = 0;
    p->unk14 = 0;
    p->unk18 = 0;
    p->unk1A = 0;
    p->unk1C = 0;
    p->unk26 = 0;
    D_801F7540[4] = func_80072F2C(func_80046224, 0x20);
    D_800B6CF0 = 0;
    D_800B73B8 = (SVECTOR *)D_800B71B8;
    if (D_800B6F00->unk0 != 0) {
        D_801F9A56 = 0xFF;
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80042AD8;
        }
    } else {
        func_8007307C(func_8001EC38, 3, 4);
        D_801F7548 = (struct Task *)func_8007307C(func_8004D31C, 3, 0x3B4);
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8004265C;
        }
    }
}

extern s32 D_800B7258[];
extern s16 D_800B6B70;
extern volatile s32 D_800B725C;

s16 func_80046658(void) {
    if (*(volatile s32 *)D_800B7258 != 0) {
        return -1;
    }
    if (D_800B6B70 == 2 || D_800B6B70 == 4) {
        return D_800B725C;
    }
    return 0;
}

typedef struct {
    s16 vx;
    s16 vy;
} DVECTOR;

void func_800466B4(DVECTOR *p) {
    s16 dx = 0xA0 - p->vx;
    s16 dy = 0x78 - p->vy;

    SquareRoot0(dx * dx + dy * dy);
    if (p->vy < -0x100) {
        p->vy = -0x100;
    }
    if (p->vx < -0x80) {
        p->vx = -0x80;
    }
    if (p->vx > 0x280) {
        p->vx = 0x280;
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} Unk80046764_G4;

extern SVECTOR D_80096F48[];
extern VECTOR D_80093A3C;
extern SVECTOR D_800B72E8;
extern SVECTOR D_800B6E90;
extern s16 D_800B63B4;
extern s16 D_800B63B6;
extern s16 D_800B63B8;
extern void SetPolyG4();

void func_80046764(void) {
    SVECTOR v[4];
    Unk80046764_G4 *p = D_800B7140;
    s16 i;

    if ((u8 *)p - D_800B70A8 > 0xD7DB) {
        return;
    }
    D_800B72E8.vy = D_800B6E90.vy;
    D_800B72E8.vx = 0;
    D_800B72E8.vz = 0;
    PushMatrix();
    func_80027444(&D_800B72E8, &D_801F9644);
    i = 3;
    do {
        ApplyMatrix(&D_801F9644, &D_80096F48[i], &D_801C9980);
        v[i].vx = D_801C9980.vx;
        v[i].vy = D_801C9980.vy;
        v[i].vz = D_801C9980.vz;
    } while (i--);
    func_80085EA0(&D_801F9644, &D_80093A3C);
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_801F9644);
    RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x3, (s32 *)&p->x2, &D_800B6A90, &D_800B7198);
    PopMatrix();
    func_800466B4((DVECTOR *)&p->x0);
    func_800466B4((DVECTOR *)&p->x1);
    func_800466B4((DVECTOR *)&p->x2);
    func_800466B4((DVECTOR *)&p->x3);
    p->r3 = D_800B63B4;
    p->g3 = D_800B63B6;
    p->b3 = D_800B63B8;
    p->r2 = D_800B63B4;
    p->g2 = D_800B63B6;
    p->b2 = D_800B63B8;
    p->r1 = 0x50;
    p->g1 = 0x20;
    p->b1 = 0x32;
    p->r0 = 0x50;
    p->g0 = 0x20;
    p->b0 = 0x32;
    SetPolyG4(p);
    AddPrim(D_800B7018 + 0x3FE, p++);
    D_800B7140 = p;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800469A8);

typedef struct {
    u32 tag;
    u32 code[2];
} DR_MODE;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Unk80046C30_Sprt;

extern void SetSprt();
extern void SetDrawMode();

void func_80046C30(pos, id, z, shade)
SVECTOR *pos;
s16 id;
s16 z;
s16 shade;
{
    Unk80046C30_Sprt *p = D_800B7140;
    DR_MODE *m;
    s16 c = shade;

    if ((u8 *)p - D_800B70A8 > 0xD807) {
        return;
    }
    p->x0 = pos->vx - 16;
    p->y0 = pos->vy - 16;
    p->h = p->w = 32;
    p->u0 = D_8015EB78[id].u0;
    p->v0 = D_8015EB78[id].v0;
    SetSprt(p);
    if (shade < 0) {
        p->clut = D_8015EB78[id].clut2;
        SetSemiTrans(p, 1);
        SetShadeTex(p, 0);
        p->r0 = -c;
        p->g0 = -c;
        p->b0 = -c;
    } else if (shade == 0xFF) {
        p->clut = D_8015EB78[id].clut2;
        SetShadeTex(p, 1);
    } else {
        p->clut = D_8015EB78[id].clut;
        SetShadeTex(p, 0);
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
    }
    AddPrim(D_800B7018 + z, p++);
    m = (DR_MODE *)p;
    if (c < 0) {
        SetDrawMode(m, 1, 1, D_8015EB78[id].tpage2, 0);
    } else {
        SetDrawMode(m, 1, 1, D_8015EB78[id].tpage0, 0);
    }
    AddPrim(D_800B7018 + z, m++);
    D_800B7140 = m;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80046E68);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80046FE0);

typedef struct {
    u8 pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[0x288 - 0x22];
    u8 unk288;
} Unk800471B4_Obj;

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    s32 unk20;
    u8 pad24[0x10];
    s16 unk34;
    s16 unk36;
    u16 unk38;
    struct Task *tasks[8];
    s32 ids[8];
    u8 pad7C[0x100];
    s32 unk17C[8];
    u8 pad19C[0x390 - 0x19C];
    s16 unk390;
    s16 unk392;
} Unk800471B4;

extern s16 D_800B6574;
extern s16 D_800B6B70;
extern s16 D_800B6C80;
extern s16 D_800B639E;
extern void *D_800B7268;
extern s32 D_800B6E50;

void func_800471B4(void) {
    Unk8002A35C b;
    Unk8002A35C a;
    Unk800471B4 *p;
    Unk800471B4_Obj *obj;
    struct Task *t;
    s16 id;
    s16 best;
    s16 found;
    s16 i;
    s16 d;
    s16 flag;
    s16 step;

    id = 0;
    best = 0x7FFF;
    found = 0;
    if ((u32)D_801F7548 >= 8) {
        p = (Unk800471B4 *)D_801F7548->vals;
        if (D_800B6B70 == 4) {
            a.x = p->unk390;
            a.z = p->unk392;
        } else {
            a.x = p->unk1C >> 8;
            a.z = p->unk20 >> 8;
        }
        if (D_800B6C80 != 0) {
            p->unk34 = func_80025570(p->unk34, 0x100, D_800B6574 * D_800B639E);
            return;
        }
        i = p->unk38;
        while (i--) {
            t = p->tasks[i];
            if (t->id == p->ids[i]) {
                D_800B7268 = t->vals;
                D_800B6E50 = p->unk17C[i];
                obj = (Unk800471B4_Obj *)p->tasks[i]->vals;
                if (obj->unk288 == 2 && found == 0) {
                    found = -1;
                    best = 0x7FFF;
                }
                if (found == 0 || obj->unk288 == 2) {
                    b.x = obj->unk1C;
                    b.z = obj->unk1E;
                    d = func_80077398(&a, &b);
                    if (d < best) {
                        best = d;
                        id = obj->unk20;
                    }
                }
            }
        }
        b.x = p->unk1C >> 8;
        b.z = p->unk20 >> 8;
        if (best < 0x40) {
            flag = -1;
            step = (0x40 - best) / 8;
        } else if (best < 0x80) {
            flag = 0;
            step = (best - 0x40) / 4;
        } else {
            flag = 0;
            step = 0x10;
        }
        D_800B6574 = func_80025570(D_800B6574, step, 4);
        if (flag) {
            if (id > 5000) {
                id = 5000;
            }
            id = (id << 10) / 5000;
            if (id < 0x100) {
                id = 0x100;
            }
            p->unk34 = func_80025570(p->unk34, id, D_800B6574 * D_800B639E);
        } else {
            p->unk34 = func_80025570(p->unk34, 0x100, D_800B6574 * D_800B639E);
        }
    }
}

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    s32 unk20;
} Unk800474F0_T;
extern struct Task *D_801F7540[];
extern void *D_801F9AA4[];
extern u8 D_800B6588[];
extern u8 D_800B658C[];
extern u8 D_800B6394[];
void func_8005D82C();

void func_800474F0(SVECTOR *pos, s16 a, s16 b, s16 c, s32 d) {
    SVECTOR v;
    DVECTOR sxy;
    Unk800474F0_T *cam;
    s16 n = 2;
    s32 i;
    s32 z;
    s32 s;
    s16 k = d;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    cam = (Unk800474F0_T *)D_801F7540[2]->vals;
    if (k < 0) {
        k = 0;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    i = a;
    if (i >= 0x1000) {
        i = 0x1000;
        n = 1;
    }
    while (n--) {
        if (i > 0x1000) {
            return;
        }
        if (i > 0) {
            v.vx = func_80072734(D_800B6E00.vx, pos->vx, i);
            v.vy = func_80072734(D_800B6E00.vy, pos->vy, i);
            v.vz = func_80072734(D_800B6E00.vz, pos->vz, i);
            RotTrans(&v, &D_801F6C7C, &D_800B7198);
            if ((u32)(D_801F6C7C.vz - 0x100) > 0x3F00) {
                return;
            }
            z = RotTransPers(&v, (s32 *)&sxy, &D_800B6A90, &D_800B7198);
            D_800B6F30 = z - 0x48;
            if (D_800B7198 & ~0x1FFF) {
                return;
            }
            if (D_800B6F30 > 0x20) {
                if (c != 0) {
                    D_800B6F30 = z - 0x88;
                    if (D_800B6F30 < 0x20) {
                        D_800B6F30 = 0x20;
                    }
                }
                D_800B72E8.vx = 0;
                D_800B72E8.vy = 0;
                if (n & 1) {
                    D_800B72E8.vz = (u16)D_800B6CC8 * 16;
                } else {
                    D_800B72E8.vz = -(u16)D_800B6CC8 * 16;
                }
                s = D_800B71C0 * b / D_800B6F30;
                if (s < 0x200) {
                    s = 0x200;
                }
                if (s > 0x800) {
                    s = 0x800;
                }
                SquareRoot0(((cam->unk1C >> 8) - sxy.vx) * ((cam->unk1C >> 8) - sxy.vx) + ((cam->unk20 >> 8) - sxy.vy) * ((cam->unk20 >> 8) - sxy.vy));
                if (c != 0) {
                    D_800B72E8.vz = D_800B6CC8 * 16;
                    func_8005D82C(D_801F9AA4[0], sxy.vx, sxy.vy, &D_800B72E8, s, D_800B6588, D_800B658C, D_800B6F30);
                    s = s * 3600 >> 12;
                    D_800B72E8.vz = -D_800B6CC8 * 16;
                    func_8005D82C(D_801F9AA4[0], sxy.vx, sxy.vy, &D_800B72E8, s, D_800B658C, D_800B6588, D_800B6F30);
                } else {
                    D_800B72E8.vz = func_80072734(0x400, 0, k);
                    func_8005D82C(D_801F9AA4[0], sxy.vx, sxy.vy, &D_800B72E8, s, D_800B6394, D_800B63E8, D_800B6F30);
                    D_800B72E8.vz = func_80072734(0x400, 0x800, k);
                    func_8005D82C(D_801F9AA4[1], sxy.vx, sxy.vy, &D_800B72E8, s, D_800B63E8, D_800B6394, D_800B6F30);
                }
            }
        }
        i += 0x200;
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6588);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B658C);

typedef struct {
    u8 pad0[0x36];
    u16 count;
    u8 pad38[0x144];
    struct Task *tasks[24];
    s32 ids[24];
} Unk80047968;

typedef struct {
    u8 pad0[0x10];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 pad13[9];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
} Unk80047968_Obj;

void func_80046FE0(s16 *box, s32 a, s32 b, s32 c);

void func_80047968(s16 *box, s16 mode) {
    Unk80047968 *d;
    Unk80047968_Obj *o;
    struct Task *t;
    s16 i;

    if ((u32)D_801F7548 < 8) {
        return;
    }
    d = (Unk80047968 *)D_801F7548->vals;
    i = d->count;
    while (i--) {
        t = d->tasks[i];
        if (t->id != d->ids[i]) {
            continue;
        }
        D_800B6E50 = (s32)t;
        D_800B7268 = d->tasks[i]->vals;
        if ((u32)D_800B7268 > 0x80200000 || (s32)D_800B7268 >= 0) {
            continue;
        }
        o = (Unk80047968_Obj *)d->tasks[i]->vals;
        if (o->unk20 < box[4] || box[5] < o->unk20 || o->unk1C < box[0] || box[2] < o->unk1C || o->unk1E < box[1] || box[3] < o->unk1E) {
            continue;
        }
        if (D_801F9A56 != 0) {
            func_80046FE0(box, 0, 0xFF, 0);
        }
        o->unk11 = 1;
        o->unk10 = 2;
        if (mode == 3) {
            o->unk12 = 1;
        } else if (mode == 2) {
            o->unk12 = 0xFF;
        } else {
            o->unk12 = 0;
        }
    }
}

typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} Unk80047B48_Box;

typedef struct {
    u8 pad0[0x10];
    VECTOR unk10;
    s16 unk20;
    u8 pad22[0x14];
    u16 unk36;
    u8 pad38[0x54];
    Unk80047B48_Box unk8C[24];
    s16 unk14C[24];
    struct Task *unk17C[24];
    s32 unk1DC[24];
    struct Unk80047B48_Q *unk23C;
    s32 unk240;
    s32 unk244;
    struct Unk80047B48_Q *unk248;
    u8 pad24C[0x13E];
    s16 unk38A;
    u8 pad38C[0x18];
    struct Task *unk3A4;
    struct Task *unk3A8;
} Unk80047B48_T;

typedef struct Unk80047B48_Q {
    u8 pad0[0x10];
    u8 unk10;
} Unk80047B48_Q;

extern struct Task *D_801F7540[];
s32 func_8004F238(SVECTOR *a, VECTOR *b);

void func_80047B48(s16 *pt) {
    SVECTOR unused;
    Unk80047B48_T *p;
    Unk80047B48_Q *q;
    s16 i;
    s16 d;
    s16 best = 0x4000;
    s16 second = 0x7D00;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    p = (Unk80047B48_T *)D_801F7540[2]->vals;
    i = p->unk36;
    p->unk23C = NULL;
    p->unk3A4 = NULL;
    p->unk248 = NULL;
    p->unk3A8 = NULL;
    p->unk38A = 0;
    while (i--) {
        if (p->unk17C[i]->id == p->unk1DC[i]) {
            D_800B6E50 = (s32)p->unk17C[i];
            D_800B7268 = p->unk17C[i]->vals;
            if ((u32)D_800B7268 > 0x80200000 || (s32)D_800B7268 >= 0) {
                return;
            }
            q = (Unk80047B48_Q *)p->unk17C[i]->vals;
            q->unk10 = 0;
            if (pt[0] >= p->unk8C[i].x0 && pt[0] <= p->unk8C[i].x1 && pt[1] >= p->unk8C[i].y0 && pt[1] <= p->unk8C[i].y1) {
                p->unk38A = -1;
                q->unk10 = 1;
                d = p->unk14C[i];
                if (d < best) {
                    p->unk248 = p->unk23C;
                    second = best;
                    best = p->unk14C[i];
                    p->unk23C = q;
                    p->unk3A4 = p->unk17C[i];
                } else if (d < second) {
                    p->unk248 = q;
                    second = d;
                    p->unk3A8 = p->unk17C[i];
                }
            }
        }
    }
    p->unk240 = func_8004F238(&D_800B6E00, &p->unk10);
    if (p->unk240 != 0) {
        p->unk244 = p->unk240;
        func_8003E6F4((Unk8004D4A0 *)p->unk240, &D_800B7408);
        if ((s16)(func_80025634(&D_800B6E00, &D_800B7408) + 0x100) < best) {
            p->unk23C = NULL;
            p->unk3A4 = NULL;
        }
    }
    if (D_801F9A56 != 0) {
        i = p->unk36;
        while (i--) {
            q = (Unk80047B48_Q *)p->unk17C[i]->vals;
            if (p->unk17C[i]->id == p->unk1DC[i]) {
                if (q == p->unk23C) {
                    func_80046FE0(&p->unk8C[i].x0, 0xFF, 0, 0);
                } else if (q->unk10 == 0) {
                    func_80046FE0(&p->unk8C[i].x0, 0, 0, 0);
                } else if (q->unk10 == 1) {
                    func_80046FE0(&p->unk8C[i].x0, 0, 0, 200);
                }
            }
        }
    }
}

void func_8006576C(Unk8002A35C *pos);
void func_80055298(s32 *obj, s32 x0, s32 x1, s32 z0, s32 z1);

void func_80047E50(s32 *obj) {
    s16 i;
    s16 j;

    func_8006576C(obj[0]);
    for (i = 0; i < 0x1000; i += 0x800) {
        for (j = 0; j < 0x1000; j += 0x400) {
            func_80055298(obj, i, i + 0x800, j, j + 0x400);
        }
    }
}

extern SVECTOR D_800B73F8;
void func_80024914(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *out);
void func_80056E74(SVECTOR *a, SVECTOR *b, s16 c);

void func_80047EF8(SVECTOR **v, void *obj) {
    func_80024914(v[0], v[1], v[2], &D_800B73F8);
    func_80056E74(obj, &D_800B73F8, -1);
}

extern SVECTOR D_800B72E8;

void func_80047F4C(void *arg0) {
    func_8003E6F4(arg0, &D_800B72E8);
    func_80033D4C(&D_800B72E8);
}

typedef struct {
    SVECTOR *v[3];
    s32 pad;
    u16 unk10;
} Unk80047F84;

void func_80056E74(SVECTOR *a, SVECTOR *b, s16 c);
void func_8006684C();
void func_80065E44(s16 id, void *pos);
void func_80055ED4();
void func_800565F0();
void func_800577F8();

void func_80047F84(Unk80047F84 *a, void *obj) {
    func_80024914(a->v[0], a->v[1], a->v[2], &D_800B73F8);
    if ((s16)func_800754C8(2)) {
        func_80056E74((SVECTOR *)obj, &D_800B73F8, 0);
        func_8006684C((s16)func_800754C8(2) + 0x3A, obj);
    }
    if ((s16)func_800754C8(2)) {
        func_80065E44(0x39, obj);
        func_80055ED4(obj, &D_800B73F8, a->unk10);
    }
    if ((s16)func_800754C8(2)) {
        func_800565F0(obj);
    }
    func_800577F8(obj, a);
}

typedef struct {
    u8 pad0[0x12];
    u16 type;
} Unk80048064;

extern void func_8005E6F4(Unk80048064 *p);

func_80048064(p, obj)
Unk80048064 *p;
void *obj;
{
    switch ((s16)(p->type & 0x7F)) {
    case 12:
        break;
    case 24:
    case 25:
        func_80047F4C(p);
        break;
    case 26:
        func_80047EF8(p, obj);
        break;
    case 27:
    case 43:
        func_80047E50(p);
        break;
    case 31:
        func_80047EF8(p, obj);
        p->type = (p->type & 0xFF80) + (func_800754C8(2) + 0x20);
        break;
    case 34:
        func_80047EF8(p, obj);
        p->type = (p->type & 0xFF80) + 0x23;
        break;
    case 36:
        func_80047F4C(p);
        p->type = (p->type & 0xFF80) + 0x25;
        break;
    case 38:
        func_8005E6F4(p);
        break;
    }
}



typedef struct {
    u8 pad0[0x10];
    u16 tile;
    u16 code;
} Unk8004816C_Cell;

typedef struct {
    u8 pad0[2];
    u16 cur;
    u8 pad4[2];
    u16 base;
} Unk8004816C_Anim;

extern u16 D_800BD63C;
extern u16 D_800BD640;
extern Unk8004816C_Cell *D_800BD648;
extern Unk8004816C_Anim *D_800BD650;

void func_8004816C(void) {
    Unk8004816C_Cell *c;
    Unk8004816C_Anim *a;
    s16 n;
    u32 t;
    u32 k;

    n = D_800BD63C;
    c = D_800BD648;
    while (n--) {
        t = c->tile / 60U;
        k = t >> 6;
        if (k >= 4 && k < 8) {
            c->tile = (t & ~0x20) * 60;
        } else if (k >= 8 && k < 10) {
            c->tile = (t & ~0x30) * 60;
        }
        if ((c->code & 0x7F) == 0x20) {
            c->code = (c->code & 0xFF80) + 0x1F;
        }
        if ((c->code & 0x7F) == 0x21) {
            c->code = (c->code & 0xFF80) + 0x1F;
        }
        if ((c->code & 0x7F) == 0x23) {
            c->code = (c->code & 0xFF80) + 0x22;
        }
        if ((c->code & 0x7F) == 0x25) {
            c->code = (c->code & 0xFF80) + 0x24;
        }
        c++;
    }
    n = D_800BD640;
    a = D_800BD650;
    while (n--) {
        a->cur = a->base;
        a++;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800482BC);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", jtbl_80088488);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800884A0);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800884AC);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800884B8);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800884C8);

typedef struct {
    u8 pad0[0x10];
    SVECTOR unk10;
} Unk80048414_Src;

extern SVECTOR D_800B7408;
extern s16 D_800B7280;
s16 func_800482BC(u16 a, Unk80047F84 *obj);

void func_80048414(Unk80047F84 *o) {
    SVECTOR v;
    Unk80048414_Src *s;
    s32 k;
    s32 t;

    if (D_801F7548 == NULL) {
        return;
    }
    s = (Unk80048414_Src *)D_801F7548->vals;
    func_8003E6F4((Unk8004D4A0 *)o, &D_800B7408);
    k = func_80025634(&D_800B6E00, &D_800B7408);
    v.vx = s->unk10.vx;
    v.vy = s->unk10.vy;
    v.vz = s->unk10.vz;
    func_80025860(&v);
    v.vx = D_800B6E00.vx + ((v.vx * k) >> 12);
    v.vy = D_800B6E00.vy + ((v.vy * k) >> 12);
    v.vz = D_800B6E00.vz + ((v.vz * k) >> 12);
    t = func_800482BC(o->unk10 / 60U, o) * 60;
    if (D_800B7280 != 0) {
        func_80048064(o, &v);
    }
    func_80047F84(o, &v);
    o->unk10 = t;
}

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x226];
    SVECTOR *unk23C;
    s32 unk240;
    u8 pad244[0x160];
    struct Task *unk3A4;
} Unk80048584_T;

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
    u8 pad26[4];
    s16 unk2A;
} Unk80048584;

extern struct Task *D_801F7540[];
extern s16 D_800B6E92;
void func_800621F0(Unk8002A35C *pos);
void func_80060AEC(SVECTOR *pos, SVECTOR *vel, struct Task *owner, s32 arg3, s16 arg4, s16 arg5, struct Task *arg6);
void func_800618D0(SVECTOR *pos, SVECTOR *rot, struct Task *owner, s32 a3, s16 a4);

void func_80048584(Unk80048584 *o) {
    SVECTOR a;
    SVECTOR b;
    SVECTOR rot;
    SVECTOR off = { -200, -100, 200 };
    SVECTOR vel;
    SVECTOR v = { 0, 0, 80 };
    Unk80048584_T *t;
    s32 d;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    t = (Unk80048584_T *)D_801F7540[2]->vals;
    D_800B72E8.vx = 0;
    D_800B72E8.vz = 0;
    D_800B72E8.vy = -D_800B6E92;
    switch (o->unk24) {
    case 4:
        break;
    case 2:
        off.vx = 200;
        break;
    }
    if (o->unk24 != 4) {
        o->unk2A = 1;
    }
    off.vx = -160;
    func_80024F70(&D_800B72E8, &off, &D_800B6E00, &a);
    if (t->unk23C != NULL) {
        d = func_80025634(&a, t->unk23C);
    } else if (t->unk240 != 0) {
        func_8003E6F4((Unk8004D4A0 *)t->unk240, &D_800B72E8);
        d = func_80025634(&a, &D_800B72E8);
    } else {
        d = 0x2000;
    }
    D_800B72E8.vx = t->unk10;
    D_800B72E8.vy = t->unk12;
    D_800B72E8.vz = t->unk14;
    func_80025860(&D_800B72E8);
    b.vx = D_800B6E00.vx + ((D_800B72E8.vx * d) >> 12);
    b.vy = D_800B6E00.vy + ((D_800B72E8.vy * d) >> 12);
    b.vz = D_800B6E00.vz + ((D_800B72E8.vz * d) >> 12);
    func_80024B8C((Unk8002A35C *)&b, (Unk8002A35C *)&a, (Unk8002A35C *)&rot);
    if (o->unk24 == 4) {
        if (o->unk2A == 3) {
            func_800618D0(&a, &rot, t->unk3A4, t->unk240, d);
        } else {
            func_800621F0((Unk8002A35C *)&b);
        }
        return;
    }
    switch (o->unk2A) {
    case 1:
        func_80025004(&rot, &v, (SVECTOR *)&D_800B67D0, &vel);
        func_80060AEC(&a, &vel, t->unk3A4, t->unk240, d, -1, 0);
        break;
    case 3:
        func_800618D0(&a, &rot, t->unk3A4, t->unk240, d);
        break;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0x2E];
    SVECTOR unk34;
    s16 unk3C;
    u8 pad3E[0x1A6];
    s16 dx;
    s16 dy;
    s16 dz;
} Unk8004EB78;

typedef struct {
    s16 x, y, z;
    u8 pad6[0xA];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 pad13[0x2B];
    u8 unk3E;
    u8 unk3F;
} Unk80048880_Obj;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x226];
    Unk80048880_Obj *unk23C;
    Unk80047F84 *unk240;
    u8 pad244[4];
    Unk80048880_Obj *unk248;
} Unk80048880_T;

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
    u8 pad26[2];
    u8 unk28;
    u8 pad29;
    s16 unk2A;
} Unk80048880;

extern struct Task *D_801F7540[];
s32 func_8004EB78(Unk8004EB78 *o);
void func_80048584();
void func_80057AB0();

void func_80048880(Unk80048880 *o) {
    SVECTOR unused[5];
    SVECTOR v = { -200, -100, 0 };
    VECTOR unused2;
    Unk80048880_T *t;
    s32 len;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    t = (Unk80048880_T *)D_801F7540[2]->vals;
    if (o->unk2A != 0 || o->unk24 == 4) {
        func_80048584(o);
        return;
    }
    if (t->unk23C != NULL) {
        if (t->unk23C->unk3E != 0) {
            if ((s16)func_8004EB78((Unk8004EB78 *)t->unk23C)) {
                func_8006684C((s16)func_800754C8(2) + 0x3A, t->unk23C);
                t->unk23C->unk10 = 2;
                t->unk23C->unk11 = o->unk28;
                t->unk23C->unk12 = 0;
            } else if (t->unk248 != NULL) {
                t->unk248->unk10 = 2;
                t->unk248->unk11 = o->unk28;
                t->unk248->unk12 = 0;
            }
        } else {
            t->unk23C->unk10 = 2;
            t->unk23C->unk11 = o->unk28;
            t->unk23C->unk12 = 0;
        }
        if (t->unk240 != NULL && t->unk23C->unk3F != 0) {
            func_8003E6F4((Unk8004D4A0 *)t->unk240, &D_800B7408);
            len = func_80025634(&D_800B6E00, &D_800B7408);
            D_800B72E8.vx = t->unk10;
            D_800B72E8.vy = t->unk12;
            D_800B72E8.vz = t->unk14;
            func_80025860(&D_800B72E8);
            D_800B72E8.vx = D_800B6E00.vx + ((D_800B72E8.vx * len) >> 12);
            D_800B72E8.vy = D_800B6E00.vy + ((D_800B72E8.vy * len) >> 12);
            D_800B72E8.vz = D_800B6E00.vz + ((D_800B72E8.vz * len) >> 12);
            func_80024914(t->unk240->v[0], t->unk240->v[1], t->unk240->v[2], &D_800B73F8);
            func_80057AB0(&D_800B72E8, t->unk240);
        }
    } else if (t->unk240 != NULL) {
        func_80048414(t->unk240);
    }
}

extern s16 D_800B71C0;
extern s16 D_800B70E8;
extern s16 D_800B71C8;
extern volatile u8 D_801F9A56;
void func_80048D40();

void func_80048B34(p, w, h, depth, id)
void *p;
s16 w;
s16 h;
s16 depth;
s16 id; {
    VECTOR v;
    s16 box[6];
    s16 k;
    s16 hw;
    s16 hh;
    s16 hd;
    s32 x, y, dx, dy;

    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    RotTrans((SVECTOR *)p, &v, &D_800B6A90);
    if (v.vz <= 0x20) {
        return;
    }
    k = (D_800B71C0 << 16) / v.vz;
    hw = -w / 2;
    hh = -h / 2;
    x = ((hw + v.vx) * k) >> 16;
    y = ((hh + v.vy) * k) >> 16;
    dx = (w * k) >> 16;
    dy = (h * k) >> 16;
    box[4] = v.vz - depth / 2;
    box[5] = v.vz + depth / 2;
    box[0] = D_800B70E8 / 2 + x;
    box[2] = box[0] + dx;
    box[1] = D_800B71C8 / 2 + y;
    box[3] = box[1] + dy;
    func_80048D40(box, id);
    if (D_801F9A56) {
        func_80046FE0(box, 0xFF, 0xFF, 0xFF);
    }
}

extern struct Task *volatile D_801F7548;
typedef struct {
    s16 unk0, unk2, unk4, unk6, unk8, unkA;
} Unk80048D40_Ent;

typedef struct {
    u8 pad0[0x2CA];
    s16 count;
    Unk80048D40_Ent ent[12];
    u8 unk35C[12];
} Unk80048D40;

void func_80048D40(Unk80048D40_Ent *src, s32 id) {
    Unk80048D40 *p;
    s16 n;

    if ((u32)D_801F7548 >= 8) {
        p = (Unk80048D40 *)D_801F7548->vals;
        n = p->count;
        if (n != 12) {
            p->ent[n].unk0 = src->unk0;
            p->ent[n].unk2 = src->unk2;
            p->ent[n].unk4 = src->unk4;
            p->ent[n].unk6 = src->unk6;
            p->ent[n].unkA = src->unkA;
            p->ent[n].unk8 = src->unk8;
            p->unk35C[n] = id;
            p->count++;
        }
    }
}

extern struct Task *volatile D_801F7548;
typedef struct {
    u8 pad0[0x38];
    s16 unk38;
    s16 pad3A;
    struct Task *unk3C[8];
    s32 unk5C[8];
} Unk80048DEC;

void func_80048DEC(void) {
    Unk80048DEC *p;
    s16 n;

    if ((u32)D_801F7548 >= 8) {
        p = (Unk80048DEC *)D_801F7548->vals;
        n = p->unk38;
        if (n != 8) {
            p->unk3C[n] = D_800B6DE0;
            p->unk5C[p->unk38++] = D_800B6DE0->id;
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80048E64);

void func_800492A8(s16 *pos, s16 idx, s16 size) {
    POLY_FT4 *p;
    u16 *tex;

    if ((u8 *)D_800B7140 - D_800B70A8 <= 0xD7D7) {
        p = (POLY_FT4 *)D_800B6B90;
        p->x0 = pos[0] - size;
        p->x1 = size + pos[0];
        p->x2 = pos[0] - size;
        p->x3 = size + pos[0];
        p->y0 = pos[1] - size;
        p->y1 = pos[1] - size;
        p->y2 = size + pos[1];
        p->y3 = size + pos[1];
        tex = (u16 *)((u8 *)D_8015EB78 + idx * 60);
        *(u32 *)&p->u0 = *(u32 *)tex;
        *(u32 *)&p->u1 = *(u32 *)(tex + 18);
        *(u16 *)&p->u2 = tex[4];
        *(u16 *)&p->u3 = tex[6];
        D_800B6B90 = (Unk8002B728_Prim *)(p + 1);
        AddPrim(D_800B7018 + 20, p);
    }
}

extern void SetPolyFT4(void *p);
extern void SetShadeTex(void *p, s32 tge);
extern void SetSemiTrans(void *p, s32 abe);

void func_800493CC(s16 *pos, s16 idx, s16 size) {
    POLY_FT4 *p = D_800B7140;
    POLY_FT4 *prim = p;
    u16 *tex;

    if ((u8 *)p - D_800B70A8 <= 0xD7D7) {
        p->x0 = pos[0] - size;
        p->x1 = size + pos[0];
        p->x2 = pos[0] - size;
        p->x3 = size + pos[0];
        p->y0 = pos[1] - size;
        p->y1 = pos[1] - size;
        p->y2 = size + pos[1];
        p->y3 = size + pos[1];
        tex = (u16 *)((u8 *)D_8015EB78 + idx * 60);
        *(u32 *)&p->u0 = *(u32 *)tex;
        *(u32 *)&p->u1 = *(u32 *)(tex + 18);
        *(u16 *)&p->u2 = tex[4];
        *(u16 *)&p->u3 = tex[6];
        SetPolyFT4(p);
        SetShadeTex(p, 1);
        SetSemiTrans(p, 1);
        p++;
        AddPrim(D_800B7018 + 20, prim);
        D_800B7140 = p;
    }
}

extern u8 *D_800B6B28;
extern s16 D_800982E4[];

void func_80049518(s16 *pos, s16 idx, s16 z, s16 size, s16 ang) {
    POLY_FT4 *p;
    u16 *tex;
    s32 c = (D_800982E4[(ang + 0x9CA) & 0xFFF] * size) >> 12;
    s32 s = (D_800982E4[(ang + 0xDCA) & 0xFFF] * size) >> 12;

    p = (POLY_FT4 *)D_800B6B90;
    if ((u8 *)p - D_800B6B28 > 0x162D7) {
        return;
    }
    p->x1 = pos[0] - c;
    p->y1 = s + pos[1];
    p->x2 = c + pos[0];
    p->y2 = pos[1] - s;
    p->x3 = pos[0] - s;
    p->y3 = pos[1] - c;
    p->x0 = s + pos[0];
    p->y0 = c + pos[1];
    tex = (u16 *)((u8 *)D_8015EB78 + idx * 60);
    *(u32 *)&p->u0 = *(u32 *)tex;
    *(u32 *)&p->u1 = *(u32 *)(tex + 18);
    *(u16 *)&p->u2 = tex[4];
    *(u16 *)&p->u3 = tex[6];
    D_800B6B90 = (Unk8002B728_Prim *)(p + 1);
    AddPrim(D_800B7018 + z, p);
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} Unk800496B0_Poly;

void func_800496B0(s16 *pos, s16 tex, s16 z, s16 size, s16 ang) {
    s32 c = (D_800982E4[(ang + 0x9CA) & 0xFFF] * size) >> 12;
    s32 s = (D_800982E4[(ang + 0xDCA) & 0xFFF] * size) >> 12;
    Unk800496B0_Poly *p = D_800B7140;
    Unk800496B0_Poly *prim = p;
    u16 *t;

    if ((u8 *)p - D_800B70A8 > 0xD7D7) {
        return;
    }
    p->x1 = pos[0] - c;
    p->y1 = s + pos[1];
    p->x2 = c + pos[0];
    p->y2 = pos[1] - s;
    p->x3 = pos[0] - s;
    p->y3 = pos[1] - c;
    p->x0 = s + pos[0];
    p->y0 = c + pos[1];
    t = (u16 *)&D_8015EB78[tex];
    *(u32 *)&p->u0 = *(u32 *)t;
    *(u32 *)&p->u1 = *(u32 *)(t + 18);
    *(u16 *)&p->u2 = t[4];
    *(u16 *)&p->u3 = t[6];
    SetPolyFT4(p);
    SetShadeTex(p, 1);
    SetSemiTrans(p, 0);
    p->r0 = 0x20;
    p->g0 = 0x20;
    p->b0 = 0x20;
    p++;
    AddPrim(D_800B7018 + z, prim);
    D_800B7140 = p;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80049888);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    struct Task *task;
    s32 id;
    s16 unk20;
    s16 unk22;
    s16 unk24;
} Unk8015EB3C;

typedef struct {
    s16 unk0;
    u8 pad2[0x28];
} Unk80097032;

extern Unk8015EB3C D_8015EB3C;
extern Unk80097032 D_80097032[];
void func_80065C10(s16 arg);
void func_800655BC(void);

void func_80049BBC(s16 id) {
    if (id == 2) {
        D_8015EB3C.unk0 = 0xDAC;
        D_8015EB3C.unk6 = func_800754C8(50) + 0x3A2;
    } else {
        D_8015EB3C.unk0 = 0x200;
        D_8015EB3C.unk6 = func_800754C8(50) + 0x406;
    }
    if (id == 4) {
        func_80065C10(0x3E);
        D_800B6C60[0] = 0x29;
        D_800B6C60[1] = 0x1A;
        func_80072F2C(func_800655BC, 0);
    } else {
        func_80065C10(D_80097032[id].unk0);
    }
}

typedef struct {
    u8 pad0[0x2C];
    s16 unk2C;
} Unk80049C9C;

extern Unk8015EB3C D_8015EB3C;
extern Unk80097032 D_80097032[];
s32 func_800754C8(s32);
void func_80066B70(Unk8015EB3C *arg0, s32 arg1);
void func_80065C10(s16 arg);

void func_80049C9C(Unk80049C9C *p) {
    if (p->unk2C == 2) {
        D_8015EB3C.unk0 = 0xDAC;
        D_8015EB3C.unk6 = func_800754C8(50) + 0x3A2;
        D_8015EB3C.unk4 = 0xFFF;
        D_8015EB3C.unk2 = 0;
        D_8015EB3C.unk8 = D_80097032[2].unk0 + 1;
        func_80066B70(&D_8015EB3C, 0);
    } else {
        func_80065C10(D_80097032[p->unk2C].unk0 + 2);
    }
}

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
} Unk80049D50;

void func_80049D50(Unk80049D50 *p) {
    if (p->unk24 == 2) {
        D_8015EB3C.unk0 = 0xDAC;
        D_8015EB3C.unk6 = func_800754C8(50) + 0x3A2;
        D_8015EB3C.unk4 = 0xFFF;
        D_8015EB3C.unk2 = 0;
        D_8015EB3C.unk8 = D_80097032[2].unk0 + 1;
        func_80066B70(&D_8015EB3C, 0);
    } else {
        func_80065C10(D_80097032[p->unk24].unk0 + 1);
    }
}

typedef struct {
    u8 pad0[2];
    s16 unk2;
    u8 pad4[2];
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[0x10];
    s16 unk1C;
    s16 unk1E;
    u8 pad20[4];
    s16 unk24;
    u8 pad26[4];
    s16 unk2A;
} Unk80049E04_Src;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[8];
    s32 unk10;
    s32 unk14;
    u8 pad18[8];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
} Unk80049E04;

void func_80049888(void);
extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);

void func_80049E04(Unk80049E04_Src *src, s16 flip) {
    Unk8003BA6C_Task *t;
    Unk80049E04 *p;

    t = func_8007307C(func_80049888, 0x10, 0x2C);
    if (t != NULL) {
        p = (Unk80049E04 *)t->data;
        p->unk0 = src->unk8 << 8;
        if (flip) {
            p->unk0 += 0x800;
        }
        p->unk4 = (src->unkA - 9) << 8;
        p->unk10 = (s16)func_800754C8(0x200) - 0x100;
        p->unk14 = -1500 - (s16)func_800754C8(0x200);
        p->unk20 = 0;
        p->unk22 = func_800754C8(0x80) - 0x40;
        p->unk24 = 15;
        p->unk26 = func_800754C8(0x40) + 0x80;
        if (src->unk2A == 1) {
            p->unk28 = -1;
        } else {
            p->unk28 = 0;
        }
        if ((s16)func_800754C8(2)) {
            p->unk26 = -p->unk26;
        }
    }
}

typedef struct {
    u8 c[4];
} Unk80049F28_C;

typedef struct {
    u8 pad0[0x388];
    s16 unk388;
} Unk80049F28_Obj;

extern char D_800B6314[];

void func_80049F28(Unk80049F28_Obj *o) {
    Unk80049F28_C c1;
    Unk80049F28_C c2;
    s16 s;
    s16 k;

    s = ABS(D_800982E4[(o->unk388 + 0x400) & 0xFFF]);
    c1.c[0] = func_80072734(0xFF, 0xC8, s);
    c1.c[1] = func_80072734(0xFF, 0x28, s);
    c1.c[2] = func_80072734(0xFF, 0x28, s);
    c2.c[0] = func_80072734(0xFF, 0xC8, s);
    c2.c[1] = func_80072734(0xFF, 0, s);
    c2.c[2] = func_80072734(0xFF, 0, s);
    k = ABS(D_800982E4[o->unk388 & 0xFFF] * 1500) >> 12;
    func_80076478(0x100, 0x78, func_80078980(D_800B6314), 0xFA0, k, c1.c, c2.c);
    o->unk388 = func_80025570(o->unk388, 0, D_800B639E * 48);
}

typedef struct {
    u8 pad0[0x388];
    s16 unk388;
    u8 pad38A[0x22];
    s16 unk3AC;
} Unk8004A0A8;

typedef struct {
    u16 unk0;
    u8 pad2[0x28];
} Unk80097034;

extern Unk80097034 D_80097034[];
extern s16 D_800B6C20;

s16 func_8004A0A8(s16 hit, Unk80049E04_Src *o) {
    Unk8004A0A8 *p = (Unk8004A0A8 *)D_800B6DE0->vals;

    if (p->unk3AC > 0 || hit == 0) {
        return 0;
    }
    if (o->unk1E == 2) {
        if (o->unk6 != 0) {
            func_80048880(o);
            func_80049BBC(o->unk24);
            p->unk3AC += D_80097034[o->unk24].unk0;
            D_800B6C20 = -1;
            func_80049E04(o, o->unk6 & 1);
            o->unk6--;
            return -1;
        }
        if (p->unk388 == 0) {
            p->unk388 = 0x800;
        }
        func_80049D50((Unk80049D50 *)o);
        o->unk2 = 0xFF;
        o->unk1C++;
        return 0;
    }
    return 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8004A1D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B65A8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B65B0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B65B4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B65B8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B65C0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B65C4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B65C8);

typedef struct {
    u16 unk0;
    u8 pad2[8];
    u16 unkA;
    u8 padC[2];
    u16 unkE;
    u8 pad10[4];
    u16 unk14;
    u8 pad16[0x14];
} Unk8009701C;

extern Unk8009701C D_8009701C[];

void func_8004A8EC(Unk8005A018 *p) {
    s32 t;
    s16 e;

    p->unk6 = D_8009701C[p->unk24].unk0;
    t = D_8009701C[p->unk24].unkA * p->unk6;
    p->unk2 = 0;
    e = D_8009701C[p->unk24].unkE;
    p->unk0 = 0x80;
    p->unk1E = 0;
    p->unk22 = -1;
    p->unk1C = 0;
    p->unk26 = 4;
    p->unkA = e;
    p->unk4 = e + t - 26;
    p->unk28 = D_8009701C[p->unk24].unk14;
    switch (p->unk2A) {
    case 1:
        p->unk28 *= 2;
    case 2:
        p->unk28 = 5;
    case 3:
        p->unk28 = 4;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8004AA38);

void func_8004AE3C() {
    u8 unused[16];
}

typedef struct {
    s16 unk0;
    s16 x[64];
    s16 y[64];
    s16 vx[64];
    s16 vy[64];
    s16 ang[64];
    s16 spin[64];
    s16 unk302;
    u8 u;
    u8 v;
    s16 size;
    u16 tpage;
    u16 clut;
} Unk8004AE48;

void func_8004AE48(void) {
    s16 i;
    Unk8004AE48 *s = (Unk8004AE48 *)D_800B6DE0->vals;
    s32 done = 0xFF;
    u8 u = s->u;
    u8 v = s->v;
    s32 u1 = u + 4;
    s32 v1 = v + 4;
    s16 ang, size;
    s32 x, y, du, dv, sn, cs;
    POLY_FT4 *p;

    if ((u8 *)D_800B6B90 - D_800B6B28 < 0x15900) {
        i = 0x3E;
        do {
            x = s->x[i] >> 4;
            y = s->y[i] >> 4;
            if (y < 0xE7) {
                du = (i & 7) * 4;
                ((POLY_FT4 *)D_800B6B90)->u2 = ((POLY_FT4 *)D_800B6B90)->u0 = u + du;
                dv = (i >> 1) & 0x1C;
                ((POLY_FT4 *)D_800B6B90)->v1 = ((POLY_FT4 *)D_800B6B90)->v0 = v + dv;
                ((POLY_FT4 *)D_800B6B90)->u1 = ((POLY_FT4 *)D_800B6B90)->u3 = u1 + du;
                ((POLY_FT4 *)D_800B6B90)->v2 = ((POLY_FT4 *)D_800B6B90)->v3 = v1 + dv;
                p = (POLY_FT4 *)D_800B6B90;
                p->tpage = s->tpage;
                p->clut = s->clut;
                ang = s->ang[i];
                size = s->size;
                sn = (D_800982E4[ang & 0xFFF] * size) >> 16;
                cs = (D_800982E4[(ang + 0x400) & 0xFFF] * size) >> 16;
                p->x1 = x - sn;
                p->x2 = x + sn;
                p->y3 = y - sn;
                p->y0 = y + sn;
                p->y1 = y + cs;
                p->y2 = y - cs;
                p->x3 = x - cs;
                p->x0 = x + cs;
                s->y[i] += s->vy[i];
                s->ang[i] += s->spin[i];
                s->x[i] += s->vx[i];
                s->vy[i] += 2;
                done = 0;
                D_800B6B90 = (Unk8002B728_Prim *)(p + 1);
                AddPrim(D_800B7018 + 2, p);
            }
        } while (i-- != 0);
        if (done == 0) {
            return;
        }
    }
    func_8007345C();
}

typedef struct {
    u8 pad0[0x254];
    s16 unk254;
    s16 unk256;
    s16 unk258;
    u8 pad25A[2];
    u8 unk25C[5];
    u8 unk261[5];
    s16 unk266;
    s16 unk268;
} Unk8004B0B4;

extern struct Task *D_801F7540[];
extern u16 D_80096F78[];
extern s16 D_801F780A;
extern s16 D_801F783A;
extern s16 D_800B6E58;
extern s16 D_800B6CC0;
void func_80065564(void);
void func_8006F110(s16 arg0);

void func_8004B0B4(void) {
    Unk8004B0B4 *p = (Unk8004B0B4 *)D_801F7540[2]->vals;
    s16 *q = (s16 *)D_800B6DE0->vals;
    s16 n = D_800B6CB0 - 1;
    s16 y = 224;
    s16 ang;

    if (D_800B7370->unk178A != 0) {
        y = 200;
    }
    if (D_801F7540[2] == NULL) {
        return;
    }
    p->unk266 = -1;
    if (n >= 0) {
        p->unk25C[n]--;
        ang = D_80096F78[p->unk261[n]];
        if ((s16)func_800754C8(2)) {
            p->unk254 = func_800754C8(4) + 4;
            p->unk258 = func_800754C8(8) + 5;
        } else {
            p->unk254 = -func_800754C8(5) - 5;
            p->unk258 = -func_800754C8(5) - 5;
        }
        p->unk258 = 0;
        p->unk254 = 0;
        if (p->unk25C[n] == 0) {
            if (--D_800B6CB0 == 0 && p->unk268 == 1) {
                D_800B6C60[0] = 2;
                D_800B6C60[1] = 60;
                func_80072F2C(func_80065564, 0);
            }
            func_8004AE3C(n * 33 + 28, y, ang);
            func_8004AE3C(n * 33 + 28, y, ang);
            p->unk256 = -10;
            *q = 0;
        } else {
            func_8004AE3C(n * 33 + 28, y, ang);
            p->unk266 = 0;
            p->unk254 >>= 1;
            p->unk258 >>= 1;
        }
    } else {
        if (D_800B6F00->unk2 == 0 && D_800B6F00->unk0 == 0) {
            func_8006F110(0x20);
            func_8006F110(-0x20);
            D_801F780A = 0;
            D_801F783A = 0;
            D_800B6E58 = 0;
            D_800B6CC0 = 0;
            D_800B6CB0 = -1;
        }
        p->unk266 = 0;
    }
}

typedef struct {
    u8 pad0[0x368];
    s16 unk368;
    s16 unk36A;
} Unk8004B348;

extern s32 D_800B6CC8;
extern s16 D_800B67D8;
extern u8 D_800B63E0[];
extern struct Task *volatile D_801F7548;

void func_8004B348(s16 a, s16 b) {
    Unk8004B348 *p = (Unk8004B348 *)D_801F7548->vals;
    s16 xy[2];

    if ((u32)D_801F7548 < 8) {
        return;
    }
    if (b != 0 && p->unk36A <= 0) {
        xy[1] = 30;
        xy[0] = 40;
        func_800496B0(xy, 0x11, 1, 30, D_800B6CC8 * 17);
        D_800B67D8 = 0;
        func_80076EF4(40, 30, b, 1800, 800, D_800B63E0, D_800B63E0);
    }
    if (a != 0 && p->unk368 < 2) {
        xy[1] = 30;
        xy[0] = 90;
        func_800496B0(xy, 3, 1, 30, D_800B6CC8 * 16);
        D_800B67D8 = 0;
        func_80076EF4(90, 30, a, 1800, 800, D_800B63E0, D_800B63E0);
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8004B4A8);

typedef struct {
    u8 pad0[0x25C];
    u8 unk25C[5];
    u8 unk261[5];
} Unk8004B990;

extern u16 D_80096F78[];
extern s16 D_800B6CB0;
void func_80046C30();

void func_8004B990(void) {
    Unk8004B990 *p = (Unk8004B990 *)D_800B6DE0->vals;
    DVECTOR pos;
    s16 y;
    s16 i;

    y = 0xE0;
    if (D_800B7370->unk178A != 0) {
        y = 0xC8;
    }
    if (D_800B6CB0 != -1) {
        i = D_800B6CB0;
        while (i--) {
            if (p->unk25C[i] != 0) {
                pos.vx = i * 33 + 28;
                pos.vy = y;
                func_80046C30(&pos, (s16)(p->unk25C[i] + D_80096F78[p->unk261[i]] - 1), 4, 0x80);
            }
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8004BA84);

typedef struct {
    u8 pad0[0x8];
    SVECTOR unk8;
    u8 pad10[0x24];
    s16 unk34;
    u8 pad36[0x336];
    s16 unk36C;
    s16 unk36E;
    u8 pad370[0x20];
    s16 unk390;
    s16 unk392;
    s16 unk394;
    s16 unk396;
} Unk8004BD7C;

typedef struct {
    u8 pad0[0xAA];
    s16 unkAA;
} Unk8004BD7C_T;

extern struct Task *D_801F7540[];

void func_8004BD7C(Unk8004BD7C *q) {
    SVECTOR a;
    SVECTOR b;
    SVECTOR mid;
    SVECTOR sc;
    SVECTOR e;
    Unk8003BA6C_Data *s = (Unk8003BA6C_Data *)D_801F7540[1]->vals;
    Unk8004BD7C_T *t = (Unk8004BD7C_T *)D_801F7540[22]->vals;
    s16 dx;
    s16 dy;
    s16 k;

    if ((u32)D_801F7540[22] < 8 || (u32)D_801F7540[1] < 8) {
        return;
    }
    mid.vx = D_800B70E8 >> 1;
    mid.vy = D_800B71C8 >> 1;
    mid.vz = 0;
    if (D_800B6B70 == 4) {
        if (t->unkAA != 0) {
            func_8003E8A4((SVECTOR *)t, &sc.vx);
            if ((D_800B7198 & ~0x1FFF) || D_800B6F30 < 0x20) {
                sc.vx = mid.vx;
                sc.vy = mid.vy;
            }
        } else {
            sc.vx = mid.vx;
            sc.vy = mid.vy;
        }
        dx = (sc.vx - q->unk390) / 8;
        dy = (sc.vy - q->unk392) / 8;
        if (dx > 12) {
            dx = 12;
        }
        if (dx < -12) {
            dx = -12;
        }
        if (dy > 12) {
            dy = 12;
        }
        if (dy < -12) {
            dy = -12;
        }
        q->unk390 += dx;
        q->unk392 += dy;
        e.vx = q->unk390;
        e.vy = q->unk392;
        a.vx = e.vx - mid.vx;
        a.vy = e.vy - mid.vy;
        a.vz = 0x100;
        func_80024B8C((Unk8002A35C *)&a, &D_800B67D0, (Unk8002A35C *)&b);
        D_800B6E90.vy = s->unk2 - b.vy;
        D_800B6E90.vx = s->unk0 - b.vx;
        a.vx = -((q->unk394 - mid.vx) << 12) / 6560;
        a.vy = -q->unk396 + mid.vy;
        a.vz = q->unk34;
        func_80026E04(&D_800B6E90, &D_801F9644);
        ApplyMatrix(&D_801F9644, &a, &D_801C9980);
        D_800B72E8.vx = D_801C9980.vx;
        D_800B72E8.vy = D_801C9980.vy;
        D_800B72E8.vz = D_801C9980.vz;
        func_80024B8C((Unk8002A35C *)&D_800B72E8, &D_800B67D0, (Unk8002A35C *)&q->unk8);
    } else {
        k = q->unk34 * 4;
        D_800B72E8.vx = (((q->unk36C - mid.vx) * k) >> 12) + mid.vx;
        D_800B72E8.vy = (((q->unk36E - mid.vy) * k) >> 12) + mid.vy;
        D_800B72E8.vz = 0x100;
        func_80024B8C((Unk8002A35C *)&D_800B72E8, (Unk8002A35C *)&mid, (Unk8002A35C *)&D_800B73F8);
        D_800B6E90.vy = s->unk2 - D_800B73F8.vy;
        D_800B6E90.vx = s->unk0 - D_800B73F8.vx;
        a.vx = -((q->unk36C - mid.vx) << 12) / 6560;
        a.vy = -q->unk36E + mid.vy;
        a.vz = q->unk34;
        func_80026E04(&D_800B6E90, &D_801F9644);
        ApplyMatrix(&D_801F9644, &a, &D_801C9980);
        D_800B72E8.vx = D_801C9980.vx;
        D_800B72E8.vy = D_801C9980.vy;
        D_800B72E8.vz = D_801C9980.vz;
        func_80024B8C((Unk8002A35C *)&D_800B72E8, &D_800B67D0, (Unk8002A35C *)&q->unk8);
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8004C16C);

typedef struct {
    u8 pad0[0x39C];
    s16 unk39C[9];
    s16 unk3AE[9];
} Unk8004C490;

extern s16 D_800B71E0;
extern s16 D_800B7388;
extern s16 D_801F6C60[2];
void func_8004C16C(void);

void func_8004C490(s16 hit, s16 i, s16 reset) {
    Unk8004C490 *p = (Unk8004C490 *)D_801F7548->vals;

    if ((u32)D_801F7548 < 8) {
        return;
    }
    if (reset) {
        p->unk3AE[i] = -1;
    }
    if (p->unk39C[i] == 0) {
        if (hit) {
            p->unk39C[i] = 4;
            D_800B71E0 = -1;
        }
        if (p->unk39C[i] == 0) {
            return;
        }
    }
    p->unk39C[i]--;
    if (D_800B7388 == 0) {
        return;
    }
    if (func_8004A0A8(-1, (Unk80049E04_Src *)&D_801F77E8[i])) {
        D_800B6C60[2] = 0;
        D_800B6C60[0] = D_801F6C60[0];
        D_800B6C60[1] = D_801F6C60[1];
        func_80072F2C(func_8004C16C, 4);
    }
    D_800B71E0 = 0;
    p->unk3AE[i] = 0;
    p->unk39C[i] = 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8004C5C4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B65D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B65D8);

typedef struct {
    Unk8002A35C a;
    s16 pad6;
    Unk8002A35C b;
} Unk8004D00C_Src;

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    u8 pad3A[0x290];
    s16 unk2CA;
} Unk8004D00C;

extern struct Task *D_801F7540[];
extern char D_80093874[];
extern char D_80093888[];
extern char D_8009361C[];
extern char D_8009380C[];
extern u8 D_800B63EC[];
extern u8 D_800B63F0[];
extern u8 D_800B63E8[];
extern u8 D_800B63E0[];
extern s32 D_800B6CC8;
extern char *func_80078980(char *);
extern void func_80076478(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern void func_800862A0(s32 a);
void func_80054C68(void);
void func_8002069C(void);
void func_8001EB8C(void);
s16 func_80046658(void);

void func_8004D00C(void) {
    Unk8004D00C_Src *s = (Unk8004D00C_Src *)D_801F7540[1]->vals;
    SVECTOR unused;
    Unk8004D00C *p = (Unk8004D00C *)D_800B6DE0->vals;

    D_800B6E90.vx = s->a.x;
    D_800B6E90.vy = s->a.y;
    D_800B6E90.vz = s->a.z;
    D_800B6E00.vx = s->b.x;
    D_800B6E00.vy = s->b.y;
    D_800B6E00.vz = s->b.z;
    func_80054C68();
    func_8002069C();
    func_800862A0(p->unk34);
    func_8001EB8C();
    if (D_800B6CC8 & 0x100) {
        func_80076478(0x100, 0x78, func_80078980(D_80093874), 3000, 0x5E8, D_800B63EC, D_800B63F0);
    } else {
        func_80076478(0x100, 0x5A, func_80078980(D_8009361C), 0x1044, 0x800, D_800B63F0, D_800B63E8);
        func_80076478(0x100, 0x96, func_80078980(D_8009380C), 0x1405, 0x400, D_800B63E8, D_800B63F0);
    }
    if (D_800B6CC8 & 0x10) {
        func_80076478(0x100, 0xD3, func_80078980(D_80093888), 0x400, 0x200, D_800B63E8, D_800B63E0);
    }
    if ((s16)func_800622D4() || func_80046658()) {
        D_800B6AA0 = 2;
        D_800B7370->unk178E = 0;
        func_8007345C();
        return;
    }
    p->unk36 = 0;
    p->unk2CA = 0;
    p->unk38 = 0;
    p->unk32 = 0;
}

extern s16 D_800B73E8;
extern s16 D_800B7290;
extern s16 D_800B6E58;
extern s16 D_800B6CC0;

void func_8004D264(void) {
    D_800B73E8 = 1;
    D_800B7290 = 0;
    D_801F77E8[0].unk2A = 0;
    D_801F77E8[0].unk24 = 1;
    D_801F77E8[1].unk2A = 0;
    D_801F77E8[1].unk24 = 1;
    D_801F77E8[0].unk2E = 0;
    D_801F77E8[0].unk2C = 1;
    D_801F77E8[1].unk2E = 0;
    D_801F77E8[1].unk2C = 1;
    func_8004A8EC(&D_801F77E8[0]);
    func_8004A8EC(&D_801F77E8[1]);
    D_801F77E8[1].unk22 = 0;
    D_801F77E8[0].unk20 = 0;
    D_801F77E8[1].unk20 = 1;
    D_800B6E58 = 10;
    D_800B6CC0 = 10;
}

typedef struct {
    u8 pad0[8];
    Unk80020030_Prim prims[1];
} Unk8005D608;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x12];
    s16 unk18;
    s16 unk1A;
    s32 unk1C;
    s32 unk20;
    u8 pad24[0xE];
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    u8 pad3A[0x202];
    s32 unk23C;
    s32 unk240;
    s32 unk244;
    u8 pad248[0x6];
    s16 unk24E;
    s16 unk250;
    s16 unk252;
    s16 unk254;
    s16 unk256;
    s16 unk258;
    s16 unk25A;
    u8 unk25C[5];
    u8 unk261[5];
    s16 unk266;
    s16 unk268;
    u8 pad26A[0x60];
    s16 unk2CA;
    u8 pad2CC[0x9C];
    s16 unk368;
    s16 unk36A;
    s16 unk36C;
    s16 unk36E;
    u8 pad370[0xC];
    s16 unk37C;
    s16 unk37E;
    u8 pad380[0x2];
    s16 unk382;
    u8 pad384[0x4];
    s16 unk388;
    s16 unk38A;
    u8 pad38C[0x4];
    s16 unk390;
    s16 unk392;
    s16 unk394;
    s16 unk396;
    u8 pad398[0x4];
    s16 unk39C;
    s16 unk39E;
    s16 unk3A0;
    u8 pad3A2[0x2];
    s32 unk3A4;
    u8 pad3A8[0x4];
    s16 unk3AC;
    s16 unk3AE;
    s16 unk3B0;
} Unk8004D31C;

typedef struct {
    u8 pad0[0x15C];
    s16 unk15C;
} Unk8004D31C_T;

extern struct Task *D_801F7540[];
extern s16 D_800B6BF0;
extern s16 D_800B6C58;
extern s16 D_800B7428;
extern s16 D_800B71A0;
extern u8 D_801F9A44[];
extern s16 D_800B6B00;
extern s16 D_800B6DD0;
extern s16 D_800B6D40;
extern s16 D_800B7390;
extern s16 D_800B7080;
extern u8 D_80096F88[];
void func_80057220(void);
void func_80057660(void);
void func_8002225C(void);
void func_80070C08(void);
void func_80073980(struct Task *task);
void func_8005D474(void);
void func_8005D608(Unk8005D608 *m);
void func_8006E960(void);
void func_8004C5C4(void);

void func_8004D31C(void) {
    Unk8004D31C *p = (Unk8004D31C *)D_800B6DE0->vals;
    s16 i;
    s16 x;
    s16 y;

    D_800B7188 = 0;
    D_801F7540[3] = (struct Task *)func_8007307C(func_80057220, 3, 0x3C2);
    D_801F7540[5] = (struct Task *)func_8007307C(func_80057660, 3, 0x3C2);
    D_801F7540[1] = (struct Task *)func_8007307C(func_8002225C, 3, 0x194);
    D_801F7540[22] = (struct Task *)func_8007307C(func_80070C08, 3, 0x100);
    func_80073980(D_801F7540[22]);
    func_80073980(D_801F7540[3]);
    func_80073980(D_801F7540[5]);
    func_80073980(D_801F7540[1]);
    D_800B6BF0 = 0;
    D_800B6E98 = 0;
    D_800B6B88 = 0;
    D_800B70F0 = 0;
    D_800B6DF8 = 0;
    D_800B6C58 = func_800754C8(2) + 1;
    D_800B7428 = 1;
    D_800B71A0 = 0;
    func_8003DE20();
    i = 19;
    do {
        D_801F9A44[i] = 0;
    } while (i--);
    D_800B73D8 = 0;
    D_800B6B00 = 0;
    D_800B61FC = D_8009348C;
    ((Unk8004D31C_T *)D_801F7540[1]->vals)->unk15C = 0;
    x = D_800B70E8 / 2;
    y = D_800B71C8 / 2;
    p->unk18 = x;
    p->unk1A = y;
    p->unk2 = 0;
    p->unk0 = 0;
    p->unk4 = 0;
    p->unk36 = 0;
    p->unk390 = x;
    p->unk394 = x;
    p->unk392 = y;
    p->unk396 = y;
    p->unk34 = 0x100;
    p->unk36 = 0;
    p->unk38 = 0;
    p->unk2CA = 0;
    p->unk32 = 0;
    p->unk24E = 0;
    p->unk250 = 0;
    p->unk252 = 0;
    p->unk254 = 0;
    p->unk256 = 0;
    p->unk258 = 0;
    p->unk1C = p->unk18 << 8;
    p->unk20 = p->unk1A << 8;
    p->unk25A = 8;
    p->unk244 = 0;
    p->unk240 = 0;
    p->unk23C = 0;
    p->unk3A4 = 0;
    p->unk266 = 0;
    p->unk268 = 0;
    p->unk36C = x;
    p->unk36E = y;
    D_800B6C80 = 0;
    i = 4;
    do {
        p->unk25C[i] = 0;
    } while (i--);
    i = D_800B6CB0;
    while (i--) {
        p->unk261[i] = func_800754C8(2) + 1;
        p->unk25C[i] = 1;
    }
    p->unk37C = 0x1000;
    p->unk37E = 0x1000;
    p->unk368 = 0;
    p->unk36A = 0;
    p->unk39C = 0;
    p->unk39E = 0;
    p->unk382 = 0;
    p->unk3A0 = 0;
    p->unk3AC = 0;
    p->unk388 = 0;
    p->unk38A = 0;
    p->unk3AE = 0;
    p->unk3B0 = 0;
    D_800B6DD0 = 0;
    i = 255;
    do {
        D_800B6E70[i].unk18 = 0;
    } while (i--);
    func_8004816C();
    if (D_80096F88[D_800B7430] != 0) {
        func_8007307C(func_8005D474, 3, 0x10A);
    }
    func_8005D608((Unk8005D608 *)D_801F9A5C[10]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[11]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[12]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[13]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[20]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[21]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[22]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[18]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[19]);
    D_800B6D40 = 0;
    D_800B7390 = 0;
    D_800B7080 = 0;
    D_800B71E0 = 0;
    if (D_800B6AA0 == 5) {
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8004D00C;
        }
    } else {
        func_8006E960();
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8004C5C4;
        }
    }
    D_8015EB3C.unk4 = 0;
    D_8015EB3C.unk0 = 0x800;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk6 = 600;
    D_8015EB3C.unk8 = 52;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8004D810);

typedef struct {
    SVECTOR pos[4][4];
    SVECTOR vel[4][4];
    s16 unk100;
    s16 unk102;
    s16 unk104;
} Unk8004DB64;

void func_8004D810(void);
extern VECTOR D_801F6C7C;

void func_8004DB64(SVECTOR *pos) {
    s16 dx[4] = {-1, 1, -1, 1};
    s16 dz[4] = {-1, -1, 1, 1};
    struct Task *t;
    Unk8004DB64 *p;
    s16 i;
    s16 j;

    if (D_800B7370->unk1788 < 0x800) {
        return;
    }
    if (D_800B7430 == 7) {
        return;
    }
    t = func_8007307C(func_8004D810, 0x10, 0x106);
    if (t == NULL) {
        return;
    }
    p = (Unk8004DB64 *)t->vals;
    i = 3;
    do {
        D_801F6C7C.vx = pos->vx + (s16)func_800754C8(0x100) - 0x80;
        D_801F6C7C.vz = pos->vz + (s16)func_800754C8(0x100) - 0x80;
        j = 3;
        do {
            p->vel[j][i].vx = ((s16)func_800754C8(0x80) + 0x80) * dx[j];
            p->vel[j][i].vz = ((s16)func_800754C8(0x80) + 0x80) * dz[j];
            p->pos[j][i].vx = D_801F6C7C.vx;
            p->pos[j][i].vy = pos->vy;
            p->pos[j][i].vz = D_801F6C7C.vz;
        } while (j--);
    } while (i--);
    p->unk102 = 0;
    p->unk100 = 0x4000;
    p->unk104 = 0;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B65EC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B65F4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B65FC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6604);

typedef struct {
    SVECTOR pos;
    SVECTOR vel[16];
    SVECTOR out[16];
    s16 angle[16];
    s16 unk128[16];
    s16 unk148;
    u8 unk14A[16];
    u8 pad15A[0x10];
    s16 unk16A;
    s16 unk16C;
} Unk8004DD70;

extern SVECTOR D_800B65EC;
extern struct Task *volatile D_801F7548;
extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);
void func_8004DFC0();

void func_8004DD70(SVECTOR *pos, s32 arg1, s16 arg2) {
    s32 y;
    SVECTOR v = D_800B65EC;
    Unk8004DD70 *d;
    Unk8003BA6C_Task *task;
    s16 n;
    s16 i;

    y = arg1;
    if (D_800B7370->unk1788 == 0) {
        return;
    }
    if (D_801F7548 == NULL) {
        return;
    }
    n = (arg2 * D_800B7370->unk1788) >> 12;
    task = func_8007307C(func_8004DFC0, 0x10, 0x16E);
    if (task == NULL) {
        return;
    }
    d = (Unk8004DD70 *)task->data;
    d->unk16C = func_80072734(4, 0x10, n);
    d->unk148 = func_80072734(20, 80, n);
    d->unk16A = 10;
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    i = 15;
    do {
        D_800B72E8.vx = func_800754C8(0x1000);
        D_800B72E8.vy = func_800754C8(0x1000);
        D_800B72E8.vz = func_800754C8(0x1000);
        func_80024F70(&D_800B72E8, &v, (SVECTOR *)&D_800B67D0, &d->out[i]);
        d->out[i].vx >>= 1;
        d->out[i].vz >>= 1;
        d->vel[i].vx = func_800754C8(10) - 5;
        d->vel[i].vy = func_800754C8(10) - 5 + y;
        d->vel[i].vz = func_800754C8(10) - 5;
        d->angle[i] = func_800754C8(0x1000);
        d->unk128[i] = func_80072734((s16)(func_800754C8(0x200) - 0x100), 0, n);
        if ((s16)func_800754C8(2)) {
            d->unk14A[i] = 1;
        } else {
            d->unk14A[i] = 4;
        }
    } while (i--);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8004DFC0);

s32 func_8004E3E4(SVECTOR *a, SVECTOR *p, SVECTOR *b, VECTOR *q, VECTOR *r) {
    s32 qpx = q->vx - p->vx;
    s32 qpy = q->vy - p->vy;
    s32 qpz = q->vz - p->vz;
    s32 rqx = r->vx - q->vx;
    s32 rqy = r->vy - q->vy;
    s32 rqz = r->vz - q->vz;
    s32 ax = a->vx - p->vx;
    s32 ay = a->vy - p->vy;
    s32 az = a->vz - p->vz;
    s32 bx = b->vx - p->vx;
    s32 by = b->vy - p->vy;
    s32 bz = b->vz - p->vz;
    s32 qy, qz, by2, bx2, bz2, qx, ry, rx, rz;
    s32 num, den;

    if (ax == 0 || ay == 0 || az == 0) {
        return 0;
    }
    qy = (qpy << 12) / ay;
    qz = (qpz << 12) / az;
    by2 = (by << 12) / ay;
    bx2 = (bx << 12) / ax;
    bz2 = (bz << 12) / az;
    qx = (qpx << 12) / ax;
    ry = (rqy << 12) / ay;
    rx = (rqx << 12) / ax;
    rz = (rqz << 12) / az;
    num = (((((qy - qz) * (by2 - bx2)) >> 12) - (((by2 - bz2) * (qy - qx)) >> 12)) * (by2 - bz2)) >> 12;
    den = (((ry - rx) * (by2 - bz2)) >> 12) - (((ry - rz) * (by2 - bx2)) >> 12);
    if (den == 0) {
        return 0;
    }
    return (num << 12) / den;
}

s32 func_8004E6D8(SVECTOR *a, SVECTOR *b, SVECTOR *c) {
    s32 bx = b->vx;
    s32 by = b->vy;

    return (by - a->vy) * (c->vx - bx) > (bx - a->vx) * (c->vy - by);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8004E720);

typedef struct {
    u8 pad0[0x10];
    SVECTOR pos;
    u8 pad18[0x360];
    u8 unk378[4];
} Unk8004EB78_Self;

extern SVECTOR D_801F6C8C[4];
extern u16 D_800B6D20;
s16 func_8004ED08(void *a, SVECTOR *pos, SVECTOR *b, s32 c);

s32 func_8004EB78(Unk8004EB78 *o) {
    Unk8004EB78_Self *self;
    SVECTOR *tri[4];
    SVECTOR unused;
    SVECTOR v;
    SVECTOR n;

    if ((u32)D_801F7548 < 8) {
        return;
    }
    self = (Unk8004EB78_Self *)D_801F7548->vals;
    D_800B72E8.vx = o->x + o->dx;
    D_800B72E8.vy = o->y + o->dy;
    D_800B72E8.vz = o->z + o->dz;
    if (func_8004ED08(self->unk378, &D_800B72E8, &o->unk34, o->unk3C)) {
        tri[0] = &D_801F6C8C[0];
        tri[1] = &D_801F6C8C[1];
        tri[2] = &D_801F6C8C[2];
        tri[3] = &D_801F6C8C[3];
        v.vx = self->pos.vx;
        v.vy = self->pos.vy;
        v.vz = self->pos.vz;
        func_80025860(&v);
        v.vx = D_800B6E00.vx + ((v.vx * 0x800) >> 12);
        v.vy = D_800B6E00.vy + ((v.vy * 0x800) >> 12);
        v.vz = D_800B6E00.vz + ((v.vz * 0x800) >> 12);
        func_80024914(&D_801F6C8C[0], &D_801F6C8C[1], &D_801F6C8C[2], &n);
        func_80056E74(&v, &n, 0);
        func_80055ED4(&v, &n, D_800B6D20);
        return -1;
    }
    return 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8004ED08);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8004F238);

typedef struct {
    u8 pad0[0x14];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[0x26A];
    u8 unk286;
} Unk8004F6F4;

void func_8004F6F4(Unk8004F6F4 *p) {
    if (p->unk286 == 6) {
        p->unk14 = -175;
        p->unk18 = 350;
    } else {
        p->unk14 = -150;
        p->unk18 = 300;
    }
    p->unk16 = -350;
    p->unk1A = 700;
}

typedef struct {
    u8 pad0[0x1C6];
    u16 unk1C6;
} Unk8004F734;

extern s16 D_800B6A74;

void func_8004F734(Unk8004F734 *p) {
    s16 r;

    if (p->unk1C6 == 0x9240) {
        func_80065E44(0x42, p);
    } else {
        r = func_800754C8(2);
        D_800B6A74 = (D_800B6A74 + r + 1) % 7;
        func_80065E44(D_800B6A74 + 0x43, p);
    }
}

extern SVECTOR D_800B65F4;
extern SVECTOR D_800B65FC;
extern void *D_801F9ABC;
extern s32 func_80020030(Unk80020030_Prim *p, SVECTOR *pos, SVECTOR *ang);

void func_8004F7DC(SVECTOR *base, SVECTOR *rot) {
    SVECTOR out;
    SVECTOR unused;

    if (D_800B7430 == 0) {
        func_800247D0(rot, &D_800B65F4, base, &out);
    } else {
        func_800247D0(rot, &D_800B65FC, base, &out);
    }
    func_80020030(D_801F9ABC, &out, rot);
}

extern SVECTOR D_800B6604;
extern void *D_801F9A94;
extern u8 func_8001F90C(void *a, SVECTOR *b, SVECTOR *c, s32 d);

void func_8004F844(SVECTOR *base, SVECTOR *rot) {
    SVECTOR out;
    SVECTOR v = D_800B6604;
    SVECTOR unused;

    func_800247D0(rot, &v, base, &out);
    func_8001F90C(D_801F9A94, &out, rot, 0);
}

typedef struct {
    SVECTOR pos;
    u8 pad8[0x38];
    s32 unk40;
    u8 pad44[0x1C4];
    s16 unk208;
} Unk8004F8B8;

extern u8 D_800B63E8[];
extern u8 D_800B63E0[];
extern void func_8007345C(void);

void func_8004F8B8(void) {
    Unk8004F8B8 *p = (Unk8004F8B8 *)D_800B6DE0->vals;
    s16 pos[2];

    p->pos.vy += 0x20;
    func_8003E8A4(&p->pos, pos);
    pos[1] -= 0x22;
    pos[0] -= 0x1C;
    func_80076478(pos[0], pos[1], "CRASHED", 2000, 1500, D_800B63E8, D_800B63E0);
    func_80076EF4(pos[0], pos[1] + 0x20, p->unk208, 2000, 1500, D_800B63E8, D_800B63E0);
    if (p->unk40-- < 0) {
        func_8005415C(p);
        func_8007345C();
    }
}

void func_8004F8B8(void);

typedef struct {
    u8 pad0[0x40];
    s32 unk40;
} Unk8004F9B4;

void func_8004F9B4(void) {
    struct Task *t = D_800B6DE0;

    ((Unk8004F9B4 *)t->vals)->unk40 = 300;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_8004F8B8;
    }
}

typedef struct {
    u8 pad0[0x208];
    s16 unk208;
    s16 unk20A;
    u8 pad20C[0x42];
    s16 unk24E;
    u16 unk250;
    u8 pad252[0xC];
    s16 unk25E;
    s16 unk260;
} Unk8004FA04;

extern s16 D_800B6B00;
void func_80051048();

s32 func_8004FA04(void) {
    Unk8004FA04 *d = (Unk8004FA04 *)D_800B6DE0->vals;

    if (D_800B6B00 == 0) {
        return;
    }
    if (d->unk24E == 0) {
        return;
    }
    if ((d->unk250 & 0xF) + 1 != D_800B6B00) {
        return;
    }
    if (d->unk25E == -1) {
        return;
    }
    d->unk20A = d->unk25E;
    d->unk208 = d->unk260;
    d->unk25E = -1;
    func_80051048(d);
}

typedef struct {
    u8 pad0[0x10];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 pad13[0x2C];
    u8 unk3F;
    u8 pad40[0x204];
    s16 unk244;
    u8 pad246[0x56];
    s16 unk29C;
    s16 unk29E;
} Unk8004FA88;

void func_8004FA88(Unk8004FA88 *obj) {
    if (obj->unk29E != 0x1000) {
        obj->unk29E = func_80025570(obj->unk29E, 0x1000, 0x200);
    }
}

s32 func_8004FAC4(void) {
    Unk8004FA88 *p = (Unk8004FA88 *)D_800B6DE0->vals;

    if ((u32)D_801F7548 < 8) {
        return 0;
    }
    if (p->unk29C != 0) {
        func_8004FA88(p);
        p->unk29C--;
        return 0;
    }
    if (p->unk10 != 0) {
        if (p->unk10 == 2) {
            p->unk244 -= p->unk11;
            if (p->unk29E == 0x1000 && p->unk12 == 0) {
                p->unk29E = 0x1FFF;
            } else {
                func_8004FA88(p);
            }
            if (p->unk3F != 0) {
                if (p->unk12 != 0) {
                    func_8004DD70((SVECTOR *)p, 200, 0x1000);
                    func_8004DD70((SVECTOR *)p, 600, 0x1000);
                } else {
                    func_8004DD70((SVECTOR *)p, 400, 0x200);
                }
            }
            return p->unk244 <= 0;
        }
    }
    func_8004FA88(p);
    return 0;
}

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 pad6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 padE[0x12];
} Unk80095F88;

typedef struct {
    u8 pad0[0x1D4];
    u16 unk1D4;
    u16 unk1D6;
    u16 unk1D8;
    u8 pad1DA[0x12];
    u16 unk1EC;
    u16 unk1EE;
    u16 unk1F0;
} Unk8004FBEC;

extern Unk80095F88 D_80095F88[];

void func_8004FBEC(Unk8004FBEC *p, s16 i) {
    p->unk1EC = D_80095F88[i].unk0;
    p->unk1EE = D_80095F88[i].unk2;
    p->unk1F0 = D_80095F88[i].unk4;
    p->unk1D4 = D_80095F88[i].unk8;
    p->unk1D6 = D_80095F88[i].unkA;
    p->unk1D8 = D_80095F88[i].unkC;
}

typedef struct {
    u8 pad0[0x268];
    s16 unk268;
} Unk8004FC84_T;

typedef struct {
    u8 pad0[0x13];
    u8 unk13;
    u8 pad14[0x232];
    s16 unk246;
} Unk8004FC84;

void func_800577F8();
void func_800565F0();
void func_8006684C();
void func_80025D44();
void func_80056E74(SVECTOR *a, SVECTOR *b, s16 c);

void func_8004FC84(Unk8004FC84 *p) {
    s16 k = p->unk246;
    s16 a = k * 85;
    s16 b;
    SVECTOR v;
    Unk8004FC84_T *t;
    SVECTOR **q;
    s16 r;
    s16 u;

    if ((u32)D_801F7540[2] >= 8) {
        b = a + 0x400;
        t = (Unk8004FC84_T *)D_801F7540[2]->vals;
        if (k == 1) {
            t->unk268 = p->unk13;
        }
        func_80025D44(&D_800B6E00, p, b, &v);
        r = func_800754C8(0x100);
        u = v.vx - 0x80;
        r += u;
        v.vx = r;
        r = func_800754C8(0x100);
        u = v.vz - 0x80;
        r += u;
        v.vz = r;
        q = (SVECTOR **)func_8003EB60(&v);
        if (q != NULL) {
            func_80024914(q[0], q[1], q[2], &D_800B73F8);
            func_80056E74(&v, &D_800B73F8, 0);
            func_800565F0(&v);
            func_800577F8(&v, q);
            func_80065E44(0x2D, p);
            func_8006684C((s16)func_800754C8(2) + 0x3A, p);
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8004FDC4);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", jtbl_800884D4);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", jtbl_800885FC);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", jtbl_80088614);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", jtbl_8008864C);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", jtbl_80088684);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800886B4);

typedef struct {
    u16 a[32];
    u16 b[64];
} Unk80051048_Row;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk80094CAC;

typedef struct {
    u8 pad0[0x40];
    s32 unk40;
    u8 pad44[0x1C4];
    s16 unk208;
    s16 unk20A;
    u16 unk20C;
    s16 unk20E;
    s16 unk210;
    u16 unk212;
    u16 unk214;
    u8 pad216[8];
    u16 unk21E;
    u8 pad220[0x42];
    u8 unk262;
    u8 unk263;
    u8 unk264;
} Unk80051048_Obj;

extern u16 D_800B6D90;
extern Unk80094CAC D_80094CAC[];
s16 func_8004FDC4(Unk80051048_Obj *o, s16 a, s16 b);

void func_80051048() {
    Unk80051048_Obj *o;
    s16 i;
    s16 r;
    s16 x;

    o = (Unk80051048_Obj *)D_800B6DE0->vals;
    i = 0;
    if (D_801F7548 == NULL) {
        return;
    }
    do {
        if (++i > 32) {
            return;
        }
        o->unk20E = ((Unk80051048_Row *)D_800B7100)[o->unk208].a[o->unk20A];
        x = ((Unk80051048_Row *)D_800B7100)[o->unk208].b[o->unk20A];
        D_800B6D90 = x;
        r = func_8004FDC4(o, o->unk20E, x);
        o->unk20C = D_800B6D90;
    } while (r);
    o->unk21E = D_800B6D90;
    o->unk40 = 0;
    o->unk210 = D_80094CAC[o->unk20E].unk4;
    o->unk212 = D_80094CAC[o->unk20E].unk0;
    o->unk214 = D_80094CAC[o->unk20E].unk2;
    o->unk262 = 0;
    o->unk263 = 0;
    o->unk264 = 0;
    if (o->unk210 == 0) {
        o->unk210 = 1;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800511BC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6614);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B661C);

typedef struct {
    SVECTOR pos;
    u8 pad8[0xA];
    u8 unk12;
    u8 pad13[3];
    s16 unk16;
    u8 pad18[2];
    s16 unk1A;
    u8 pad1C[0x20];
    s16 unk3C;
    u8 pad3E;
    u8 unk3F;
    s32 unk40;
    s16 unk44;
    u8 pad46[0x162];
    Anim anim;
    u8 pad1C8[0xB];
    u8 unk1D3;
    s16 unk1D4;
    s16 unk1D6;
    s16 unk1D8;
    u8 pad1DA[0x12];
    s16 unk1EC;
    s16 unk1EE;
    s16 unk1F0;
    u8 pad1F2[0xE];
    s32 unk200;
    s32 unk204;
    u8 pad208[4];
    s16 unk20C;
    u8 pad20E[0x12];
    s16 unk220;
    u8 pad222[4];
    s16 unk226;
    s16 unk228;
    u8 pad22A[6];
    s16 unk230;
    u8 pad232[0x12];
    s16 unk244;
    u8 pad246[0xA];
    s16 unk250;
    u8 pad252[0x34];
    u8 unk286;
    u8 pad287[2];
    u8 unk289;
    u8 pad28A[0x10];
    s16 unk29A;
} Unk80051B9C;

extern s16 D_800B6B88;
extern s16 D_800B6DF8;
extern u8 D_800B6424[];
extern s16 D_800B6D28;
extern SVECTOR D_800B72E8;
extern void func_8004F734(Unk8004F734 *p);
extern void func_800524D8(SVECTOR *pos, s16 id);
Unk8002B728_Face *func_8003EB60(SVECTOR *);
void func_800511BC(void);

void func_80051820(void) {
    Unk80051B9C *p = (Unk80051B9C *)D_800B6DE0->vals;

    if (D_800B7370->unk1788 > 0xC00 && p->unk12 == 0xFF && (s16)func_800754C8(8) == 0) {
        p->unk1D3 = 6;
    }
    if (p->unk3F != 0xFF) {
        func_8007345C();
        return;
    }
    func_8004F734((Unk8004F734 *)p);
    if (p->unk286 == 6) {
        D_800B6B88++;
    } else {
        D_800B6DF8++;
    }
    if (p->unk289 != 0xFF) {
        func_800524D8(p, p->unk3C);
    }
    if (p->unk20C > 0) {
        D_800B72E8.vx = p->pos.vx;
        D_800B72E8.vy = p->pos.vy;
        D_800B72E8.vz = p->pos.vz;
        func_8003EB60(&D_800B72E8);
        p->unk44 = D_800B72E8.vy;
    } else {
        p->unk44 = p->pos.vy + p->unk20C * 10;
    }
    if (p->unk12 != 0) {
        p->unk228 = func_800754C8(10) + 0x30;
        p->pos.vy++;
    }
    p->unk3F = 0;
    p->unk228 = 0;
    func_80035448(&p->anim, D_800B6424[D_800B6D28 & 7], 0, 0x52, 4);
    p->unk40 = 200;
    p->unk244 = 1;
    p->unk230 = 0;
    p->unk220 = 0;
    p->unk226 = 0;
    D_800B6D28++;
    p->anim.unk15 = 0xFF;
    p->anim.unk14 = 1;
    p->unk250 = func_800754C8(5);
    p->unk1D4 = 0;
    p->unk1D6 = 0;
    p->unk1D8 = 0;
    p->unk1EC = 0;
    p->unk1EE = 0;
    p->unk1F0 = -20;
    p->unk16 = -100;
    p->unk1A = 100;
    p->unk200 = 0;
    p->unk204 = -1;
    if (D_800B7370->unk1788 != 0) {
        p->unk29A = 120;
    } else {
        p->unk29A = 40;
    }
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_800511BC;
    }
    func_800511BC();
}

typedef struct {
    u8 pad0[0x3C];
    s16 unk3C;
    u8 pad3E;
    u8 unk3F;
    u8 pad40[0x246];
    u8 unk286;
    u8 pad287[2];
    u8 unk289;
} Unk80051ACC;

extern s16 D_800B6B88;
extern s16 D_800B6DF8;
extern void func_8004F734(Unk8004F734 *p);
extern void func_800524D8(SVECTOR *pos, s16 id);

void func_80051ACC(void) {
    Unk80051ACC *p = (Unk80051ACC *)D_800B6DE0->vals;

    if (p->unk3F == 0xFF) {
        func_8004F734((Unk8004F734 *)p);
        if (p->unk286 == 6) {
            D_800B6B88++;
        } else {
            D_800B6DF8++;
        }
        if (p->unk289 != 0xFF) {
            func_800524D8(p, p->unk3C);
        }
        func_8004DD70((SVECTOR *)p, 200, 0x1000);
        func_8004DD70((SVECTOR *)p, 600, 0x1000);
    }
    func_8007345C();
}

void func_80051B9C(void) {
    Unk80051B9C *p = (Unk80051B9C *)D_800B6DE0->vals;

    func_8004F734((Unk8004F734 *)p);
    D_800B72E8.vx = p->pos.vx;
    D_800B72E8.vy = p->pos.vy;
    D_800B72E8.vz = p->pos.vz;
    func_8003EB60(&D_800B72E8);
    p->unk44 = D_800B72E8.vy;
    p->unk3F = 0;
    func_80035448(&p->anim, D_800B6424[D_800B6D28 & 7], 0, 0x52, 4);
    p->unk40 = 200;
    p->unk244 = 1;
    p->unk230 = 0;
    p->unk220 = 0;
    p->unk226 = 0;
    D_800B6D28++;
    p->anim.unk14 = 1;
    p->unk250 = func_800754C8(5);
    p->unk1D4 = 0;
    p->unk1D6 = 0;
    p->unk1D8 = 0;
    p->unk1EC = 0;
    p->unk1EE = 0;
    p->unk1F0 = 0;
    p->unk16 = -150;
    p->unk1A = 150;
    p->unk200 = 0;
    p->unk204 = -1;
    if (D_800B7370->unk1788 != 0) {
        p->unk29A = 120;
    } else {
        p->unk29A = 40;
    }
    if (p->unk286 == 6) {
        D_800B6B88++;
    } else {
        D_800B6DF8++;
    }
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_800511BC;
    }
    func_800511BC();
}

typedef struct {
    u8 pad0[0x40];
    s32 unk40;
    u8 pad44[0x1C6];
    s16 unk20A;
    s16 unk20C;
    u8 pad20E[2];
    s16 unk210;
} Unk80051D68;

void func_80051D68(Unk80051D68 *p) {
    p->unk40++;
    if (p->unk210 < p->unk40) {
        if (--p->unk20C != 0) {
            p->unk40 = 0;
        } else {
            p->unk20A++;
            func_80051048(p);
        }
    }
}

typedef struct Unk80051FD0_Face {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    void (*draw)(struct Unk80051FD0_Face *f);
    s32 unk18;
} Unk80051FD0_Face;

typedef struct {
    u8 pad0[0x3C];
    s16 model;
    u8 pad3E[0x1B6];
    s32 unk1F4;
    u8 pad1F8[0x94];
    u16 unk28C;
    u8 pad28E[0xA];
    s16 unk298;
} Unk80051FD0;

extern VECTOR D_800BD758;
extern VECTOR D_8015EB68;
extern VECTOR D_801D99B4;
extern VECTOR D_80093A3C;
extern SVECTOR D_800B6E90;
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern VECTOR D_801F6C7C;
extern s32 D_800B6A90;

void func_80051DD0(Unk80051FD0 *o) {
    MATRIX unused[2];
    SVECTOR r2;
    SVECTOR r;
    Unk80051FD0_Face *f;
    u8 *m;

    func_80024C0C(&D_8015EB68, &D_801D99B4, &r);
    r.vy -= D_800B6E90.vy;
    func_80024C0C(&D_80093A3C, &D_8015EB68, &r2);
    r2.vz = 0;
    r2.vy -= D_800B6E90.vy;
    r2.vx += D_800B6E90.vx;
    if (o->unk1F4 != 0 && o->unk28C < 60) {
        o->unk298 = func_800255BC(o->unk298, (s16)-func_80025254((Unk8002A35C *)&((SVECTOR *)D_800B7398)[6], (Unk8002A35C *)&((SVECTOR *)D_800B7398)[7]), 0x40);
        r.vy = r2.vy;
        r.vx = r2.vx;
    }
    func_8002702C(&r, &D_801F9644);
    MulMatrix2(&D_80169F78, &D_801F9644);
    SetRotMatrix(&D_801F9644);
    func_80085EA0(&D_801F9644, &D_8015EB68);
    SetTransMatrix(&D_801F9644);
    RotTrans((SVECTOR *)&D_800B67D0, &D_801F6C7C, &D_800B6A90);
    if (D_801F6C7C.vz < 0x200) {
        return;
    }
    if (D_801F6C7C.vz > 0x4000) {
        return;
    }
    if (o->model != -1) {
        m = (u8 *)D_801F9A5C[o->model];
        if (m != NULL) {
            for (f = (Unk80051FD0_Face *)(m + 8); f->draw != NULL; f++) {
                f->draw(f);
            }
        }
    }
}

extern VECTOR D_800886B4;
extern VECTOR D_800BD758;
extern VECTOR D_8015EB68;
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern s16 D_800B6E92;
extern VECTOR D_801F6C7C;
extern s32 D_800B6A90;

void func_80051FD0(Unk80051FD0 *o) {
    MATRIX unused[2];
    VECTOR tmp;
    Unk80051FD0_Face *f;
    u8 *m;

    tmp = D_800886B4;
    if (o->unk1F4 != 0 && o->unk28C < 60) {
        o->unk298 = func_800255BC(o->unk298, (s16)-func_80025254((Unk8002A35C *)&((SVECTOR *)D_800B7398)[7], (Unk8002A35C *)&((SVECTOR *)D_800B7398)[11]), 0x20);
    }
    func_80024C0C(&D_800BD758, &D_8015EB68, &D_800B72E8);
    D_800B72E8.vy -= D_800B6E92;
    func_8002702C(&D_800B72E8, &D_801F9644);
    MulMatrix2(&D_80169F78, &D_801F9644);
    SetRotMatrix(&D_801F9644);
    func_80085EA0(&D_801F9644, &D_8015EB68);
    SetTransMatrix(&D_801F9644);
    RotTrans((SVECTOR *)&D_800B67D0, &D_801F6C7C, &D_800B6A90);
    if (D_801F6C7C.vz < 0x200) {
        return;
    }
    if (D_801F6C7C.vz > 0x4000) {
        return;
    }
    if (o->model != -1) {
        m = (u8 *)D_801F9A5C[o->model];
        if (m != NULL) {
            for (f = (Unk80051FD0_Face *)(m + 8); f->draw != NULL; f++) {
                f->draw(f);
            }
        }
    }
}

typedef struct {
    u8 pad0[0x1D4];
    s16 unk1D4;
    s16 unk1D6;
    s16 unk1D8;
} Unk800521B8;

void func_800521B8(Unk800521B8 *obj) {
    obj->unk1D4 = func_800754C8(0x80) - 0x40;
    obj->unk1D6 = func_800754C8(0x80) - 0x40;
    obj->unk1D8 = func_800754C8(0x80) - 0x40;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80052208);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
    u8 unk10;
    u8 pad11[0x23];
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 pad3A;
    s16 unk3C;
    u8 unk3E;
    u8 unk3F;
    u8 pad40[0x1AC];
    s16 unk1EC;
    s16 unk1EE;
    s16 unk1F0;
    u8 pad1F2[0x50];
    s16 unk242;
} Unk800524D8;

void func_80052208();
extern SVECTOR D_800B6C98;

void func_800524D8(SVECTOR *pos, s16 id) {
    struct Task *t;
    Unk800524D8 *o;
    VECTOR v;

    if (id != -1 && D_801F9A5C[id] != 0) {
        t = (struct Task *)func_8007307C(func_80052208, 0x10, 0x2A0);
        if (t != NULL) {
            o = (Unk800524D8 *)t->vals;
            func_8002702C(&D_800B6C98, &D_801F9644);
            ApplyMatrix(&D_801F9644, &D_800B7398->unk38, &v);
            o->unk10 = 0;
            o->x = v.vx + pos->vx;
            o->y = v.vy + pos->vy;
            o->z = v.vz + pos->vz;
            o->unk34 = func_800754C8(0x1000);
            o->unk36 = func_800754C8(0x1000);
            o->unk38 = func_800754C8(0x1000);
            func_800521B8((Unk800521B8 *)o);
            o->unk1EC = func_800754C8(0x20) - 0x10;
            o->unk1EE = func_800754C8(8) + 0x10;
            o->unk1F0 = func_800754C8(0x20) - 0x10;
            o->unk3F = 0;
            o->unk3E = 0;
            o->unk3C = id;
            o->unk242 = 1;
            func_80031C00(o);
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80052640);

typedef struct {
    u8 pad0[0x12];
    u16 unk12;
    u16 unk14;
    u16 unk16;
} Unk80052A14_Ent;

typedef struct {
    s16 x, y, z;
    u8 pad6[0xA];
    u8 unk10;
    u8 pad11[0x23];
    SVECTOR rot;
    u8 pad3C[2];
    u8 unk3E;
    u8 pad3F[0x169];
    u8 anim[2];
    u16 unk1AA;
    u8 pad1AC[2];
    s16 unk1AE;
    u8 pad1B0[4];
    u32 unk1B4;
    u8 pad1B8[0x34];
    s16 unk1EC;
    s16 unk1EE;
    s16 unk1F0;
    u8 pad1F2[0x18];
    s16 unk20A;
    u8 pad20C[0x1C];
    s16 unk228;
    u8 pad22A[0x38];
    u8 unk262;
    u8 pad263[0x1F];
    u8 unk282;
    u8 pad283[6];
    u8 unk289;
    u8 pad28A;
    u8 unk28B;
    u8 pad28C[0x12];
    s16 unk29E;
} Unk80052A14;

extern struct Task *D_801F7540[];
extern s16 D_80095F70[];
s32 func_80035A18();
void func_8005371C();
void func_80053404();
void func_8005415C();

void func_80052A14(Unk80052A14 *p) {
    SVECTOR v;
    Unk80052A14_Ent *e;
    s16 r;

    if (D_801F7540[1] == NULL) {
        return;
    }
    v.vx = p->x;
    v.vy = p->y;
    v.vz = p->z;
    func_8003EB60(&v);
    p->unk3E = 0;
    if (p->unk262 != 1) {
        r = func_80035A18(p, &p->rot, p->unk29E, p->unk28B, p->anim);
    } else if (p->unk28B != 0) {
        r = func_80035A18(p, &p->rot, p->unk29E, p->y - v.vy + 1, p->anim);
    } else {
        r = func_80035A18(p, &p->rot, p->unk29E, 0, p->anim);
    }
    if (r >= 4) {
        if (p->unk289 == 1) {
            func_80051DD0((Unk80051FD0 *)p);
        }
        if (p->unk289 == 0) {
            func_80051FD0((Unk80051FD0 *)p);
        }
    }
    if (p->unk282 != 0) {
        func_8005371C(p);
    }
    e = (Unk80052A14_Ent *)D_800B73F0[p->unk1AA].p;
    switch (p->unk262) {
    case 0:
        if (e->unk12 < p->unk1B4) {
            p->unk262 = 1;
        }
        break;
    case 1:
        p->y += p->unk228 * D_800B639E;
        p->unk228 -= D_800B639E * 2;
        if (p->unk1B4 >= e->unk14) {
            p->unk1AE = 20;
        }
        if (p->unk1B4 >= e->unk16) {
            p->unk1B4 = e->unk16;
        }
        if (v.vy >= p->y) {
            func_80065E44(0x4A, p);
            p->y = v.vy;
            p->unk262 = 2;
            p->unk1EC = 0;
            p->unk1EE = 0;
            p->unk1F0 = 0;
            func_80035448(p->anim, D_80095F70[0], e->unk16, 0xF6, 3);
        }
        break;
    }
    func_80053404(p);
    if (func_8003580C((Anim *)p->anim)) {
        p->unk20A++;
        func_80051048();
    }
    if ((s16)func_8004FAC4()) {
        func_8003D570(1000);
        p->unk10 = 0;
        func_8005415C(p);
        func_80051B9C();
    }
}

typedef struct {
    SVECTOR pos;
    u8 pad8[0xB];
    u8 type;
} Unk80052CD8;

extern VECTOR D_801F6C7C;
extern SVECTOR D_800B6C98;
extern Unk800B7398 *D_800B7398;
void func_80059118(SVECTOR *pos, s32 type, s32 flag, struct Task *t);

void func_80052CD8(Unk80052CD8 *p) {
    func_80027898(&D_800B6C98, &D_801F9644);
    ApplyMatrix(&D_801F9644, &D_800B7398->unk38, &D_801F6C7C);
    D_800B73F8.vx = D_801F6C7C.vx + p->pos.vx;
    D_800B73F8.vy = D_801F6C7C.vy + p->pos.vy;
    D_800B73F8.vz = D_801F6C7C.vz + p->pos.vz;
    func_80059118(&D_800B73F8, p->type, 0, D_800B6DE0);
}

void func_80052D94(Unk80052CD8 *p) {
    func_80027898(&D_800B6C98, &D_801F9644);
    ApplyMatrix(&D_801F9644, &D_800B7398->unk38, &D_801F6C7C);
    D_800B73F8.vx = D_801F6C7C.vx + p->pos.vx;
    D_800B73F8.vy = D_801F6C7C.vy + p->pos.vy;
    D_800B73F8.vz = D_801F6C7C.vz + p->pos.vz;
    func_80059118(&D_800B73F8, p->type, 1, D_800B6DE0);
}

typedef struct {
    SVECTOR pos;
    u8 pad8[0xB];
    u8 unk13;
    u8 pad14[0x20];
    SVECTOR rot;
    u8 pad3C[3];
    u8 unk3F;
    u8 pad40[0x1A4];
    SVECTOR ofs;
    u8 pad1EC[0x5A];
    s16 unk246;
} Unk80052E50;

s32 func_8005C678(SVECTOR *a, SVECTOR *b, s32 c, struct Task *d);

void func_80052E50(Unk80052E50 *o) {
    if (o->unk3F != 0) {
        func_80027898(&D_800B6C98, &D_801F9644);
        ApplyMatrix(&D_801F9644, &D_800B7398->unk38, &D_801F6C7C);
        D_800B73F8.vx = D_801F6C7C.vx + o->pos.vx;
        D_800B73F8.vy = D_801F6C7C.vy + o->pos.vy;
        D_800B73F8.vz = D_801F6C7C.vz + o->pos.vz;
    } else {
        func_80024F70(&o->rot, &o->ofs, &o->pos, &D_800B73F8);
    }
    if (o->unk246 != 1) {
        D_800B7408.vx = D_800B6E00.vx;
        D_800B7408.vy = D_800B6E00.vy;
        D_800B7408.vz = D_800B6E00.vz;
        if ((s16)func_800754C8(2)) {
            D_800B7408.vx += o->unk246 * 32;
        } else {
            D_800B7408.vx -= o->unk246 * 32;
        }
        D_800B7408.vy += 0x80 - func_800754C8(0x100);
        func_8005C678(&D_800B73F8, &D_800B7408, 0, NULL);
    } else {
        func_8005C678(&D_800B73F8, &D_800B6E00, o->unk13, D_800B6DE0);
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80053014);

typedef struct {
    u8 pad0[0x268];
    s16 unk268;
} Unk800532A4_Data;

typedef struct {
    u8 pad0[0x13];
    u8 unk13;
    u8 pad14[0x232];
    s16 unk246;
} Unk800532A4;

extern struct Task *volatile D_801F7548;
void func_80065E44(s16 id, void *pos);

void func_800532A4(Unk800532A4 *obj) {
    Unk800532A4_Data *d;

    if (D_801F7548 != NULL) {
        d = (Unk800532A4_Data *)D_801F7548->vals;
        func_80065E44(0x24, obj);
        if (obj->unk246 == 1) {
            d->unk268 = obj->unk13;
        }
    }
}

typedef struct {
    SVECTOR pos;
    s16 unk8;
    u8 padA[6];
    u8 unk10;
    u8 pad11;
    u8 unk12;
    u8 pad13[0x21];
    SVECTOR unk34;
    u8 pad3C[0x1A8];
    SVECTOR unk1E4;
    u8 pad1EC[0x14];
    struct Task *unk200;
    s32 unk204;
    s16 unk208;
    s16 unk20A;
    u8 pad20C[0xA];
    s16 unk216;
    s16 unk218;
    s16 unk21A;
} Unk800536A8;

void func_80053310(Unk800536A8 *p) {
    struct Task *t = p->unk200;
    Unk800536A8 *q;

    if (t != NULL) {
        if (p->unk204 == t->id) {
            q = (Unk800536A8 *)t->vals;
            if (q->unk8 != 0) {
                if (p->unk218 == -1) {
                    p->unk12 = 0;
                    p->unk216 = 1;
                } else {
                    p->unk10 = 0;
                    p->unk208 = p->unk21A;
                    p->unk20A = p->unk218;
                    func_80051048();
                }
            } else {
                p->pos.vx = q->pos.vx;
                p->pos.vy = q->pos.vy;
                p->pos.vz = q->pos.vz;
                p->unk34.vx = q->unk34.vx;
                p->unk34.vy = q->unk34.vy;
                p->unk34.vz = q->unk34.vz;
                func_80024F70(&p->unk34, &p->unk1E4, &p->pos, &p->pos);
            }
        } else {
            p->unk200 = NULL;
            p->unk204 = -1;
        }
    }
}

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

void func_80053404(Unk80053404 *p) {
    VECTOR v;
    s16 n;
    s32 dt;

    p->rot.vx += p->spin.vx;
    p->rot.vy += p->spin.vy;
    p->rot.vz += p->spin.vz;
    n = p->vel.vz;
    if (n > 0) {
        if (p->unk1BE == 0) {
            p->vel.vz = func_80035584((Anim *)p->anim);
        }
        func_80024F70(&p->rot, &p->vel, &p->pos, &p->pos);
    } else {
        func_80027898(&p->rot, &D_801F9644);
        ApplyMatrix(&D_801F9644, &p->vel, &v);
        dt = D_800B639E;
        p->pos.vx += dt * v.vx;
        p->pos.vy += dt * v.vy;
        p->pos.vz += dt * v.vz;
    }
    p->vel.vz = n;
    func_80053310((Unk800536A8 *)p);
}

typedef struct {
    u8 pad0[0x34];
    u8 unk34[8];
    u8 pad3C[2];
    u8 unk3E;
    u8 unk3F;
    u8 pad40[0x168];
    u8 unk1A8[0x62];
    s16 unk20A;
    s16 unk20C;
    u8 pad20E[8];
    s16 unk216;
    u8 pad218[0x36];
    s16 unk24E;
    u8 pad250[0x2F];
    u8 unk27F;
    u8 unk280;
    u8 unk281;
    u8 pad282[7];
    u8 unk289;
    u8 pad28A;
    u8 unk28B;
    u8 pad28C[6];
    u8 unk292;
    u8 pad293[3];
    u16 unk296;
    u8 pad298[6];
    s16 unk29E;
} Unk80054100;

void func_80053544(Unk80054100 *p) {
    if (D_800B7430 == 7 && (p->unk292 != 0 || p->unk281 == 2)) {
        p->unk24E = -1;
        p->unk296 = 0;
        return;
    }
    if (p->unk280 != 0) {
        if (p->unk27F < 4) {
            p->unk296++;
            if (p->unk296 > 300) {
                if (D_800B7430 == 7 && (p->unk292 != 0 || p->unk281 == 2)) {
                    p->unk24E = 0;
                    p->unk296 = 0;
                    return;
                }
                p->unk216 = 2;
            }
        } else {
            p->unk296 = 0;
        }
        if (p->unk27F == 6) {
            p->unk24E = -1;
        } else {
            p->unk24E = 0;
        }
        return;
    }
    if (p->unk27F == 6) {
        p->unk24E = -1;
        p->unk296 = 0;
    }
    if (p->unk24E != 0 && D_800B71C0 == 0x100) {
        if (p->unk27F == 1 || p->unk27F == 2 || p->unk27F == 4) {
            p->unk216 = 2;
            return;
        }
        p->unk296 = 0;
    }
}

extern s32 func_8004FAC4(void);
extern s32 func_8004FA04(void);
void func_80051048();

void func_800536A8(Unk800536A8 *p) {
    if ((s16)func_8004FAC4() != 0) {
        p->unk10 = 0;
        if (p->unk218 == -2) {
            return;
        }
        if (p->unk218 == -1) {
            p->unk216 = 1;
        }
        p->unk208 = p->unk21A;
        p->unk20A = p->unk218;
        func_80051048();
        p->unk218 = -2;
    }
    func_8004FA04();
}

typedef struct {
    u8 pad0[0x36];
    s16 unk36;
    u8 pad38[0x24A];
    u8 unk282;
} Unk8005371C;

void func_8005371C(Unk8005371C *p) {
    s16 a = func_80025254((Unk8002A35C *)&D_800B6E00, (Unk8002A35C *)p);

    if (p->unk282 == 2) {
        p->unk36 = func_800255BC(p->unk36, a, 0x60);
    } else {
        p->unk36 = func_800255BC(p->unk36, a, 0x20);
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80053794);

void func_80053544(Unk80054100 *obj);
void func_80051DD0();
void func_80051FD0();

void func_800538F4(Unk80054100 *p) {
    if (p->unk3F != 0) {
        p->unk3E = 0;
        func_800536A8((Unk800536A8 *)p);
        p->unk27F = func_80035A18(p, p->unk34, p->unk29E, p->unk28B, p->unk1A8);
        if (p->unk27F >= 4) {
            if (p->unk289 == 1) {
                func_80051DD0(p);
            }
            if (p->unk289 == 0) {
                func_80051FD0(p);
            }
        }
        func_8004FA04();
        func_80053544(p);
    }
    if (--p->unk20C <= 0) {
        p->unk20A++;
        func_80051048();
    }
}

typedef struct {
    u8 pad0[0x36];
    s16 unk36;
    u8 pad38[6];
    u8 unk3E;
    u8 pad3F[0x169];
    u8 unk1A8[0x14];
    u8 unk1BC;
    u8 pad1BD[0x37];
    s32 unk1F4;
    u8 pad1F8[0x12];
    s16 unk20A;
    s16 unk20C;
    u8 pad20E[0x54];
    u8 unk262[3];
    u8 pad265[0x1A];
    u8 unk27F;
    u8 pad280[2];
    u8 unk282;
    u8 pad283[6];
    u8 unk289;
    u8 pad28A;
    u8 unk28B;
    u8 pad28C[7];
    u8 unk293;
    u8 pad294[4];
    s16 unk298;
    u8 pad29A[4];
    s16 unk29E;
} Unk800539D0;

extern SVECTOR D_800B6624;
void func_80053794();

void func_800539D0(Unk800539D0 *p) {
    s16 i;

    p->unk3E = 0;
    p->unk1BC = 0;
    D_800B6624.vy = p->unk36 + p->unk298;
    if (p->unk1F4 == 0) {
        p->unk298 = func_800255BC(p->unk298, 0, 0x80);
    }
    if (p->unk293 != 0) {
        func_8004F844((SVECTOR *)p, &D_800B6624);
    }
    p->unk27F = func_80035A18(p, &D_800B6624, p->unk29E, p->unk28B, p->unk1A8);
    if (p->unk27F >= 4) {
        if (p->unk289 == 1) {
            func_80051DD0(p);
        }
        if (p->unk289 == 0) {
            func_80051FD0(p);
        }
    }
    func_80053544((Unk80054100 *)p);
    if (p->unk282 != 0) {
        func_8005371C((Unk8005371C *)p);
    }
    func_80053794(p);
    func_800536A8((Unk800536A8 *)p);
    func_80053404((Unk80053404 *)p);
    if (func_8003580C((Anim *)p->unk1A8) != 0) {
        i = 2;
        do {
            p->unk262[i] = 0;
        } while (i--);
        if (--p->unk20C == 0) {
            p->unk20A++;
            func_80051048();
        }
    }
    func_8004FA04();
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0x2E];
    SVECTOR rot;
    u8 pad3C[2];
    u8 unk3E;
    u8 pad3F;
    s32 unk40;
    u8 pad44[0x24];
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    u8 pad6E[0x1C];
    s16 unk8A;
    u8 pad8C[0x110];
    s32 unk19C;
    s16 unk1A0;
    u8 pad1A2[6];
    u8 unk1A8[0x14];
    u8 unk1BC;
    u8 pad1BD[0x1F];
    u8 unk1DC[8];
    u8 unk1E4[0x26];
    s16 unk20A;
    u8 pad20C[0x3E];
    s16 unk24A;
    u8 pad24C[0xC];
    s16 unk258[3];
    u8 pad25E[4];
    u8 unk262[3];
    u8 pad265[0x1A];
    u8 unk27F;
    u8 pad280[9];
    u8 unk289;
    u8 pad28A[9];
    u8 unk293;
    u8 pad294[0xA];
    s16 unk29E;
} Unk80053B58;

void func_80053310();
void func_80020AFC();
void func_8004F844();
void func_80053544();
void func_80053794();
void func_800536A8();
s16 func_8003580C();
void func_80051048();
extern s16 D_800B639E;

void func_80053B58(Unk80053B58 *o) {
    s16 i;

    func_80053310(o);
    o->unk3E = 0;
    o->unk1BC = 0;
    o->unk19C = o->unk40;
    func_80020AFC(&o->unk68, o->unk1DC);
    o->rot.vx = 0;
    o->rot.vz = 0;
    o->x = o->unk68;
    o->y = o->unk6A;
    o->z = o->unk6C;
    o->rot.vy = -o->unk8A;
    func_80024F70(&o->rot, (SVECTOR *)o->unk1E4, (SVECTOR *)o, (SVECTOR *)o);
    if (o->unk293) {
        func_8004F844(o, &o->rot);
    }
    o->unk27F = func_80035A18(o, &o->rot, o->unk29E, 0, o->unk1A8);
    if (o->unk27F >= 4) {
        if (o->unk289 == 1) {
            func_80051DD0(o);
        }
        if (o->unk289 == 0) {
            func_80051FD0(o);
        }
    }
    func_80053544(o);
    func_80053794(o);
    func_800536A8(o);
    if ((s16)func_8003580C(o->unk1A8)) {
        i = 3;
        while (i--) {
            if (o->unk258[i] != -1) {
                o->unk262[i] = 0;
            }
        }
    }
    o->unk40 += o->unk24A * D_800B639E;
    if (D_800B71B8[o->unk1A0].unk100 < o->unk40) {
        o->unk20A++;
        func_80051048();
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80053D44);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80053E20);

typedef struct {
    u8 pad0[0x36];
    s16 unk36;
    u8 pad38[8];
    s32 unk40;
    u8 pad44[0xA];
    s16 unk4E;
    u8 pad50[0x1BC];
    u16 unk20C;
    u8 pad20E[0x10];
    s16 unk21E;
    u8 pad220[0x4E];
    u8 unk26E[16];
} Unk800540A8;

void func_800540A8(Unk800540A8 *p) {
    s16 i;

    p->unk40 = 0;
    p->unk4E = 0;
    p->unk21E = p->unk20C & 0xF;
    p->unk36 += 0x800;
    i = 15;
    do {
        p->unk26E[i] = 0;
    } while (i--);
}

typedef struct {
    u8 pad0[0x216];
    s16 unk216;
} Unk800540F4;

void func_800540F4(Unk800540F4 *obj) {
    obj->unk216 = 2;
}

u8 func_80024864();
void func_80051048();

void func_80054100(Unk80054100 *obj) {
    obj->unk27F = func_80024864();
    func_80053544(obj);
    if (obj->unk20C-- < 0) {
        obj->unk20A++;
        func_80051048();
    }
}

extern s16 D_800B6BF0;

typedef struct {
    u8 pad0[0x291];
    u8 unk291;
} Unk8005415C;

void func_8005415C(Unk8005415C *p) {
    if (p->unk291) {
        D_800B6BF0--;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8005418C);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", jtbl_800886C4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B662C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6630);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6634);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6638);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B663C);

void func_8005418C(void);

void func_8005472C(void) {
    struct Task *t = D_800B6DE0;

    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_8005418C;
    }
    func_80051048();
}

typedef struct {
    SVECTOR pos;
    u8 pad8[8];
    u8 unk10;
    u8 pad11[0x23];
    SVECTOR rot;
    s16 unk3C;
    u8 unk3E;
    u8 pad3F[0x1A5];
    SVECTOR ofs;
    u8 pad1EC[0x1C];
    s16 unk208;
    s16 unk20A;
    s16 unk20C;
    u8 pad20E[0xA];
    s16 unk218;
    s16 unk21A;
    u8 pad21C[0x63];
    u8 unk27F;
    u8 pad280[0x12];
    u8 unk292;
    u8 unk293;
} Unk80054784;

extern u8 func_8001FB8C(s32 a, SVECTOR *b, SVECTOR *c, s32 d);
extern void func_80053D44(Unk80054784 *p);

void func_80054784(Unk80054784 *p) {
    p->unk3E = 0xFF;
    func_80053404((Unk80053404 *)p);
    func_80053D44(p);
    D_800B72E8.vx = p->pos.vx + p->ofs.vx;
    D_800B72E8.vy = p->pos.vy + p->ofs.vy;
    D_800B72E8.vz = p->pos.vz + p->ofs.vz;
    if (p->unk292 != 0) {
        p->unk27F = func_8001FB8C(D_801F9A5C[p->unk3C], &D_800B72E8, &p->rot, -1);
    } else {
        if (p->unk293 != 0) {
            func_8004F7DC((SVECTOR *)p, &p->rot);
        }
        p->unk27F = func_8001F90C((void *)D_801F9A5C[p->unk3C], &D_800B72E8, &p->rot, -1);
    }
    func_80053544((Unk80054100 *)p);
    if ((s16)func_8004FAC4() != 0) {
        p->unk10 = 0;
        if (p->unk218 != -1) {
            p->unk208 = p->unk21A;
            p->unk20A = p->unk218;
            p->unk218 = -1;
            func_80051048();
            return;
        }
    }
    if (--p->unk20C <= 0) {
        p->unk20A++;
        func_80051048();
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x2];
    s16 unk8;
    u8 padA[0x2];
    s32 unkC;
    u8 unk10;
    u8 pad11[0x1];
    u8 unk12;
    u8 unk13;
    u8 pad14[0x20];
    s16 unk34;
    s16 unk36;
    s16 unk38;
    u8 pad3A[0x2];
    s16 unk3C;
    u8 unk3E;
    u8 unk3F;
    u8 pad40[0x6];
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x2];
    s16 unk4E;
    s16 unk50;
    s16 unk52;
    u8 pad54[0x14E];
    s16 unk1A2;
    u8 pad1A4[0x4];
    Unk80035384 unk1A8;
    s16 unk1D4;
    s16 unk1D6;
    s16 unk1D8;
    u8 pad1DA[0xA];
    s16 unk1E4;
    s16 unk1E6;
    s16 unk1E8;
    u8 pad1EA[0x2];
    s16 unk1EC;
    s16 unk1EE;
    s16 unk1F0;
    u8 pad1F2[0x2];
    s32 unk1F4;
    u8 pad1F8[0x4];
    s32 unk1FC;
    s32 unk200;
    s32 unk204;
    s16 unk208;
    s16 unk20A;
    u8 pad20C[0x2];
    s16 unk20E;
    u8 pad210[0x6];
    s16 unk216;
    s16 unk218;
    u8 pad21A[0x6];
    s16 unk220;
    u8 pad222[0x4];
    s16 unk226;
    u8 pad228[0x4];
    s16 unk22C;
    s16 unk22E;
    u8 pad230[0x12];
    s16 unk242;
    s16 unk244;
    s16 unk246;
    s16 unk248;
    u8 pad24A[0x4];
    s16 unk24E;
    s16 unk250;
    s16 unk252;
    s16 unk254;
    s16 unk256;
    s16 unk258;
    s16 unk25A;
    u8 pad25C[0x2];
    s16 unk25E;
    u8 pad260[0x2];
    u8 unk262[3];
    u8 pad265[0x9];
    u8 unk26E[16];
    u8 unk27E;
    u8 unk27F;
    u8 unk280;
    u8 unk281;
    u8 unk282;
    u8 unk283;
    u8 unk284;
    u8 unk285;
    u8 unk286;
    u8 pad287[0x1];
    u8 unk288;
    u8 unk289;
    u8 pad28A[0x1];
    u8 unk28B;
    s16 unk28C;
    s16 unk28E;
    u8 unk290;
    u8 unk291;
    u8 unk292;
    u8 unk293;
    s16 unk294;
    s16 unk296;
    s16 unk298;
    u8 pad29A[0x2];
    s16 unk29C;
    s16 unk29E;
} Unk8005490C;
extern struct Task *D_801F7540[];
s32 func_800754C8(s32 n);

s32 func_8005490C(o, a, b, c, slot)
Unk800462F0_Obj *o;
s16 a;
s16 b;
s16 c;
s16 slot;
{
    Unk8003BA6C_Task *task;
    Unk8005490C *p;
    s16 i;

    if (D_801F7540[1] != NULL) {
        task = func_8007307C(func_8005472C, 3, 0x2A0);
        if (task == NULL) {
            return 0;
        }
        task->unk28 = 0;
        task->unk29 = 200;
        task->unk2A = 0;
        p = (Unk8005490C *)task->data;
        p->unk0 = o->x;
        p->unk2 = o->y;
        p->unk4 = o->z;
        p->unkC = 0x12345678;
        p->unk12 = 0;
        p->unk20E = -1;
        p->unk20A = 0;
        p->unk218 = -1;
        p->unk216 = 0;
        p->unk242 = slot;
        p->unk25E = -1;
        p->unk34 = 0;
        p->unk38 = 0;
        p->unk36 = a;
        p->unk1D4 = 0;
        p->unk1D6 = 0;
        p->unk1D8 = 0;
        p->unk208 = b;
        p->unk1A2 = 0;
        p->unk290 = 0;
        p->unk1E4 = 0;
        p->unk1E6 = 0;
        p->unk1E8 = 0;
        p->unk10 = 0;
        p->unk220 = 0;
        p->unk226 = c;
        p->unk22C = -1500;
        p->unk22E = 0;
        p->unk1EC = 0;
        p->unk1EE = 0;
        p->unk1F0 = 0;
        p->unk288 = 0;
        p->unk283 = 0;
        p->unk285 = 0;
        p->unk284 = 0;
        p->unk282 = 0xFF;
        p->unk3C = -1;
        p->unk13 = 1;
        p->unk1F4 = 0;
        p->unk246 = 1;
        p->unk248 = 1;
        p->unk1FC = 0x7FFF;
        p->unk244 = 1;
        p->unk286 = 0xFF;
        p->unk3E = 0;
        p->unk291 = 0;
        p->unk24E = 0;
        p->unk27F = 1;
        p->unk4E = 0;
        p->unk27E = 0;
        p->unk289 = 0xFF;
        p->unk3F = 0;
        p->unk281 = 0;
        p->unk250 = func_800754C8(0x8000);
        p->unk280 = 0;
        p->unk200 = 0;
        p->unk204 = -1;
        i = 2;
        do {
            p->unk262[i] = 0;
        } while (i--);
        p->unk252 = 0x27;
        p->unk258 = 0x37;
        p->unk254 = 0x27;
        p->unk25A = 0x37;
        p->unk256 = -1;
        p->unk292 = 0;
        p->unk28B = 1;
        p->unk28E = 0x64;
        p->unk28C = 0x64;
        p->unk293 = 0;
        p->unk294 = 0x400;
        p->unk296 = 0;
        p->unk298 = 0;
        p->unk8 = 0;
        p->unk29C = 5;
        p->unk29E = 0x1000;
        i = 15;
        do {
            p->unk26E[i] = 0;
        } while (i--);
        p->unk46 = D_800B67D0.x;
        p->unk48 = D_800B67D0.y;
        p->unk4A = D_800B67D0.z;
        p->unk4E = D_800B67D0.x;
        p->unk50 = D_800B67D0.y;
        p->unk52 = D_800B67D0.z;
        func_80035384(&p->unk1A8);
        func_80035448((Anim *)&p->unk1A8, 1, 0, 0, 0);
        func_8003580C((Anim *)&p->unk1A8);
        func_800351A4(&p->unk1A8);
        if (D_800B6F00->unkC != 0) {
            p->unk1A8.unk2A = func_800754C8(0x40) + 100;
            if ((s16)func_800754C8(2)) {
                p->unk1A8.unk28 = 0x800;
            } else {
                p->unk1A8.unk28 = 0x2000;
            }
            p->unk1A8.unk28 = func_800754C8(0x2000) + 0x800;
        }
        return (s32)task;
    }
    return 0;
}

typedef struct {
    u8 pad0[0x150];
    s16 unk150;
    s16 unk152;
    u32 unk154;
    u32 unk158;
    s16 unk15C;
    s16 unk15E;
} Unk80054C68;

extern s32 func_8005490C(Unk800462F0_Obj *o, s32 a, s32 b, s32 c, s32 i);

void func_80054C68(void) {
    u32 best;
    Unk80054C68 *v;
    s16 i;
    s32 id;

    if (D_801F7544 == NULL) {
        return;
    }
    v = (Unk80054C68 *)D_801F7544->vals;
    best = 0x3FFFFFFF;
    if (v->unk150 != 0) {
        i = 0xFF;
        do {
            if (D_800B6E70[i].unk16 != 0 && (id = D_800B6E70[i].unk14) == D_800B6C90 && D_800B6E70[i].unk12 != 0 && D_800B6E70[i].unk18 == 0) {
                if (D_800B6E70[i].unk8 < best) {
                    best = D_800B6E70[i].unk8;
                }
                if (D_800B6E70[i].unk8 <= v->unk158) {
                    v->unk15C = 10;
                    if (func_8005490C(&D_800B6E70[i], -D_800B6E70[i].unk1A, D_800B6E70[i].unk10, id, i)) {
                        D_800B6E70[i].unk18 = -1;
                    } else {
                        D_800B6E70[i].unk18 = 0;
                    }
                }
            }
        } while (i-- != 0);
        v->unk15C--;
        if (best != 0x3FFFFFFF && v->unk15C == 0) {
            v->unk158 = best + 1;
        }
        if ((best == 0x3FFFFFFF) & (v->unk15C < 0)) {
            v->unk15E = -1;
        }
    } else {
        i = 0xFF;
        do {
            if (D_800B6E70[i].unk16 != 0 && D_800B6E70[i].unk14 == D_800B6C90 && D_800B6E70[i].unk12 == 0 && D_800B6E70[i].unk18 == 0 && v->unk154 > D_800B6E70[i].unk8) {
                if (func_8005490C(&D_800B6E70[i], -D_800B6E70[i].unk1A, D_800B6E70[i].unk10, -1, i)) {
                    D_800B6E70[i].unk18 = -1;
                } else {
                    D_800B6E70[i].unk18 = 0;
                }
            }
        } while (i-- != 0);
        v->unk15C = 10;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80054F04);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80055298);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80055A30);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80055ED4);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80056178);

typedef struct {
    SVECTOR pos[8];
    s16 unk40[8];
    s16 unk50[8];
    s16 unk60[8];
    s16 unk70[8];
    s16 unk80[8];
    u8 unk90[8];
    s16 unk98[8];
    s16 unkA8[8];
    s16 unkB8[8];
} Unk800565F0;

void func_80056178(void);

void func_800565F0(SVECTOR *pos) {
    struct Task *t = func_8007307C(func_80056178, 0x10, 0xC8);
    Unk800565F0 *d;
    s16 i;
    s16 r;

    if (t != NULL) {
        d = (Unk800565F0 *)t->vals;
        i = 7;
        do {
            r = func_800754C8(0x1000);
            (d->pos + i)->vx = pos->vx;
            (d->pos + i)->vy = pos->vy;
            (d->pos + i)->vz = pos->vz;
            d->unk40[i] = func_80072734(1, 0x10, r);
            d->unk70[i] = 1;
            d->unk50[i] = func_800754C8(8) + 0x10;
            if (i & 1) {
                d->unk50[i] = -d->unk50[i];
            }
            d->unk80[i] = func_80072734(0x20, 0x10, r);
            d->unkB8[i] = func_80072734(0, 8, r);
            d->unk98[i] = func_80072734(0x80, 0, r);
            d->unk60[i] = func_800754C8(0x1000);
            d->unk90[i] = 0xFF;
            d->unkA8[i] = 0;
        } while (i--);
    }
}

typedef struct {
    SVECTOR pos[16];
    SVECTOR vel[16];
    SVECTOR origin;
    u8 pad108[8];
    SVECTOR dir;
    u8 unk118[16];
    s16 unk128;
    s16 unk12A;
    s16 unk12C;
    s16 unk12E;
    s16 unk130;
} Unk8005673C;

void func_8005673C(s16 i) {
    Unk8005673C *d = (Unk8005673C *)D_800B6DE0->vals;

    d->pos[i].vx = func_800754C8(8) - 4;
    d->pos[i].vy = func_800754C8(8) - 4;
    d->pos[i].vz = func_800754C8(8) - 4;
    d->vel[i].vx = -d->dir.vx >> 7;
    d->vel[i].vy = -d->dir.vy >> 7;
    d->vel[i].vz = -d->dir.vz >> 7;
    d->vel[i].vz = func_800754C8(16) + (s16)(d->vel[i].vz - 8);
    d->vel[i].vx = func_800754C8(16) + (s16)(d->vel[i].vx - 8);
    d->vel[i].vy = func_800754C8(16) + (s16)(d->vel[i].vy - 8);
    d->unk118[i] = 0xFF;
}

void func_80056844(s16 i) {
    Unk8005673C *d = (Unk8005673C *)D_800B6DE0->vals;
    s16 j;
    s16 dx, dy, dz;

    j = func_800754C8(0x10);
    if (d->unk118[i] != 0) {
        d->pos[j].vx = d->pos[i].vx;
        d->pos[j].vy = d->pos[i].vy;
        d->pos[j].vz = d->pos[i].vz;
        dx = func_800754C8(0x20) - 0x10;
        dy = func_800754C8(0x20) - 0x10;
        dz = func_800754C8(0x20) - 0x10;
        d->vel[j].vx = dx + d->vel[i].vx;
        d->vel[j].vy = dy + d->vel[i].vy;
        d->vel[j].vz = dz + d->vel[i].vz;
        d->vel[i].vx -= dx;
        d->vel[i].vy -= dy;
        d->vel[i].vz -= dz;
        d->unk118[j] = d->unk118[i];
    }
}

extern void LoadAverageShort12(SVECTOR *v0, SVECTOR *v1, s32 p0, s32 p1, SVECTOR *v2);
extern void SetDrawMode();
extern u16 D_8015EB9E;

void func_80056974(void) {
    Unk8005673C *d = (Unk8005673C *)D_800B6DE0->vals;
    LINE_G2 *prim = D_800B7140;
    LINE_G2 *p;
    LINE_G2 *t;
    s16 b;
    s16 i;

    if ((u8 *)prim - D_800B70A8 > 0xD6BF) {
        func_8007345C();
        return;
    }
    PushMatrix();
    d->unk12A = 0;
    D_800B72C0.vx = d->origin.vx - D_800B6E00.vx;
    D_800B72C0.vy = d->origin.vy - D_800B6E00.vy;
    D_800B72C0.vz = d->origin.vz - D_800B6E00.vz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    SetRotMatrix(&D_80169F78);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    D_800B6F30 = RotTransPers((SVECTOR *)&D_800B67D0, (s32 *)&prim->x1, &D_800B6A90, &D_800B7198);
    if (D_800B6F30 < 0x200 || D_800B6F30 > 0x1000 || (D_800B7198 & ~0x1FFF) != 0) {
        PopMatrix();
        func_8007345C();
        return;
    }
    D_800B6F30 -= 0x100;
    i = 15;
    p = prim;
    do {
        if (d->unk118[i] != 0) {
            b = d->unk118[i];
            b -= 8;
            if (b < 0) {
                d->unk118[i] = 0;
            } else {
                d->unk118[i] = b;
                RotTransPers(&d->pos[i], (s32 *)&prim->x0, &D_800B6A90, &D_800B7198);
                if (!(D_800B7198 & ~0x1FFF)) {
                    LoadAverageShort12(&d->pos[i], &d->vel[i], 0x1000, b * 16, &d->pos[i]);
                    d->vel[i].vy -= 2;
                    if (d->pos[i].vy < d->unk12C) {
                        d->vel[i].vy = func_800754C8(0x20);
                    }
                    RotTransPers(&d->pos[i], (s32 *)&prim->x1, &D_800B6A90, &D_800B7198);
                    if (!(D_800B7198 & ~0x1FFF)) {
                        SetLineG2(prim);
                        SetSemiTrans(prim, 1);
                        p->r0 = 0;
                        p->g0 = 0;
                        p->b0 = 0;
                        p->r1 = b;
                        p->g1 = b >> 1;
                        p->b1 = b >> 2;
                        t = p;
                        p++;
                        prim++;
                        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t);
                        d->unk12A = -1;
                    }
                }
            }
        }
    } while (i--);
    SetDrawMode(prim, 1, 1, D_8015EB9E, 0);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    D_800B7140 = (u8 *)prim + 0xC;
    func_80056844((s16)func_800754C8(0x10));
    func_80056844((s16)func_800754C8(0x10));
    if (d->unk128 != 0) {
        if (--d->unk128 == 0) {
            d->unk128 = func_800754C8(40) + 1;
            d->unk130 = func_800754C8(10) + 1;
        }
    }
    if (d->unk128 < d->unk130 && d->unk12E != 0) {
        func_8005673C((s16)func_800754C8(0x10));
        func_8005673C((s16)func_800754C8(0x10));
    }
    PopMatrix();
    if (d->unk12A == 0 && d->unk12E == 0) {
        func_8007345C();
    }
}

void func_8005673C(s16);
void func_80056974(void);

typedef struct {
    u8 pad0[0x128];
    s16 unk128;
    s16 unk12A;
    s16 unk12C;
    s16 pad12E;
    s16 unk130;
} Unk80056DD4;

void func_80056DD4(void) {
    s16 i = 15;
    Unk80056DD4 *p = (Unk80056DD4 *)D_800B6DE0->vals;

    do {
        func_8005673C(i);
    } while (i--);
    p->unk128 = 1;
    p->unk12A = 0;
    p->unk12C = -0x400;
    p->unk130 = 1;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80056974;
    }
}

typedef struct {
    u8 pad0[0x100];
    SVECTOR a;
    u8 pad108[8];
    SVECTOR b;
    u8 pad118[0x16];
    s16 unk12E;
} Unk80056E74;

void func_80056DD4(void);

void func_80056E74(SVECTOR *a, SVECTOR *b, s16 c) {
    struct Task *t = (struct Task *)func_8007307C(func_80056DD4, 0x10, 0x132);
    Unk80056E74 *d;

    if (t != NULL) {
        d = (Unk80056E74 *)t->vals;
        d->a.vx = a->vx;
        d->a.vy = a->vy;
        d->a.vz = a->vz;
        d->b.vx = b->vx;
        d->b.vy = b->vy;
        d->b.vz = b->vz;
        d->unk12E = c;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80056F14);

void func_80056F14(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk80057220_Entry;

typedef struct {
    Unk80057220_Entry a[30];
    Unk80057220_Entry b[90];
    s16 unk3C0;
} Unk80057220;

void func_80057220(void) {
    Unk80057220 *p = (Unk80057220 *)D_800B6DE0->vals;
    s16 i = 29;

    do {
        p->a[i].unk6 = 0;
        p->b[i].unk6 = 0;
    } while (i--);
    p->unk3C0 = 0;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80056F14;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80057298);

void func_80057298(void);

void func_80057660(void) {
    Unk80057220 *p = (Unk80057220 *)D_800B6DE0->vals;
    s16 i = 29;

    do {
        p->a[i].unk6 = 0;
        p->b[i].unk6 = 0;
    } while (i--);
    p->unk3C0 = 0;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80057298;
    }
}

void func_800576D8(SVECTOR *a, SVECTOR *b, SVECTOR *out) {
    out->vx = b->vx - a->vx;
    out->vy = b->vy - a->vy;
    out->vz = b->vz - a->vz;
    func_80025860(out);
}

void func_80057734(SVECTOR *out, SVECTOR *base, SVECTOR *dir, s16 n) {
    s16 k;

    k = func_800754C8(n);
    k += n;
    out->vx = base->vx + ((dir->vx * k) >> 12);
    out->vy = base->vy + ((dir->vy * k) >> 12);
    out->vz = base->vz + ((dir->vz * k) >> 12);
}

typedef struct {
    SVECTOR v0[30];
    SVECTOR v1[30];
    SVECTOR v2[30];
    SVECTOR v3[30];
    s16 unk3C0;
} Unk800577F8;

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 unk12;
} Unk800577F8_Face;

extern struct Task *D_801F7540[];

void func_800577F8(SVECTOR *pos, Unk800577F8_Face *f) {
    SVECTOR c;
    SVECTOR d0;
    SVECTOR d1;
    SVECTOR d2;
    SVECTOR d3;
    Unk800577F8 *p = (Unk800577F8 *)D_801F7540[3]->vals;
    s32 t;
    s16 n;

    if ((u32)D_801F7540[3] < 8) {
        return;
    }
    if ((f->unk10 / 60U) >> 6 == 6) {
        return;
    }
    t = f->unk12 & 0x3F;
    if (t == 0x1C) {
        return;
    }
    if (t == 0x1D) {
        return;
    }
    if (t == 0x32) {
        return;
    }
    if (t == 0x1E) {
        return;
    }
    if (t == 0x2D) {
        return;
    }
    c.vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
    c.vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
    c.vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    func_800576D8(&c, f->v[0], &d0);
    func_800576D8(&c, f->v[1], &d1);
    func_800576D8(&c, f->v[2], &d2);
    func_800576D8(&c, f->v[3], &d3);
    n = p->unk3C0;
    func_80057734(&p->v0[n], pos, &d0, 0x20);
    func_80057734(&p->v1[n], pos, &d1, 0x20);
    func_80057734(&p->v2[n], pos, &d2, 0x20);
    func_80057734(&p->v3[n], pos, &d3, 0x20);
    p->v0[n].pad = 0x30;
    p->v1[n].pad = 0;
    p->v2[n].pad = func_80025B40(p->unk3C0 - 4) % 30;
    p->unk3C0 = (p->unk3C0 + 1) % 30;
}

extern struct Task *D_801F7540[];

void func_80057AB0(SVECTOR *pos, Unk800577F8_Face *f) {
    SVECTOR c;
    SVECTOR r;
    SVECTOR d0;
    SVECTOR d1;
    SVECTOR d2;
    SVECTOR d3;
    SVECTOR *v[4];
    SVECTOR unused;
    Unk800577F8 *p = (Unk800577F8 *)D_801F7540[5]->vals;
    s32 y;
    s32 n;
    s32 len;
    s16 k;

    if ((u32)D_801F7540[5] < 8) {
        return;
    }
    if (D_800B7370->unk1788 == 0) {
        return;
    }
    c.vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
    c.vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
    c.vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    func_80024914(f->v[0], f->v[1], f->v[2], &D_800B73F8);
    if (D_800B73F8.vy > 4000) {
        return;
    }
    D_800B72E8.vx = c.vx;
    D_800B72E8.vy = c.vy;
    D_800B72E8.vz = c.vz;
    func_8003EB60(&D_800B72E8);
    y = D_800B72E8.vy;
    v[0] = f->v[0];
    v[1] = f->v[1];
    v[2] = f->v[2];
    v[3] = f->v[3];
    func_800325FC(v);
    n = func_80072734(0, 16, D_800B7370->unk1788);
    len = func_80072734(80, 150, D_800B7370->unk1788);
    while (--n != -1) {
        r.vx = c.vx + func_800754C8(1200) - 600;
        r.vy = c.vy + func_800754C8(1200) - 600;
        r.vz = c.vz + func_800754C8(1200) - 600;
        func_800576D8(&r, v[0], &d0);
        func_800576D8(&r, v[1], &d1);
        func_800576D8(&r, v[2], &d2);
        func_800576D8(&r, v[3], &d3);
        k = p->unk3C0;
        func_80057734(&p->v0[k], pos, &d0, len);
        func_80057734(&p->v1[k], pos, &d1, len);
        func_80057734(&p->v2[k], pos, &d2, len);
        func_80057734(&p->v3[k], pos, &d3, len);
        p->v1[k].pad = y;
        p->v0[k].pad = 180;
        p->v2[k].pad = func_800754C8(5) + 1;
        p->v3[k].pad = func_800754C8(3);
        p->unk3C0 = (p->unk3C0 + 1) % 30;
    }
}

typedef struct {
    SVECTOR pos;
    SVECTOR v[4];
    u8 u0, v0;
    u8 u1, v1;
    u8 u3, v3;
    u8 u2, v2;
    u16 tpage;
    u16 clut;
    SVECTOR rot;
    s16 drx, dry, drz;
    s16 pad42;
    s16 vx, vy, vz;
    s16 pad4A;
    s16 bounces;
    s16 floor;
} Unk80057E50_Piece;

typedef struct {
    Unk80057E50_Piece piece[4];
    u16 frame;
} Unk80057E50;

void func_80048B34(void *p, s32 a, s32 b, s32 c, s32 d);
void func_80065F3C(s16 id, void *pos);

void func_80057E50(void) {
    Unk80057E50 *d = (Unk80057E50 *)D_800B6DE0->vals;
    Unk80057E50_Piece *p;
    Unk80057E50_Piece *q;
    s16 visible = 0;
    s16 k;

    if ((u8 *)D_800B6B90 - D_800B6B28 > 0x1625F) {
        goto kill;
    }
    PushMatrix();
    q = &d->piece[d->frame = (d->frame + 1) & 3];
    if (q->vy < -0x3C && q->bounces < 2) {
        func_80048B34(q, 0x320, 0x190, 0x7D0, 3);
    }
    k = 4;
    while (k--) {
        p = &d->piece[k];
        if (p->bounces < 2) {
            D_800B72C0.vx = p->pos.vx - D_800B6E00.vx;
            D_800B72C0.vy = p->pos.vy - D_800B6E00.vy;
            D_800B72C0.vz = p->pos.vz - D_800B6E00.vz;
            ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
            func_8002702C(&p->rot, &D_801F9644);
            MulMatrix2(&D_80169F78, &D_801F9644);
            SetRotMatrix(&D_801F9644);
            func_80085EA0(&D_801F9644, &D_801C9980);
            SetTransMatrix(&D_801F9644);
            D_800B6F30 = RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198) - 0x20;
            if (D_800B6F30 > 8 && !(D_800B7198 & ~0x1FFF)) {
                ((POLY_FT4 *)D_800B6B90)->u0 = p->u0;
                ((POLY_FT4 *)D_800B6B90)->v0 = p->v0;
                ((POLY_FT4 *)D_800B6B90)->u1 = p->u1;
                ((POLY_FT4 *)D_800B6B90)->v1 = p->v1;
                ((POLY_FT4 *)D_800B6B90)->u3 = p->u3;
                ((POLY_FT4 *)D_800B6B90)->v3 = p->v3;
                ((POLY_FT4 *)D_800B6B90)->u2 = p->u2;
                ((POLY_FT4 *)D_800B6B90)->v2 = p->v2;
                D_800B6B90->clut = p->clut;
                visible = -1;
                D_800B6B90->tpage = p->tpage;
                D_800B6F30 -= 0x80;
                if (D_800B6F30 > 0) {
                    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
                }
            }
            p = &d->piece[k];
            p->pos.vy += p->vy * D_800B639E;
            p->pos.vx += p->vx * D_800B639E;
            p->pos.vz += p->vz * D_800B639E;
            if (p->pos.vy < p->floor) {
                p->vy = func_800754C8(0x30);
                p->vx = func_800754C8(0x30) - 0x18;
                p->vz = func_800754C8(0x30) - 0x18;
                p->drx = func_800754C8(0x100) - 0x80;
                p->dry = func_800754C8(0x100) - 0x80;
                p->drz = func_800754C8(0x100) - 0x80;
                p->pos.vy = p->floor;
                p->bounces++;
                if (k == 0) {
                    func_80065F3C(0x4A, d);
                }
            }
            d->piece[k].vy -= D_800B639E * 2;
            d->piece[k].rot.vx += d->piece[k].drx;
            d->piece[k].rot.vy += d->piece[k].dry;
            d->piece[k].rot.vz += d->piece[k].drz;
        }
    }
    PopMatrix();
    if (visible) {
        return;
    }
kill:
    func_8007345C();
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80058338);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6640);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6644);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B664C);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800589F4);

typedef struct {
    u8 pad0[8];
    s16 unk8;
} Unk80058DC4;

void func_800589F4(Unk80058DC4 *obj, s32 a, s32 b);
extern void func_8007345C(void);

void func_80058DC4(void) {
    Unk80058DC4 *obj = (Unk80058DC4 *)D_800B6DE0->vals;

    func_800589F4(obj, 0x400, 1);
    if (++obj->unk8 > 30) {
        func_8007345C();
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[2];
    s16 unk8;
} Unk80058E28;

void func_80058E28(SVECTOR *pos) {
    struct Task *t = (struct Task *)func_8007307C(func_80058DC4, 0x10, 0xA);
    Unk80058E28 *d;

    if (t != NULL) {
        d = (Unk80058E28 *)t->vals;
        d->unk8 = 0;
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
    }
}

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
} Unk800705A0_Src;

typedef struct {
    s16 x, y, z;
    u8 pad6[0xD];
    u8 unk13;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[0x18];
    SVECTOR rot;
    s16 unk3C;
    u8 pad3E[2];
    s32 unk40;
    s16 unk44;
    u8 pad46[0x10];
    s16 dx, dy, dz;
    u8 pad5C[2];
    s16 rx, ry;
    u8 pad62[0x1C6];
    s16 unk228;
    s16 unk22A;
} Unk80058E94;

typedef struct {
    u8 pad0[0x15C];
    s16 unk15C;
    u8 pad15E[0x10A];
    s16 unk268;
} Unk80058E94_T;

extern struct Task *D_801F7540[];
void func_800705A0(SVECTOR *pos, s32 b, s32 c, s32 d, s16 id, Unk800705A0_Src *src);

void func_80058E94(void) {
    Unk80058E94 *p = (Unk80058E94 *)D_800B6DE0->vals;
    Unk80058E94_T *t;
    SVECTOR v;
    s16 n;

    if ((u32)D_801F7540[2] < 8 || (u32)D_801F7540[1] < 8) {
        return;
    }
    t = (Unk80058E94_T *)D_801F7540[2]->vals;
    ((Unk80058E94_T *)D_801F7540[1]->vals)->unk15C = 10;
    v.vx = p->x;
    v.vz = p->z;
    v.vy = p->y + ((p->unk44 * p->unk22A) >> 12);
    if (func_8004FAC4()) {
        func_8003D570(5000);
        func_8003E210(&v, &p->rot, p->unk3C, 0, 0, 0);
        func_8003E210(&v, &p->rot, p->unk3C, 0, 0, 0);
        D_800B6BF0--;
        func_8007345C();
        return;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    p->unk14 = -200;
    p->unk18 = 400;
    p->unk16 = -200;
    p->unk1A = 400;
    func_800705A0(&v, 0x1000, 0x200, 0, -1, (Unk800705A0_Src *)D_800B6DE0);
    func_8001F90C((void *)D_801F9A5C[p->unk3C], &v, &p->rot, -1);
    func_80048DEC();
    n = D_800B639E;
    while (n--) {
        p->unk44 += p->unk228;
        p->unk228--;
        p->x += p->dx;
        p->y += p->dy;
        p->z += p->dz;
        p->rot.vx += p->rx;
        p->rot.vy += p->ry;
        if (--p->unk40 == 0) {
            t->unk268 = p->unk13;
            D_800B6BF0--;
            func_8007345C();
            return;
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80059118);

typedef struct {
    u8 pad0[0x12C];
    s16 unk12C;
} Unk80059394;

typedef struct {
    u8 pad0[0x368];
    s16 unk368;
} Unk80059394_Ctl;

extern struct Task *volatile D_801F7548;
extern void func_8005B9F0(Unk80059394 *p);

void func_80059394(void) {
    Unk80059394 *p = (Unk80059394 *)D_800B6DE0->vals;
    Unk80059394_Ctl *ctl;

    if ((u32)D_801F7548 >= 8) {
        ctl = (Unk80059394_Ctl *)D_801F7548->vals;
        func_8005B9F0(p);
        p->unk12C += D_800B639E * 100;
        if (p->unk12C > 0x1000) {
            ctl->unk368--;
            func_8007345C();
        }
    }
}

typedef struct {
    u8 pad0[0x124];
    SVECTOR pos;
    s16 unk12C;
    s16 unk12E;
    SVECTOR unk130;
    SVECTOR vel;
    s16 unk140;
    s16 unk142;
    u8 pad144[4];
    s16 unk148;
    s16 unk14A;
    s16 unk14C;
} Unk80059440;

extern void *D_801F9A68;
void func_80033518(SVECTOR *v);
void func_8005BFCC();

void func_80059440(void) {
    Unk80059440 *p = (Unk80059440 *)D_800B6DE0->vals;
    s16 n;

    if ((u32)D_801F7548 >= 8) {
        D_800B72E8.vx = p->pos.vx;
        D_800B72E8.vz = p->pos.vz;
        D_800B72E8.vy = p->pos.vy + (p->unk12E * p->unk14A >> 12);
        func_8001F90C(D_801F9A68, &D_800B72E8, &p->unk130, 0);
        func_8005BFCC(p, &D_800B72E8);
        func_8005B9F0((Unk80059394 *)p);
        n = D_800B639E;
        while (n--) {
            p->unk12E += p->unk148;
            p->unk148--;
            p->pos.vx += p->vel.vx;
            p->pos.vy += p->vel.vy;
            p->pos.vz += p->vel.vz;
            p->unk130.vx += p->unk140;
            p->unk130.vy += p->unk142;
            if (--p->unk12C == 0) {
                func_80033518(&p->pos);
                if (D_800B6DE0->func == D_800B7350) {
                    TRAP();
                } else {
                    D_800B6DE0->func = func_80059394;
                }
            }
        }
    }
}

typedef struct {
    u8 pad0[6];
    s16 unk6;
} Unk8005BF98Slot;

typedef struct {
    Unk8005BF98Slot slots[0x24];
    s16 unk120;
    s16 unk122;
} Unk8005BF98;

typedef struct {
    u8 pad0[0x23C];
    SVECTOR *unk23C;
    u8 pad240[0x4];
    Unk8002B728_Face *unk244;
    u8 pad248[0x120];
    s16 unk368;
} Unk800595DC;
extern struct Task *D_801F7540[];
extern Unk8002B728_Face *D_800B642C;
extern s16 D_800B6C58;
extern s32 D_800B7200;
void func_80065D58(s16 arg);
void func_8005BF98(Unk8005BF98 *p, s16 v);

s32 func_800595DC(void) {
    SVECTOR n;
    SVECTOR pos;
    SVECTOR *v;
    Unk800595DC *t;
    Unk80059440 *p;
    Unk8002B728_Face *f;
    Unk8003BA6C_Task *task;
    s32 d;

    if ((u32)D_801F7540[2] >= 8) {
        t = (Unk800595DC *)D_801F7540[2]->vals;
        if (t->unk23C == NULL && t->unk244 == NULL) {
            return 0;
        }
        D_800B642C = NULL;
        v = t->unk23C;
        if (v != NULL) {
            pos.vx = v->vx;
            pos.vy = v->vy;
            pos.vz = v->vz;
        } else {
            f = t->unk244;
            D_800B642C = f;
            func_80024914(f->v[0], f->v[1], f->v[2], &n);
            if (n.vy >= -0xBFF) {
                func_8003E6F4((Unk8004D4A0 *)f, &D_800B72E8);
                f = func_8003EB60(&D_800B72E8);
                if (f == NULL) {
                    f = t->unk244;
                }
            }
            func_8003E6F4((Unk8004D4A0 *)f, &pos);
        }
        d = func_80077398((Unk8002A35C *)&D_800B6E00, (Unk8002A35C *)&pos);
        if (d < 0x670) {
            func_8003D51C(0x15);
            return 0;
        }
        D_800B7200 = d;
        task = func_8007307C(func_80059440, 3, 0x152);
        if (task == NULL) {
            return 0;
        }
        if (--D_800B6C58 == 0) {
            func_80065D58(6);
            D_800B6C58 = func_800754C8(3) + 3;
        }
        p = (Unk80059440 *)task->data;
        p->pos.vx = pos.vx;
        p->pos.vy = pos.vy;
        p->pos.vz = pos.vz;
        func_8005BF98((Unk8005BF98 *)p, -1);
        d /= 100;
        t->unk368++;
        p->unk130.vx = 0;
        p->unk130.vy = 0;
        p->unk130.vz = 0;
        if (d == 0) {
            d = 2;
        }
        p->vel.vx = (p->pos.vx - D_800B6E00.vx) / d;
        p->vel.vy = (p->pos.vy - D_800B6E00.vy) / d;
        p->vel.vz = (p->pos.vz - D_800B6E00.vz) / d;
        p->pos.vx = D_800B6E00.vx;
        p->pos.vy = D_800B6E00.vy;
        p->pos.vz = D_800B6E00.vz;
        p->unk148 = d >> 1;
        p->unk14C = (p->unk148 + 1) * (p->unk148 / 2);
        p->unk12E = 0;
        p->unk140 = func_800754C8(0x80) - 0x40;
        p->unk142 = func_800754C8(0x80) - 0x40;
        p->unk12C = d - 2;
        p->unk14A = 0x2000;
        return -1;
    }
}

typedef struct {
    u8 pad0[8];
    SVECTOR v[1];
} Unk80059978;

extern SVECTOR D_800B6644;

void func_80059978(Unk80059978 *p, s16 i) {
    SVECTOR a = D_800B6644;
    SVECTOR b = D_800B6644;
    s16 d;

    p->v[i].vx = func_800754C8(6000) - 3000;
    p->v[i].vz = func_800754C8(6000) - 3000;
    d = func_80077398((Unk8002A35C *)&D_800B6E00, (Unk8002A35C *)&p->v[i]);
    p->v[i].vy = D_800B6E00.vy + d / 4;
    p->v[i].pad = func_800754C8(16) + 16;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80059A68);

typedef struct {
    SVECTOR pos;
    SVECTOR v[120];
} Unk80059CF8;

void func_80059A68(void);

void func_80059CF8(SVECTOR *pos) {
    Unk8003BA6C_Task *t;
    Unk80059CF8 *d;
    s16 i;

    t = func_8007307C(func_80059A68, 0x10, 0x3C8);
    if (t != NULL) {
        i = 119;
        d = (Unk80059CF8 *)t->data;
        d->pos.vx = pos->vx;
        d->pos.vy = pos->vy;
        d->pos.vz = pos->vz;
        func_8003EB60(&d->pos);
        do {
            func_80059978((Unk80059978 *)d, i);
            d->v[i].vy = func_800754C8(d->v[i].vy);
        } while (i--);
    }
}

void func_800669A0(s16 v);

void func_80059DAC(void) {
    struct Task *t = D_800B6DE0;

    if (t->unk16 <= 0) {
        D_8015EB3C.unk4 = 0x3FFF;
        D_8015EB3C.unk0 = 0;
        D_8015EB3C.unk10 = 0x100;
        D_8015EB3C.unk2 = 0;
        D_8015EB3C.unk6 = 0x400;
        D_8015EB3C.unk14 = 5;
        D_8015EB3C.unk8 = 50;
        func_80066B70(&D_8015EB3C, (s32)func_800669A0);
        D_8015EB3C.unk0 = 0x1000;
        D_8015EB3C.unk10 = -0x100;
        D_8015EB3C.unk14 = 7;
        D_8015EB3C.unk8 = 50;
        func_80066B70(&D_8015EB3C, (s32)func_800669A0);
    } else {
        t->unk16 -= D_800B639E;
        t->unk14 += D_800B639E * 100;
        if (t->unk14 <= 0x1000) {
            return;
        }
    }
    func_8007345C();
}

void func_80059EE8(s16 n) {
    s16 *d = (s16 *)D_801F7548->vals;

    d[0x1C6] = 1;
    d[0x1C1] += n * 60;
}

extern s16 D_800B6CC0;
void func_8003D570(s32 arg);

void func_80059F20(void) {
    func_8003D570(4000);
    D_800B6CC0++;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80059F58);

extern s16 D_800B6E58;

void func_80059FE0(void) {
    func_8003D570(2000);
    D_800B6E58++;
}

extern s16 D_801F7808;
extern Unk8005A018 D_801F7818;
extern s16 D_801F7838;
extern s16 D_800B73E8;

void func_8005A018(s16 id, s16 arg) {
    Unk8005A018 *p;

    if (id == 2) {
        p = &D_801F7818;
        if (D_801F7838 != 0) {
            D_801F7838 = 1;
        }
    } else {
        p = &D_801F77E8[0];
        if (id != D_800B73E8) {
            D_801F7808 = 1;
        } else {
            D_801F7808 = 0;
        }
    }
    p->unk22 = -1;
    p->unk2C = id;
    p->unk2E = arg;
    p->unk1E = 1;
}

void func_8005A0A4(s16 a) {
    Unk8005A018 *p = &D_801F77E8[0];

    p->unk2C = p->unk24;
    if (a == D_800B7290) {
        if (p->unk1E == 2) {
            p->unk2C = p->unk24;
            p->unk22 = -1;
            p->unk1E = 1;
            p->unk2E = p->unk2A;
            if (p->unk20 == 3) {
                p->unk20 = 1;
            }
        }
    } else if (a != 1 || p->unk24 != 4) {
        if (a == -1) {
            p->unk2E = p->unk2A;
        } else {
            p->unk2E = a;
        }
        p->unk1E = 1;
        if (p->unk20 != 0) {
            p->unk20 = 1;
        }
    }
}

extern s16 D_801F780C;
extern s16 D_801F7808;
extern s16 D_801F7814;
extern s16 D_801F7816;
extern s16 D_801F7806;

void func_8005A1A0(s16 a, s16 b) {
    if (D_801F780C == a) {
        D_801F7814 = D_801F780C;
        D_801F7816 = b;
        D_801F7806 = 1;
        if (D_801F7808 == 3) {
            D_801F7808 = 1;
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8005A1FC);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[0xC];
} Unk80096A8C;

extern Unk80096A8C D_80096A8C[];
extern char *D_80096FC4[];
extern char *D_80096FE8[];
extern s16 D_800B7080;
extern char D_800B632C[];
extern char D_800B634C[];
extern char D_800B6354[];
extern char D_800B6324[];
extern char D_80093958[];
extern char D_800B664C[];
extern char *func_80078980(char *);

char *func_8005A2F0(s16 type) {
    switch (D_80096A8C[type].unk6) {
    case 0:
        D_800B7080 = 0;
        return func_80078980(D_80096FC4[D_80096A8C[type].unk2]);
    case 1:
        if (D_80096A8C[type].unk4 == -1) {
            return func_80078980(D_80096FE8[0]);
        }
        return func_80078980(D_80096FE8[D_80096A8C[type].unk4]);
    case 2:
        if (D_80096A8C[type].unk4 == -1) {
            return func_80078980(D_80096FE8[0]);
        }
        return func_80078980(D_80096FE8[D_80096A8C[type].unk4]);
    case 5:
        return func_80078980(D_800B632C);
    case 3:
        return func_80078980(D_800B634C);
    case 4:
        return func_80078980(D_800B6354);
    case 6:
        return func_80078980(D_800B6324);
    case 7:
        return func_80078980(D_80093958);
    }
    return D_800B664C;
}


typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xC];
    u8 unk12;
    u8 pad13[0x21];
    SVECTOR unk34;
    s16 unk3C;
    u8 pad3E[0x6];
    s16 unk44;
    u8 pad46[0x1D8];
    s16 unk21E;
    u8 pad220[0xC];
    s16 unk22C;
    u8 pad22E[0x51];
    u8 unk27F;
    u8 pad280[0x16];
    u16 unk296;
} Unk8005A4CC;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 type;
    u8 pad6[14];
} Unk8005A4CC_Tab;

extern struct Task *D_801F7540[];
extern Unk8005A4CC_Tab D_80096A8E[];
void func_80059F58(void);
void func_8005A1FC(void);

void func_8005A4CC(void) {
    Unk8005A4CC *p = (Unk8005A4CC *)D_800B6DE0->vals;
    SVECTOR pos;
    DVECTOR sxy;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    pos.vx = p->unk0;
    if (p->unk44 < 0x140) {
        pos.vy = p->unk2 + p->unk44 + 0x100;
    } else {
        pos.vy = p->unk2 + 0x240;
    }
    pos.vz = p->unk4;
    p->unk44 = func_80025570(p->unk44, 0x400, D_800B639E * 2);
    p->unk34.vy += D_800B639E * 16;
    func_80053D44((Unk80054784 *)p);
    func_80048DEC();
    p->unk27F = func_8001F90C((void *)D_801F9A5C[p->unk3C], &pos, &p->unk34, -1);
    func_800474F0(&pos, p->unk22C, 0x400, -1, 0);
    if (p->unk27F < 4) {
        p->unk296++;
        if (p->unk296 > 60) {
            func_8007345C();
            return;
        }
    } else {
        p->unk296 = 0;
    }
    func_8003E8A4(&pos, &sxy.vx);
    if (p->unk44 < 800) {
        if (D_800B6CC8 & 8) {
            func_80076478(sxy.vx, sxy.vy, func_8005A2F0(p->unk21E), 0x600, 0x300, D_800B63E0, D_800B63E0);
        }
    } else if (D_800B63A8 & 1) {
        func_80076478(sxy.vx, sxy.vy, func_8005A2F0(p->unk21E), 0x600, 0x300, D_800B63E0, D_800B63E0);
    } else {
        func_80076478(sxy.vx, sxy.vy, func_8005A2F0(p->unk21E), 0x600, 0x300, D_800B63E8, D_800B63E8);
    }
    p->unk22C = func_80025570(p->unk22C, 0x1000, D_800B639E * 160);
    if (p->unk44 == 0x400) {
        func_8003E210(&pos, &p->unk34, p->unk3C, 0, 0, 0);
        func_8007345C();
        return;
    }
    if (func_8004FAC4() == 0) {
        return;
    }
    if (p->unk12 != 0) {
        func_8003E210(&pos, &p->unk34, p->unk3C, 0, 0, 0);
        func_8007345C();
        return;
    }
    if (p->unk44 <= 20) {
        return;
    }
    D_800B6C60[0] = 0;
    D_800B6C60[1] = 0;
    func_80072F2C(func_80059DAC, 0);
    switch (D_80096A8E[p->unk21E].type) {
    case 0:
        D_800B7080 = 0;
        if (D_80096A8E[p->unk21E].unk0 == 2) {
            func_8005A018(1, 0);
        }
        func_8005A018(D_80096A8E[p->unk21E].unk0, D_80096A8E[p->unk21E].unk2);
        break;
    case 1:
        func_8005A0A4(D_80096A8E[p->unk21E].unk2);
        break;
    case 2:
        func_8005A1A0(D_80096A8E[p->unk21E].unk0, D_80096A8E[p->unk21E].unk2);
        break;
    case 5:
        func_80059F58();
        break;
    case 3:
        func_80059FE0();
        break;
    case 4:
        func_80059F20();
        break;
    case 6:
        func_80059EE8(D_80096A8E[p->unk21E].unk0);
        break;
    case 7:
        func_8005A018(4, 3);
        break;
    }
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8005A1FC;
    }
}

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088824);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088834);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088848);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088858);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088868);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_8008887C);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088888);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088898);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800888A8);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800888B4);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800888C0);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800888D0);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800888DC);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800888E8);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800888F4);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_8008890C);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088918);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088924);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088930);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_8008893C);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088948);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088954);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088964);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088970);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088984);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088990);

Unk8002B728_Face *func_8003EB60(SVECTOR *);
void func_8005A4CC(void);

typedef struct {
    u8 pad0[0x40];
    s32 unk40;
    s16 unk44;
} Unk8005A9B0;

void func_8005A9B0(void) {
    Unk8005A9B0 *p = (Unk8005A9B0 *)D_800B6DE0->vals;

    if (--p->unk40 < 0) {
        p->unk44 = 0;
        func_8003EB60(p);
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8005A4CC;
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8005AA2C);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8005ABB8);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8005AFD0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6650);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6658);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8005B9F0);

typedef struct {
    u8 pad0[0x40];
    u8 unk40[0x14A];
    s16 unk18A;
    u8 pad18C[0x10];
    s16 unk19C;
} Unk8005BE40_Obj;

typedef struct {
    u8 pad0[0x36A];
    s16 unk36A;
} Unk8005BE40_Owner;

void func_80048B34(void *p, s32 a, s32 b, s32 c, s32 d);

void func_8005BE40(void) {
    Unk8005BE40_Obj *o;
    Unk8005BE40_Owner *w;
    SVECTOR unused;
    SVECTOR v;
    s16 a;
    s16 b;
    s16 c;

    o = (Unk8005BE40_Obj *)D_800B6DE0->vals;
    if ((u32)D_801F7548 < 8) {
        return;
    }
    w = (Unk8005BE40_Owner *)D_801F7548->vals;
    a = func_80072734(2000, 0x1068, o->unk18A);
    b = func_80072734(2000, 0x1068, o->unk18A);
    c = v.vx + func_80072734(2000, 0x1068, o->unk18A);
    if (o->unk19C == -1) {
        func_80048B34(o, a, b, c, 2);
    }
    o->unk18A += D_800B639E * 100;
    func_800589F4((Unk80058DC4 *)o, a, 1);
    func_8005B9F0((Unk80059394 *)o->unk40);
    if (o->unk18A > 0x1000) {
        if (o->unk19C == -1) {
            w->unk36A--;
        }
        func_8007345C();
    }
}

void func_8005BF98(Unk8005BF98 *p, s16 v) {
    s16 i = 0x17;

    do {
        p->slots[i].unk6 = -1;
    } while (i--);
    p->unk122 = v;
    p->unk120 = 0;
}

typedef struct {
    SVECTOR pts[24];
    s16 unkC0[24];
    s16 unkF0[24];
    s16 idx;
} Unk8005BFCC;

void func_8005BFCC(Unk8005BFCC *p, SVECTOR *v) {
    p->idx = (p->idx + 1) % 24;
    p->pts[p->idx].vx = v->vx;
    p->pts[p->idx].vy = v->vy;
    p->pts[p->idx].vz = v->vz;
    p->pts[p->idx].pad = 0x80;
    p->unkC0[p->idx] = func_800754C8(0x1000);
    p->unkF0[p->idx] = func_800754C8(200) - 100;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8005C0AC);

void func_800669A0(s16 v);

void func_8005C5C0(void) {
    D_8015EB3C.unk0 = 0x1000;
    D_8015EB3C.unk10 = -0x66;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0x3FFF;
    D_8015EB3C.unk12 = -0xCC;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk14 = -10;
    D_8015EB3C.unk8 = 0x21;
    func_80066B70(&D_8015EB3C, (s32)func_800669A0);
    D_8015EB3C.unk0 = 0;
    D_8015EB3C.unk10 = 0x66;
    D_8015EB3C.unk14 = -8;
    func_80066B70(&D_8015EB3C, (s32)func_800669A0);
}

typedef struct {
    u8 pad0[0x36A];
    s16 unk36A;
} Unk8005C678_T;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
    u8 unk10;
    u8 pad11[0x3];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[0x18];
    SVECTOR unk34;
    s16 unk3C;
    u8 unk3E;
    u8 pad3F[0x1];
    Unk8005BF98 unk40;
    SVECTOR unk164;
    SVECTOR unk16C;
    s16 unk174;
    s16 unk176;
    u8 pad178[0x8];
    s16 unk180;
    s16 unk182;
    s16 unk184;
    s16 unk186;
    s16 unk188;
    s16 unk18A;
    s16 unk18C;
    s16 unk18E[3];
    s16 unk194[3];
    s16 unk19A;
    s16 unk19C;
    u8 pad19E[0x2];
    struct Task *unk1A0;
    s32 unk1A4;
    s16 unk1A8;
    s16 unk1AA;
} Unk8005C678;
extern struct Task *D_801F7540[];
extern s16 D_800B6BF0;
void func_8005C0AC(void);

s32 func_8005C678(SVECTOR *a, SVECTOR *b, s32 c, struct Task *owner) {
    SVECTOR unused;
    SVECTOR v = { -512, 0, 0 };
    Unk8005C678_T *t;
    Unk8005C678 *p;
    Unk8003BA6C_Task *task;
    s16 type = c;
    s32 d;
    s32 i;

    if ((u32)D_801F7540[2] < 8) {
        return 0;
    }
    t = (Unk8005C678_T *)D_801F7540[2]->vals;
    d = func_80025634(a, b);
    if ((s16)c == -1 && d < 0x670) {
        func_8003D51C(0x15);
        return 0;
    }
    task = func_8007307C(func_8005C0AC, 3, 0x1AC);
    if (task == NULL) {
        return 0;
    }
    func_8005C5C0();
    p = (Unk8005C678 *)task->data;
    p->unk1AA = 0;
    p->unk1A0 = owner;
    if (owner != NULL) {
        p->unk1A4 = owner->id;
    }
    if (type == -1) {
        if (--D_800B6C58 == 0) {
            func_80065D58(6);
            D_800B6C58 = func_800754C8(3) + 3;
        }
    }
    p->unk0 = a->vx;
    p->unk2 = a->vy;
    p->unk4 = a->vz;
    p->unk3C = 4;
    p->unk10 = 0;
    p->unk14 = -200;
    p->unk18 = 400;
    p->unk16 = -200;
    p->unk1A = 400;
    p->unk34.vx = D_800B6E90.vx;
    p->unk34.vy = D_800B6E90.vy;
    p->unk34.vz = 0;
    p->unk19C = type;
    p->unk3E = 0;
    if (type == -1) {
        d /= 96;
        t->unk36A++;
        p->unk182 = func_800754C8(0x1770) - 0x800;
        p->unk184 = func_800754C8(0x2000) - 0x1000;
        p->unk186 = func_800754C8(0x2000) - 0x1000;
    } else {
        if (type == -2) {
            d = func_80025634(a, b) / 96;
        } else {
            d = func_80025634(a, b) / 32;
        }
        p->unk1AA = -1;
        D_800B6BF0++;
        p->unk182 = func_800754C8(0xBB8) - 0x418;
        p->unk184 = func_800754C8(0x1060) - 0x830;
        p->unk186 = func_800754C8(0x1448) - 0x830;
    }
    if (d == 0) {
        d = 4;
    }
    p->unk16C.vx = (b->vx - a->vx) / d;
    p->unk16C.vy = (b->vy - a->vy) / d;
    p->unk16C.vz = (b->vz - a->vz) / d;
    p->unk164.vx = p->unk0;
    p->unk164.vy = p->unk2;
    p->unk164.vz = p->unk4;
    p->unk18C = 0;
    p->unk180 = d >> 1;
    p->unk188 = (p->unk180 + 1) * (p->unk180 / 2);
    p->unk174 = func_800754C8(0x80) - 0x40;
    p->unk176 = func_800754C8(0x80) - 0x40;
    p->unk1A8 = p->unk18A = d - 2;
    p->unk40.unk120 = 0;
    p->unk19A = 4;
    i = 2;
    do {
        p->unk18E[i] = func_800754C8(0x1000);
        if (type == -1) {
            p->unk194[i] = func_800754C8(0x140) - 0xA0;
        } else {
            p->unk194[i] = func_800754C8(0x40) - 0x20;
        }
    } while (i--);
    func_8005BF98(&p->unk40, -1);
    return -1;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6668);

s16 D_800B6670 = 0;
s16 D_800B6672 = 0x1000;

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6674);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B667C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6684);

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
    s16 unk148[32];
    s16 rotB[32];
    s16 spin[32];
    s16 unk208;
    s16 pad20A[3];
    Unk8002A35C ground;
} Unk8005D0E0_Data;

extern s16 D_800B71C0;

void func_8005CB50(void) {
    Unk8005D0E0_Data *d = (Unk8005D0E0_Data *)D_800B6DE0->vals;
    POLY_FT4 *prim = D_800B7140;
    POLY_FT4 *p;
    s16 sxy[2];
    s16 gxy[2];
    s32 otz;
    s16 z;
    s16 shade;
    s16 size;
    s16 a;
    s16 r;
    s16 b;
    s32 dx;
    s32 dy;
    s16 s;
    s16 c;
    s16 i;

    if ((u8 *)prim - D_800B70A8 > 0xD2FF) {
        func_8007345C();
        return;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    RotTransPers((SVECTOR *)&d->ground, (s32 *)gxy, &D_800B6A90, &D_800B7198);
    otz = RotTransPers((SVECTOR *)d, (s32 *)sxy, &D_800B6A90, &D_800B7198);
    D_800B6F30 = otz;
    d->unk208 += 12;
    if (d->unk208 > 0x280) {
        func_8007345C();
        return;
    }
    z = D_800B6F30;
    if (z < 400) {
        z = 400;
    }
    if (otz < 0x100) {
        return;
    }
    if (otz > 6000) {
        return;
    }
    if (D_800B7198 & 0xFFFFE000) {
        return;
    }
    D_800B6F30 = otz - 0x100;
    shade = 0x80;
    if (d->unk208 > 0x180) {
        shade = (u32)(0x280 - d->unk208) >> 1;
    }
    shade >>= 2;
    p = prim;
    i = func_8002470C(0x20, 8);
    while (i--) {
        size = (d->velY[i] * D_800B71C0) / z;
        a = d->rotA[i];
        r = d->size[i];
        dx = (D_800982E4[a & 0xFFF] * r * 4) >> 16;
        dy = (D_800982E4[(a + 0x400) & 0xFFF] * r * 4) >> 16;
        p->x0 = (dx * D_800B71C0) / z + sxy[0];
        p->y0 = (dy * D_800B71C0) / z + sxy[1];
        b = d->rotB[i];
        s = (D_800982E4[b & 0xFFF] * size) >> 12;
        c = (D_800982E4[(b + 0x400) & 0xFFF] * size) >> 12;
        s = func_80024790(s, 0x100);
        c = func_80024790(c, 0x100);
        d->rotB[i] += d->spin[i];
        p->x1 = s + p->x0;
        p->y1 = c + p->y0;
        p->x2 = p->x0 - s;
        p->y2 = p->y0 - c;
        p->x3 = c + p->x0;
        p->y3 = p->y0 - s;
        p->x0 = p->x0 - c;
        p->y0 = s + p->y0;
        if (p->y0 > gxy[1]) {
            p->y0 = gxy[1] + ((p->y0 - gxy[1]) >> 3);
        }
        if (p->y1 > gxy[1]) {
            p->y1 = gxy[1] + ((p->y1 - gxy[1]) >> 3);
        }
        if (p->y2 > gxy[1]) {
            p->y2 = gxy[1] + ((p->y2 - gxy[1]) >> 3);
        }
        if (p->y3 > gxy[1]) {
            p->y3 = gxy[1] + ((p->y3 - gxy[1]) >> 3);
        }
        *(u32 *)&p->u0 = *(u32 *)&D_8015EB78[7];
        *(u32 *)&p->u1 = ((u32 *)&D_8015EB78[7])[9];
        *(u16 *)&p->u2 = ((u16 *)&D_8015EB78[7])[4];
        *(u16 *)&p->u3 = ((u16 *)&D_8015EB78[7])[6];
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        p->r0 = shade;
        p->g0 = shade;
        p->b0 = shade;
        SetSemiTrans(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), p++);
        prim++;
        d->size[i] += d->life[i];
        if (d->life[i] != 0 && d->unk208 > 0x180) {
            d->life[i]--;
        }
    }
    D_800B7140 = prim;
}

extern void func_8005CB50();
extern s32 D_800B6434;
void func_800658EC(s16 id);
void func_80065C10(s16 arg);

void func_8005D0E0(Unk8002A35C *pos) {
    Unk8003BA6C_Task *t;
    Unk8005D0E0_Data *d;
    s16 i;

    t = func_8007307C(func_8005CB50, 3, 0x218);
    if (t == NULL) {
        return;
    }
    d = (Unk8005D0E0_Data *)t->data;
    d->unk208 = 0;
    d->x = pos->x;
    d->y = pos->y;
    d->z = pos->z;
    i = 31;
    D_800B6434 = 0x3FFF;
    do {
        d->size[i] = func_800754C8(0x20) + 0x40;
        d->rotA[i] = func_800754C8(0x1000);
        d->rotB[i] = func_800754C8(0x1000);
        d->spin[i] = func_800754C8(0x40) - 0x20;
        d->life[i] = func_800754C8(6) + 5;
        d->velX[i] = func_800754C8(0x40) - 0x20;
        d->velY[i] = func_800754C8(0x80) + 0x10;
    } while (i--);
    d->ground.x = pos->x;
    d->ground.y = pos->y;
    d->ground.z = pos->z;
    func_8003EB60(&d->ground);
    if (d->ground.y > pos->y - 0x100) {
        d->ground.y -= 0x200;
    }
    func_800658EC(0x40);
    func_80065C10(0x3F);
}

typedef struct {
    SVECTOR origin;
    SVECTOR pts[32];
    s16 unk108;
} Unk8005D2DC;

void func_8005D24C(s16 i) {
    Unk8005D2DC *d = (Unk8005D2DC *)D_800B6DE0->vals;

    d->pts[i].vy = func_800754C8(240) + 50;
    d->pts[i].vy = func_800754C8(160);
    d->pts[i].vx = func_800754C8(0x800) - 0x400;
    d->pts[i].vz = func_800754C8(0x800) - 0x400;
    func_80025860(&d->pts[i]);
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
} TILE_1;

extern void SetTile1(TILE_1 *p);
void func_8005D24C(s16);

void func_8005D2DC(void) {
    Unk8005D2DC *d = (Unk8005D2DC *)D_800B6DE0->vals;
    TILE_1 *t = D_800B7140;
    s32 sxy;
    s16 i;

    if ((u8 *)t - D_800B70A8 > 0xD67F) {
        return;
    }
    SetRotMatrix(&D_80169F78);
    func_80085EA0(&D_801F9644, &D_80093A3C);
    SetTransMatrix(&D_801F9644);
    RotTransPers(&d->origin, &sxy, &D_800B6A90, &D_800B7198);
    i = 31;
    do {
        RotTransPers(&d->pts[i], (s32 *)&t->x0, &D_800B6A90, &D_800B7198);
        if (D_800B7198 & ~0x1FFF) {
            func_8005D24C(i);
        } else {
            SetTile1(t);
            t->r0 = 0x40;
            t->g0 = 0x40;
            t->b0 = 0x80;
            AddPrim(D_800B7018 + 0x3FE, t++);
        }
    } while (i--);
    D_800B7140 = t;
    if (--d->unk108 < 0) {
        d->unk108 = 20;
        func_8005D24C((s16)func_800754C8(0x20));
    }
}

void func_8005D24C(s16);
void func_8005D2DC(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x102];
    s16 unk108;
} Unk8005D474;

void func_8005D474(void) {
    Unk8005D474 *p = (Unk8005D474 *)D_800B6DE0->vals;
    s16 i = 31;

    p->unk0 = 0x1002;
    p->unk2 = 0xD90;
    p->unk4 = -0x2000;
    p->unk108 = 0;
    do {
        func_8005D24C(i);
    } while (i--);
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8005D2DC;
    }
}

void func_8005D510(SVECTOR *v, s16 a, s16 b) {
    s16 n;

    if (v != (SVECTOR *)-1) {
        n = ((s16)(func_80025998(v) - b) << 2) / (a - b);
        if (n < 0) {
            n = 0;
        }
        if (n >= 4) {
            n = 3;
        }
        v->pad = n;
    }
}

s16 func_8005D5D8(SVECTOR *v) {
    if (v == (SVECTOR *)-1) {
        return -1;
    }
    return func_80025998(v);
}

extern s16 D_800B6670;
extern s16 D_800B6672;

#define DEPTH_RANGE(vp)                 \
    n = func_8005D5D8(vp);              \
    if (n != -1) {                      \
        if (n < D_800B6672) {           \
            D_800B6672 = n;             \
        }                               \
        if (D_800B6670 < n) {           \
            D_800B6670 = n;             \
        }                               \
    }

void func_8005D608(Unk8005D608 *m) {
    Unk80020030_Prim *p;
    s16 n;

    if (m != NULL) {
        D_800B6670 = 0;
        D_800B6672 = 0x1000;
        for (p = m->prims; p->unk14 != 0; p++) {
            DEPTH_RANGE(p->v[0]);
            DEPTH_RANGE(p->v[1]);
            DEPTH_RANGE(p->v[2]);
            DEPTH_RANGE(p->v[3]);
        }
        for (p = m->prims; p->unk14 != 0; p++) {
            func_8005D510(p->v[0], D_800B6670, D_800B6672);
            func_8005D510(p->v[1], D_800B6670, D_800B6672);
            func_8005D510(p->v[2], D_800B6670, D_800B6672);
            func_8005D510(p->v[3], D_800B6670, D_800B6672);
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8005D82C);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8005DF50);

typedef struct {
    SVECTOR pos;
    u8 pad8[4];
    SVECTOR v[9][5];
} Unk8005E250;

s16 func_8005E250(Unk8005E250 *obj, s16 dstep, s16 step, s16 y) {
    s16 i;
    s16 j;
    s16 k;
    s16 r;
    s16 prev;
    s32 x;
    s32 z;

    for (i = 0; i < 5; i++) {
        r = i * 250 + 0x80;
        j = 8;
        do {
            k = j;
            if (j == 8) {
                k = 0;
            }
            k *= 2;
            r -= 0x20;
            x = D_800982E4[(k * 0x200) & 0xFFF] * r;
            z = D_800982E4[(k * 0x200 + 0x400) & 0xFFF] * r;
            obj->v[j][i].vx = (x >> 12) + obj->pos.vx;
            obj->v[j][i].vz = (z >> 12) + obj->pos.vz;
            obj->v[j][i].vy = y + func_800754C8(0x40);
        } while (j-- != 0);
        prev = y;
        y -= step;
        step += dstep;
    }
    return prev;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8005E3EC);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 unk8;
    u8 padA[0x16C];
    s16 unk176;
    s16 unk178;
    s16 unk17A;
    s16 unk17C;
    s16 unk17E;
} Unk8005E6F4;

extern void func_8005E3EC();
extern void func_80066168(s16 voice);

void func_8005E6F4(Unk80048064 *f) {
    struct Task *t = (struct Task *)func_8007307C(func_8005E3EC, 0x10, 0x180);
    Unk8005E6F4 *d;

    if (t == NULL) {
        return;
    }
    d = (Unk8005E6F4 *)t->vals;
    func_8003E6F4((Unk8004D4A0 *)f, &D_800B72E8);
    d->x = D_800B72E8.vx;
    d->y = D_800B72E8.vy;
    d->z = D_800B72E8.vz;
    d->unk17E = 0;
    d->unk17A = d->y;
    func_8003EB60(&D_800B72E8);
    d->unk17C = D_800B72E8.vy;
    d->unk176 = -1;
    d->unk178 = 0x40;
    func_8005E250((Unk8005E250 *)d, 0x40, 0x40, d->unk17A);
    d->unk8 = 0;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = 0x35;
    D_8015EB3C.task = t;
    D_8015EB3C.id = t->id;
    D_8015EB3C.unk24 = 1;
    func_80066B70(&D_8015EB3C, (s32)func_80066168);
}

int func_8005E828(int a, int b, int c) {
    int t;

    if (b <= 0) {
        t = (b * c) >> 12;
    } else {
        t = b >> 2;
    }
    return a + t;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8005E84C);

typedef struct {
    SVECTOR origin;
    SVECTOR pos[12];
    s16 unk68;
    s32 unk6C[12];
    s32 unk9C[12];
    s16 unkCC[12];
    s16 unkE4[12];
    s16 unkFC[12];
    s16 unk114[12];
    u8 pad12C[0x30];
    s16 unk15C[12];
    s16 unk174;
} Unk8005EDB8;

void func_8005E84C();

void func_8005EDB8(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8005EDB8 *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = func_8007307C(func_8005E84C, 0x10, 0x17C);
    if (task == NULL) {
        return;
    }
    i = 11;
    d = (Unk8005EDB8 *)task->data;
    d->origin.vx = pos->vx;
    d->origin.vy = pos->vy;
    d->origin.vz = pos->vz;
    d->unk174 = 0x1000;
    do {
        if (i < 4) {
            t = func_800754C8(0x400);
        } else {
            t = func_800754C8(3000) + 0x400;
        }
        d->unk9C[i] = func_80072734(0x1000, 0x1000, t);
        d->unkCC[i] = func_80072734(1500, 0x200, t);
        d->unk15C[i] = func_80072734(0x20, 8, t);
        d->unk6C[i] = func_80072734(80, 120, t);
        ang = i * 0x155;
        r = func_80072734(0, 500, t);
        d->pos[i].vx = pos->vx + ((D_800982E4[ang] * r) >> 12);
        d->pos[i].vy = pos->vy;
        d->pos[i].vz = pos->vz + ((D_800982E4[(ang + 0x400) & 0xFFF] * r) >> 12);
        d->unkE4[i] = func_800754C8(800) + 100;
        d->unkFC[i] = func_800754C8(8) + 16;
        d->unk114[i] = 10;
        if ((s16)func_800754C8(2)) {
            d->unkFC[i] = -d->unkFC[i];
        }
    } while (i--);
    d->unk68 = 0xFF;
}

extern void StartPAD(void);
extern void StartCARD(void);
extern void _bu_init(void);
extern void _card_auto(long val);
extern long D_800B6F60;
extern long D_800B6F68;
extern long D_800B6F70;
extern long D_800B6F78;
extern long D_800B7098;
extern long D_800B70A0;
extern long D_800B70B0;
extern long D_800B70C0;

void func_8005F00C(void) {
    StopPAD();
    func_8001EB30();
    func_8007FD1C();
    D_800B6F60 = OpenEvent(0xF4000001, 0x0004, 0x2000, NULL);
    D_800B6F68 = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    D_800B6F70 = OpenEvent(0xF4000001, 0x0100, 0x2000, NULL);
    D_800B6F78 = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    D_800B7098 = OpenEvent(0xF0000011, 0x0004, 0x2000, NULL);
    D_800B70A0 = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    D_800B70B0 = OpenEvent(0xF0000011, 0x0100, 0x2000, NULL);
    D_800B70C0 = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    EnableEvent(D_800B6F60);
    EnableEvent(D_800B6F68);
    EnableEvent(D_800B6F70);
    EnableEvent(D_800B6F78);
    EnableEvent(D_800B7098);
    EnableEvent(D_800B70A0);
    EnableEvent(D_800B70B0);
    EnableEvent(D_800B70C0);
    StartCARD();
    func_8007FFB4();
    _bu_init();
    _card_auto(0);
    StartPAD();
    func_8001EA84();
}

extern long D_800B6F60;
extern long D_800B6F68;
extern long D_800B6F70;
extern long D_800B6F78;

s32 func_8005F1EC(void) {
    while (1) {
        if (TestEvent(D_800B6F60) == 1) {
            return 0;
        }
        if (TestEvent(D_800B6F68) == 1) {
            return 1;
        }
        if (TestEvent(D_800B6F70) == 1) {
            return 2;
        }
        if (TestEvent(D_800B6F78) == 1) {
            return 3;
        }
    }
}

s32 func_8005F26C(s16 chan) {
    if (_card_info(chan) == 0) {
        return 2;
    }
    return func_8005F1EC();
}

extern s32 D_8009739C[];

s32 func_8005F2A0(s32 i) {
    return D_8009739C[i];
}

extern s32 D_80097368[];

s32 func_8005F2BC(s32 i) {
    return D_80097368[i];
}

typedef struct {
    char name[8];
    s32 chan;
} McPort;

struct DIRENTRY {
    char name[20];
    s32 attr;
    s32 size;
    struct DIRENTRY *next;
    s32 head;
    char system[4];
};

extern McPort D_80097350[2];
extern char D_801F92B8[][16];
extern char *strcpy(char *, const char *);
extern char *strcat(char *, char *);
extern struct DIRENTRY *firstfile(char *name, struct DIRENTRY *dir);
extern struct DIRENTRY *nextfile(struct DIRENTRY *dir);

void func_8005F2D8(s16 port) {
    struct DIRENTRY de;
    char path[128];
    s16 n = 0;

    strcpy(path, D_80097350[port].name);
    strcat(path, ":*");
    if (firstfile(path, &de) != NULL) {
        do {
            strcpy(D_801F92B8[n], de.name);
            D_801F92B8[n][12] = 0;
            n++;
        } while (nextfile(&de) != NULL);
    }
    D_801F92B8[n][0] = 0;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6690);

extern char D_800B6690[];
char *func_8005F4E4(s16 n);
extern char *strcat(char *, char *);

void func_8005F3B0(char *name, s16 n) {
    char buf[128];

    strcpy(buf, func_8005F4E4(n));
    strcat(buf, D_800B6690);
    strcat(buf, name);
    delete(buf);
}

u8 func_8005F40C(u8 *p, s32 n) {
    u8 sum = 0;

    while (n--) {
        sum ^= *p++;
    }
    return sum;
}

s16 func_8005F440(u8 *p, s32 n, u8 *out) {
    u8 *q = p;
    s32 i = 0;

    while (n > 0x400) {
        out[i] = func_8005F40C(q, 0x400);
        i++;
        n -= 0x400;
        q += 0x400;
    }
    if (n > 0) {
        out[i] = func_8005F40C(q, n);
        i++;
    }
    return i;
}

extern char D_800888F4[];

char *func_8005F4E4(s16 n) {
    s32 st[2];
    s32 a;
    s32 b;

    st[0] = func_8005F26C(D_80097350[0].chan);
    st[1] = func_8005F26C(D_80097350[1].chan);
    a = func_8005F2A0(st[0]);
    b = func_8005F2A0(st[1]);
    printf(D_800888F4, a, b);
    if (n < 2) {
        if (n >= 0) {
            if (st[n] == 0 || st[n] == 3) {
                return D_80097350[n].name;
            }
            return NULL;
        }
    }
    if (st[0] == 0 || st[0] == 3) {
        return D_80097350[0].name;
    }
    if (st[1] == 0 || st[1] == 3) {
        return D_80097350[1].name;
    }
    return NULL;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8005F604);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6694);

typedef struct {
    s32 size;
    u8 sum[0xFC];
} SaveHeader;

extern u8 D_801F90A8[];
extern s32 D_800B7360;
s16 func_8005F440(u8 *p, s32 n, u8 *out);

s32 func_8005FBB0(char *name, u8 *dst, s16 slot) {
    char path[128];
    u8 sum[32];
    SaveHeader hdr;
    char *dir;
    s32 fd;
    s32 size;
    s16 n;
    s16 i;

    dir = func_8005F4E4(slot);
    if (dir == NULL) {
        return 1;
    }
    strcpy(path, dir);
    strcat(path, D_800B6690);
    strcat(path, name);
    fd = open(path, 1);
    if (fd < 0) {
        return 3;
    }
    D_800B72F0 = read(fd, D_801F90A8, 0x200);
    if (D_800B72F0 != 0x200) {
        close(fd);
        return 6;
    }
    D_800B72F0 = read(fd, &hdr, 0x100);
    if (D_800B72F0 != 0x100) {
        close(fd);
        return 8;
    }
    size = hdr.size;
    D_800B7360 = size;
    size += 0x80;
    D_800B72F0 = read(fd, dst, size);
    if (D_800B72F0 != size) {
        close(fd);
        return 7;
    }
    close(fd);
    n = func_8005F440(dst, D_800B7360, sum);
    for (i = 0; i < n; i++) {
        if (sum[i] != hdr.sum[i]) {
            return 12;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8005FD68);

typedef struct {
    s16 x, y, z;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk8006007C;

extern void func_8005FD68(void);

void func_8006007C(SVECTOR *pos) {
    struct Task *t = (struct Task *)func_8007307C(func_8005FD68, 0x10, 0x16);
    Unk8006007C *p;

    if (t != NULL) {
        p = (Unk8006007C *)t->vals;
        p->x = pos->vx;
        p->y = pos->vy;
        p->z = pos->vz;
        p->unkA = func_800754C8(8) + 16;
        p->unk8 = func_800754C8(8) - 4;
        p->unkC = func_800754C8(8) - 4;
        p->unk10 = 0;
        p->unk12 = func_800754C8(128) - 64;
        p->unk14 = 20;
    }
}

extern VECTOR D_801F6C7C;
extern SVECTOR D_800B6C98;
extern MATRIX D_801F9644;
extern Unk800B7398 *D_800B7398;
extern SVECTOR D_800B72E8;
extern MATRIX *func_8002702C(SVECTOR *r, MATRIX *m);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);

void func_80060130(SVECTOR *pos) {
    func_8002702C(&D_800B6C98, &D_801F9644);
    ApplyMatrix(&D_801F9644, &D_800B7398->unk38, &D_801F6C7C);
    D_800B72E8.vx = D_801F6C7C.vx + pos->vx;
    D_800B72E8.vy = D_801F6C7C.vy + pos->vy;
    D_800B72E8.vz = D_801F6C7C.vz + pos->vz;
    func_8006007C(&D_800B72E8);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800601E4);

typedef struct {
    SVECTOR unk0;
    SVECTOR unk8;
    SVECTOR unk10;
    SVECTOR unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    void *unk28;
    struct Task *unk2C;
    s32 unk30;
    s32 unk34;
    struct Task *unk38;
    s32 unk3C;
} Unk80060AEC;

void func_800601E4();

void func_80060AEC(SVECTOR *pos, SVECTOR *vel, struct Task *owner, s32 arg3, s16 arg4, s16 arg5, struct Task *arg6) {
    struct Task *t = (struct Task *)func_8007307C(func_800601E4, 3, 0x40);
    Unk80060AEC *d;

    if (t != NULL) {
        d = (Unk80060AEC *)t->vals;
        if (owner != NULL) {
            void *v = owner->vals;

            d->unk2C = owner;
            d->unk28 = v;
            d->unk30 = owner->id;
        } else {
            d->unk28 = NULL;
        }
        d->unk38 = arg6;
        if (arg6 != NULL) {
            d->unk3C = arg6->id;
        }
        d->unk26 = arg5;
        if (arg5 != -1) {
            d->unk20 = 1;
        } else {
            d->unk20 = 0;
        }
        d->unk22 = (arg5 > 0) ? 100 : 0xFF;
        d->unk34 = arg3;
        d->unk24 = arg4;
        d->unk8.vx = pos->vx;
        d->unk8.vy = pos->vy;
        d->unk8.vz = pos->vz;
        d->unk18.vx = pos->vx;
        d->unk18.vy = pos->vy;
        d->unk18.vz = pos->vz;
        d->unk10.vx = vel->vx;
        d->unk10.vy = vel->vy;
        d->unk10.vz = vel->vz;
        d->unk0.vx = pos->vx;
        d->unk0.vy = pos->vy;
        d->unk0.vz = pos->vz;
        d->unk0.vx += d->unk10.vx * 8;
        d->unk0.vy += d->unk10.vy * 8;
        d->unk0.vz += d->unk10.vz * 8;
        d->unk8.vx -= d->unk10.vx * 3;
        d->unk8.vy -= d->unk10.vy * 3;
        d->unk8.vz -= d->unk10.vz * 3;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80060CFC);

typedef struct {
    SVECTOR pts[20];
    SVECTOR vel[20];
    s16 unk140[20];
    s16 unk168[20];
    s16 unk190;
    s16 unk192;
    s16 unk194[20];
    s16 unk1BC[20];
    s32 unk1E4;
    s32 unk1E8;
} Unk80061130;

extern SVECTOR D_800B669C;
void func_80060CFC(void);

void func_80061130(SVECTOR *pos, SVECTOR *rot, s32 a, s32 b, s16 c) {
    struct Task *t;
    Unk80061130 *p;
    SVECTOR v;
    SVECTOR dir;
    s16 i;
    s16 k;

    t = func_8007307C(func_80060CFC, 3, 0x1F0);
    v = D_800B669C;
    if (t == NULL) {
        return;
    }
    p = (Unk80061130 *)t->vals;
    p->unk192 = 0xFF;
    p->unk1E4 = a;
    p->unk1E8 = b;
    p->unk190 = c;
    func_80025004(rot, &v, (SVECTOR *)&D_800B67D0, &dir);
    i = 19;
    do {
        (p->pts + i)->vx = pos->vx;
        (p->pts + i)->vy = pos->vy;
        (p->pts + i)->vz = pos->vz;
        func_800754C8(0x1000);
        (p->pts + i)->vx = pos->vx;
        (p->pts + i)->vy = pos->vy;
        (p->pts + i)->vz = pos->vz;
        k = 0x1000 - i * 0x98;
        p->vel[i].vx = (dir.vx * k) >> 12;
        p->vel[i].vy = (dir.vy * k) >> 12;
        p->vel[i].vz = (dir.vz * k) >> 12;
        p->unk194[i] = c;
        p->unk1BC[i] = (k * 25) >> 8;
        p->unk140[i] = func_800754C8(0x1000);
        p->unk168[i] = 8;
    } while (i--);
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B669C);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80061314);

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR start;
    u8 pad18[0xF8];
    s16 unk110;
    u8 pad112[0x3E];
    s16 unk150;
    u8 pad152[0x3E];
    s16 unk190;
    u8 pad192[0x3E];
    s16 unk1D0;
    s16 unk1D2;
    s16 unk1D4;
    u8 pad1D6[8];
    s16 unk1DE;
    s16 unk1E0;
    s16 unk1E2;
    void *unk1E4;
    s32 unk1E8;
    struct Task *unk1EC;
    s32 unk1F0;
} Unk800618D0;

extern void func_80061314();

void func_800618D0(SVECTOR *pos, SVECTOR *rot, struct Task *owner, s32 a3, s16 a4) {
    Unk8003BA6C_Task *t = func_8007307C(func_80061314, 3, 0x1F4);
    SVECTOR v = {0, 0, 100};
    Unk800618D0 *d;

    if (t == NULL) {
        return;
    }
    d = (Unk800618D0 *)t->data;
    d->unk1E0 = 0xFF;
    if (owner != NULL) {
        d->unk1E4 = owner->vals;
        d->unk1EC = owner;
        d->unk1F0 = owner->id;
    } else {
        d->unk1E4 = NULL;
    }
    d->unk1E8 = a3;
    if (d->unk1E4 == NULL && a3 == 0) {
        d->unk1E2 = -1;
    } else {
        d->unk1E2 = a4;
    }
    func_80025004(rot, &v, (SVECTOR *)&D_800B67D0, &d->rot);
    d->start.vx = pos->vx;
    d->start.vy = pos->vy;
    d->start.vz = pos->vz;
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    d->unk110 = d->unk1D2;
    d->unk150 = 0x20;
    d->unk190 = 0x80;
    d->unk1D4 = -1;
    d->unk1D0 = 1;
    d->unk1DE = 1;
}



INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B66AC);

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
    s16 unk208;
    s16 pad20A;
    s16 unk20C;
    s16 unk20E;
} Unk80061F6C_Data;

extern s16 D_800B71C0;
extern s16 D_800B639E;
void func_80048B34(void *p, s32 a, s32 b, s32 c, s32 d);

void func_80061A44(void) {
    Unk80061F6C_Data *d = (Unk80061F6C_Data *)D_800B6DE0->vals;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    s16 sxy[2];
    s32 otz;
    s32 shade;
    s16 z;
    s16 size;
    s16 a;
    s16 b;
    s16 r;
    u16 *tex;
    s32 dx;
    s32 dy;
    s32 s;
    s32 c;
    s16 i;
    s16 t;

    t = d->unk20C + 0x20;
    d->unk20C = t;
    if (d->unk208 < 0x200) {
        if (d->unk20E != 0) {
            func_80048B34(d, t * 2, t * 2, t * 4, 1);
        }
        func_800589F4((Unk80058DC4 *)d, t, 2);
    }
    prim = D_800B7140;
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    otz = RotTransPers((SVECTOR *)d, (s32 *)sxy, &D_800B6A90, &D_800B7198);
    D_800B6F30 = otz;
    d->unk208 += 0x20;
    z = D_800B6F30;
    if (d->unk208 > 0x280) {
        func_8007345C();
        return;
    }
    if (otz > 0x40 && !(D_800B7198 & 0xFFFFE000) && (u8 *)D_800B7140 - D_800B70A8 < 0xD580) {
        D_800B6F30 = otz - 0x40;
        shade = 0x80;
        if (d->unk208 > 0x180) {
            shade = (u32)(0x280 - d->unk208) >> 1;
        }
        i = 15;
        p = prim;
        do {
            size = (d->velY[i] * D_800B71C0) / z;
            if (size > 0x40) {
                size = 0x40;
            }
            a = d->rotA[i];
            r = d->size[i];
            dx = (D_800982E4[a & 0xFFF] * r * 4) >> 16;
            dy = (D_800982E4[(a + 0x400) & 0xFFF] * r * 4) >> 16;
            p->x0 = (dx * D_800B71C0) / D_800B6F30 + sxy[0];
            p->y0 = (dy * D_800B71C0) / D_800B6F30 + sxy[1];
            b = d->rotB[i];
            s = (D_800982E4[b & 0xFFF] * size) >> 12;
            c = (D_800982E4[(b + 0x400) & 0xFFF] * size) >> 12;
            d->rotB[i] += d->spin[i];
            tex = (u16 *)&D_8015EB78[7];
            *(u32 *)&p->u0 = *(u32 *)tex;
            p->x1 = s + p->x0;
            p->y1 = c + p->y0;
            p->x2 = p->x0 - s;
            p->y2 = p->y0 - c;
            p->x3 = c + p->x0;
            p->y3 = p->y0 - s;
            p->x0 = p->x0 - c;
            p->y0 = s + p->y0;
            *(u32 *)&p->u1 = ((u32 *)tex)[9];
            *(u16 *)&p->u2 = tex[4];
            *(u16 *)&p->u3 = tex[6];
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            p->r0 = shade;
            p->g0 = shade;
            p->b0 = shade;
            SetSemiTrans(prim, 1);
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), p++);
            prim++;
            d->size[i] += d->life[i] * D_800B639E;
            d->velY[i] += d->velZ[i] * D_800B639E;
            if (d->life[i] != 0 && d->unk208 > 0x180) {
                d->life[i]--;
            }
        } while (i--);
        D_800B7140 = prim;
    }
}

typedef struct {
    u8 pad0[0x24E];
    s16 unk24E;
    s16 unk250;
    s16 unk252;
} Unk80061F6C_Owner;

extern void func_80061A44();
extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);
extern struct Task *volatile D_801F7548;
extern s32 D_800B6434;
void func_800658EC(s16 id);

void func_80061F6C(Unk8002A35C *pos, s16 arg1) {
    struct Task *t;
    Unk80061F6C_Data *d;
    Unk80061F6C_Owner *o;
    s16 i;

    t = (struct Task *)func_8007307C(func_80061A44, 3, 0x218);
    o = (Unk80061F6C_Owner *)D_801F7548->vals;
    if (D_801F7548 != NULL && t != NULL) {
        d = (Unk80061F6C_Data *)t->vals;
        d->unk208 = 0;
        d->unk20C = 0x140;
        d->unk20E = arg1;
        d->x = pos->x;
        d->y = pos->y;
        d->z = pos->z;
        i = 15;
        D_800B6434 = 0x305F;
        do {
            d->size[i] = func_800754C8(0x10) + 0x10;
            d->rotA[i] = func_800754C8(0x1000);
            d->rotB[i] = func_800754C8(0x1000);
            d->spin[i] = func_800754C8(0x40) - 0x20;
            d->life[i] = func_800754C8(4) + 6;
            d->velX[i] = func_800754C8(0x40) - 0x20;
            d->velY[i] = func_800754C8(0x30) + 0x20;
            d->velZ[i] = func_800754C8(2) + 1;
        } while (i--);
        o->unk24E = func_800754C8(0x30) - 0x18;
        o->unk250 = func_800754C8(0x30) - 0x18;
        o->unk252 = func_800754C8(0x30) - 0x18;
        func_800658EC(0x3E);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x9A];
    SVECTOR unkA0;
    u8 padA8[0xEA];
    s16 unk192;
    u8 pad194[0x58];
    s16 unk1EC;
} Unk800621F0;

extern s16 D_800B639E;
void func_80048B34(void *p, s32 a, s32 b, s32 c, s32 d);
extern void func_8007345C(void);

void func_800620F8(void) {
    Unk800621F0 *p = (Unk800621F0 *)D_800B6DE0->vals;
    s16 n = D_800B639E;

    while (n--) {
        func_80048B34(p, p->unk1EC, p->unk1EC >> 1, 0x800, 1);
        p->unk0 += p->unkA0.vx;
        p->unk2 += p->unkA0.vy;
        p->unk4 += p->unkA0.vz;
        func_800589F4((Unk80058DC4 *)p, p->unk1EC / 2, 4);
        p->unk1EC += 0x20;
        p->unk192--;
    }
    if (p->unk192 < 0) {
        func_8007345C();
    }
}

extern SVECTOR D_800B66AC;
void func_800620F8(void);

void func_800621F0(Unk8002A35C *pos) {
    struct Task *t;
    Unk800621F0 *p;
    SVECTOR v;
    SVECTOR unused;
    SVECTOR out;

    t = func_8007307C(func_800620F8, 3, 0x1F0);
    v = D_800B66AC;
    if (t != NULL) {
        p = (Unk800621F0 *)t->vals;
        p->unk192 = 0x30;
        func_80024B8C(pos, (Unk8002A35C *)&D_800B6E00, (Unk8002A35C *)&out);
        func_80025004(&out, &v, (SVECTOR *)&D_800B67D0, &p->unkA0);
        p->unk0 = D_800B6E00.vx;
        p->unk2 = D_800B6E00.vy;
        p->unk4 = D_800B6E00.vz;
        p->unk1EC = 0x200;
    }
}

s32 func_800622D4(void) {
    if (D_800B6B70 == 1 && (D_8009B468[11] & *(volatile s32 *)D_800B7258)) {
        return -1;
    }
    if (D_800B6B70 == 4) {
        if (D_8009B468[15] & *(volatile s32 *)D_800B7258) {
            return -1;
        }
        if (D_8009B468[17] & *(volatile s32 *)D_800B7258) {
            return -1;
        }
        if (D_8009B468[11] & D_800B725C) {
            return -1;
        }
    }
    if (D_800B6B70 == 2) {
        if (D_8009B468[12] & *(volatile s32 *)D_800B7258) {
            return -1;
        }
        if (D_8009B468[13] & *(volatile s32 *)D_800B7258) {
            return -1;
        }
        if (D_8009B468[11] & D_800B725C) {
            return -1;
        }
    }
    return 0;
}

extern void MoveImage(RECT *rect, s32 x, s32 y);
extern u16 GetClut(s32 x, s32 y);

void func_80062400(void) {
    RECT r0 = {0x280, 0x100, 0x80, 0x100};
    RECT r1 = {0x300, 0x100, 0x100, 0x100};
    s16 i;
    s32 x;

    DrawSync(0);
    MoveImage(&r0, 0x280, 0);
    DrawSync(0);
    MoveImage(&r1, 0x300, 0);
    DrawSync(0);
    i = 0x2FF;
    do {
        x = ((i + 0x40) & 0x40) + 0x280;
        D_8015EB78[i].tpage0 = GetTPage(0, 0, x, 0);
        D_8015EB78[i].tpage1 = GetTPage(0, 1, x, 0);
        D_8015EB78[i].tpage2 = GetTPage(0, 2, x, 0);
        D_8015EB78[i].clut = GetClut(D_8015EB78[i].cx * 16, D_8015EB78[i].cy);
    } while (i--);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80062594);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B66C4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B66CC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B66D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B66DC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B66E0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B66E4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B66E8);

typedef struct {
    u8 pad0[0x2C];
} Unk800628E4_Anim;

typedef struct {
    SVECTOR pos[6];
    SVECTOR unk30[6];
    SVECTOR rot[6];
    SVECTOR out[6];
    Unk800628E4_Anim anim[6];
    s16 unk1C8[6];
    s16 state[6];
    s16 unk1E0[6];
    s16 unk1EC;
    s16 unk1EE;
    u8 pad1F0[2];
    s16 unk1F2;
    s16 unk1F4[6];
} Unk800628E4;

extern SVECTOR D_800B66D4;
void func_80034DF4(void *anim, s16 arg);

void func_800628E4(Unk800628E4 *obj, s16 idx, s16 arg2) {
    SVECTOR v = D_800B66D4;

    obj->pos[idx].vx = idx * 500 - 750;
    obj->pos[idx].vy = 0;
    obj->pos[idx].vz = obj->unk1F2;
    obj->rot[idx].vx = 0;
    obj->rot[idx].vy = func_800754C8(0x1000);
    obj->rot[idx].vz = 0;
    obj->state[idx] = 0;
    obj->unk1C8[idx] = func_800754C8(0x800);
    obj->unk1E0[idx] = 0;
    func_80024F70(&obj->rot[idx], &v, &obj->pos[idx], &obj->out[idx]);
    func_80035384(&obj->anim[idx]);
    func_80034DF4(&obj->anim[idx], arg2);
    func_80035448(&obj->anim[idx], 14, func_800353DC(14), 0xA4, 8);
    obj->unk1F4[idx] = arg2;
}

typedef struct {
    u8 pad0[0x1EC];
    s16 unk1EC;
    s16 unk1EE;
    u8 pad1F0[2];
    s16 unk1F2;
} Unk8005EA78;
typedef struct {
    u8 pad[0x1C];
    Unk8005EA78 *data;
} Unk8005EA78_Task;

extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);
extern void func_80062594();
extern void func_800628E4();

s32 func_80062A3C(s16 a, s16 b) {
    Unk8005EA78_Task *task;
    Unk8005EA78 *obj;
    s16 i;
    s16 n;

    task = (Unk8005EA78_Task *)func_8007307C(func_80062594, 9, 0x200);
    i = 3;
    if (task != NULL) {
        obj = task->data;
        obj->unk1F2 = a;
        while (1) {
            func_800628E4(obj, i, b);
            n = i--;
            if (n == 0) break;
        }
        obj->unk1EE = 0;
        obj->unk1EC = 0;
        return (s32)obj;
    }
    return 0;
}

typedef struct {
    u8 pad0[0x1D4];
    s16 unk1D4[4];
} Unk80062AD8_Obj;

typedef struct {
    s32 unk0;
    Unk80062AD8_Obj *unk4[4];
} Unk80062AD8;

void func_80062AD8(void) {
    Unk80062AD8 *d = (Unk80062AD8 *)D_800B6DE0->vals;
    s16 i, j;

    i = 3;
    do {
        Unk80062AD8_Obj *o = d->unk4[i];
        j = 3;
        do {
            o->unk1D4[j] = 5;
        } while (j--);
    } while (i--);
}

typedef struct {
    s32 pad0;
    s32 objs[4];
} Unk80062B38;

void func_80062B38(s32 b) {
    Unk80062B38 *d = (Unk80062B38 *)D_800B6DE0->vals;
    s16 i = 3;

    do {
        d->objs[i] = func_80062A3C((s16)(i * 500 - 750), (s16)b);
    } while (i--);
}

extern s16 D_800B72A0;
extern s16 D_800B70E8;
extern s16 D_800B71C8;
extern s16 D_800B6BD8;
extern s16 D_800B6BE0;
extern void func_8007345C(void);
void func_8006851C(s16, s16);
void func_80067E08(void);
void func_8003D5C8(void);
void func_800246A8(s16 arg0);
void func_800739F8(void);
void func_80069518(void);

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk80062BD0;

void func_80062BD0(void) {
    Unk80062BD0 *p = (Unk80062BD0 *)D_800B6DE0->vals;

    func_8006851C(p->unk0, p->unk2);
    p->unk0 += 8;
    p->unk2 += 0x40;
    func_80067E08();
    func_8003D5C8();
    if (D_800B6B08 == 6) {
        if (D_800B72A0 == 1 || D_800B72A0 == 4) {
            func_800735F8(8);
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_80069518;
            }
        } else {
            D_800B6D38 = 0;
            func_800246A8(0x200);
            D_800B6BD8 = D_800B70E8 >> 1;
            D_800B6BE0 = D_800B71C8 >> 1;
            func_800739F8();
            func_800735F8(8);
            func_80023754(0x14);
            func_8007345C();
        }
    }
}

void func_80062D04(void) {
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80062D0C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B66F4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B66F8);

typedef struct {
    u8 pad0[0x48];
    s16 size;
    u8 pad4A[2];
    s16 kind;
} Unk80063004;

extern Color4 D_800B66DC;
extern Color4 D_800B66E0;
extern Color4 D_800B66E4;
extern Color4 D_800B66E8;
extern char D_8009396C[];
extern char D_80093980[];
extern char D_80093990[];
extern char *func_80078980(char *);
extern void func_80076478(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_80063004(Unk80063004 *p) {
    Color4 top1 = D_800B66DC;
    Color4 bottom1 = D_800B66E0;
    Color4 top2 = D_800B66E4;
    Color4 bottom2 = D_800B66E8;
    s16 n;
    s32 w;
    s32 h;
    u8 *t1 = top1.c;
    u8 *b1 = bottom1.c;

    if (p->size > 0x300) {
        return;
    }
    n = p->size + D_800B639E * 32;
    w = 0x80000 / n;
    h = 0x38400 / n;
    p->size = n;
    switch (p->kind) {
    case 0:
        func_80076478(0xA0, 0x34, func_80078980(D_8009396C), (s16)w, (s16)h, t1, b1);
        break;
    case 1:
        func_80076478(0xA0, 0x34, func_80078980(D_80093980), (s16)w, (s16)h, t1, b1);
        break;
    case 2:
        func_80076478(0xA0, 0x34, func_80078980(D_80093990), (s16)w, (s16)h, t1, b1);
        break;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800631EC);

typedef struct {
    u8 c[3];
} Color3;

typedef struct {
    u8 pad0[0x2A];
    s16 value;
    u8 pad2C[0x1C];
    s16 unk48;
    s16 size;
} Unk800634FC;

extern Color4 D_800B66F4;
extern Color4 D_800B66F8;
extern Color3 D_800B66FC;
extern char D_800B6700[];

void func_800634FC(Unk800634FC *p) {
    Color4 top = D_800B66F4;
    Color4 bottom = D_800B66F8;
    Color3 unused = D_800B66FC;
    s32 w;
    s32 h;

    if (p->size < 0x100) {
        p->size += D_800B639E * 32;
        if (p->size >= 0x100) {
            func_80065C10(0x27);
            top.c[0] = 0xFF;
            top.c[1] = 0xFF;
            top.c[2] = 0xFF;
            bottom.c[0] = 0xFF;
            bottom.c[1] = 0xFF;
            bottom.c[2] = 0xFF;
        }
    } else {
        p->unk48 = 0x100;
    }
    w = 0x200000 / p->size;
    h = 0xAF000 / p->size;
    func_80076EF4(0xA0, 0x7F, p->value, w, h, top.c, bottom.c);
    if (p->value == 100) {
        func_80076478(0x118, 0x7F, D_800B6700, w / 3, h / 2, top.c, bottom.c);
    } else {
        func_80076478(0x104, 0x7F, D_800B6700, w / 3, h / 2, top.c, bottom.c);
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B66FC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6700);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6704);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6708);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B670C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6710);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6714);

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad2C[0x1E];
    s16 unk4A;
} Unk80063748;

extern Color4 D_800B66F4;
extern Color4 D_800B66F8;
extern s16 D_800B639E;

void func_80063748(Unk80063748 *p) {
    Color4 top = D_800B66F4;
    Color4 bottom = D_800B66F8;

    if (p->unk4A >= 0x30) {
        p->unk4A -= D_800B639E * 32;
        if (p->unk4A >= 0x30) {
            func_80076EF4(160, 127, p->unk2A, 0x300000 / p->unk4A, 0xAF000 / p->unk4A, top.c, bottom.c);
        }
    }
}

typedef struct {
    u8 pad0[0x38];
    char *value;
} Unk8006385C;

extern Color4 D_800B6704;
extern Color4 D_800B6708;
extern Color4 D_800B66E4;
extern Color4 D_800B66E8;
extern char D_800B6374[];
extern char *func_80078980(char *);
extern void func_80076478(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_8006385C(Unk8006385C *p) {
    Color4 top1 = D_800B6704;
    Color4 bottom1 = D_800B6708;
    Color4 top2 = D_800B66E4;
    Color4 bottom2 = D_800B66E8;

    func_80076478(80, 190, func_80078980(D_800B6374), 0xC00, 1280, top1.c, bottom1.c);
    func_80076EF4(240, 188, p->value, 0xC00, 1280, top2.c, bottom2.c);
}

typedef struct {
    u8 pad0[0x38];
    u32 unk38;
    u32 unk3C;
} Unk8005F880;

void func_80063954(Unk8005F880 *arg0) {
    if (arg0->unk38 != 0) {
        if (arg0->unk38 < arg0->unk3C) {
            func_8003D590(arg0->unk38);
            arg0->unk38 = 0;
        } else {
            func_8003D590(arg0->unk3C);
            arg0->unk38 -= arg0->unk3C;
        }
    }
}

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad2C[0xC];
    u32 unk38;
    u32 unk3C;
    u8 pad40[6];
    s16 unk46;
} Unk8005F8F0;

void func_800639C4(Unk8005F8F0 *obj) {
    obj->unk38 = obj->unk2A * obj->unk46;
    obj->unk3C = obj->unk38 >> 5;
    if (obj->unk3C == 0) {
        obj->unk3C = 1;
    }
}

extern char D_800939A0[];
extern u8 D_800B63E8[];
extern u8 D_800B63E0[];

void func_80063A00(void) {
    if (D_800B6CC8 & 8) {
        if (D_800B70E8 == 0x200) {
            func_80076478(256, 210, func_80078980(D_800939A0), 0x400, 300, D_800B63E8, D_800B63E0);
        } else {
            func_80076478(160, 210, func_80078980(D_800939A0), 0x200, 300, D_800B63E8, D_800B63E0);
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80063ACC);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", jtbl_800889A0);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800889B8);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800889D0);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800889DC);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_800889F8);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088A14);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088A2C);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088A50);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088A64);

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088A78);

void func_800642A4(u8 shade) {
    u8 *p = D_800B7140;
    TILE *t = (TILE *)p;

    t->x0 = 0;
    t->y0 = 0;
    t->w = 511;
    t->h = 255;
    if (p - D_800B70A8 <= 0xD7FB) {
        SetTile(t);
        t->r0 = shade;
        t->g0 = shade;
        t->b0 = shade;
        SetSemiTrans(t, 1);
        p += sizeof(TILE);
        AddPrim(D_800B7018 + 1, t);
        SetDrawMode(p, 1, 1, GetTPage(0, 2, 0, 0), NULL);
        AddPrim(D_800B7018 + 1, p);
        D_800B7140 = p + 12;
    }
}

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80060168;
extern void func_8007345C(void);
extern void func_800642A4(u8 shade);

void func_80064394(void) {
    Unk80060168 *obj = (Unk80060168 *)D_800B6DE0->vals;

    func_800642A4(obj->unk32);
    obj->unk32 -= 0x20;
    if (obj->unk32 < 0) {
        func_8007345C();
    }
}

void func_80064394(void);

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk800643F0;

void func_800643F0(void) {
    struct Task *t = D_800B6DE0;

    ((Unk800643F0 *)t->vals)->unk32 = 0xFF;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_80064394;
    }
    func_80064394();
}

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80064454;

extern s16 D_800B6D38;
extern void *D_800B7140;
extern u8 *D_800B70A8;
extern u32 *D_800B7018;
extern void SetTile(TILE *p);
extern void AddPrim(void *ot, void *p);
extern void func_8003DD54(void);

void func_80064454(void) {
    Unk80064454 *data = (Unk80064454 *)D_800B6DE0->vals;
    TILE *tile = D_800B7140;
    s16 w, h;

    if ((u8 *)tile - D_800B70A8 > 0xD7EF) {
        return;
    }
    data->unk32 = func_80025570(data->unk32, 0x1068, 0x100);
    w = func_80072734(0, D_800B70E8 / 2, data->unk32);
    h = func_80072734(0, D_800B71C8 / 2, data->unk32);
    tile->w = w * 2;
    tile->h = h * 2;
    tile->x0 = D_800B70E8 / 2 - w;
    tile->y0 = D_800B71C8 / 2 - h;
    SetTile(tile);
    tile->r0 = 0;
    tile->g0 = 0;
    tile->b0 = 0;
    AddPrim(D_800B7018, tile);
    D_800B7140 = tile + 1;
    if (data->unk32 == 0x1068) {
        D_800B6D38 = 2;
        func_8003DD54();
    }
}

void func_80064454(void);

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk800645A8;

void func_800645A8(void) {
    struct Task *t = D_800B6DE0;

    ((Unk800645A8 *)t->vals)->unk32 = 0;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_80064454;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800645F8);

void func_80064C6C(void) {
    Unk80061F6C_Data *d = (Unk80061F6C_Data *)D_800B6DE0->vals;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    s16 sxy[2];
    s32 otz;
    s32 shade;
    s16 z;
    s16 size;
    s16 a;
    s16 b;
    s16 r;
    u16 *tex;
    s32 dx;
    s32 dy;
    s32 s;
    s32 c;
    s16 i;
    s16 m;
    s16 h;

  if ((u8 *)D_800B7140 - D_800B70A8 >= 0xD760) {
        func_8007345C();
        return;
    }
    prim = D_800B7140;
    d->unk20C += 0x20;
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    otz = RotTransPers((SVECTOR *)d, (s32 *)sxy, &D_800B6A90, &D_800B7198);
    D_800B6F30 = otz;
    d->unk208 += 0x10;
    z = D_800B6F30;
    if (d->unk208 > 0x280) {
        func_8007345C();
        return;
    }
    if (otz > 0x40 && !(D_800B7198 & 0xFFFFE000)) {
        D_800B6F30 = otz - 0x40;
        if (d->unk208 <= 0x180) {
            shade = 0x80;
        } else {
            shade = (u32)(0x280 - d->unk208) >> 1;
        }
        r = D_800B6F30;
        m = r;
        if (m < 0x200) {
            m = 0x200;
        }
        i = 3;
        p = prim;
        do {
            size = (d->velY[i] * D_800B71C0) / z;
            a = d->rotA[i];
            r = d->size[i];
            dx = (D_800982E4[a & 0xFFF] * r * 4) >> 16;
            dy = (D_800982E4[(a + 0x400) & 0xFFF] * r * 4) >> 16;
            p->x0 = (dx * D_800B71C0) / m + sxy[0];
            h = (dy * D_800B71C0) / m;
            p->y0 = sxy[1] - abs(h);
            b = d->rotB[i];
            s = (D_800982E4[b & 0xFFF] * size) >> 12;
            c = (D_800982E4[(b + 0x400) & 0xFFF] * size) >> 12;
            d->rotB[i] += d->spin[i];
            p->x1 = s + p->x0;
            p->y1 = c + p->y0;
            p->x2 = p->x0 - s;
            p->y2 = p->y0 - c;
            p->x3 = c + p->x0;
            p->y3 = p->y0 - s;
            p->x0 = p->x0 - c;
            p->y0 = s + p->y0;
            if (sxy[1] < p->y0) {
                p->y0 = sxy[1];
            }
            if (sxy[1] < p->y1) {
                p->y1 = sxy[1];
            }
            if (sxy[1] < p->y2) {
                p->y2 = sxy[1];
            }
            if (sxy[1] < p->y3) {
                p->y3 = sxy[1];
            }
            tex = (u16 *)&D_8015EB78[7];
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = ((u32 *)tex)[9];
            *(u16 *)&p->u2 = tex[4];
            *(u16 *)&p->u3 = tex[6];
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            p->r0 = shade;
            p->g0 = shade;
            p->b0 = shade;
            SetSemiTrans(prim, 1);
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), p++);
            prim++;
            d->size[i] += d->life[i] * D_800B639E;
            d->velY[i] += d->velZ[i] * D_800B639E;
            if (d->life[i] != 0 && d->unk208 > 0x180) {
                d->life[i]--;
            }
        } while (i--);
        D_800B7140 = prim;
    }
}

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
    s16 unk208;
    s16 unk20A;
    s16 unk20C;
} Unk800651C8;

void func_80064C6C(void);

void func_800651C8(SVECTOR *pos) {
    struct Task *t = (struct Task *)func_8007307C(func_80064C6C, 3, 0x218);
    Unk800651C8 *d;
    s16 i = 3;

    if (t != NULL) {
        d = (Unk800651C8 *)t->vals;
        d->unk208 = 0;
        d->unk20C = 0x140;
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
        do {
            d->size[i] = func_800754C8(8) + 0x10;
            d->rotA[i] = func_800754C8(0x1000);
            d->rotB[i] = func_800754C8(0x1000);
            d->spin[i] = func_800754C8(0x40) - 0x20;
            d->life[i] = func_800754C8(3) + 4;
            d->velX[i] = func_800754C8(0x40) - 0x20;
            d->velY[i] = func_800754C8(0x40) + 0x30;
            d->velZ[i] = func_800754C8(2) + 1;
        } while (i--);
    }
}

extern SpuVoiceAttr D_801F6CB0;

void func_800652DC(void) {
    D_801F6CB0.volume.left = 0;
    D_801F6CB0.volume.right = 0;
    D_801F6CB0.mask = 3;
    D_801F6CB0.voice = 0xFFFFFF;
    SpuSetVoiceAttr(&D_801F6CB0);
}

extern SpuVolume D_801F9548[];

void func_80065328(void) {
    s16 i = 23;

    do {
        D_801F6CB0.volume.left = D_801F9548[i].left;
        D_801F6CB0.volume.right = D_801F9548[i].right;
        D_801F6CB0.mask = 3;
        D_801F6CB0.voice = 1 << i;
        SpuSetVoiceAttr(&D_801F6CB0);
    } while (i-- != 0);
}

void func_80066B70(Unk8015EB3C *arg0, s32 arg1);

void func_800653C4(s16 arg0, s16 arg1, s16 arg2) {
    s32 unused[2];

    D_8015EB3C.unk0 = arg2;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = arg1;
    D_8015EB3C.unk6 = func_800754C8(100) + 0x400;
    D_8015EB3C.unk8 = arg0;
    func_80066B70(&D_8015EB3C, 0);
}

void func_80065430(s16 arg0) {
    s32 unused[2];

    D_8015EB3C.unk0 = 0x800;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0x3FFF;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = arg0;
    func_80066B70(&D_8015EB3C, 0);
}

extern SpuVoiceAttr D_801F6CB0;
extern SpuVolume D_801F9548[];

void func_8006548C(s32 left, s32 right, s16 voice) {
    if (D_800B7370->unk178C != 0) {
        left = (left + right) >> 1;
        D_801F6CB0.volume.left = (left * D_800B7370->unk1786) >> 12;
        D_801F6CB0.volume.right = (left * D_800B7370->unk1786) >> 12;
    } else {
        D_801F6CB0.volume.left = (left * D_800B7370->unk1786) >> 12;
        D_801F6CB0.volume.right = (right * D_800B7370->unk1786) >> 12;
    }
    D_801F9548[voice].left = D_801F6CB0.volume.left;
    D_801F9548[voice].right = D_801F6CB0.volume.right;
}

void func_80065D58(s16 arg);

void func_80065564(void) {
    struct Task *t = D_800B6DE0;

    t->unk16 -= D_800B639E;
    if (t->unk16 < 0) {
        func_80065D58(t->unk14);
        func_8007345C();
    }
}

void func_80065C10(s16 arg);

void func_800655BC(void) {
    struct Task *t = D_800B6DE0;

    t->unk16 -= D_800B639E;
    if (t->unk16 < 0) {
        func_80065C10(t->unk14);
        func_8007345C();
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    u32 state;
    union {
        s32 any;
        struct {
            s16 pan;
            s16 vol;
        } d;
    } fade;
    s16 bend;
    u8 pad16[0xA];
    s16 unk20;
    u8 pad22[6];
    s32 unk28;
} Unk801D9DAC;

extern Unk801D9DAC D_801D9DAC[];
void func_800663D0(s16 voice);

void func_80065614(s16 voice) {
    Unk801D9DAC *e = &D_801D9DAC[voice];
    s16 st;

    if (e->state > 10) {
        st = SpuGetKeyStatus(1 << voice);
        if (st == 0 || st == 3) {
            func_800663D0(voice);
            return;
        }
    }
    if (e->unk20 < e->state) {
        e->unk4 -= 0x100;
        if (e->unk4 < 0) {
            e->unk4 = 0;
        }
        func_8006548C((s16)((e->unk4 * e->unk0) >> 12), (s16)((e->unk4 * (0x1000 - e->unk0)) >> 12), voice);
        D_801F6CB0.mask = 3;
        D_801F6CB0.voice = 1 << voice;
        SpuSetVoiceAttr(&D_801F6CB0);
    }
    if (e->unk4 == 0) {
        func_800663D0(voice);
    }
}

extern s16 D_800B6E92;
extern s16 D_800982E4[];
void func_800666F0(s16 voice);

void func_8006576C(Unk8002A35C *pos) {
    s16 dist;
    s16 pan;
    s16 vol;
    SVECTOR unused;

    dist = func_80077398(pos, (Unk8002A35C *)&D_800B6E00);
    pan = (D_800982E4[((u16)D_800B6E92 + func_80025254((Unk8002A35C *)&D_800B6E00, pos)) & 0xFFF] + 0x1000) >> 1;
    vol = func_80072734(0x3FFF, 10000, dist / 2);
    if (vol < 0x400) {
        vol = 0x400;
    }
    D_8015EB3C.unk4 = vol;
    D_8015EB3C.unk0 = pan;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = 0x41;
    D_8015EB3C.unk20 = 20;
    func_80066B70(&D_8015EB3C, (s32)func_80065614);
    D_8015EB3C.unk0 = pan - 0x200;
    D_8015EB3C.unk2 = func_800754C8(0x200);
    D_8015EB3C.unk6 = func_800754C8(0x3F) + 0x4B0;
    func_80066B70(&D_8015EB3C, (s32)func_800666F0);
    D_8015EB3C.unk0 = pan + 0x200;
    D_8015EB3C.unk2 = func_800754C8(0x200);
    D_8015EB3C.unk6 = func_800754C8(0x109) + 0x384;
    func_80066B70(&D_8015EB3C, (s32)func_800666F0);
}

void func_800658EC(s16 id) {
    s32 unused[2];

    D_8015EB3C.unk0 = 0x800;
    D_8015EB3C.unk10 = func_800754C8(0x40) + 0x40;
    D_8015EB3C.unk2 = 5;
    D_8015EB3C.unk4 = 9000;
    D_8015EB3C.unk12 = 400;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk14 = -func_800754C8(3) - 3;
    D_8015EB3C.unk8 = id;
    func_80066B70(&D_8015EB3C, (s32)func_800669A0);
    D_8015EB3C.unk10 = -func_800754C8(0x40) - 0x40;
    D_8015EB3C.unk14 = -func_800754C8(3) - 3;
    D_8015EB3C.unk8 = id;
    func_80066B70(&D_8015EB3C, (s32)func_800669A0);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800659E0);

extern s16 D_800973EC[][10];
void func_800666F0(s16 voice);

void func_80065B0C(s16 id) {
    s16 i;
    s16 v;

    for (i = 0; i < 10; i++) {
        v = D_800973EC[D_800B7430][i];
        if (v == -1) {
            break;
        }
        if (v == id) {
            func_80065D58(id);
            return;
        }
    }
    if ((s16)func_800754C8(2)) {
        D_8015EB3C.unk0 = 0;
    } else {
        D_8015EB3C.unk0 = 0x1000;
    }
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0x3FFF;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = id;
    func_80066B70(&D_8015EB3C, (s32)func_800666F0);
}

void func_80065614();

void func_80065C10(s16 id) {
    u8 unused[8];

    D_8015EB3C.unk0 = 0;
    D_8015EB3C.unk2 = 5;
    D_8015EB3C.unk4 = 0x3FFF;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = id;
    D_8015EB3C.unk20 = 200;
    func_80066B70(&D_8015EB3C, (s32)func_80065614);
    D_8015EB3C.unk0 = 0x1000;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0x3FFF;
    func_80066B70(&D_8015EB3C, (s32)func_80065614);
}

extern Unk801D9DAC D_801D9DAC[];
extern SpuVoiceAttr D_801F6CB0;
extern s16 D_800B7020;
void func_800663D0(s16 voice);

void func_80065CB0(s16 voice) {
    s16 status = SpuGetKeyStatus(1 << voice);
    Unk801D9DAC *p = &D_801D9DAC[voice];

    if (D_801D9DAC[voice].state >= 6 && (status == 0 || status == 3) && p->state >= 11) {
        D_800B7020 = 0;
        func_800663D0(voice);
    }
}

extern s16 D_800B6E40;
extern s16 D_800B6F88;
void func_800666F0(s16 voice);

void func_80065D58(s16 voice) {
    s32 unused[2];

    if (D_800B7020 == 0 && (D_800B6E40 == 0 || voice != D_800B6F88)) {
        D_800B6F88 = voice;
        D_800B6E40 = 300;
        D_8015EB3C.unk0 = 0;
        D_8015EB3C.unk2 = 5;
        D_8015EB3C.unk4 = 0x3FFF;
        D_8015EB3C.unk6 = 0x400;
        D_8015EB3C.unk8 = voice;
        func_80066B70(&D_8015EB3C, (s32)func_800666F0);
        D_8015EB3C.unk0 = 0x1000;
        D_8015EB3C.unk2 = 0;
        D_8015EB3C.unk4 = 0x3FFF;
        func_80066B70(&D_8015EB3C, (s32)func_80065CB0);
        D_800B7020 = -1;
    }
}

extern s16 D_800B6E92;

void func_80065E44(s16 id, void *pos) {
    u8 unused[8];
    s16 dist = func_80077398(pos, (Unk8002A35C *)&D_800B6E00);
    s32 ang = func_80025254((Unk8002A35C *)&D_800B6E00, pos);
    s16 pan = (D_800982E4[((u16)D_800B6E92 + ang) & 0xFFF] + 0x1000) >> 1;
    s16 vol = func_80072734(0x3FFF, 0x2710, dist / 2);

    if (vol < 0x400) {
        vol = 0x400;
    }
    D_8015EB3C.unk0 = pan;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = vol;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = id;
    func_80066B70(&D_8015EB3C, 0);
}

void func_80065F3C(s16 id, void *pos) {
    u8 unused[8];
    s16 dist = func_80077398(pos, (Unk8002A35C *)&D_800B6E00);
    s32 ang = func_80025254((Unk8002A35C *)&D_800B6E00, pos);
    s16 pan = (D_800982E4[((u16)D_800B6E92 + ang) & 0xFFF] + 0x1000) >> 1;
    s16 vol = func_80072734(0x3FFF, 0x2710, dist / 2);

    if (vol < 0x400) {
        vol = 0x400;
    }
    D_8015EB3C.unk0 = pan + func_800754C8(0x200) - 0x100;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = vol;
    D_8015EB3C.unk6 = func_800754C8(0x100) + 0x380;
    D_8015EB3C.unk8 = id;
    func_80066B70(&D_8015EB3C, 0);
}

void func_80066058(s16 id, void *pos) {
    u8 unused[8];
    s16 dist = func_80077398(pos, (Unk8002A35C *)&D_800B6E00);
    s32 ang = func_80025254((Unk8002A35C *)&D_800B6E00, pos);
    s16 pan = (D_800982E4[((u16)D_800B6E92 + ang) & 0xFFF] + 0x1000) >> 1;
    s16 vol = func_80072734(0xFFF, 0x1388, dist);

    if (vol >= 0) {
        D_8015EB3C.unk0 = pan;
        D_8015EB3C.unk2 = func_800754C8(0x800);
        D_8015EB3C.unk4 = vol;
        D_8015EB3C.unk6 = dist / 256 + 0x400;
        D_8015EB3C.unk8 = id;
        func_80066B70(&D_8015EB3C, 0);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    u32 state;
    u8 pad10[8];
    struct Task *task;
    s32 id;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 pad26;
    s32 unk28;
} Unk80066168;

typedef struct {
    Unk8002A35C pos;
    s16 pad6;
    s16 unk8;
} Unk80066168_Obj;

extern void func_8006548C(s32 left, s32 right, s16 voice);

void func_80066168(s16 voice) {
    Unk80066168 *p = (Unk80066168 *)&D_801D9DAC[voice];
    struct Task *t = p->task;
    s32 unused[2];
    s16 status;
    s16 vol;
    s16 l;
    s16 r;

    if (p->id != -1) {
        if (t->id != p->id) {
            p->unk24 = 60;
            p->id = -1;
        } else {
            Unk80066168_Obj *o = (Unk80066168_Obj *)t->vals;
            s16 dist;
            s32 ang;

            if (o->unk8 != 0) {
                func_800663D0(voice);
                return;
            }
            dist = func_80077398(&o->pos, (Unk8002A35C *)&D_800B6E00);
            ang = func_80025254((Unk8002A35C *)&D_800B6E00, &o->pos);
            p->unk0 = (D_800982E4[((u16)D_800B6E92 + ang) & 0xFFF] + 0x1000) >> 1;
            p->unk4 = func_80072734(0x3FFF, 0x2710, dist / 4);
        }
    }
    vol = p->unk4 * p->unk22 >> 12;
    p->unk22 = func_80025570(p->unk22, 0, p->unk24 * D_800B639E);
    status = SpuGetKeyStatus(1 << voice);
    if ((status == 0 || status == 3 || p->unk22 == 0) && p->state >= 11) {
        func_800663D0(voice);
        return;
    }
    l = vol * p->unk0 >> 12;
    r = vol * (0x1000 - p->unk0) >> 12;
    func_8006548C(l, r, voice);
    if (D_801F6CB0.volume.left + D_801F6CB0.volume.right == 0) {
        func_8006548C(1, 1, voice);
    }
    D_801F6CB0.mask = 3;
    D_801F6CB0.voice = 1 << voice;
    SpuSetVoiceAttr(&D_801F6CB0);
}

extern void func_8006548C(s32 left, s32 right, s16 voice);

void func_800663D0(s16 voice) {
    s32 bit;

    D_801D9DAC[voice].unk28 = 0;
    D_801D9DAC[voice].state = -1;
    func_8006548C(0, 0, voice);
    D_801F6CB0.mask = 3;
    bit = 1 << voice;
    D_801F6CB0.voice = bit;
    SpuSetVoiceAttr(&D_801F6CB0);
    SpuSetKey(0, bit);
}

extern s16 D_800B72A8;
extern s16 D_800B6C50;
extern u8 D_800B7228;
extern u32 D_800B6FA8;
extern SpuVolume D_801F9548[];
void SpuSetKey(long on_off, unsigned long voice_bit);
void SpuSetVoiceAttr(SpuVoiceAttr *arg);

void func_80066474(void) {
    SpuVoiceAttr attr;
    s16 i;

    D_800B72A8 = -1;
    D_800B6C50 = 0;
    D_800B6FA8 = 0;
    D_800B7228 = 0;
    D_800B6F88 = -1;
    D_800B6E40 = 0;
    i = 0x17;
    do {
        D_801D9DAC[i].state = -1;
        D_801D9DAC[i].unk28 = 0;
        D_801F9548[i].left = 0;
        D_801F9548[i].right = 0;
    } while (i--);
    D_800B7020 = 0;
    SpuSetKey(0, 0xFFFFFF);
    attr.mask = 0xFF93;
    attr.voice = 0xFFFFFF;
    attr.volume.left = 0x3FFF;
    attr.volume.right = 0x3FFF;
    attr.pitch = 0x1000;
    attr.a_mode = 1;
    attr.s_mode = 1;
    attr.r_mode = 3;
    attr.ar = 0;
    attr.dr = 0;
    attr.sr = 0;
    attr.rr = 0;
    attr.sl = 15;
    SpuSetVoiceAttr(&attr);
    D_800B72A8 = 0;
}

extern u32 D_800B6FA8;
void SpuSetKey(long on_off, unsigned long voice_bit);

void func_800665B4(void) {
    SpuSetKey(1, D_800B6FA8);
    D_800B6FA8 = 0;
}

extern u8 D_800B72B8;
extern s16 D_800B639E;
extern s16 D_800B6E40;

void func_800665E4(void) {
    s32 n;

    if (D_800B6C30 != 0 && D_800B72A8 == 0) {
        func_800665B4();
        n = 0x117;
        D_800B72B8 = n;
        do {
            if (D_801D9DAC[D_800B72B8].unk28 != 0) {
                D_801D9DAC[D_800B72B8].state += D_800B639E;
                ((void (*)())D_801D9DAC[D_800B72B8].unk28)(D_800B72B8);
            }
        } while (D_800B72B8--);
        D_800B6E40 = func_80025570(D_800B6E40, 0, D_800B639E);
    }
}

void func_800666F0(s16 voice) {
    s16 status = SpuGetKeyStatus(1 << voice);

    if (D_801D9DAC[voice].state >= 11 && (status == 0 || status == 3)) {
        func_800663D0(voice);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA[0x1E];
} Unk80066770;

void func_80066770(s16 voice) {
    Unk80066770 s;
    Unk801D9DAC *e = &D_801D9DAC[voice];

    if (e->state == 8 && e->unk4 > 0x100) {
        s.unk0 = 0x1000 - e->unk0;
        s.unk2 = e->unk2;
        s.unk4 = e->unk4 >> 1;
        s.unk6 = e->unk6;
        s.unk8 = e->unk8;
        func_80066B70((Unk8015EB3C *)&s, (s32)func_80066770);
    } else if (e->state > 8) {
        func_800666F0(voice);
    }
}

void func_8006684C(s32 vol, Unk8002A35C *pos) {
    s16 pan;
    s32 dir;
    s16 dist;

    pan = (D_800982E4[((u16)D_800B6E92 + func_80025254((Unk8002A35C *)&D_800B6E00, pos)) & 0xFFF] + 0x1000) >> 1;
    dir = (pan < 0x800) ? 0x100 : -0x100;
    dist = func_80077398(pos, (Unk8002A35C *)&D_800B6E00);
    if (dist < 0) {
        dist = 0;
    }
    if (dist > 0x1000) {
        dist = 0x1000;
    }
    D_8015EB3C.unk0 = pan;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = func_80072734(0x3FFF, 0x400, dist / 2);
    D_8015EB3C.unk6 = func_800754C8(0x200) + 0x300;
    D_8015EB3C.unk8 = vol;
    D_8015EB3C.unk14 = -func_800754C8(0x10);
    D_8015EB3C.unk10 = dir;
    D_8015EB3C.unk12 = 0;
    func_80066B70(&D_8015EB3C, (s32)func_800669A0);
}

void func_800663D0(s16 v);
void func_8006548C(s32 left, s32 right, s16 voice);
void func_800666F0(s16 v);

void func_800669A0(s16 v) {
    Unk801D9DAC *e = &D_801D9DAC[v];
    s32 n;

    D_801F6CB0.mask = 0;
    if (e->fade.d.vol != 0) {
        e->unk4 += e->fade.d.vol;
        if (e->unk4 <= 0) {
            func_800663D0(v);
            return;
        }
        if (e->unk4 >= 0x4000) {
            e->unk4 = 0x3FFF;
        }
    }
    if (e->fade.any != 0) {
        e->unk0 += e->fade.d.pan;
        if (e->unk0 > 0x1000) {
            e->unk0 = 0x1000;
            e->fade.d.pan = 0;
        } else if (e->unk0 < 0) {
            e->unk0 = 0;
            e->fade.d.pan = 0;
        }
        func_8006548C((s16)((e->unk4 * e->unk0) >> 12), (s16)((e->unk4 * (0x1000 - e->unk0)) >> 12), v);
        D_801F6CB0.mask |= 3;
    }
    if (e->bend != 0) {
        n = (u16)e->unk6 + e->bend;
        D_801F6CB0.pitch = e->unk6;
        D_801F6CB0.mask |= 0x10;
        if (n <= 0) {
            func_800663D0(v);
            return;
        }
        e->unk6 = n;
    }
    D_801F6CB0.voice = 1 << v;
    SpuSetVoiceAttr(&D_801F6CB0);
    func_800666F0(v);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80066B70);

void func_80066ECC(s32 vol, s32 pan) {
    SpuCommonAttr attr;
    s32 d = (vol * pan) >> 14;

    attr.mask = 0x3;
    attr.mvol.left = vol - d;
    attr.mvol.right = vol + d;
    SpuSetCommonAttr(&attr);
}

extern char D_801F95B0[];

void func_80066F18(void) {
    SpuVoiceAttr v;
    SpuCommonAttr c;
    SpuReverbAttr r;

    SpuInitMalloc(16, D_801F95B0);
    SpuSetTransferMode(0);
    c.mask = 0x3F3;
    c.mvol.left = 0x3FFF;
    c.mvol.right = 0x3FFF;
    c.mvolx.left = 0x3FFF;
    c.mvolx.right = 0x3FFF;
    c.cd.volume.left = func_80072734(0, 0x3FFF, D_800B7370->unk1784);
    c.cd.volume.right = func_80072734(0, 0x3FFF, D_800B7370->unk1784);
    c.cd.reverb = 0;
    c.cd.mix = 1;
    SpuSetCommonAttr(&c);
    SpuReserveReverbWorkArea(0);
    r.mode = 5;
    r.mask = 0x1F;
    SpuSetReverbModeParam(&r);
    r.depth.left = 4000;
    r.depth.right = 4000;
    r.mask = 6;
    SpuSetReverb(0);
    v.mask = 0xFF93;
    v.voice = 0xFFFFFF;
    v.volume.left = 0x3FFF;
    v.volume.right = 0x3FFF;
    v.pitch = 0x1000;
    v.a_mode = 1;
    v.s_mode = 1;
    v.r_mode = 3;
    v.ar = 0;
    v.dr = 0;
    v.sr = 0;
    v.rr = 0;
    v.sl = 15;
    SpuSetVoiceAttr(&v);
}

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

extern int printf(const char *fmt, ...);
extern char D_800889B8[];
extern s32 D_801F93B8[];

s32 func_8006704C(s32 base, Unk8006704C *bank) {
    s32 count = bank->count;
    Unk8006704C_Entry *e = bank->entries;
    u8 *data = (u8 *)(e + count);
    s32 addr = SpuMalloc(bank->size);
    s32 i;

    if (addr == -1) {
        printf(D_800889B8);
    } else {
        SpuSetTransferStartAddr(addr);
        SpuRead(data, bank->size);
        for (i = count - 1; i != -1; i--) {
            D_801F93B8[base++] = addr + e->offset;
            e++;
        }
    }
    return addr;
}

void func_80067138(void) {
    D_8015EB3C.unk0 = 0x800;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0x3000;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = 0x4C;
    func_80066B70(&D_8015EB3C, 0);
}

void func_80067194(void) {
    D_8015EB3C.unk0 = 0x800;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0x3000;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = func_800754C8(8) + 0x42;
    func_80066B70(&D_8015EB3C, 0);
}

extern s16 D_800B7418;
extern s16 D_800B741C;

s16 func_80067200(SVECTOR *pos) {
    s16 dx = pos->vx - D_800B7418;
    s16 dz = pos->vz - D_800B741C;
    s16 dist = SquareRoot0(dx * dx + dz * dz);

    if (dist > 3000) {
        dist = 3000;
    }
    return 0x1000 - dist;
}

typedef struct {
    u8 pad0[0x2C];
    SVECTOR pos;
    SVECTOR rot;
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    u8 pad42[4];
    s16 unk46;
} Unk80067298;

typedef struct {
    u8 pad0[0x266];
    u8 unk266[1];
} Unk80067298_Owner;

extern struct Task *volatile D_801F758C;
extern s16 D_800B7108;
extern void func_800676BC();

void func_80067298(void) {
    Unk80067298 *p = (Unk80067298 *)D_800B6DE0->vals;
    s16 r = func_80067200(&p->pos);
    Unk80067298_Owner *o;
    SVECTOR v;

    if (D_801F758C != NULL) {
        o = (Unk80067298_Owner *)D_801F758C->vals;
        if (p->unk46-- > 0) {
            return;
        }
        v.vx = p->pos.vx;
        v.vy = p->pos.vy;
        v.vz = p->pos.vz;
        v.vy += p->unk40;
        SetRotMatrix(&D_80169F78);
        SetTransMatrix(&D_80169F78);
        func_80035A18(&v, &p->rot, r, 0, p);
        func_800676BC(&v, p->unk3E + 0x41, -0x200, D_800B7108, 0);
        p->unk40 += p->unk3C;
        p->unk3C -= 8;
        if (p->unk40 >= 0) {
            return;
        }
        func_80065430(0x4A);
        o->unk266[p->unk3E] = 0;
    }
    func_8007345C();
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800673DC);

extern SVECTOR D_800B63D4;
typedef struct {
    u8 pad0[0x3E];
    s16 unk3E;
    u8 pad40[2];
    s16 unk42;
    s16 unk44;
} Unk800674E8;

extern SVECTOR D_800B72E8;
extern s16 D_800B7108;

void func_800674E8(void) {
    Unk800674E8 *p = (Unk800674E8 *)D_800B6DE0->vals;
    SVECTOR v;

    p->unk42 -= 0x20;
    if (p->unk42 < -0x1068) {
        func_8007345C();
        return;
    }
    D_800B72E8.vz = p->unk42;
    D_800B72E8.vy = 0;
    D_800B72E8.vx = 0;
    D_800B73F8.vx = 0;
    D_800B73F8.vz = 0;
    D_800B73F8.vy = p->unk44;
    func_80024F70(&D_800B73F8, &D_800B72E8, &D_800B63D4, &v);
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    D_800B73F8.vy += 0x800;
    func_80034FD8(p, p->unk3E);
    func_80035A18(&v, &D_800B73F8, 0xFFF, 0, p);
    func_800676BC(&v, p->unk3E + 0x41, 0x400, D_800B7108, -1);
    func_8003580C(p);
}

typedef struct {
    u8 pad0[0x3E];
    s16 unk3E;
    u8 pad40[2];
    s16 unk42;
    s16 unk44;
} Unk8006762C;

void func_800674E8(void);
struct Task *func_80072F2C(void (*fn)(), s16 size);

void func_8006762C(s16 a, s16 b, s16 c) {
    struct Task *t = func_80072F2C(func_800674E8, 0x48);
    Unk8006762C *d;

    if (t != NULL) {
        d = (Unk8006762C *)t->vals;
        func_80035384(d);
        func_80035448(d, 7, 0, 0x52, 8);
        d->unk42 = b;
        d->unk44 = c;
        d->unk3E = a - 0x41;
    }
}

// NON_MATCHING: registers only: the original keeps arg1 in s4 and spills arg3 and arg4 to the stack; ours spills arg1 and keeps arg4 in s8 (3 extra lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800676BC);
#else
typedef struct {
    SVECTOR *v[4];
    u8 pad10[2];
    u16 tri;
} Unk800676BC_Face;

typedef struct {
    u8 pad0[0xC];
    u16 count;
    u8 padE[6];
    Unk800676BC_Face faces[1];
} Unk800676BC_Mesh;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 r1, g1, b1, pad1;
    s32 xy1;
    u8 r2, g2, b2, pad2;
    s32 xy2;
    u8 r3, g3, b3, pad3;
    s32 xy3;
} Unk800676BC_Prim;

extern SVECTOR D_8009749C[];
extern u8 D_800B6718[];
extern u8 D_800B671C[];
extern u8 D_800B6720[];
extern u8 D_800B6724[];
extern s32 D_8009B48C[];
extern void *func_80072768(void *data, s16 i);
extern void SetPolyG3(void *p);
extern void SetPolyG4();

void func_800676BC(pos, arg1, arg2, arg3, arg4)
    SVECTOR *pos;
    s32 arg1;
    s32 arg2;
    s16 arg3;
    u16 arg4;
{
    SVECTOR unused[5];
    SVECTOR ang;
    VECTOR a;
    VECTOR b;
    VECTOR c;
    u8 grad[8][4];
    Unk800676BC_Mesh *mesh;
    Unk800676BC_Face *f;
    Unk800676BC_Prim *p;
    s32 z;
    s16 id;
    s16 n;
    s16 k;

    func_80027898(&D_800B6C98, &D_801F9644);
    ApplyMatrix(&D_801F9644, &D_800B7398->unk38, &a);
    ApplyMatrix(&D_801F9644, (SVECTOR *)((u8 *)D_800B7398 + 0x58), &b);
    c.vx = pos->vx + ((a.vx + b.vx) >> 1);
    c.vy = pos->vy + ((a.vy + b.vy) >> 1);
    c.vz = pos->vz + ((a.vz + b.vz) >> 1);
    D_800B72C0.vx = c.vx - D_800B6E00.vx;
    D_800B72C0.vy = c.vy - D_800B6E00.vy;
    D_800B72C0.vz = c.vz - D_800B6E00.vz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    func_80024C0C(&a, &b, &ang);
    ang.vy = 0xC00 - ang.vy;
    func_8002702C(&ang, &D_801F9644);
    MulMatrix2(&D_80169F78, &D_801F9644);
    SetRotMatrix(&D_801F9644);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    if (RotNclip3(&D_8009749C[0], &D_8009749C[1], &D_8009749C[2], (s32 *)&D_800B72E8, (s32 *)&D_800B72E8,
                  (s32 *)&D_800B72E8, &D_800B6A90, &D_800B6A90, &D_800B7198) > 0) {
        return;
    }
    k = 7;
    do {
        if (arg4 != 0) {
            grad[k][0] = func_80072734(D_800B6720[0], D_800B6724[0], k * 0x249);
            grad[k][1] = func_80072734(D_800B6720[1], D_800B6724[1], k * 0x249);
            grad[k][2] = func_80072734(D_800B6720[2], D_800B6724[2], k * 0x249);
        } else {
            grad[k][0] = func_80072734(D_800B6718[0], D_800B671C[0], k * 0x249);
            grad[k][1] = func_80072734(D_800B6718[1], D_800B671C[1], k * 0x249);
            grad[k][2] = func_80072734(D_800B6718[2], D_800B671C[2], k * 0x249);
        }
    } while (k-- != 0);
    z = RotTransPers((SVECTOR *)&D_800B67D0, (s32 *)&D_800B72E8, &D_800B6A90, &D_800B7198);
    D_800B6F30 = z;
    if (z < arg3) {
        D_800B6F30 = z - 0x60;
    } else {
        D_800B6F30 = z + 0x80;
    }
    D_800B6F30 >>= 3;
    if ((u32)D_800B6F30 <= 0x400 && (u16)(id = arg1 - 0x37) < 0x24) {
        mesh = func_80072768(D_8009B48C, id);
        n = mesh->count;
        f = mesh->faces;
        while (n-- != 0) {
            if (f->tri != 0) {
                p = D_800B7140;
                RotTransPers3(f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy2, &D_800B6A90, &D_800B7198);
                if (!(D_800B7198 & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[1]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    SetPolyG3(p);
                    AddPrim(D_800B7018 + D_800B6F30, p);
                    p = (Unk800676BC_Prim *)((u8 *)p + 0x1C);
                    D_800B7140 = p;
                }
            } else {
                p = D_800B7140;
                RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800B6A90, &D_800B7198);
                if (!(D_800B7198 & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[3]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    *(u32 *)&p->r3 = *(u32 *)grad[f->v[1]->pad];
                    SetPolyG4(p);
                    AddPrim(D_800B7018 + D_800B6F30, p);
                    p++;
                    D_800B7140 = p;
                }
            }
            f++;
        }
    }
}
#endif

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6718);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B671C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6720);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6724);

void func_80067CF8(u8 *col, s16 x, s16 y) {
    s32 dx = (x - D_800B7418) / 6;
    s32 dy = (y - D_800B741C) / 6;
    s32 d = SquareRoot0(dx * dx + dy * dy);
    s32 v;

    if (d > 250) {
        d = 250;
    }
    v = ((255 - d) * 3800) >> 12;
    col[0] = v;
    col[1] = v;
    col[2] = 255 - d;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80067E08);

typedef struct {
    u8 pad0[0x2C];
} Unk80068104_Anim;

typedef struct {
    s16 a;
    s16 b;
    u8 pad4[4];
} Unk80068104_Seg;

typedef struct {
    u8 pad0[0x34];
    Unk80068104_Anim anim0;
    u8 pad60[0x2C];
    Unk80068104_Anim anim[8];
    Unk80068104_Seg seg[8];
    s16 unk22C;
    s16 unk22E;
    u8 pad230[0x6A];
    u8 unk29A[8];
    s16 unk2A2[8];
    u16 count;
    s16 mode;
    s16 unk2B6;
    u8 pad2B8[4];
    s16 unk2BC;
} Unk80068104;

void func_80068104(void) {
    Unk80068104 *v = (Unk80068104 *)D_800B6DE0->vals;
    SVECTOR rot;
    SVECTOR p1;
    SVECTOR off = {0, 0, -0x708, 0};
    SVECTOR unused = {0, 0, 0x28, 0};
    SVECTOR p2;
    s16 fade;
    s16 dist;
    s16 i;
    Unk80068104_Anim *a;

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = v->unk22C;
    off.vz = -0x834;
    func_80024F70(&rot, &off, &D_800B63D4, &D_800B72E8);
    D_800B73F8.vx = 0;
    D_800B73F8.vz = 0;
    D_800B73F8.vy = v->unk22E + rot.vy;
    dist = func_80067200(&D_800B72E8);
    if (dist < 0xC00) {
        dist = 0xC00;
    }
    func_80035A18(&D_800B72E8, &D_800B73F8, dist, 0, &v->anim0);
    off.vz = -0x708;
    if (v->unk2BC > 0x10C0) {
        fade = 0x1000 - (v->unk2B6 - 0x10C0) * 8;
        if (fade > 0x1000) {
            fade = 0x1000;
        }
    } else {
        fade = 0x1000;
    }
    i = v->count;
    while (i--) {
        rot.vy += 100;
        func_80024F70(&rot, &off, &D_800B63D4, &p1);
        D_800B72E8.vx = 0;
        D_800B72E8.vy = 0;
        D_800B72E8.vz = v->seg[i].a;
        D_800B73F8.vx = 0;
        D_800B73F8.vz = 0;
        D_800B73F8.vy = v->seg[i].b;
        func_80024F70(&D_800B73F8, &D_800B72E8, &D_800B63D4, &p2);
        v->seg[i].a = func_80025570(v->seg[i].a, v->unk2BC, 0x28);
        v->seg[i].b = func_800255BC(v->seg[i].b, rot.vy, 0x20);
        if (v->mode == 2) {
            D_800B73F8.vy = rot.vy + 0x800;
        } else {
            D_800B73F8.vy = func_80025254((Unk8002A35C *)&p1, (Unk8002A35C *)&p2);
        }
        if (func_80077398((Unk8002A35C *)&p1, (Unk8002A35C *)&p2) > 10) {
            func_8003553C((Anim *)&v->anim[i], 14, func_800353DC(14), (s16)func_800754C8(0x14) + 0x52, 8);
        } else {
            D_800B73F8.vy = rot.vy + 0x800;
            func_80035448(&v->anim[i], 0x19, 0, 0, 8);
        }
        a = &v->anim[i];
        func_8003580C((Anim *)a);
        D_800B73F8.vy = v->unk2A2[i] = func_800255BC(v->unk2A2[i], D_800B73F8.vy, 0xA0);
        dist = fade;
        func_80034FD8(a, v->unk29A[i] - 0x41);
        func_80035A18(&p2, &D_800B73F8, dist, 0, a);
        func_800676BC(&p2, v->unk29A[i], 0x400, D_800B7108, -1);
    }
}

s32 D_800B6738 = -0x1204;

s32 D_800B673C = 0x508;

s32 D_800B6740 = -0x38;

s32 D_800B6744 = -0xDC4;

s32 D_800B6748 = 0x688;

s32 D_800B674C = -0x28;

extern s32 D_800B6738;
extern s32 D_800B673C;
extern s32 D_800B6740;
extern s32 D_800B6744;
extern s32 D_800B6748;
extern s32 D_800B674C;
extern SVECTOR D_800B72E8;
extern SVECTOR D_800B73F8;
extern SVECTOR D_800B63D4;
extern SVECTOR D_800B6E00;
extern SVECTOR D_800B6E90;
extern s16 D_800B70E8;
extern s16 D_800B71C8;
extern s16 D_800B71C0;
extern void SetFogNear(s32 a, s32 h);
extern void func_800862A0(s32 a);
void func_800863D0(s32 a, s32 b);

void func_8006851C(s16 y, s16 unused) {
    s16 vy = D_800B673C;
    s16 vz = D_800B6738;

    D_800B72E8.vx = 0;
    D_800B72E8.vz = 0;
    D_800B72E8.vy = y;
    D_800B73F8.vx = 0;
    D_800B73F8.vz = vz;
    D_800B73F8.vy = vy;
    func_80024F70(&D_800B72E8, &D_800B73F8, &D_800B63D4, &D_800B6E00);
    func_80024B8C((Unk8002A35C *)&D_800B63D4, (Unk8002A35C *)&D_800B6E00, (Unk8002A35C *)&D_800B6E90);
    D_800B6E90.vx -= D_800B6740;
    func_800863D0(D_800B70E8 / 2, D_800B71C8 / 2);
    SetFogNear(0x7D00, 0x100);
    func_800862A0(0x100);
    D_800B71C0 = 0x100;
    func_8002069C();
}

void func_8006861C(s16 y, s16 unused) {
    s16 vy = D_800B6748;
    s16 vz = D_800B6744;

    D_800B72E8.vx = 0;
    D_800B72E8.vz = 0;
    D_800B72E8.vy = y;
    D_800B73F8.vx = 0;
    D_800B73F8.vz = vz;
    D_800B73F8.vy = vy;
    func_80024F70(&D_800B72E8, &D_800B73F8, &D_800B63D4, &D_800B6E00);
    func_80024B8C((Unk8002A35C *)&D_800B63D4, (Unk8002A35C *)&D_800B6E00, (Unk8002A35C *)&D_800B6E90);
    D_800B6E90.vx -= D_800B674C;
    func_800863D0(D_800B70E8 / 2, D_800B71C8 / 2);
    SetFogNear(0x7D00, 0x100);
    func_800862A0(0x100);
    D_800B71C0 = 0x100;
    func_8002069C();
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006871C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6750);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6758);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk80069368;

extern SVECTOR D_800B63D4;

void func_80069368(void) {
    Unk80069368 *p = (Unk80069368 *)D_800B6DE0->vals;
    SVECTOR v;
    SVECTOR rot;

    v.vz = p->unk0;
    v.vy = 0;
    v.vx = 0;
    rot.vy = p->unk2;
    rot.vx = 0;
    rot.vz = 0;
    func_80024F70(&rot, &v, &D_800B63D4, (SVECTOR *)&D_800B7418);
    p->unk0 += p->unk4;
    p->unk2 += p->unk6;
    if (p->unkC-- < 0) {
        p->unkC = func_800754C8(0x20);
        p->unkA = func_800754C8(0x80) - 0x40;
        p->unk8 = func_800754C8(0x834);
    }
    p->unk6 = func_80025570(p->unk6, p->unkA, 1);
    if (p->unk0 < p->unk8) {
        p->unk4 = func_80025570(p->unk4, 0x40, 2);
    } else {
        p->unk4 = func_80025570(p->unk4, -0x40, 2);
    }
}

void func_80069368(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk80069474;

void func_80069474(void) {
    Unk80069474 *p = (Unk80069474 *)D_800B6DE0->vals;

    p->unk0 = 0;
    p->unk8 = 0x500;
    p->unk4 = 0;
    p->unk6 = 0x20;
    p->unkC = func_800754C8(0x20);
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80069368;
    }
}

extern s16 D_800B741A;

void func_800694F8(void) {
    D_800B7418 = 0;
    D_800B741A = 0;
    D_800B741C = 0;
}

typedef struct {
    s16 next;
    u32 score;
    char name[12];
} ScoreEntry;

typedef struct {
    ScoreEntry e[10];
    s16 free;
    s16 head;
    s16 last;
} ScoreTable;

typedef struct {
    s16 unk0;
    u8 pad2[0x2];
    s32 unk4;
    Unk80035384 unk8;
    Unk80035384 unk34;
    Unk80035384 unk60;
    Unk80035384 unk8C[8];
    u8 pad1EC[0x40];
    s16 unk22C;
    s16 unk22E;
    s16 unk230;
    u8 pad232[0x34];
    u8 unk266[26];
    u8 unk280[26];
    u8 pad29A[0x18];
    s16 unk2B2;
    s16 unk2B4;
    s16 unk2B6;
    s16 unk2B8;
    s16 unk2BA;
    s16 unk2BC;
    s16 unk2BE[26];
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
} Unk80069518;
extern struct Task *D_801F7540[];
s16 func_80069864(ScoreTable *t, u32 score, char *name);
void func_800673DC(s32 a, s16 b);
void func_8006871C(void);
void func_8006A474(void);

void func_80069518(void) {
    s16 i;
    Unk80069518 *p = (Unk80069518 *)D_800B6DE0->vals;
    u8 *t = &D_800B7370->maps[D_800B7370->unk1780][0xF0];

    func_80023754(0xA);
    D_800B61FC = D_8009348C;
    func_8002625C();
    func_800246A8(0x200);
    D_800B6BD8 = D_800B70E8 >> 1;
    D_800B6BE0 = D_800B71C8 >> 1;
    func_800739F8();
    func_8003DC78(6);
    func_80065D58(1);
    p->unk2F4 = 3600;
    p->unk2F6 = 0;
    D_801F7540[19] = D_800B6DE0;
    func_8007307C(func_80069474, 3, 0xE);
    func_80035384(&p->unk8);
    func_80034FD8(&p->unk8, 1);
    func_80035448((Anim *)&p->unk8, 0x19, 0, 0, 8);
    func_80035448((Anim *)&p->unk8, 0x43, 0, 0, 8);
    i = 7;
    do {
        func_80035384(&p->unk8C[i]);
        func_80034FD8(&p->unk8C[i], 1);
        func_80035448((Anim *)&p->unk8C[i], 0x19, 0, 0x52, 8);
        func_80035448((Anim *)&p->unk8, 0x43, 0, 0, 8);
    } while (i--);
    func_80035384(&p->unk34);
    func_80034FD8(&p->unk34, 0);
    func_80035448((Anim *)&p->unk34, 7, func_800353DC(7), 0x52, 8);
    p->unk22E = -0x80;
    p->unk2BC = -0x708;
    p->unk2F2 = 0x5D0;
    p->unk2B6 = 0x500;
    p->unk2B4 = 1;
    p->unk2B8 = 0x1A;
    p->unk2BA = 0x3C;
    p->unk2B2 = 0;
    p->unk230 = 0;
    p->unk4 = D_800B6A6C;
    p->unk22C = p->unk0;
    if (func_80069864((ScoreTable *)t, p->unk4, NULL)) {
        i = 25;
        do {
            p->unk266[i] = 0xFF;
            p->unk2BE[i] = 0;
            p->unk280[i] = 0;
            func_800673DC(i, i * 3);
        } while (i--);
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8006871C;
        }
        func_8006871C();
    } else {
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8006A474;
        }
        func_8006A474();
    }
}

extern char *strcpy(char *, const char *);

s16 func_80069864(ScoreTable *t, u32 score, char *name) {
    ScoreEntry *e;
    s16 ret = 0;
    s16 prev = -1;
    s16 n = 9;
    s16 cur = t->head;
    s16 i;

    do {
        e = &t->e[cur];
        if (e->score <= score) {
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

extern s16 D_800982E4[];
extern u8 D_800B6394[];

void func_800699F4(ScoreTable *t, s16 time) {
    s16 *tbl;
    u8 top[3];
    u8 bottom[3];
    s16 n;
    s16 i;
    s16 y0;
    u32 prev;
    s16 rank;
    s32 h;
    s32 sy;
    ScoreEntry *e;
    s32 sy2;
    s16 cur;
    s16 a, b;
    s16 y;

    tbl = D_800982E4;
    i = 0;
    prev = 0;
    rank = 1;
    y0 = func_80072734(0x38, 0x10E, time);
    h = (s16)func_80072734(0x400, 0x1FA0, time);
    cur = t->head;
    sy = (h * 0x800) >> 12;
    n = 0;
    sy2 = sy;
loop:
    // FAKE: one pass per row; the extra loop level only sets the register order (y, cur, t)
    while (1) {
        a = i * 17 + D_800B6CC8;
        top[0] = ((tbl[(a * 16) & 0xFF0] * 127) >> 12) + 127;
        top[1] = ((tbl[(a * 19) & 0xFFF] * 127) >> 12) + 127;
        b = (i + 1) * 17 + D_800B6CC8;
        top[2] = ((tbl[(a * 6) & 0xFFE] * 127) >> 12) + 127;
        bottom[0] = ((tbl[(b * 16) & 0xFF0] * 127) >> 12) + 127;
        bottom[1] = ((tbl[(b * 19) & 0xFFF] * 127) >> 12) + 127;
        bottom[2] = ((tbl[(b * 6) & 0xFFE] * 127) >> 12) + 127;
        y = y0 + ((h * i << 6) >> 12);
        e = &t->e[cur];
        if (prev != e->score) {
            func_80076EF4(0x32, y, rank, 0xBB8, sy, top, bottom);
            prev = e->score;
            func_80076E28(0x94, y, prev, 0x658, sy, top, bottom, 10);
            rank++;
        }
        if (cur == t->last && (D_800B6CC8 & 8)) {
            func_80076478(0x160, y, e->name, 0xC00, sy, D_800B63E0, D_800B6394);
        } else {
            func_80076478(0x160, y, t->e[cur].name, 0xC00, sy2, top, bottom);
        }
        i++;
        cur = t->e[cur].next;
        if (++n < 10)
            goto loop;
        break;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk80069DC4;

extern RECT D_800B6760;
extern char D_800939F4[];
extern u8 D_800B6400[];
extern u8 D_800B63E8[];
extern s16 D_800B73C8;
extern volatile s32 D_800B6FB0[];
extern s32 D_800B6FB4;
extern void func_8006A434(void);
extern void func_80067E08(void);
extern void func_80063A00(void);
extern void func_8007345C(void);
extern void func_800735F8(s16 mask);
extern void func_80076478(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_80069DC4(void) {
    Unk80069DC4 *d = (Unk80069DC4 *)D_800B6DE0->vals;
    RECT unused = D_800B6760;
    ScoreTable *t = (ScoreTable *)&D_800B7370->maps[D_800B7370->unk1780][0xF0];
    s16 y;
    s32 dy;
    s32 x;

    D_800B73C8 = 8;
    if ((s16)func_800622D4() != 0 || d->unk14-- < 0) {
        if (D_800B72A0 == 4) {
            if (D_800B7370->maps[D_800B7370->unk1780][2] == 100
                && D_800B7370->maps[D_800B7370->unk1780][0xC] == D_800B7370->maps[D_800B7370->unk1780][2]
                && D_800B7370->maps[D_800B7370->unk1780][0x16] == D_800B7370->maps[D_800B7370->unk1780][0xC]) {
                D_800B6AA0 = 9;
                return;
            }
            D_800B72A0 = 1;
        }
        if (D_800B6FB0[0] != 0 || D_800B6FB4 != 0) {
            D_800B7370->unk178E = 0;
        }
        if (D_800B7370->unk178E != 0) {
            D_800B6AA0 = 9;
        } else {
            D_800B6AA0 = 2;
        }
        D_800B6D38 = 0;
        D_800B6B08 = 6;
        func_800735F8(2);
        t->last = -1;
        func_8007345C();
        return;
    }
    D_800B73C8 = 9;
    D_800B639E = 3;
    if (d->unk12-- < 0 && d->unk10 != 0) {
        func_8006A434();
        d->unk12 = 2;
        d->unk10--;
    }
    func_80076478(0x100, 0x18, func_80078980(D_800939F4), 0xBB8, 0x578, D_800B6400, D_800B63E8);
    func_800699F4(t, d->unk4);
    d->unk4 = func_80025570(d->unk4, 0, 0x40);
    func_8006851C(d->unk0, d->unk2);
    D_800B73C8 = 10;
    y = d->unk2;
    d->unk2 = y + d->unkC;
    x = (u16)d->unk0 + 1;
    dy = y - d->unk2;
    dy >>= 1;
    x += ABS(dy);
    d->unk0 = x;
    if (d->unk2 < 0xC8) {
        d->unk2 = 0xC8;
    }
    if (d->unk2 > d->unk6 && d->unkC >= -0x3F) {
        d->unkC--;
    }
    if (d->unk2 < d->unk6 && d->unkC < 0x40) {
        d->unkC++;
    }
    if (d->unkC == 0 && d->unkE == 0) {
        d->unkE = -1;
        d->unk6 = d->unk2;
    }
    if (d->unkA-- < 0) {
        d->unkA = func_800754C8(60) + 30;
        d->unk6 = func_800754C8(3048) + 200;
        d->unkE = 0;
    }
    D_800B73C8 = 11;
    func_80067E08();
    D_800B73C8 = 12;
    func_80063A00();
    D_800B73C8 = 13;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6760);

u8 D_800B6768 = 0;

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B676C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6770);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6774);

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xE];
} Unk80096104;

extern Unk80096104 D_80096104[];

typedef struct {
    u8 pad0[0x1A8];
    Anim anim;
    u8 pad1C8[0xC];
    s16 unk1D4;
    u8 pad1D6[2];
    s16 unk1D8;
} Unk8006A1CC;

void func_8006A1CC(Unk8006A1CC *p) {
    s16 r = func_800754C8(0x57);

    func_8003553C(&p->anim, D_80096104[r].unk0, 0, 0x52, 0x10);
    func_8004FBEC((Unk8004FBEC *)p, D_80096104[r - 1].unk2);
    p->unk1D4 = 0;
    p->unk1D8 = 0;
}

typedef struct {
    SVECTOR rot;
    u8 pad8[0x16C];
} Unk80061844_Model;
typedef struct {
    Unk8002A35C pos;
    u8 pad6[0x26];
    Unk80061844_Model model;
    Anim anim;
    u8 pad1C0[0x10];
    SVECTOR vel;
    SVECTOR unk1D8;
    SVECTOR v1E0;
    SVECTOR v1E8;
    u8 pad1F0[0xC];
    struct Task *unk1FC;
    s32 unk200;
} Unk80061844;

typedef struct {
    u8 pad0[0x34];
    SVECTOR rot;
    u8 pad3C[0x16C];
    Anim anim;
    u8 pad1C8[0x38];
    s32 unk200;
} Unk8006A268;

void func_8006A268(Unk80061844 *obj) {
    Unk8006A268 *p = (Unk8006A268 *)obj;

    D_800B72E8.vx = 0;
    D_800B72E8.vz = 0;
    D_800B72E8.vy = func_800754C8(0x1000);
    D_800B73F8.vx = 0;
    D_800B73F8.vz = 0xAF0;
    D_800B73F8.vy = 0;
    func_80024F70(&D_800B72E8, &D_800B73F8, &D_800B63D4, (SVECTOR *)p);
    p->rot.vx = 0;
    p->rot.vz = 0;
    p->rot.vy = D_800B72E8.vy + 0x800;
    p->unk200 = 0;
    func_80035384(&p->anim);
    func_80035448(&p->anim, D_80096104[0].unk0, 0, 0x52, 0x10);
    func_80034DF4(&p->anim, (s16)func_800754C8(20));
    func_8006A1CC(p);
}

void func_8006A1CC();

void func_8006A350(void) {
    Unk80054100 *p = (Unk80054100 *)D_800B6DE0->vals;
    s16 scale = 0x1000;
    s16 d = func_80077398((Unk8002A35C *)p, (Unk8002A35C *)&D_800B63D4);

    if (d > 0x9F0) {
        scale = 0x1000 - (d - 0x9F0) * 16;
        if (scale < 0) {
            scale = 0;
        }
    }
    func_80035A18(p, p->unk34, scale, 0, p->unk1A8);
    func_80053404(p);
    if ((s16)func_8003580C(p->unk1A8)) {
        func_8006A1CC(p);
    }
    if (d > 0xAF1) {
        func_8006A268(p);
    }
}

extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);
extern void func_8006A268(Unk80061844 *obj);
extern void func_8006A350(void);

void func_8006A434(void) {
    Unk8003BA6C_Task *task;

    task = func_8007307C(func_8006A350, 3, 0x2a0);
    if (task != NULL) {
        func_8006A268((Unk80061844 *)task->data);
    }
}

extern s16 D_800B7238;
extern s16 D_800B73C8;
extern s16 D_800B6AA0;
void func_8003DE20(void);
void func_80069DC4(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk8006A474;

void func_8006A474(void) {
    Unk8006A474 *p = (Unk8006A474 *)D_800B6DE0->vals;

    D_800B73C8 = 7;
    D_800B6AA0 = 2;
    p->unk4 = 0x1000;
    p->unkA = 30;
    p->unk6 = 0x5D0;
    p->unkC = 0;
    p->unk14 = 300;
    p->unk10 = 6;
    p->unk12 = 30;
    if (D_800B7238 == 2) {
        func_8003DE20();
    }
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80069DC4;
    }
    func_80069DC4();
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006A538);

typedef struct {
    SVECTOR pos[12];
    s16 unk60;
    s16 pad62;
    s32 unk64[12];
    s32 unk94[12];
    s16 unkC4[12];
    s16 unkDC[12];
    s16 unkF4[12];
    s16 unk10C[12];
    s16 unk124[12];
    s16 unk13C[12];
    u8 unk154[12];
} Unk8006AC48;

extern void func_8006A538();
extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);
extern int func_80072734(s32 a, s32 b, s32 t);
extern s16 D_800982E4[];
extern s32 D_800B6434;
void func_800658EC(s16 id);
void func_80065C10(s16 arg);

void func_8006AC48(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8006AC48 *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = func_8007307C(func_8006A538, 3, 0x164);
    if (task == NULL) {
        return;
    }
    D_800B6434 = 0x3FFF;
    i = 11;
    d = (Unk8006AC48 *)task->data;
    do {
        if (i < 4) {
            t = func_800754C8(0x400);
        } else {
            t = func_800754C8(3000) + 0x400;
        }
        ang = i * 0x155;
        r = func_80072734(0, 400, t);
        d->unk94[i] = func_80072734(0x1000, 0x1000, t);
        if (t < 0x800) {
            d->unk64[i] = func_80072734(30, 150, t);
            d->unk13C[i] = 0;
            d->unkC4[i] = func_80072734(0x5A8, 1000, t);
            d->unkF4[i] = func_800754C8(8) + 16;
            d->unk154[i] = 0xFF;
            d->pos[i].vy = pos->vy;
        } else {
            d->unk64[i] = func_80072734(200, 200, t);
            d->unk94[i] = 0x800;
            d->unkC4[i] = func_80072734(4, 8, t);
            d->unk13C[i] = func_80072734(0x28, 0x30, t);
            d->unkF4[i] = func_800754C8(8) + 32;
            d->unk154[i] = 0;
            d->pos[i].vy = pos->vy + 120;
        }
        d->unk10C[i] = func_80072734(0x30, 0x30, t);
        d->pos[i].vx = pos->vx + ((D_800982E4[ang] * r) >> 12);
        d->pos[i].vz = pos->vz + ((D_800982E4[(ang + 0x400) & 0xFFF] * r) >> 12);
        d->unkDC[i] = func_800754C8(800) + 100;
        if ((s16)func_800754C8(2)) {
            d->unkF4[i] = -d->unkF4[i];
        }
    } while (i--);
    d->unk60 = 0xFF;
    func_800658EC(0x40);
    func_80065C10(0x3F);
}

extern Unk800B6F00 *D_800B6F00;

void func_8006AF40(void) {
    D_800B6F00->unk10 = D_800B6F00->unk10 == 0;
}

void func_8006AF60(void) {
    D_800B6F00->unk0 ^= 1;
}

void func_8006AF80(void) {
    D_800B6F00->unk2 ^= 1;
}

void func_8006AFA0(void) {
    D_800B6F00->unkC = D_800B6F00->unkC == 0;
}

void func_8006AFC0(void) {
    D_800B6F00->unkE = D_800B6F00->unkE == 0;
}

void func_8006AFE0(void) {
    D_800B6CC0 = 99;
    D_800B6E58 = 99;
}

extern u8 D_800B6768;
extern u8 D_800BD984[];

void func_8006AFFC(u8 c) {
    D_800B6768 = (D_800B6768 + 1) % 16;
    D_800BD984[D_800B6768] = c;
}

typedef struct {
    u8 code[16];
    void (*func)(void);
} Unk800974B4;

extern Unk800974B4 D_800974B4[];
extern volatile s32 D_800B6FE8[];
extern s32 D_800B6D60;
extern u16 D_8009B464;
extern u16 D_8009B466;
extern u16 D_8009B468[];
extern u16 D_8009B46A;
extern u16 D_8009B46C;
extern u16 D_8009B46E;
extern u16 D_8009B470;
extern u16 D_8009B472;

s32 func_8006B040(void) {
    s16 pad = D_800B6FE8[0];
    s16 hit = 0;
    s16 i, j, k;

    if (!(*(volatile s32 *)&D_800B6D60 & 2)) {
        return 0;
    }
    if (pad & 0xF0) {
        if (pad & D_8009B46C) {
            func_8006AFFC('A');
        } else if (pad & D_8009B472) {
            func_8006AFFC('E');
        } else if (pad & D_8009B46E) {
            func_8006AFFC('O');
        } else if (pad & D_8009B470) {
            func_8006AFFC('X');
        }
        hit = -1;
    }
    if (pad & 0xF000) {
        if (pad & D_8009B464) {
            func_8006AFFC('U');
        } else if (pad & D_8009B466) {
            func_8006AFFC('D');
        } else if (pad & D_8009B468[0]) {
            func_8006AFFC('L');
        } else if (pad & D_8009B46A) {
            func_8006AFFC('R');
        }
        hit = -1;
    }
    if (hit == 0) {
        return 0;
    }
    for (i = 0; ; i++) {
        k = D_800B6768;
        if (D_800974B4[i].code[0] == 0) {
            return 0;
        }
        for (j = 0; j < 16; j++) {
            if (D_800974B4[i].code[j] == 0) {
                D_800974B4[i].func();
                return -1;
            }
            if (D_800974B4[i].code[j] != D_800BD984[k]) {
                break;
            }
            k = (k - 1) % 16;
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006B2C4);

typedef struct {
    u8 pad0[0x60];
    SVECTOR pos;
    u8 pad68[4];
    s32 unk6C[12];
    s16 unk9C[12];
    s16 unkB4[12];
    s16 unkCC[12];
    s16 unkE4[12];
    s16 unkFC[12];
    s16 unk114[12];
    s16 unk12C[12];
    s16 unk144[12];
    s16 unk15C;
    s16 unk15E;
    s16 unk160;
    s16 unk162;
    s16 unk164;
} Unk8006B800;

void func_8006B2C4(void);

void func_8006B800(SVECTOR *pos) {
    Unk8003BA6C_Task *t = func_8007307C(func_8006B2C4, 3, 0x168);
    Unk8006B800 *d;
    s16 i;
    s16 r;
    s32 j;
    s32 x;

    if (t != NULL) {
        d = (Unk8006B800 *)t->data;
        d->pos.vx = pos->vx;
        d->pos.vy = pos->vy;
        d->pos.vz = pos->vz;
        i = 11;
        do {
            r = func_800754C8(0x1000);
            x = func_80072734(0x32, 0x32, r);
            j = i;
            d->unk6C[j] = x;
            d->unk114[j] = func_80072734(2, 2, r);
            d->unkFC[j] = func_80072734(6, 10, r);
            d->unk9C[j] = j * 341;
            d->unkCC[j] = 0xF0;
            d->unkB4[j] = 0x80;
            d->unk12C[j] = func_800754C8(0x1000);
            d->unk144[j] = func_800754C8(10) + 10;
            d->unk15C = 9;
            d->unk162 = 0x1E;
            d->unk164 = 2;
        } while (i--);
    }
}

void func_8006B95C(SVECTOR *pos) {
    Unk8003BA6C_Task *t = func_8007307C(func_8006B2C4, 3, 0x168);
    Unk8006B800 *d;
    s16 i;
    s16 r;
    s32 j;
    s32 x;

    if (t != NULL) {
        d = (Unk8006B800 *)t->data;
        func_800658EC(0x3E);
        d->pos.vx = pos->vx;
        d->pos.vy = pos->vy;
        d->pos.vz = pos->vz;
        i = 11;
        do {
            r = func_800754C8(0x1000);
            x = func_80072734(6, 8, r);
            j = i;
            d->unk114[j] = x;
            d->unk164 = 6;
            d->unk6C[j] = func_80072734(0x28, 0x28, r);
            d->unkFC[j] = func_80072734(0xF, 0x1E, r);
            d->unk9C[j] = j * 341;
            d->unkCC[j] = 0xF0;
            d->unkB4[j] = 0x80;
            d->unk12C[j] = func_800754C8(0x1000);
            d->unk144[j] = func_800754C8(10) + 10;
            d->unk15C = 7;
            d->unk162 = 0x28;
        } while (i--);
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006BAC0);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006BC98);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Unk8006C1B4;

typedef struct {
    u8 pad0[0x378];
    s16 unk378;
    s16 unk37A;
} Unk8006C1B4Src;

void func_8006BC98(void);

void func_8006C1B4(void) {
    Unk8006C1B4Src *src = (Unk8006C1B4Src *)D_801F7548->vals;
    struct Task *t;
    Unk8006C1B4 *p;

    if (D_801F7548 != NULL) {
        t = func_8007307C(func_8006BC98, 0x10, 0xA);
        if (t != NULL) {
            p = (Unk8006C1B4 *)t->vals;
            p->unk0 = 0;
            p->unk2 = 0x80;
            p->unk4 = 0;
            p->unk6 = src->unk378;
            p->unk8 = src->unk37A;
            if (p->unk6 > D_800B70E8 || p->unk6 < 0 || p->unk8 < 0 || p->unk8 > D_800B71C8) {
                p->unk6 = D_800B70E8 >> 1;
                p->unk8 = D_800B71C8 >> 1;
            }
        }
    }
}

extern s16 D_800B6DC8;

void func_8006C298(void) {
    if ((D_8009B46A & D_800B6FE8[D_800B6DC8]) || (D_8009B470 & D_800B6FE8[D_800B6DC8])) {
        func_80067138();
        D_800B7370->unk1782 = (D_800B7370->unk1782 + 1) % 6;
    }
    if (D_8009B468[0] & D_800B6FE8[D_800B6DC8]) {
        func_80067138();
        D_800B7370->unk1782 = (D_800B7370->unk1782 + 5) % 6;
    }
}

extern volatile s32 D_800B6FE8[];
extern s16 D_800B6DC8;
extern u16 D_8009B468[];

void func_8006C3DC(void) {
    if ((D_8009B468[1] & D_800B6FE8[D_800B6DC8]) || (D_8009B468[4] & D_800B6FE8[D_800B6DC8])) {
        func_80067138();
        D_800B7370->unk1780++;
    }
    if (D_8009B468[0] & D_800B6FE8[D_800B6DC8]) {
        func_80067138();
        D_800B7370->unk1780--;
    }
    D_800B7370->unk1780 &= 7;
}

extern s16 D_800B6AA0;
extern s16 D_800B6CB8;
extern s16 D_800B6CB0;
extern s32 D_800B6D08;
void func_8004D264(void);

void func_8006C4D8(void) {
    D_800B6AA0 = 3;
    D_800B6CB8 = 1;
    func_8004D264();
    D_800B6CB0 = 5;
    D_800B7260 = 0;
    D_800B6A6C = 0;
    D_800B6C48 = 0;
    D_800B6D08 = 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006C53C);

extern s16 D_800B6AA0;

void func_8006C638(s32 arg0, s32 arg1) {
    D_800B6AA0 = 9;
}

typedef struct {
    u8 pad0[0x1C];
    void *unk1C;
    s16 unk20[7];
    s16 unk2E[7];
    s16 unk3C;
    s16 pad3E;
    s16 unk40;
    s16 pad42;
    s16 unk44;
} Unk8006C64C;

void func_8006C64C(Unk8006C64C *p) {
    s16 i;

    p->unk44 = 0;
    i = 4;
    do {
        p->unk2E[i] = 0;
        p->unk20[i] = 0x1000;
    } while (i--);
    p->unk3C = 0;
    p->unk2E[0] = 2;
    p->unk40 = 0;
}

typedef struct {
    u8 pad0[0x1C];
    u8 *unk1C;
} Unk8006C690;

extern u8 D_800975DC[];

void func_8006C690(Unk8006C690 *obj) {
    D_800B6F00->unk0 = 0;
    obj->unk1C = D_800975DC;
    func_8006C64C(obj);
}

typedef struct {
    u8 pad0[0x3E];
    s16 unk3E;
} Unk8006C714;

extern s16 D_800B6CE0;

void func_8006C6C4(Unk8006C714 *obj) {
    obj->unk3E = 0;
    D_800B6CE0 = -1;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006C6DC);

void func_8006C714(Unk8006C714 *obj) {
    obj->unk3E = 0;
}

void func_8006C71C(Unk8006C714 *obj) {
    D_800B6AA0 = 2;
    obj->unk3E = 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006C730);

extern s16 D_800982E4[];

void func_8006C8E4(void *p, void *q, s16 ang) {
    u8 *a = p;
    u8 *b = q;
    s32 v;
    u8 c;

    v = (D_800982E4[ang & 0xFFF] * 255) >> 12;
    c = v;
    if (v < 0) {
        a[0] = 0;
    } else {
        a[0] = c;
    }
    v = (D_800982E4[(ang + 0x400) & 0xFFF] * 255) >> 12;
    c = v;
    if (v < 0) {
        a[1] = 0;
    } else {
        a[1] = c;
    }
    v = (D_800982E4[(ang + 0x800) & 0xFFF] * 255) >> 12;
    c = v;
    if (v < 0) {
        a[2] = 0;
    } else {
        a[2] = c;
    }
    v = D_800982E4[(ang * 2) & 0xFFF] * 255;
    c = ABS(v) >> 12;
    b[0] = c;
    b[1] = c;
    b[2] = c;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} POLY_G4;

extern void SetPolyG4(POLY_G4 *p);

void func_8006C9F4(s16 t, s32 y) {
    POLY_G4 *p = D_800B7140;
    POLY_G4 *prim = p;
    s16 c;
    SVECTOR unused;

    if ((u8 *)p - D_800B70A8 > 0xD7B7) {
        return;
    }
    p->x0 = p->x2 = 0x128;
    p->x1 = p->x3 = 0x1B4;
    p->y0 = p->y1 = y - 8;
    p->y2 = p->y3 = y + 8;
    func_8006C8E4(&p->r0, &p->r2, t);
    func_8006C8E4(&p->r1, &p->r3, t);
    SetPolyG4(p);
    p++;
    AddPrim(D_800B7018 + 2, prim);
    p->x0 = p->x2 = func_80072734(0x128, 0x1A0, t);
    p->x1 = p->x3 = func_80072734(0x12C, 0x1B4, t);
    p->y0 = p->y1 = y - 9;
    p->y2 = p->y3 = y + 9;
    c = func_80072734(0x78, 0xFF, t);
    p->r0 = c;
    p->g0 = c;
    p->b0 = c;
    p->r1 = c;
    p->g1 = c;
    p->b1 = c;
    c >>= 1;
    p->r2 = c;
    p->g2 = c;
    p->b2 = c;
    p->r3 = c;
    p->g3 = c;
    p->b3 = c;
    SetPolyG4(p);
    AddPrim(D_800B7018 + 1, p++);
    D_800B7140 = p;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006CB88);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006CD80);

typedef struct {
    s16 buf;
    s16 env;
    u8 pad4[0xC];
} Unk800B61FC;

typedef struct {
    DRAWENV draw;
    DISPENV disp;
} Unk801F9884;

extern Unk801F9884 D_801F9884[];
extern DRAWENV *PutDrawEnv(DRAWENV *env);
extern void DrawOTag(u32 *ot);
extern u32 *ClearOTagR(u32 *ot, s32 n);
extern int VSync(int mode);
extern s16 D_800B73C0;
extern s32 D_800B63A8;
void func_80074AE4(void);

void func_8006D640(void) {
    s16 buf;
    s16 i;
    s16 idx;
    u8 unused[8];

    D_800B61FC = D_8009348C;
    func_800665B4();
    func_80074AE4();
    idx = D_800B73D8;
    D_800B73D8 = D_800B73D8 + 1;
    buf = ((Unk800B61FC *)D_800B61FC)[idx].buf;
    if (((Unk800B61FC *)D_800B61FC)[D_800B73D8].buf == -1) {
        D_800B73D8 = 0;
    }
    if (buf != ((Unk800B61FC *)D_800B61FC)[D_800B73D8].buf) {
        D_800B7400 = buf;
        if (D_800B6F80 != (s16)D_800B7400) {
            i = 3;
            do {
                VSync(0);
                if (D_800B6F80 == (s16)D_800B7400) {
                    break;
                }
            } while (i--);
        }
    }
    PutDrawEnv(&D_801F9884[((Unk800B61FC *)D_800B61FC)[D_800B73D8].env].draw);
    DrawOTag(D_800B7018 + 0x3FF);
    D_800B73C0 = (D_800B73C0 + 1) & 1;
    D_800B63A8++;
    DrawSync(0);
    ClearOTagR(D_800B7018, 10);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006D80C);

extern char D_8009361C[];
extern char D_8009380C[];
extern u8 D_800B63F0[];
extern s32 D_800B6D64;
s16 func_8006DE18(void);
void func_8006D80C(void *p, s32 a, s32 b, s32 c);
void func_8006CD80(void *p, s32 a);

void func_8006DC08(void) {
    void *p = D_800B6DE0->vals;

    if (D_800B6AA0 != 9) {
        func_800665B4();
        D_800B6DC8 = func_8006DE18();
        func_80076478(0xA0, 0x4B, func_80078980(D_8009361C), 0xA28, 0x800, D_800B63F0, D_800B63E8);
        func_80076478(0xA0, 0x87, func_80078980(D_8009380C), 0xC80, 0x400, D_800B63E8, D_800B63F0);
        func_8006D80C(p, 0, 0, 0);
        func_8006CD80(p, 0);
        if (*(volatile s32 *)&D_800B6D60 != 0 || D_800B6D64 != 0) {
            D_800B7370->unk178E = 0;
        }
    }
}

extern u8 D_80097ABC[];
extern u8 D_80097A20[];
void func_8003D824(void);
void func_8006DC08(void);

typedef struct {
    u8 pad0[0x1C];
    u8 *unk1C;
    u8 pad20[0x2A];
    s16 unk4A;
} Unk8006DD40;

void func_8006DD40(void) {
    Unk8006DD40 *p = (Unk8006DD40 *)D_800B6DE0->vals;

    func_8003D824();
    func_80066474();
    if (D_800B7370->maps[D_800B7370->unk1780][0xE] != 0) {
        p->unk1C = D_80097ABC;
    } else {
        p->unk1C = D_80097A20;
    }
    p->unk4A = 1;
    func_8006C64C(p);
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8006DC08;
    }
}

extern u16 D_8009B486;
extern u16 D_8009B488;
extern u16 D_8009B48A;
extern u16 D_8009B480;
extern u16 D_8009B482;
extern u16 D_8009B47E;

s16 func_8006DE18(void) {
    if (D_800B6B70 == 1) {
        return 0;
    }
    if (D_800B6B70 == 4) {
        if (D_8009B486 & D_800B6FE8[0]) {
            D_800B6FEC |= D_8009B470;
        }
        if (D_8009B488 & D_800B6FE8[0]) {
            D_800B6FEC |= D_8009B466;
        }
        if (D_8009B48A & D_800B6FE8[0]) {
            D_800B6FEC |= D_8009B47E;
        }
    }
    if (D_800B6B70 == 2) {
        if (D_8009B480 & D_800B6FE8[0]) {
            D_800B6FEC |= D_8009B470;
        }
        if (D_8009B482 & D_800B6FE8[0]) {
            D_800B6FEC |= D_8009B466;
        }
    }
    return 1;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006DF98);

extern u8 D_800975DC[];
extern u8 D_800977B0[];
extern u8 D_80097678[];
extern u8 D_80097714[];
extern u8 D_8009784C[];
extern u8 D_800978E8[];
extern u8 D_80097984[];
extern u8 *D_800BDA74[7];
extern s16 D_800B71A0;
extern s16 D_800B7428;
void func_8006DF98(void);

typedef struct {
    u8 pad0[0x18];
    s16 unk18;
    u8 pad1A[0x28];
    s16 unk42;
} Unk8006E740;

void func_8006E740(void) {
    struct Task *t = D_800B6DE0;
    Unk8006E740 *p;

    t->unk28 = 0xFF;
    p = (Unk8006E740 *)t->vals;
    D_800B6DE0->unk29 = 0;
    D_800B6DE0->unk2A = 0;
    p->unk18 = -1;
    p->unk42 = 0;
    D_800BDA74[0] = D_800975DC;
    D_800BDA74[1] = D_800977B0;
    D_800BDA74[2] = D_80097678;
    D_800BDA74[3] = D_80097714;
    D_800BDA74[4] = D_8009784C;
    D_800BDA74[5] = D_800978E8;
    D_800BDA74[6] = D_80097984;
    D_800B71A0 = 0;
    D_800B7428 = 0;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8006DF98;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    char unk12[0x20];
    s16 unk32;
} Unk8006E838;

extern u8 D_800B6400[];
extern u8 D_800B63E8[];

void func_8006E838(void) {
    Unk8006E838 *p = (Unk8006E838 *)D_800B6DE0->vals;
    SVECTOR v;

    if (p->unkC != 0) {
        p->unkC--;
        return;
    }
    v.vx = func_80072734(p->unk0, p->unk4, p->unkA);
    v.vy = func_80072734(p->unk2, p->unk6, p->unkA);
    func_80076478(v.vx, v.vy, p->unk12, 4000, p->unk10, D_800B6400, D_800B63E8);
    p->unkA -= p->unk8;
    if (p->unkA <= 0) {
        p->unkA = 0;
        if (--p->unk32 < 0 || (D_8009B468[4] & D_800B6FE8[D_800B6DC8])) {
            func_8007345C();
        }
    }
}

extern char D_80093868[];
extern char *D_80097BE4[];
extern char *func_80078980(char *);
extern char *func_8007891C(char *);
extern char *strcpy(char *, const char *);

void func_8006E960(void) {
    struct Task *t;
    Unk8006E838 *p;

    t = func_80072F2C(func_8006E838, 0x34);
    if (t != NULL) {
        p = (Unk8006E838 *)t->vals;
        p->unkE = D_800B7430 + 1;
        if (p->unkE < 10) {
            func_8007891C(func_80078980(D_80093868))[0] = p->unkE + '0';
            func_8007891C(func_80078980(D_80093868))[1] = 0;
        } else {
            func_8007891C(func_80078980(D_80093868))[0] = p->unkE % 10 + '0';
            func_8007891C(func_80078980(D_80093868))[1] = p->unkE / 10 + '0';
        }
        strcpy(p->unk12, func_80078980(D_80093868));
        p->unk10 = 1800;
        p->unkC = 10;
        p->unk6 = 90;
        p->unk4 = 600;
        p->unk2 = 90;
        p->unk0 = 0x100;
        p->unk32 = 30;
        p->unk8 = 400;
        p->unkA = 0x1000;
    }
    t = func_80072F2C(func_8006E838, 0x34);
    if (t != NULL) {
        p = (Unk8006E838 *)t->vals;
        strcpy(p->unk12, func_80078980(D_80097BE4[D_800B7430]));
        p->unk10 = 1800;
        p->unkC = 20;
        p->unk6 = 140;
        p->unk4 = -100;
        p->unk2 = 140;
        p->unk0 = 0x100;
        p->unkA = 0x1000;
        p->unk8 = 400;
        p->unk32 = 20;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006EBA0);

typedef struct {
    s16 unk0[16];
    s16 unk20[16];
    s16 unk40[16];
    s16 unk60[16];
    s16 unk80[16];
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
} Unk8006F110;

typedef struct {
    u8 pad0[0x18A];
    s16 unk18A;
    s16 unk18C;
    s16 unk18E;
    s16 unk190;
} Unk8006F110_Vals;

struct Task *func_800731DC(void (*fn)(), s16 size);
void func_8006EBA0();

void func_8006F110(s16 arg0) {
    Unk8006F110_Vals *v = (Unk8006F110_Vals *)D_801F7544->vals;
    struct Task *t;
    Unk8006F110 *d;
    s16 i;
    s32 j;

    if (D_801F7544 != NULL) {
        t = func_800731DC(func_8006EBA0, 0xA8);
        if (t != NULL) {
            D_800B6AA0 = 8;
            d = (Unk8006F110 *)t->vals;
            i = 15;
            do {
                d->unk20[i] = 0;
                d->unk60[i] = func_800754C8(5) + 2;
                d->unk40[i] = 0;
                d->unk80[i] = func_800754C8(8) + 8;
            } while (i--);
            i = 15;
            do {
                j = i;
                d->unk0[j] = j << 8;
            } while (i--);
            d->unkA4 = 0x1000;
            d->unkA6 = 0x10;
            d->unkA0 = func_800754C8(0x1000);
            d->unkA2 = arg0;
            v->unk18A = 0x60;
            v->unk18E = 0x30;
            if ((s16)func_800754C8(2) != 0) {
                v->unk18E = -0x30;
            }
            v->unk18C = 0;
            v->unk190 = -1;
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006F258);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006F9B0);

s16 func_8006FD28(SVECTOR *v) {
    return 0x1000 - (SquareRoot0((v->vx * v->vx + v->vz * v->vz) >> 4) << 14) / 16000;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8006FDB8);

typedef struct {
    u8 pad0[0xF4];
    SVECTOR unkF4;
    s16 unkFC;
} Unk800702F0;

typedef struct {
    u8 pad0[0x378];
    s16 unk378;
    s16 unk37A;
} Unk800702F0_T;

extern struct Task *D_801F7540[];
extern s32 D_801F9A90;
void func_8005D82C();

void func_800702F0(Unk800702F0 *o) {
    DVECTOR sxy;
    SVECTOR d;
    SVECTOR r;
    Unk800702F0_T *t;
    s32 k;

    if (D_801F7540[2] == NULL || D_800B6AA0 == 5) {
        return;
    }
    t = (Unk800702F0_T *)D_801F7540[2]->vals;
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    RotTransPers(&o->unkF4, (s32 *)&sxy, &D_800B6A90, &D_800B7198);
    if (sxy.vx > 0x40 && sxy.vx < D_800B70E8 - 0x40 && sxy.vy > 0x20 && sxy.vy < D_800B71C8 - 0x20) {
        o->unkFC = 0;
        return;
    }
    d.vx = sxy.vx;
    d.vz = sxy.vy;
    if (++o->unkFC < 15) {
        return;
    }
    D_800B72E8.vx = t->unk378;
    D_800B72E8.vz = t->unk37A;
    D_800B72E8.vy = 0;
    r.vz = func_80025254((Unk8002A35C *)&d, (Unk8002A35C *)&D_800B72E8);
    r.vx = 0;
    r.vy = 0;
    d.vy = 0;
    d.vx -= D_800B72E8.vx;
    d.vz -= D_800B72E8.vz;
    if (func_80025998(&d) < 0x40) {
        return;
    }
    func_80025860(&d);
    k = D_800B71C0 / 12;
    sxy.vx = t->unk378 + ((((d.vx * k) >> 12) * 0x19A0) >> 12);
    sxy.vy = t->unk37A + ((d.vz * k) >> 12);
    func_8005D82C(D_801F9A90, sxy.vx, sxy.vy, &r, ((D_800B6CC8 * 8) & 0xFF) | 0x100, D_800B63E0, D_800B63E8, 1);
}

typedef struct {
    s16 x, y, z, w;
} Unk800705A0_V;

typedef struct {
    u8 pad0[8];
    Unk800705A0_V unk8[16];
    s16 unk88;
    s16 unk8A[19];
    s32 unkB0;
    s32 unkB4[1];
} Unk800705A0;

extern MATRIX D_80169F78;
extern VECTOR D_801F6C7C;
extern s32 D_800B7198;
extern s32 D_800B6A90;
extern s32 D_800B6F30;
extern s16 D_800B71C0;
extern s32 D_801F9A84;
extern Unk8002A35C D_800B67D0;
extern u8 D_800B63F4[];
extern u8 D_800B63F8[];
extern struct Task *D_801F7540[];
void func_8005D82C();

void func_800705A0(SVECTOR *pos, s32 b, s32 c, s32 d, s16 id, Unk800705A0_Src *src) {
    SVECTOR unused;
    DVECTOR sxy;
    Unk800705A0 *p;
    s32 size;

    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    if (D_801F7540[22] == NULL) {
        return;
    }
    p = (Unk800705A0 *)D_801F7540[22]->vals;
    if (id == -1) {
        p->unkB0 = -2;
    }
    RotTrans(pos, &D_801F6C7C, &D_800B7198);
    if (D_801F6C7C.vz >= 0x100 && D_801F6C7C.vz <= 0x4000) {
        D_800B6F30 = RotTransPers(pos, &sxy, &D_800B6A90, &D_800B7198) - 0x48;
        if (D_800B6F30 > 0x20 && !(D_800B7198 & ~0x1FFF)) {
            size = (D_800B71C0 << 11) / D_800B6F30;
            if (size < 0x200) {
                size = 0x200;
            }
            if (size > 0x800) {
                size = 0x800;
            }
            if (sxy.vx >= -0x9F && sxy.vx < 0x320) {
                func_8005D82C(D_801F9A84, sxy.vx, sxy.vy, &D_800B67D0, size, D_800B63F4, D_800B63F8, D_800B6F30);
            }
            (p->unk8 + p->unk88)->x = pos->vx;
            (p->unk8 + p->unk88)->y = pos->vy;
            (p->unk8 + p->unk88)->z = pos->vz;
            p->unk8A[p->unk88] = id;
            p->unkB4[p->unk88] = src->unk20;
            p->unk88++;
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800707D8);

void func_800707D8(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x82];
    s16 unk88;
    u8 pad8A[0x20];
    s16 unkAA;
    s16 unkAC;
    s16 padAE;
    s32 unkB0;
    u8 padB4[0x48];
    s16 unkFC;
} Unk80070C08;

void func_80070C08(void) {
    struct Task *t = D_800B6DE0;
    Unk80070C08 *p = (Unk80070C08 *)t->vals;

    p->unk88 = 0;
    p->unkAA = 0;
    p->unkAC = 0;
    p->unkB0 = -1;
    p->unkFC = 0;
    p->unk0 = D_800B6E00.vx;
    p->unk2 = D_800B6E00.vy;
    p->unk4 = D_800B6E00.vz;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_800707D8;
    }
}

extern u8 D_80169FD0[];

void func_80070C98(void) {
    u8 *src = D_800B7370->maps[D_800B7370->unk1780];
    u8 *dst = D_80169FD0;
    s16 i = 0x2EF;

    do {
        dst[i] = src[i];
    } while (i-- != 0);
}

extern u8 D_80169FDC;
extern u8 D_80169FDD;
extern u8 D_80169FDE;
extern s16 D_80169FE2;
extern s16 D_80169FE4;
extern s16 D_800B6CB0;
extern s32 D_800B6A6C;

void func_80070CFC(void) {
    func_80070C98();
    D_80169FDD = D_800B6CB0;
    D_80169FE2 = D_800B6A6C;
    D_80169FE4 = D_800B6A6C >> 16;
    D_80169FDE = D_800B7430;
    D_80169FDC = D_800B7430 * 100 / 8;
}

extern u8 D_80169FD0[];

void func_80070D90(void) {
    u8 *src = D_80169FD0;
    u8 *dst = (u8 *)D_800B7370 + D_800B7370->unk1780 * 0x2F0;
    s16 i;

    i = 0x2EF;
    do {
        dst[i] = src[i];
    } while (i--);
    D_800B6F00 = (Unk800B6F00 *)((u8 *)D_800B7370 + D_800B7370->unk1780 * 0x2F0 + 0x2B0);
}

u8 func_80070E2C(u8 *data, s32 len) {
    s32 sum = 5;

    while (len != 0) {
        sum = sum + *data++ + 1;
        len--;
    }
    return sum;
}

u8 func_80070E2C(u8 *data, s32 len);

s32 func_80070E54(u8 *data, s32 len, u8 *out) {
    s32 n = 0;

    while (len > 0x400) {
        out[n++] = func_80070E2C(data, 0x400);
        len -= 0x400;
        data += 0x400;
    }
    if (len != 0) {
        out[n++] = func_80070E2C(data, len);
    }
    return n;
}

extern long D_800B6A10;
extern long D_800B6A18;
extern long D_800B6A20;
extern long D_800B6A28;
extern long EnableEvent(long event);
extern long OpenEvent(unsigned long desc, long spec, long mode, long (*func)());
extern void StartCARD(void);
extern void StopPAD(void);
extern void _bu_init(void);
extern void _card_auto(long val);
extern void func_8007FD1C(void);
extern void func_8007FFB4(void);

void func_80070EF4(void) {
    StopPAD();
    StartCARD();
    _bu_init();
    func_8007FD1C();
    D_800B6A10 = OpenEvent(0xF4000001, 0x0004, 0x2000, NULL);
    D_800B6A18 = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    D_800B6A20 = OpenEvent(0xF4000001, 0x0100, 0x2000, NULL);
    D_800B6A28 = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    func_8007FFB4();
    EnableEvent(D_800B6A10);
    EnableEvent(D_800B6A18);
    EnableEvent(D_800B6A20);
    EnableEvent(D_800B6A28);
    _card_auto(0);
}

extern long TestEvent(long event);
extern long _card_info(long chan);

long func_80070FFC(s16 chan) {
    s32 i = 0;

    if (_card_info(chan) != 0) {
        for (; i < 120; i++) {
            if (TestEvent(D_800B6A10) == 1) {
                return -1;
            }
            if (TestEvent(D_800B6A18) == 1) {
                return 0;
            }
            if (TestEvent(D_800B6A20) == 1) {
                return 0;
            }
            if (TestEvent(D_800B6A28) == 1) {
                return -1;
            }
            VSync(0);
        }
    }
    return 0;
}

extern void StopCARD(void);
extern void StartPAD(void);
extern long CloseEvent(long event);

void func_800710B4(void) {
    StopCARD();
    func_8007FD1C();
    CloseEvent(D_800B6A10);
    CloseEvent(D_800B6A18);
    CloseEvent(D_800B6A20);
    CloseEvent(D_800B6A28);
    func_8007FFB4();
    StartPAD();
}

extern char D_800B7818[];
extern char D_800889D0[];
int sprintf(char *buf, const char *fmt, ...);
int delete(char *name);

void func_8007112C(s32 arg0, s32 arg1) {
    sprintf(D_800B7818, D_800889D0, arg1, arg0);
    delete(D_800B7818);
}

typedef struct {
    char d[64];
} McTitle;

typedef struct {
    char d[32];
} McClut;

typedef struct {
    char d[128];
} McIcon;

typedef struct {
    u8 id0;
    u8 id1;
    u8 type;
    u8 blocks;
    McTitle title;
    u8 pad44[0x1C];
    McClut clut;
    McIcon icon[3];
} McHeader;

typedef struct {
    s32 size;
    u8 sum[0xFC];
} McData;

extern McHeader D_800B74F8;
extern McData D_800B76F8;
extern McTitle D_80097DC4;
extern McClut D_80097DA4;
extern McIcon D_80097C24;
extern McIcon D_80097CA4;
extern McIcon D_80097D24;
extern s32 open(char *name, s32 mode);
extern s32 close(s32 fd);
extern s32 write(s32 fd, void *buf, s32 n);
s32 func_80070E54(u8 *data, s32 len, u8 *out);

s32 func_80071174(s32 arg0, u8 *data, s32 size, s32 arg3) {
    s32 n;
    s32 fd;

    D_800B74F8.id0 = 'S';
    D_800B74F8.id1 = 'C';
    if (D_800B7370->unk178A != 0) {
        D_800B74F8.type = 0x13;
    } else {
        D_800B74F8.type = 0x11;
    }
    D_800B74F8.title = D_80097DC4;
    D_800B74F8.clut = D_80097DA4;
    D_800B74F8.icon[0] = D_80097C24;
    D_800B74F8.icon[1] = D_80097CA4;
    D_800B74F8.icon[2] = D_80097D24;
    n = size + 0x300;
    n = n / 0x2000 * 0x2000 + ((n & 0x1FFF) ? 0x2000 : 0);
    D_800B74F8.blocks = n / 0x2000 + ((n & 0x1FFF) != 0);
    D_800B76F8.size = size;
    func_80070E54(data, size, D_800B76F8.sum);
    sprintf(D_800B7818, D_800889D0, arg3, arg0);
    fd = open(D_800B7818, 2);
    if (fd >= 0) {
        close(fd);
        return 0;
    }
    fd = open(D_800B7818, (D_800B74F8.blocks << 16) | 0x200);
    if (fd == -1) {
        return 0;
    }
    close(fd);
    fd = open(D_800B7818, 2);
    if (fd == -1) {
        return 0;
    }
    if (write(fd, &D_800B74F8, 0x200) == 0x200 && write(fd, &D_800B76F8, 0x100) == 0x100 && write(fd, data, size) == size) {
        close(fd);
        return -1;
    }
    close(fd);
    delete(D_800B7818);
    return 0;
}

extern s16 D_800B6EB8;
extern s16 D_800B7170;
extern void func_800717CC(s32, s16);

void func_80071680(s32 arg0) {
    D_800B6EB8 = -1;
    func_800717CC(arg0, D_800B7170);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800716B4);

extern char *func_800716B4(s16 arg0);
extern s32 read(s32 fd, void *buf, s32 n);

s32 func_800716D8(s16 slot) {
    char *name;
    s32 fd;

    if (slot == 0) {
        name = func_800716B4(0);
    } else {
        name = func_800716B4(1);
    }
    fd = open(name, 1);
    if (fd == -1) {
        close(fd);
        return 0;
    }
    if (read(fd, &D_800B74F8, 0x200) != 0x200) {
        close(fd);
        return 0;
    }
    close(fd);
    return -1;
}

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} Unk80071778;

extern u8 D_80097F3C[];
extern s16 D_800B70B8;
void func_80070D90(void);
void func_8006C64C();
void func_8001EA84(void);
void func_8003DDA0(void);

void func_80071778(Unk80071778 *obj) {
    func_80070D90();
    obj->unk1C = (s32)D_80097F3C;
    func_8006C64C(obj);
    func_8001EA84();
    D_800B70B8 = 1;
    func_8003DDA0();
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800717CC);

extern s32 func_80071A08(Unk8006C64C *, s32);

void func_800719E0(s32 arg0, s16 arg1) {
    D_800B7170 = arg1;
    func_80071A08(arg0, 0);
}

extern s16 D_800B70B8;
extern u8 D_80098074[];
extern u8 D_80097E04[];
extern u8 D_80098110[];
extern long format(char *fs);

s32 func_80071A08(Unk8006C64C *p, s32 arg1) {
    char buf[128];
    s16 a;
    s16 b;

    D_800B70B8 = 2;
    func_80022B58();
    func_8001EB30();
    func_80070EF4();
    a = func_80070FFC(0);
    b = func_80070FFC(0x10);
    if (D_800B7170 == 1) {
        b = 0;
    } else if (D_800B7170 == 2) {
        a = 0;
    }
    if (a == 0 && b == 0) {
        func_800710B4();
        p->unk1C = D_80098074;
    } else if (a != 0 && b != 0) {
        func_800710B4();
        p->unk1C = D_80097E04;
    } else {
        goto error;
    }
    func_8006C64C(p);
    func_8001EA84();
    D_800B70B8 = 1;
    return 0;

error:
    if (a != 0) {
        format("bu00:");
    } else {
        format("bu10:");
    }
    p->unk1C = D_80098110;
    func_8006C64C(p);
    func_8001EA84();
    D_800B70B8 = 1;
    func_800710B4();
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B678C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6794);

Entry18 *D_800B679C = (Entry18 *)0x80010000;

extern long CloseEvent(long event);
extern long D_800B6A30;
extern long D_800B6A38;
extern long D_800B6A40;
extern long D_800B6A48;
extern long _card_read(long chan, long block, unsigned char *buf);

long func_80071B54(s16 chan) {
    unsigned char buf[128];
    s32 i = 180;

    func_8007FD1C();
    D_800B6A30 = OpenEvent(0xF0000011, 0x0004, 0x2000, NULL);
    D_800B6A38 = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    D_800B6A40 = OpenEvent(0xF0000011, 0x0100, 0x2000, NULL);
    D_800B6A48 = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    func_8007FFB4();
    EnableEvent(D_800B6A30);
    EnableEvent(D_800B6A38);
    EnableEvent(D_800B6A40);
    EnableEvent(D_800B6A48);
    buf[0] = 0;
    _card_read(chan, 0, buf);
    while (i--) {
        VSync(0);
    }
    if (_card_info(chan) != 0) {
        for (; i < 600; i++) {
            if (TestEvent(D_800B6A30) == 1) {
                break;
            }
            if (TestEvent(D_800B6A38) == 1) {
                break;
            }
            if (TestEvent(D_800B6A40) == 1) {
                break;
            }
            if (TestEvent(D_800B6A48) == 1) {
                break;
            }
            VSync(0);
        }
    }
    CloseEvent(D_800B6A30);
    CloseEvent(D_800B6A38);
    CloseEvent(D_800B6A40);
    CloseEvent(D_800B6A48);
    if (buf[0] != 'M' || buf[1] != 'C') {
        return 0;
    }
    return -1;
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80071D74);

extern s32 DrawSync(s32 mode);
extern void StoreImage(RECT *rect, u32 *p);
extern RECT D_800B678C;
extern RECT D_800B6794;
extern s32 *D_800B7088;
extern s32 D_800B6A80;
extern s32 D_800B6BA8;
extern s32 func_80077CE0(s32 *buf, u32 size);

s32 func_80071E20(void) {
    RECT rect = D_800B678C;
    RECT unused = D_800B6794;
    s32 ret;

    DrawSync(0);
    StoreImage(&rect, (u32 *)D_800B7088);
    DrawSync(0);
    D_800B6BA8 = func_80077CE0(D_800B7088, 0x28000);
    if (D_800B6BA8 == D_800B6A80) {
        D_800B7088 = 0;
        ret = -1;
    } else {
        D_800B7088 = 0;
        ret = 0;
    }
    return ret;
}

void func_80071EEC(void) {
    SpuCommonAttr attr;

    attr.cd.volume.left = 0x3FFF;
    attr.cd.volume.right = 0x3FFF;
    attr.mask = 0xC0;
    SpuSetCommonAttr(&attr);
}

extern s16 D_800B70B8;
extern s16 D_800B70E8;
extern s16 D_800B71C8;
extern s16 D_800B6BD8;
extern s16 D_800B6BE0;
void func_80023754(s32 mask);
void func_800735F8(s16 mask);
void func_80073D10(void);
void func_80066474(void);
void func_800246A8(s16 arg0);
void func_800739F8(void);
void func_80071EEC(void);

void func_80071F20(void) {
    func_800739C0();
    func_8003DD54();
    func_80023754(10);
    DrawSync(0);
    func_8001EB30();
    func_800735F8(1);
    func_80073D10();
    func_80066474();
    D_800B70B8 = 2;
    func_80022B58();
    ResetCallback();
    func_800246A8(0x140);
    D_800B6BD8 = D_800B70E8 >> 1;
    D_800B6BE0 = D_800B71C8 >> 1;
    func_800739F8();
    func_80071EEC();
}

extern s16 D_800B6D38;
void func_80031B9C(void);
void func_8006DD40(void);

void func_80071FDC(void) {
    D_800B6D38 = 0;
    D_800B6AA0 = 2;
    func_80031B9C();
    D_800B6DE0->unk14 = 0;
    DrawSync(0);
    func_80078430(2, D_800BDB04);
    func_80072F2C(func_8006DD40, 0x4C);
}

extern s16 D_800B6D38;
extern s16 D_800B6AA0;
extern s32 D_800BDB04[];
void func_80071F20(void);
void func_80078430(s16 id, u32 *buf);

void func_80072044(void) {
    func_80071F20();
    D_800B6D38 = 0;
    D_800B6AA0 = 2;
    D_800B6DE0->unk14 = 0;
    func_80078430(4, D_800BDB04);
}

void func_80072094(void) {
    func_80071F20();
    D_800B6D38 = 0;
    D_800B6AA0 = 2;
    D_800B6DE0->unk14 = 0;
    func_80078430(3, D_800BDB04);
}

extern s32 D_800B6C00;

void func_800720E4(void) {
    RECT r = D_800B678C;

    if (D_800B6AA0 == 9) {
        func_80023858();
        return;
    }
    func_80022B58();
    func_800246A8(0x140);
    D_800B6CC8++;
    D_800B6D08++;
    D_800B6DE0->unk14++;
    func_8002370C();
    if (D_800B6AA0 == 3 || D_800B6AA0 == 5) {
        if (D_800B72E0 != 0) {
            return;
        }
        D_800B70B8 = 1;
        func_80022B58();
        if (D_800B6AA0 == 3) {
            D_800B6D08 = 0;
            D_800B6C00 = 0x4650;
            D_800B6AD8++;
        }
        if (D_800B7088 != NULL && (s16)func_80071E20() == 0) {
            D_800B7430 = -1;
        }
        func_8003D750();
        func_800735F8(0x14);
        func_80066474();
        D_800B7040 = 0;
        DrawSync(0);
        func_80023754(0x14);
        func_800246A8(0x200);
        D_800B6BD8 = D_800B70E8 >> 1;
        D_800B6BE0 = D_800B71C8 >> 1;
        func_800739F8();
        D_800B61FC = D_8009348C;
        D_800B73D8 = 0;
        if (D_800B7260 != D_800B7430) {
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_80023DA0;
            }
        } else {
            func_8001EA84();
            func_80024124();
            func_8001EA84();
            func_8003D1F8(D_800B7260);
            func_8003DE20();
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_8002318C;
            }
        }
    } else {
        if (D_800B72E0 != 0) {
            return;
        }
        if (D_800B7430 != 0) {
            if (D_800B7088 != NULL && (s16)func_80071E20() == 0) {
                D_800B7430 = -1;
            }
            D_800B6D38 = 2;
            D_800B6430 = -1;
            D_800B72A0 = 2;
            D_800B6AA0 = 2;
            D_800B6B08 = 6;
            func_80072F2C(func_800645F8, 1000);
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_8002359C;
            }
        } else {
            D_800B6AA0 = 5;
            func_8004D264();
            D_800B6CB0 = 5;
            D_800B7260 = 0;
            D_800B6A6C = 0;
            D_800B6C48 = 0;
            D_800B6D08 = 0;
        }
    }
}

extern char D_800939D8[];
extern u16 D_8009B47E;
extern u16 D_8009B470;
extern volatile s16 D_800B73D8;
extern s16 D_800B72A0;
extern void func_80024124(void);

void func_80072484(void) {
    RECT unused = D_800B678C;

    func_800246A8(0x140);
    func_8002370C();
    func_80076478(0xA0, 0x78, func_80078980(D_800939D8), 0x800, 0x400, D_800B63E8, D_800B63F0);
    if ((D_8009B47E & ((volatile s32 *)D_800B7258)[0]) || (D_8009B470 & ((volatile s32 *)D_800B7258)[0])) {
        D_800B6CB8 = 1;
    }
    if (D_800B72E0 == 0) {
        if (D_800B7088 != NULL && (s16)func_80071E20() == 0) {
            D_800B7430 = -1;
        }
        func_8003D750();
        func_800735F8(0x14);
        func_80023754(0xA);
        D_800B73D8 = 0;
        D_800B6D38 = 2;
        D_800B72A0 = 1;
        func_80031B9C();
        func_80024124();
    }
}

extern char D_800939E4[];

void func_800725EC(void) {
    RECT unused = D_800B678C;

    func_800246A8(0x140);
    func_8002370C();
    func_80076478(0xA0, 0x78, func_80078980(D_800939E4), 0x800, 0x400, D_800B63E8, D_800B63F0);
    if (D_800B72E0 == 0) {
        if (D_800B7088 != NULL && (s16)func_80071E20() == 0) {
            D_800B7430 = -1;
        }
        func_8003D750();
        func_800735F8(0x14);
        func_80023754(0xA);
        D_800B73D8 = 0;
        func_80031B9C();
        D_800B6D38 = 2;
        D_800B72A0 = 4;
        func_80024124();
    }
}

extern Entry18 *D_800B679C;

s32 func_8007270C(n)
s16 n;
{
    return D_800B679C[n].unk4;
}

s32 func_80072734(s32 a, s32 b, s32 t) {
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

void *func_80072768(void *data, s16 i) {
    Pack *pack = data;
    return (u8 *)pack + pack->entries[i].offset;
}

u32 func_80072780(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unk4;
}

s32 func_80072798(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unk8;
}

s32 func_800727B0(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unkC;
}

extern s16 D_800B7218;
extern u8 D_801DA1CC[][4];
int CdGetToc(u8 (*loc)[4]);

s32 func_800727C8(void) {
    u8 param[16];

    param[0] = 5;
    CdControlB(0xE, param, 0);
    D_800B7218 = CdGetToc(D_801DA1CC);
    return -1;
}

extern volatile s16 D_800B6B50;

void func_80072810(void) {
    D_800B6B50 = 20;
}

extern char D_80088A2C[];
int printf(const char *fmt, ...);
int ResetGraph(int mode);
void PadStop(void);
void StopPAD(void);
void *ResetCallback(void);
void func_8007BC3C(void);
void func_800739C0(void);

void func_80072824(void) {
    printf(D_80088A2C);
    ResetGraph(3);
    PadStop();
    StopPAD();
    ResetCallback();
    func_8007BC3C();
    func_800739C0();
    func_80078EBC(1);
}

extern volatile s16 D_800B7338;
extern u32 D_800B7120;
extern s16 D_800B6B78;
extern volatile s16 D_800B7278;
extern volatile s16 D_800B6D48;
extern void *D_800B6EC0;
extern Entry18 *D_800B72D0;
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
void func_80072824(void);
extern char D_80088A50[];
extern char D_80088A64[];
extern char D_80088A78[];
extern void (*D_800B72C8)(void);
extern void func_800789FC(void);
void func_800739C0(void);
void func_80072810(void);

void func_80072884(void) {
    u8 unused[8];
    u8 result[8];
    s16 status;

    if (D_800B7278 != 0) {
        status = CdSync(1, result);
        printf(D_80088A50, result[0]);
        printf(D_80088A64, status);
        if (status == 5) {
            D_800B7120 = 601;
        } else if (status == 2) {
            ResetCallback();
            CdReadCallback(func_80072810);
            CdRead(((u32)D_800B679C[D_800B6D48].unk4 + 0x7FF) >> 11, D_800B6EC0, 0x80);
            D_800B7278 = 0;
        }
    }
    if (D_800B6B50 != 0) {
        D_800B6B50--;
        if (D_800B6B50 == 0) {
            func_800739C0();
            D_800B6B78 = 0;
            D_800B6DE0->func = D_800B72C8;
            return;
        }
    }
    if (++D_800B7120 >= 601) {
        printf(D_80088A78);
        D_800B7338++;
        if (D_800B7338 >= 4) {
            func_80072824();
        }
        D_800B7120 = 0;
        D_800B6B50 = 0;
        ResetCallback();
        CdReadCallback(0);
        if (D_800B6B18 != 0) {
            D_800B7278 = 100;
            D_800B6B18 = 0;
        } else {
            D_800B7278 = 30;
        }
        D_800B72D0 = &D_800B679C[D_800B6D48];
        func_800789FC();
        CdControl(0x15, (unsigned char *)D_800B72D0, 0);
    }
}

void func_80072B00(buf, track)
void *buf;
s16 track;
{
    D_800B6EB0 = -1;
    D_800B7338 = 0;
    D_800B7120 = 0;
    D_800B6B50 = 0;
    D_800B6B78 = -1;
    ResetCallback();
    if (D_800B6B18 != 0) {
        D_800B7278 = 100;
        D_800B6B18 = 0;
    } else {
        D_800B7278 = 30;
    }
    D_800B6D48 = track;
    D_800B6EC0 = buf;
    if (D_800B679C[track].unk4 == 0) {
        func_80072824();
    }
    D_800B72D0 = &D_800B679C[track];
    CdControl(0x15, (unsigned char *)&D_800B679C[track], 0);
}

extern struct {
    s16 count[3];
    s16 size[3];
    s16 total;
    s16 unkE;
    s32 left;
} D_801D9B18;
extern u8 D_801C99A4[];
extern u8 *D_801F6F40[];
extern u8 *D_801F7140[];
extern u8 *D_801F7340[];
extern u8 D_801F6DC0[];
extern u8 D_801F6E40[];
extern u8 D_801F6EC0[];
extern struct {
    s16 free[3];
    s16 pad6;
    u8 used[3][0x80];
    u8 *ptr[3][0x80];
} D_801F6DB8;
extern struct Task D_800BBE2C[];
extern struct Task *D_800B6FB8;
extern struct Task *D_801F7540[];
extern s32 D_800B6B48;
extern s32 D_800BD608;

void func_80072BF8(void) {
    s32 left;
    u8 *p;
    s16 i;

    D_801D9B18.count[0] = 0x20;
    D_801D9B18.count[1] = 0x20;
    D_801D9B18.count[2] = 0x10;
    D_801D9B18.size[0] = 0x400;
    D_801D9B18.size[1] = 0x200;
    D_801D9B18.size[2] = 0x100;
    D_801D9B18.unkE = 0x20;
    left = 0x10000;
    p = D_801C99A4;
    for (i = 0; i < D_801D9B18.count[0]; i++) {
        if (left - D_801D9B18.size[0] < 0) {
            D_801D9B18.count[0] = i;
            break;
        }
        D_801F6F40[i] = p;
        D_801F6DC0[i] = 0;
        p += D_801D9B18.size[0];
        left -= D_801D9B18.size[0];
    }
    if (left > 0) {
        for (i = 0; i < D_801D9B18.count[1]; i++) {
            if (left - D_801D9B18.size[1] < 0) {
                D_801D9B18.count[1] = i;
                break;
            }
            D_801F7140[i] = p;
            D_801F6E40[i] = 0;
            p += D_801D9B18.size[1];
            left -= D_801D9B18.size[1];
        }
    } else {
        D_801D9B18.count[1] = 0;
    }
    if (left > 0) {
        for (i = 0; ; i++) {
            if (left - D_801D9B18.size[2] < 0) {
                D_801D9B18.count[2] = i;
                break;
            }
            D_801F7340[i] = p;
            D_801F6EC0[i] = 0;
            p += D_801D9B18.size[2];
            left -= D_801D9B18.size[2];
        }
        D_801D9B18.count[2] = i;
    } else {
        D_801D9B18.count[2] = 0;
    }
    D_801D9B18.left = left;
    D_800B6B48 = 0;
    D_800B6DE0 = D_800BBE2C;
    D_800BBE2C[0].unk2E = 0;
    D_800BBE2C[0].unk2F = 0;
    D_801F6DC0[0] = 0xFF;
    D_800B6FB8 = &D_800BBE2C[1];
    D_800BBE2C[0].next = D_800BBE2C;
    D_800BBE2C[0].prev = D_800BBE2C;
    D_801D9B18.total = D_801D9B18.count[0] + D_801D9B18.count[1] + D_801D9B18.count[2];
    D_801F6DB8.free[0] = D_801D9B18.count[0];
    D_801F6DB8.free[1] = D_801D9B18.count[1];
    D_801F6DB8.free[2] = D_801D9B18.count[2];
    D_800BBE2C[0].vals = (Unk800A317CVals *)D_801F6F40[0];
    D_801F6DB8.free[0] = D_801D9B18.count[0] - 1;
    for (i = 1; i < 0x80; i++) {
        D_800BBE2C[i].next = &D_800BBE2C[i + 1];
        D_801F7540[i] = NULL;
    }
    D_800BD608 = 0;
}

extern struct Task *D_800B6FB8;
extern struct Task D_801F7868;
extern void (*D_800B6DE8)();
extern s32 D_800B6B48;
extern s16 D_800B6C60[3];
extern s16 func_80074304(s16 size, struct Task *t);

struct Task *func_80072F2C(void (*fn)(), s16 size) {
    struct Task *t;

    if (D_800B6FB8 == NULL) {
        return NULL;
    }
    D_800B6DE8 = fn;
    D_801F7868.flags = 1;
    if (func_80074304(size, &D_801F7868) == 0) {
        return NULL;
    }
    t = D_800B6FB8;
    t->vals = D_801F7868.vals;
    D_800B6FB8 = t->next;
    t->unk2E = D_801F7868.unk2E;
    t->unk2F = D_801F7868.unk2F;
    t->func = fn;
    t->saved = fn;
    D_800B6DE0->next->prev = t;
    t->next = D_800B6DE0->next;
    D_800B6DE0->next = t;
    t->prev = D_800B6DE0;
    t->unk14 = D_800B6C60[0];
    t->unk16 = D_800B6C60[1];
    t->unk18 = D_800B6C60[2];
    t->id = D_800B6B48++;
    t->unk28 = 0xFF;
    t->unk29 = 0xFF;
    t->unk2A = 0xFF;
    t->flags = 1;
    t->cleanup = NULL;
    t->unk2C = 0;
    t->unk28 = 200;
    t->unk29 = 200;
    t->unk2A = 200;
    return t;
}

extern void *D_800B7330;

Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size) {
    struct Task *t;
    s16 f;

    if (D_800B6FB8 == NULL) {
        return NULL;
    }
    D_800B6DE8 = fn;
    GET_RA(D_800B7330); // caller address store, see GET_RA in common.h
    D_801F7868.flags = f = flags | 1;
    if (func_80074304(size, &D_801F7868) == 0) {
        return NULL;
    }
    t = D_800B6FB8;
    t->vals = D_801F7868.vals;
    D_800B6FB8 = t->next;
    t->unk2E = D_801F7868.unk2E;
    t->unk2F = D_801F7868.unk2F;
    t->flags = f;
    t->func = fn;
    t->saved = fn;
    D_800B6DE0->next->prev = t;
    t->next = D_800B6DE0->next;
    D_800B6DE0->next = t;
    t->prev = D_800B6DE0;
    t->unk14 = D_800B6C60[0];
    t->unk16 = D_800B6C60[1];
    t->unk18 = D_800B6C60[2];
    t->id = D_800B6B48++;
    t->unk28 = 0xFF;
    t->unk29 = 0xFF;
    t->unk2A = 0xFF;
    t->cleanup = NULL;
    t->unk2C = 0;
    t->unk28 = 200;
    t->unk29 = 200;
    t->unk2A = 200;
    return (Unk8003BA6C_Task *)t;
}

extern struct Task *D_801F7540[];

struct Task *func_800731DC(void (*fn)(), s16 size) {
    struct Task *anchor = D_801F7540[0];
    struct Task *t;

    if (D_800B6FB8 == NULL) {
        return NULL;
    }
    D_800B6DE8 = fn;
    D_801F7868.flags = 1;
    if (func_80074304(size, &D_801F7868) == 0) {
        return NULL;
    }
    t = D_800B6FB8;
    t->vals = D_801F7868.vals;
    D_800B6FB8 = t->next;
    t->unk2E = D_801F7868.unk2E;
    t->unk2F = D_801F7868.unk2F;
    t->flags = 1;
    t->func = fn;
    t->saved = fn;
    anchor->next->prev = t;
    t->next = anchor->next;
    anchor->next = t;
    t->prev = anchor;
    t->unk14 = D_800B6C60[0];
    t->unk16 = D_800B6C60[1];
    t->unk18 = D_800B6C60[2];
    t->id = D_800B6B48++;
    t->cleanup = NULL;
    t->unk2C = 0;
    t->unk28 = 200;
    t->unk29 = 200;
    t->unk2A = 200;
    return t;
}

struct Task *func_80073320(struct Task *parent, void (*fn)(), s16 size) {
    struct Task *t;

    if (D_800B6FB8 == NULL) {
        return NULL;
    }
    D_800B6DE8 = fn;
    D_801F7868.flags = 1;
    if (func_80074304(size, &D_801F7868) == 0) {
        return NULL;
    }
    t = D_800B6FB8;
    t->vals = D_801F7868.vals;
    D_800B6FB8 = t->next;
    t->unk2E = D_801F7868.unk2E;
    t->unk2F = D_801F7868.unk2F;
    t->func = fn;
    t->saved = fn;
    parent->next->prev = t;
    t->next = parent->next;
    parent->next = t;
    t->prev = parent;
    t->unk14 = D_800B6C60[0];
    t->unk16 = D_800B6C60[1];
    t->unk18 = D_800B6C60[2];
    t->id = D_800B6B48++;
    t->flags = 1;
    t->unk2C = 0;
    t->cleanup = NULL;
    t->unk28 = 200;
    t->unk29 = 200;
    t->unk2A = 200;
    return t;
}

void func_8007345C(void) {
    struct Task *t;
    struct Task *next;
    s16 i;

    switch (D_800B6DE0->unk2E) {
    case -1:
        break;
    case 0:
    case 1:
        D_801F6DC0[D_800B6DE0->unk2F] = 0;
        D_801F6DB8.free[0]++;
        break;
    case 2:
        D_801F6E40[D_800B6DE0->unk2F] = 0;
        D_801F6DB8.free[1]++;
        break;
    case 3:
        D_801F6EC0[D_800B6DE0->unk2F] = 0;
        D_801F6DB8.free[2]++;
        break;
    }
    D_800B6DE0->unk2E = 0xFF;
    D_800B6DE0->unk2F = 0xFF;
    D_800B6DE0->vals = NULL;
    D_800B6DE0->id = -1;
    i = 0x7F;
    do {
        if (D_801F7540[i] == D_800B6DE0) {
            D_801F7540[i] = NULL;
            break;
        }
    } while (i--);
    t = D_800B6DE0;
    t->prev->next = t->next;
    t->next->prev = t->prev;
    next = D_800B6FB8;
    D_800B6FB8 = t;
    t->next = next;
    D_800B6DE0 = t->prev;
}

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80089804);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80089808);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80092AD4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80092B14);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800932D4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800932DC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800933B0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800933B8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009348C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800934BC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800934EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009351C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093520);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093524);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009357C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093594);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800935AC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800935BC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800935D8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800935EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800935F8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093604);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093610);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009361C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009362C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093638);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093648);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093658);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093668);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093674);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093680);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093694);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936B8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936C4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936D0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936DC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936FC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009370C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009371C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009372C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093738);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093744);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093750);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093760);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009376C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093780);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009378C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009379C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800937A8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800937B8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800937CC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800937D8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800937F8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009380C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093818);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093828);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093834);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093844);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093858);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093868);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093874);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093888);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009389C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938AC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938B8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938CC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938DC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938FC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009390C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093918);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093924);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093934);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093944);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093958);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009396C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093980);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093990);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800939A0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800939B4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800939C4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800939D8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800939E4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800939F4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093A04);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093A1C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093A3C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093A4C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093A58);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093B80);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093C3C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093CF4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093E08);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093EC0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009402C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094198);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094304);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094470);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800945DC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094710);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009487C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800949E8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094B54);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094B64);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094B74);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094B94);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094BAC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094BB0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094C0C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094CAC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094CB0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094CFC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094E00);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094E60);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095310);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095620);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095630);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095640);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095DC8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095E34);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095E84);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F70);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F78);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F88);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F8C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F90);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F94);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800960F8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096104);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096108);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096728);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096734);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096738);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800967C8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096828);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800968E8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800968F8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800968FC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800969C0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800969D0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096A80);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096A8C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096A90);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096CB0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096CB4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096CB8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096F20);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096F48);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096F68);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096F78);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096F88);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096F90);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096FB4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096FC4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096FE8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009700C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009701C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097020);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097024);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097028);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009702C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097030);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097034);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800971B0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800971D0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097250);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800972D0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097350);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097358);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009735C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097364);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097368);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009739C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800973AC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800973CC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800973EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009748C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009749C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800974B4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800974C4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097540);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800975DC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097678);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097714);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097734);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097748);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097770);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800977B0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800977D0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800977E4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800977F8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009780C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009784C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800978E8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097984);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097A20);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097ABC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097BE4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097C04);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097C24);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097CA4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097D24);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097DA4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097DC4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097E04);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097EA0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097F3C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80097FD8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80098074);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80098110);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800981AC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80098248);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800982E4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009A2E4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009B344);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009B444);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009B464);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009B468);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009B46C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009B470);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009B474);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009B478);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009B47C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009B480);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009B484);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009B488);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009B48C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009F164);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009F72C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A1DEC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A1F0C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A1FE4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A1FE8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A1FEC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A1FF0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A200C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2190);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2194);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2198);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A219C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21A0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21A4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21A8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21AC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21B0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21B4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21B8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21BC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21C0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21C4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21C8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21CC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21D0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21D4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21E4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21E8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21F0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21F4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21F8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A21FC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2200);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2208);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A220C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2210);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2214);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2218);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2248);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A224C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2250);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2650);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2654);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2658);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A265C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2660);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A26B0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2958);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A295C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2960);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2964);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2968);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A296C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2970);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2974);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2978);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A297C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2980);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2984);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2988);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2A08);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2A0C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2A14);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2A18);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2A1C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2A20);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2A24);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2A28);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2A2C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2AAC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2ACC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2B4C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2BCC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2C4C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2CB0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2CCC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2CD0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2CD4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2CD8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2CDC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2CE0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2CE4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2CE8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D00);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D04);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D08);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D0C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D10);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D24);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D2C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D30);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D34);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D38);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D3C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D40);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D44);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D54);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2D6C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2DE4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2DE8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2DEC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2DFC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2E00);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2E04);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2E30);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2E34);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A2E3C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3E68);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3E88);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3E8C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3E90);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3E94);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3E98);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3E9C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3EA0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3EC0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3EC4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3EE4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3EE8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3EEC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3EF0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3EF4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3EF8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3EFC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3F3C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3F40);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3F44);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3F48);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3F4C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3F50);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3F54);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3FB0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3FB4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3FB8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3FBC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3FC0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3FC4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3FD8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3FEC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3FF4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3FF8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A3FFC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4000);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4014);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4018);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A401C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4020);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4024);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4028);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A402C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4030);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4034);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4038);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A403C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4040);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4048);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A404C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4050);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4054);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4058);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A405C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4060);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4064);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4074);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4080);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4084);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4088);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A408C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4090);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A41E4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A41E8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A41EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4BEC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4BF0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4BF4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4C00);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4C04);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4E84);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4F04);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A4F14);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A5094);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A5098);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A50D8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A5118);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A511C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A519C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A51A0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A51A4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A51A8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A51AC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A51B0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A51CC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A51D0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A51D4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800A59D8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800B59D8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800B61D8);

extern void *D_800B7330;

void func_800735F8(s16 mask) {
    struct Task *cur = D_800B6DE0;

    GET_RA(D_800B7330); // caller address store, see GET_RA in common.h
    for (D_800B6DE0 = cur->next; D_800B6DE0 != cur; D_800B6DE0 = D_800B6DE0->next) {
        if (mask & D_800B6DE0->flags) {
            if (D_800B6DE0->cleanup != NULL) {
                D_800B6DE0->cleanup();
            }
            func_8007345C();
        }
    }
}

extern s16 D_801D9B1E[3];
extern void func_80073828(struct Task *task);

s16 func_800736AC(s16 size) {
    struct Task *cur = D_800B6DE0;
    struct Task *t;

    if (D_801D9B1E[2] >= size) {
        for (t = cur->next; t != cur; t = t->next) {
            if ((t->flags & 0x10) && t->unk2E == 3) {
                func_80073828(t);
                return -1;
            }
        }
    }
    if (D_801D9B1E[1] >= size) {
        for (t = cur->next; t != cur; t = t->next) {
            if ((t->flags & 0x10) && t->unk2E == 2) {
                func_80073828(t);
                return -1;
            }
        }
    }
    if (D_801D9B1E[0] >= size) {
        for (t = cur->next; t != cur; t = t->next) {
            if ((t->flags & 0x10) && t->unk2E == 1) {
                func_80073828(t);
                return -1;
            }
        }
    }
    return 0;
}

extern struct Task *D_801F7540[];

void func_80073828(struct Task *task) {
    struct Task *saved = D_800B6DE0;
    s16 i;

    if (task->cleanup != NULL) {
        task->cleanup();
    }
    i = 0x7F;
    do {
        if (D_801F7540[i] == task) {
            D_801F7540[i] = NULL;
            break;
        }
    } while (i-- != 0);
    D_800B6DE0 = task;
    func_8007345C();
    D_800B6DE0 = saved;
}

extern void func_80072BF8(void);
extern void func_80073CF0(void);
extern s16 D_800B6CA8;
extern s16 D_800B6BC0;
extern s32 D_800B7270;
extern u16 D_800B6C88;
extern struct Task *D_800B6FA0;

void func_800738C0(void) {
    func_80072BF8();
    D_800B6CA8 = 0;
    D_800B6BC0 = 0;
    D_800B6DE0->func = func_80073CF0;
    while (D_800B6AA0 != 10) {
        D_800B7270++;
        D_800B6C88++;
        D_800B6DE0->func();
        D_800B6FA0 = D_800B6DE0;
        D_800B6DE0 = D_800B6DE0->next;
    }
}

void func_80073980(struct Task *task) {
    struct Task *saved = D_800B6DE0;

    D_800B6DE0 = task;
    task->func();
    D_800B6DE0 = saved;
}

extern s32 DrawSync(s32 mode);
extern void FlushCache(void);

void func_800739C0(void) {
    DrawSync(0);
    func_8007FD1C();
    FlushCache();
    func_8007FFB4();
}

extern s16 D_800B6BD8;
extern s16 D_800B6BE0;
extern s16 D_800B70E0;
void func_800863D0(s32 a, s32 b);

void func_800739F8(void) {
    func_800863D0(D_800B6BD8, D_800B6BE0 + D_800B70E0);
}

extern s16 D_800B6FF0;
extern s16 D_800B6E68;
extern s16 D_800B6B98;
extern s16 D_800B71C0;
extern void func_800862A0(s32 a);
extern void SetGraphDebug(int level);
extern void InitGeom(void);
extern int ClearImage(RECT *rect, u8 r, u8 g, u8 b);

void func_80073A30(void) {
    RECT r;

    CdControlB(8, NULL, NULL);
    PadStop();
    func_800739C0();
    D_800B6FF0 = 0;
    D_800B6E68 = 0;
    D_800B6B98 = 0;
    ResetGraph(0);
    SetGraphDebug(0);
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    InitGeom();
    if (D_800B7370->unk178A != 0) {
        D_800B6BE0 = 0x78;
    } else {
        D_800B6BE0 = 0x80;
    }
    D_800B6BD8 = 0xA0;
    func_800739F8();
    D_800B71C0 = 0x200;
    func_800862A0(0x200);
    r.x = 0;
    r.y = 0;
    r.w = 0x3FF;
    r.h = 0x100;
    ClearImage(&r, 0, 0, 0);
    D_800B6AA0 = 0;
    VSync(0);
    SetDispMask(1);
}

extern void CdSetDebug(int level);
extern void SetGraphDebug(int level);
extern void InitGeom(void);
extern int ClearImage(RECT *rect, u8 r, u8 g, u8 b);
extern void func_80080024(s32 mode);
extern void func_800862A0(s32 a);
extern s16 D_800B7110;
extern s16 D_800B7050;
extern s16 D_800B72E0;
extern s16 D_800B6FF0;
extern s16 D_800B6E68;
extern s16 D_800B6B98;
extern s16 D_800B7068;
extern s16 D_800B71C0;
extern s16 D_800B7160;
extern u8 D_8009F72C[];
extern s16 func_8007608C(void *data, s32 a1);
extern void func_80078EBC(s16 arg0);
extern void func_80078F5C(void);
extern void func_8007637C(void);
extern int CdInit(void);

void func_80073B44(void) {
    u8 unused[0x78];
    RECT rect;
    u8 unused2[0x28];

    func_80078F5C();
    ResetGraph(0);
    D_800B7110 = 0;
    D_800B7050 = 0;
    D_800B72E0 = 0;
    ResetCallback();
    func_800739C0();
    D_800B6FF0 = 0;
    D_800B6E68 = 0;
    D_800B6B98 = 0;
    D_800B7370 = (Unk800B7370 *)0x80011000;
    D_800B7068 = 0;
    CdInit();
    CdSetDebug(0);
    func_800727C8();
    SetGraphDebug(0);
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    InitGeom();
    if (D_800B7370->unk178A != 0) {
        D_800B6BD8 = 0xA0;
        D_800B6BE0 = 0x78;
        func_80080024(0);
    } else {
        D_800B6BD8 = 0xA0;
        D_800B6BE0 = 0x80;
        func_80080024(1);
    }
    func_800739F8();
    D_800B71C0 = 0x200;
    func_800862A0(0x200);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x3FF;
    rect.h = 0x100;
    ClearImage(&rect, 0, 0, 0);
    func_8007608C(D_8009F72C, 0);
    func_8007637C();
    D_800B6AA0 = 0;
    VSync(0);
    SetDispMask(1);
    func_800738C0();
    func_80078EBC(D_800B7160);
}

extern s16 D_800B6D30;
extern void func_80073F3C(void);

void func_80073CF0(void) {
    D_800B6D30 = 0;
    D_800B6DE0->func = func_80073F3C;
}

typedef struct {
    DISPENV disp[2];
    DRAWENV draw[2];
    u32 *prim[2];
    u32 *ot[2];
    s16 id;
} Unk80074138;

void func_80074138(void);
void func_800742C4(void);
typedef struct {
    u8 pad[0xF0];
    s16 unkF0;
} Unk80077300;

extern struct {
    u8 pad[0x1C];
    Unk80077300 *unk1C;
} *D_801F7594;
extern u8 D_801DA35C[];
extern u8 D_801E835C[];
extern DISPENV *SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
extern DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
void func_80073980(struct Task *task);

void func_80073D10(void) {
    struct Task *t;
    Unk80074138 *db;

    t = func_80074950(func_80074138, 5);
    D_801F7594 = (void *)t;
    db = *(Unk80074138 **)((u8 *)t + 0x1C);
    db->prim[0] = (u32 *)D_801DA35C;
    db->prim[1] = (u32 *)D_801E835C;
    if (D_800B7370->unk178A != 0) {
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
    db->ot[0] = (u32 *)func_8007307C(func_800742C4, 5, 0x400)->data;
    db->ot[1] = (u32 *)func_8007307C(func_800742C4, 5, 0x400)->data;
    ClearOTagR(db->ot[0], 0xFA);
    ClearOTagR(db->ot[1], 0xFA);
    D_800B7018 = db->ot[0];
    D_800B70A8 = D_800B7140 = db->prim[0];
    func_80073980((struct Task *)D_801F7594);
}

extern s16 D_800B6AF8;

void func_80073F00(void) {
    if (D_800B6AF8 == 1) {
        D_800B6AF8 = 2;
        func_8007345C();
    }
}

extern void func_80073A30(void);
extern void func_80075EC0(void);
extern void func_80075E28(void);
extern void func_800742CC(void);
extern void InitPAD(u8 *bufA, s32 lenA, u8 *bufB, s32 lenB);
extern u16 LoadTPage(u32 *pix, s32 tp, s32 abr, s32 x, s32 y, s32 w, s32 h);
extern u16 LoadClut(u32 *clut, s32 x, s32 y);
extern s16 D_800B7388;
extern s16 D_800B6B30;
extern s16 D_800B7240;
extern s16 D_800B70E8;
extern s16 D_800B71C8;
extern u32 D_8009A2E4[];
extern u32 D_8009B344[][8];

void func_80073F3C(void) {
    RECT rect;
    s16 table[7] = {0x24, 0x48, 0x64, 0xB4, 0xD8, 0xFC, 0x120};
    s16 i;

    i = 0;
    func_80072BF8();
    func_80073A30();
    D_800B6AF8 = 0;
    VSync(0);
    DrawSync(0);
    SetDispMask(0);
    ResetGraph(1);
    StopPAD();
    InitPAD((u8 *)0x80012F00, 0x60, (u8 *)0x80012F80, 0x60);
    D_800B6C40 = (u8 *)0x80012F00;
    D_800B6C44 = (u8 *)0x80012F80;
    StartPAD();
    D_800B70B8 = 0;
    D_800B7388 = 0;
    D_800B6B30 = 0;
    func_80075EC0();
    DrawSync(0);
    VSync(0);
    LoadTPage(D_8009A2E4, 0, 0, 0x280, 0, 0x100, 0x100);
    do {
        DrawSync(0);
        VSync(0);
        LoadClut(D_8009B344[i], 0x2C0, i);
        i++;
    } while (i < 7);
    DrawSync(0);
    VSync(0);
    VSync(0);
    SetDispMask(1);
    D_800B7240 = 0;
    D_800B70E8 = 0x140;
    D_800B71C8 = 0x100;
    func_80074950(func_80075E28, 4);
    func_80073D10();
    D_800B6DE0->func = func_800742CC;
}

INCLUDE_RODATA("asm/dh2/nonmatchings/dh2", D_80088AB8);

extern void DrawOTag(u32 *ot);
extern u32 *ClearOTagR(u32 *ot, s32 n);
extern DRAWENV *PutDrawEnv(DRAWENV *env);
void func_80074DFC(void);
void func_80074AE4(void);
extern s16 D_800B6C38;

void func_80074138(void) {
    Unk80074138 *db = (Unk80074138 *)D_800B6DE0->vals;
    s16 n = 20;

    DrawOTag(db->ot[db->id] + 0xF9);
    while (DrawSync(1) != 0) {
        VSync(0);
        if (n-- == 0) {
            D_800B6AA0 = 9;
            return;
        }
    }
    func_80074DFC();
    func_80074AE4();
    D_800B6CC8++;
    PutDispEnv(&db->disp[db->id]);
    ClearOTagR(db->ot[db->id], 0xFA);
    D_800B7018 = db->ot[db->id];
    D_800B70A8 = D_800B7140 = db->prim[db->id];
    PutDrawEnv(&db->draw[db->id]);
    db->id ^= 1;
    D_800B6C38 = db->draw[db->id].ofs[0];
}

void func_800742C4(void) {
}

extern s16 D_800B7040;
extern void func_8001E890(void);

void func_800742CC(void) {
    if (D_800B6D30 != -1) {
        D_800B7040 = 1;
        D_800B6DE0->func = func_8001E890;
    }
}

s16 func_80074304(s16 size, struct Task *t) {
    s16 i;
    s16 freed = 0;

    do {
        if (size == 0) {
            t->vals = NULL;
            t->unk2E = 0xFF;
            t->unk2F = 0xFF;
            return -1;
        }
        if (D_801D9B18.size[2] >= size && D_801F6DB8.free[2] != 0) {
            for (i = 0; i < D_801D9B18.count[2]; i++) {
                if (D_801F6DB8.used[2][i] == 0) {
                    D_801F6DB8.used[2][i] = 0xFF;
                    D_801F6DB8.free[2]--;
                    t->vals = (Unk800A317CVals *)D_801F6DB8.ptr[2][i];
                    t->unk2E = 3;
                    t->unk2F = i;
                    return -1;
                }
            }
        }
        if (D_801D9B18.size[1] >= size && D_801F6DB8.free[1] != 0) {
            for (i = 0; i < D_801D9B18.count[1]; i++) {
                if (D_801F6DB8.used[1][i] == 0) {
                    D_801F6DB8.used[1][i] = 0xFF;
                    D_801F6DB8.free[1]--;
                    t->vals = (Unk800A317CVals *)D_801F6DB8.ptr[1][i];
                    t->unk2E = 2;
                    t->unk2F = i;
                    return -1;
                }
            }
        }
        if (D_801D9B18.size[0] >= size && D_801F6DB8.free[0] != 0) {
            for (i = D_801D9B18.count[0] - 1; i > 0; i--) {
                if (D_801F6DB8.used[0][i] == 0) {
                    D_801F6DB8.used[0][i] = 0xFF;
                    D_801F6DB8.free[0]--;
                    t->vals = (Unk800A317CVals *)D_801F6DB8.ptr[0][i];
                    t->unk2E = 1;
                    t->unk2F = i;
                    return -1;
                }
            }
        }
        if (D_800B6DE0->flags & 0x10) {
            return 0;
        }
        if (!(t->flags & 0x10)) {
            freed = func_800736AC(size);
            if (freed == 0) {
                break;
            }
            D_800B6CA8++;
        }
    } while (freed);
    D_800B6BC0++;
    return 0;
}

void func_80074658(void) {
    s32 left;
    u8 *p;
    s16 i;

    if (D_801D9B18.count[0] < D_801D9B18.unkE) {
        D_801D9B18.count[0] = D_801D9B18.unkE + 1;
    }
    if (D_801D9B18.size[0] & 3) {
        D_801D9B18.size[0] = (D_801D9B18.size[0] + 3) & ~3;
    }
    if (D_801D9B18.size[1] & 3) {
        D_801D9B18.size[1] = (D_801D9B18.size[1] + 3) & ~3;
    }
    if (D_801D9B18.size[2] & 3) {
        D_801D9B18.size[2] = (D_801D9B18.size[2] + 3) & ~3;
    }
    left = 0x10000;
    p = D_801C99A4;
    left -= D_801D9B18.size[0] * D_801D9B18.unkE;
    p += D_801D9B18.size[0] * D_801D9B18.unkE;
    for (i = 0; i < D_801D9B18.count[0]; i++) {
        if (i >= D_801D9B18.unkE) {
            if (left - D_801D9B18.size[0] < 0) {
                D_801D9B18.count[0] = i;
                break;
            }
            D_801F6F40[i] = p;
            D_801F6DC0[i] = 0;
            p += D_801D9B18.size[0];
            left -= D_801D9B18.size[0];
        }
    }
    if (left > 0) {
        for (i = 0; i < D_801D9B18.count[1]; i++) {
            if (left - D_801D9B18.size[1] < 0) {
                D_801D9B18.count[1] = i;
                break;
            }
            D_801F7140[i] = p;
            D_801F6E40[i] = 0;
            p += D_801D9B18.size[1];
            left -= D_801D9B18.size[1];
        }
    } else {
        D_801D9B18.count[1] = 0;
    }
    if (left > 0) {
        for (i = 0; ; i++) {
            if (left - D_801D9B18.size[2] < 0) {
                D_801D9B18.count[2] = i;
                break;
            }
            D_801F7340[i] = p;
            D_801F6EC0[i] = 0;
            p += D_801D9B18.size[2];
            left -= D_801D9B18.size[2];
        }
        D_801D9B18.count[2] = i;
    } else {
        D_801D9B18.count[2] = 0;
    }
    D_801D9B18.left = left;
    D_801D9B18.total = D_801D9B18.count[0] + D_801D9B18.count[1] + D_801D9B18.count[2];
    D_801F6DB8.free[2] = D_801D9B18.count[2];
    D_801F6DB8.free[1] = D_801D9B18.count[1];
    D_801F6DB8.free[0] = D_801D9B18.count[0] - D_801F6DB8.free[0];
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80074950);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80074AE4);

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80074DFC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67A0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67A4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67AC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67B4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67BC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67C4);

extern s32 GetRCnt(s32 spec);
extern s32 D_800B6CC8;
extern s32 D_800B6C70;

s32 func_800754C8(s32 range) {
    s32 r;

    r = D_800B6C70 = GetRCnt(0xF2000000) * 39 + (s16)range + D_800B6CC8 + D_800B6C70;
    if ((s16)range == 0) {
        return 0;
    }
    if (r < 0) {
        r = -r;
    }
    return (s16)(r % (s16)range);
}

MATRIX *func_80075578(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800982E4[ax & 0xFFF];
    sy = D_800982E4[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800982E4[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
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

extern MATRIX *func_80075578(SVECTOR *r, MATRIX *m);

void func_800757A8(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80075578(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern SVECTOR D_800B6E90;
extern SVECTOR D_800B6BB0;
extern SVECTOR D_800B72C0;
extern MATRIX D_80169F78;
extern VECTOR D_801C9980;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *func_80085EA0(MATRIX *m, VECTOR *v);

void func_8007583C(void) {
    D_800B72C0.vx = -D_800B6BB0.vx;
    D_800B72C0.vy = -D_800B6BB0.vy;
    D_800B72C0.vz = -D_800B6BB0.vz;
    func_80075578(&D_800B6E90, &D_80169F78);
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    func_80085EA0(&D_80169F78, &D_801C9980);
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
}

extern void *D_800B7140;
extern s16 D_800B7110;
extern u32 *D_800B7018;
typedef struct {
    s16 x, y, w, h;
} Unk80075900_Rect;

typedef struct {
    u32 tag;
    u32 code[2];
} Unk80075900_Area;

extern s16 D_800B6C38;
extern void SetDrawArea(Unk80075900_Area *p, Unk80075900_Rect *r);

void func_80075900(s32 top, s32 bottom) {
    Unk80075900_Rect r;
    Unk80075900_Area *area = D_800B7140;

    r.w = 320;
    r.h = bottom - top;
    r.x = D_800B6C38;
    r.y = top + D_800B7110;
    SetDrawArea(area, &r);
    AddPrim(D_800B7018 + 0xF9, area++);
    D_800B7140 = area;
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
} Unk800BD768;

extern Unk800BD768 D_800BD768[8];
extern u16 D_8009B444[];

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[6];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk8007597C;

typedef struct {
    s16 x;
    s16 y;
    s16 val;
} Unk8007597C_Arg;

void func_800774D8(s32 level);
s32 func_800770DC(u8 *data, Unk8007597C_Arg *arg);

void func_8007597C(void) {
    Unk8007597C *d = (Unk8007597C *)D_800B6DE0->vals;
    Unk8007597C_Arg arg;

    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    if (d->unk10 < 0x1000) {
        d->unk10 += 0x199;
        func_800774D8(0x1000 - d->unk10);
    }
    if (d->unkC > 0) {
        d->unkC -= 0x400;
        func_800770DC(D_8009F72C, &arg);
    } else {
        D_800B6AF8 = 3;
        func_8007345C();
    }
}

extern SVECTOR D_800B67A4;
extern SVECTOR D_800B67AC;
extern SVECTOR D_800B67B4;
extern SVECTOR D_800B67BC;

extern CVECTOR D_800B67C4;

void func_80075A34(void) {
    Unk8007597C *d = (Unk8007597C *)D_800B6DE0->vals;
    SVECTOR a = D_800B67A4;
    SVECTOR v = D_800B67AC;
    SVECTOR base = D_800B67B4;
    Unk8007597C_Arg arg;
    SVECTOR unused;
    SVECTOR e = D_800B67BC;

    D_800B6E90.vz = 0;
    D_800B6E90.vy = d->unk2;
    D_800B6E90.vx = 0;
    v.vz = -1000;
    v.vy = -40;
    v.vx = 0;
    func_800757A8(&D_800B6E90, &v, &base, &D_800B6BB0);
    func_8007583C();
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    func_800770DC(D_8009F72C, &arg);
    d->unk10 -= 0x200;
    func_800774D8(0x1000 - d->unk10);
    if (d->unk10 < 0) {
        D_800B6AF8 = 2;
        D_800B6DE0->func = func_8007597C;
    }
}

void func_80075BC0(void) {
    Unk8007597C *d = (Unk8007597C *)D_800B6DE0->vals;
    SVECTOR a = D_800B67A4;
    SVECTOR v = D_800B67AC;
    SVECTOR base = D_800B67B4;
    Unk8007597C_Arg arg;
    SVECTOR unused;
    SVECTOR e = D_800B67BC;
    CVECTOR col = D_800B67C4;
    s16 t;

    D_800B6E90.vz = 0;
    D_800B6E90.vy = d->unk2;
    D_800B6E90.vx = 0;
    t = d->unkA;
    v.vz = func_80072734(-1000, -1000, t);
    v.vy = func_80072734(-120, -40, t);
    v.vz = -2000;
    v.vy = -50;
    v.vx = 0;
    if (d->unkE != 0) {
        d->unkE--;
    } else if (d->unkA < 0x1000) {
        d->unkA += 0x40;
    }
    func_800757A8(&D_800B6E90, &v, &base, &D_800B6BB0);
    func_8007583C();
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    func_800770DC(D_8009F72C, &arg);
    if (D_800B6AF8 == 1) {
        d->unk10 = 0x1000;
        D_800B6DE0->func = func_80075A34;
    }
    if (d->unk10 != 0) {
        d->unk10 -= 0x3E;
        func_800774D8(0x1000 - d->unk10);
        if (d->unk10 < 0) {
            D_800B6DE0->func = func_8007597C;
            return;
        }
        if (d->unk10 >= 0x7D) {
            func_80075900(0x60, 0xA8);
        }
    } else if (d->unkC >= 0xC80) {
        func_80075900(0x60, 0xA8);
    }
}

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk80075E28;

extern void func_80075BC0(void);

void func_80075E28(void) {
    Unk80075E28 *p = (Unk80075E28 *)D_800B6DE0->vals;
    SVECTOR pos = {100, 0, 0};

    p->unkC = 0x7210;
    p->unkA = 0;
    p->unkE = 10;
    p->unk10 = 0;
    func_80077BB0(&pos);
    func_80077BB0(&pos);
    func_80077BB0(&pos);
    D_800B6DE0->func = func_80075BC0;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67D8);

void func_80075EC0(void) {
    u16 *clut = D_8009B444;
    s16 i;

    for (i = 0; i < 8; i++) {
        s16 u = (i & 7) << 5;
        s16 v = ((i >> 3) & 7) << 5;

        D_800BD768[i].u0 = u;
        D_800BD768[i].v0 = v;
        D_800BD768[i].u1 = u + 0x1F;
        D_800BD768[i].v1 = v;
        D_800BD768[i].u4 = u + 0x1F;
        D_800BD768[i].v4 = v;
        D_800BD768[i].u5 = u + 0x1F;
        D_800BD768[i].v5 = v;
        D_800BD768[i].u2 = u;
        D_800BD768[i].v2 = v | 0x1F;
        D_800BD768[i].u3 = u + 0x1F;
        D_800BD768[i].v3 = v | 0x1F;
        D_800BD768[i].tpage = GetTPage(0, 0, 0x280, 0);
        D_800BD768[i].tpage2 = GetTPage(0, 2, 0x280, 0);
        D_800BD768[i].tpage3 = GetTPage(0, 1, 0x280, 0);
        D_800BD768[i].clut = GetClut(0x2C0, *clut++);
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_8007608C);

extern s32 D_8009B48C[];
extern s8 D_801F9D8C[];
extern void *func_80072768(void *data, s16 i);
extern s16 func_8007608C(void *data, s32 a1);

void func_8007637C(void) {
    s16 i;

    for (i = 0; i < D_8009B48C[0]; i++) {
        D_801F9D8C[i] = (func_8007608C(func_80072768(D_8009B48C, i), -1) << 5) / 200;
    }
    i = 9;
    do {
        D_801F9D8C[i] = 30;
    } while (i--);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80076478);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67DC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67E0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67E8);

extern s16 D_800B72B0;
extern void func_80076478(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_80076DD8(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    D_800B72B0 = -1;
    func_80076478(x, y, text, a3, a4, a5, a6);
}

extern char D_80169FC0[];

void func_80076E28(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    short i, j;

    i = len - 1;
    if (len != 0) {
        do {
            D_80169FC0[i] = value % 10 + '0';
            value /= 10;
            j = i;
            i--;
        } while (j != 0);
    }
    D_80169FC0[len] = 0;
    func_80076478(x, y, D_80169FC0, d, a, b, c);
}

INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_80076EF4);

extern void func_80076EF4(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_8007702C(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    D_800B72B0 = -1;
    func_80076E28(x, y, value, d, a, b, c, len);
}

void func_8007708C(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    D_800B72B0 = -1;
    func_80076EF4(x, y, text, a3, a4, a5, a6);
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} Unk800770DC_F3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
} Unk800770DC_F4;

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 tri;
} Unk800770DC_Face;

typedef struct {
    u8 pad[0xC];
    u16 count;
    u8 padE[6];
    Unk800770DC_Face face[1];
} Unk800770DC_Model;

extern SVECTOR D_800B67E0;
extern VECTOR D_80088AB8;
extern void PushMatrix(void);
extern void PopMatrix(void);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);
extern void SetPolyF4(void *p);

s32 func_800770DC(u8 *data, Unk8007597C_Arg *arg) {
    Unk800770DC_Model *m = (Unk800770DC_Model *)data;
    SVECTOR unused;
    SVECTOR rot = D_800B67E0;
    VECTOR scale = D_80088AB8;
    Unk800770DC_Face *f;
    s16 n;

    if (m == NULL) {
        return 0;
    }
    D_801C9980.vx = arg->x - 0xA0;
    D_801C9980.vy = arg->y - 0xB4;
    D_801C9980.vz = arg->val;
    PushMatrix();
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    func_80075578(&rot, &D_801F9644);
    ScaleMatrix(&D_801F9644, &scale);
    SetRotMatrix(&D_801F9644);
    f = m->face;
    n = m->count;
    while (n--) {
        if (f->tri != 0) {
            Unk800770DC_F3 *p = D_800B7140;

            D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy2, &D_800B6A90, &D_800B7198);
            if (!(D_800B7198 & ~0x1FFF)) {
                SetPolyF3(p);
                p->b0 = p->g0 = p->r0 = 0;
                AddPrim(D_800B7018, p);
                p++;
                D_800B7140 = p;
            }
        } else {
            Unk800770DC_F4 *p = D_800B7140;

            D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800B6A90, &D_800B7198);
            if (!(D_800B7198 & ~0x1FFF)) {
                SetPolyF4(p);
                p->b0 = p->g0 = p->r0 = 0;
                AddPrim(D_800B7018, p);
                p++;
                D_800B7140 = p;
            }
        }
        f++;
    }
    PopMatrix();
}

s32 func_80077398(Unk8002A35C *a, Unk8002A35C *b) {
    s32 dx = a->x - b->x;
    s32 dz = a->z - b->z;

    if ((dx < 0 ? -dx : dx) > 0x4000) {
        return 0xFFFF;
    }
    if ((dz < 0 ? -dz : dz) > 0x4000) {
        return 0xFFFF;
    }
    return SquareRoot0(dx * dx + dz * dz);
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0x22];
    s16 unk28[16];
    s16 unk48[16];
    s16 unk68[16];
    s16 unk88[16];
    s16 unkA8;
    s16 unkAA;
    s16 unkAC[16];
    s16 unkCC[16];
    s16 unkEC[16];
    s16 unk10C[16];
    s16 unk12C;
    s16 unk12E;
    s16 unk130;
    s16 unk132;
    s16 unk134;
    s16 unk136;
} Unk80077BB0;

typedef struct {
    u8 pad0[0x132];
    s16 unk132;
} Unk80077424;

extern s16 D_800982E4[];

s32 func_80077424(SVECTOR *pos, Unk80077BB0 *d, s16 h) {
    s16 dist = func_80077398((Unk8002A35C *)pos, (Unk8002A35C *)d);
    s16 t = D_800982E4[(dist * 6 + 0x400) & 0xFFF];
    Unk80077424 *vals = (Unk80077424 *)D_800B6DE0->vals;

    if (dist > 200) {
        return -1;
    }
    if (t < 0) {
        t = 0;
    }
    pos->vy = d->y + ((vals->unk132 * h) >> 12);
    return 0;
}

extern u16 D_800BD78E;

void func_800774D8(s32 level) {
    TILE *t = D_800B7140;
    void *p;
    s32 v = ((s16)level * 255) >> 12;
    u8 c;

    c = v;
    if (v < 0) {
        return;
    }
    if (v > 255) {
        c = 255;
    }
    t->x0 = 0;
    t->y0 = 60;
    t->w = 319;
    t->h = 140;
    SetTile(t);
    t->r0 = c;
    t->g0 = 0;
    t->b0 = 0;
    SetSemiTrans(t, 1);
    AddPrim(D_800B7018 + 1, t++);
    p = t;
    SetDrawMode(p, 1, 1, D_800BD78E, 0);
    AddPrim(D_800B7018 + 1, p);
    D_800B7140 = (void *)((u8 *)p + 12);
}

extern struct Task *func_80074950(void (*func)(void), s16 flags);
extern void func_800775BC(void);

// NON_MATCHING: scheduling only: the k spill store, the abs/2 else branch (u2 store hoisted above the abs, tail not cross-jumped, one instruction longer) and the p++ before AddPrim
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/dh2", func_800775BC);
#else
extern s32 func_80077424(SVECTOR *pos, Unk80077BB0 *d, s16 phase);
extern u32 D_800BD90C;
extern u32 D_800BD930;
extern u16 D_800BD914;
extern u16 D_800BD918;
extern u32 D_800BD858;
extern u32 D_800BD878;
extern u16 D_800BD860;
extern u16 D_800BD864;

void func_800775BC(void) {
    Unk80077BB0 *d = (Unk80077BB0 *)D_800B6DE0->vals;
    VECTOR unused;
    SVECTOR unused2;
    s16 sxy[2];
    SVECTOR pos;
    VECTOR unused3;
    VECTOR unused4;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    s32 size;
    s32 sn;
    s32 cs;
    s32 m;
    s16 c;
    s16 a;
    s16 ph;
    s16 row;
    s16 col;
    u16 k;
    s16 i;

    if ((u8 *)D_800B7140 - D_800B70A8 <= 0xD25F) {
        k = 0;
        row = 5;
        func_800862A0(D_800B71C0 = d->unk136);
        prim = D_800B7140;
        PushMatrix();
        SetRotMatrix(&D_80169F78);
        SetTransMatrix(&D_80169F78);
        do {
            col = 5;
            p = prim;
            do {
                k = (k + 1) & 0xF;
                if (d->unk88[k] != -1) {
                    a = d->unk10C[k];
                    ox = (D_800982E4[a] * 15) >> 10;
                    oz = (D_800982E4[(a + 0x400) & 0xFFF] * 15) >> 10;
                    cx = row - 3;
                    pos.vx = ox + (cx * 16 + d->x);
                    cz = col - 3;
                    pos.vz = oz + (cz * 16 + d->z);
                    if ((s16)func_80077424(&pos, d, d->unk88[k]) == 0) {
                        pos.vx = ox + (cx * d->unk130 + d->x);
                        pos.vz = oz + (cz * d->unk130 + d->z);
                        D_800B6F30 = RotTransPers(&pos, (s32 *)sxy, &D_800B6A90, &D_800B7198);
                        if (D_800B6F30 >= 8) {
                            a = d->unk48[k];
                            func_80072734(0x10, 0x20, d->unk88[k]);
                            size = func_80072734(0x18, 0x38, d->unk88[k]) * D_800B71C0 / D_800B6F30;
                            sn = (D_800982E4[a & 0xFFF] * size) >> 12;
                            cs = (D_800982E4[(a + 0x400) & 0xFFF] * size) >> 12;
                            p->y0 = sn + sxy[1];
                            p->y1 = cs + sxy[1];
                            p->y2 = sxy[1] - cs;
                            p->y3 = sxy[1] - sn;
                            p->x0 = sxy[0] - cs;
                            p->x1 = sn + sxy[0];
                            p->x2 = sxy[0] - sn;
                            p->x3 = cs + sxy[0];
                            if (D_800B6F30 >= 0x20 && !(D_800B7198 & 0xFFFE0000)) {
                                SetPolyFT4(prim);
                                SetShadeTex(prim, 0);
                                ph = d->unk88[k];
                                m = (D_800982E4[d->unkAC[k]] * 0xFF) >> 12;
                                if (ph < 0x100) {
                                    c = func_80072734(0, m, ph * 16);
                                } else {
                                    c = func_80072734(m, 0, ph);
                                }
                                if (c > 0) {
                                    *(u32 *)&p->u0 = D_800BD90C;
                                    *(u32 *)&p->u1 = D_800BD930;
                                    *(u16 *)&p->u2 = D_800BD914;
                                    *(u16 *)&p->u3 = D_800BD918;
                                } else {
                                    *(u32 *)&p->u0 = D_800BD858;
                                    *(u32 *)&p->u1 = D_800BD878;
                                    c = (c < 0 ? -c : c) / 2;
                                    *(u16 *)&p->u2 = D_800BD860;
                                    *(u16 *)&p->u3 = D_800BD864;
                                }
                                SetSemiTrans(prim, 1);
                                p->r0 = c;
                                p->g0 = c;
                                p->b0 = c;
                                prim++;
                                if ((D_800B6F30 >> 6) > 0xFA) {
                                    TRAP();
                                }
                                AddPrim(D_800B7018 + (D_800B6F30 >> 6), p++);
                            }
                        }
                    }
                }
            } while (col-- != 0);
        } while (row-- != 0);
        i = 15;
        do {
            d->unk10C[i] = (d->unk10C[i] + 0x30) & 0xFFF;
            d->unk48[i] = (d->unk48[i] + d->unk68[i]) & 0xFFF;
            if (d->unk88[i] != -1) {
                d->unk88[i] += 0x82;
            }
            if (d->unk88[i] > 0x1000) {
                d->unk88[i] = 0;
            }
        } while (i-- != 0);
        D_800B7140 = prim;
        PopMatrix();
        d->unk130 = 0xAA;
        d->unk132 = func_80072734(-100, 400, d->unkA8);
        if (d->unkA8 < 0xFFF) {
            d->unkA8 += 0x10;
        }
        if (D_800B6AF8 == 0) {
            return;
        }
    }
    func_8007345C();
}
#endif

void func_80077BB0(SVECTOR *pos) {
    struct Task *t = func_80074950(func_800775BC, 5);
    Unk80077BB0 *d;
    s16 i;

    if (t != NULL) {
        d = (Unk80077BB0 *)t->vals;
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
        i = 15;
        do {
            func_800754C8(0x1000);
            d->unk28[i] = func_800754C8(0x1000);
            d->unk12C = 0;
            d->unk12E = 32;
        } while (i--);
        i = 15;
        do {
            d->unk48[i] = func_800754C8(0x1000);
            d->unkAC[i] = func_800754C8(0x1000);
            d->unk10C[i] = func_800754C8(0x1000);
            d->unk68[i] = func_800754C8(0x80) - 0x40;
            d->unk88[i] = func_800754C8(0x1000);
        } while (i--);
        d->unkA8 = 0;
        d->unkAA = 30;
        d->unk130 = 16;
        d->unk132 = 128;
        d->unk134 = 30;
        d->unk136 = 0x200;
    }
}

s32 func_80077CE0(s32 *buf, u32 size) {
    s32 sum = 0;
    s32 n = size >> 2;

    while (n-- != 0) {
        sum += buf[n];
    }
    return sum;
}
INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67F0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B67F8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6808);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6810);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6814);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6818);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B681C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6820);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6828);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B682C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6830);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6834);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6838);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B683C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6840);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6844);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6848);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B684C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B68B8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B68BC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B68C0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B68C8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B68CC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B68D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B68D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B68D8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B68E0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B68EC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6908);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6968);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B69C8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B69CC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B69D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B69D4);

u8 D_800B69E0[8] = {0};

s16 D_800B69E8 = 0;

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B69EA);

s16 D_800B69F0 = 0;

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B69F2);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A10);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A18);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A20);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A28);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A30);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A38);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A40);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A48);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A54);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A64);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A6C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A74);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A7C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A80);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A88);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A90);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6A98);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6AA0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6AD8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6AE8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6AF8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B00);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B08);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B10);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B18);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B20);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B28);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B30);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B40);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B48);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B50);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B58);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B60);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B68);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B70);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B78);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B80);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B88);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B90);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6B98);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6BA8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6BB0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6BB4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6BC0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6BC8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6BD8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6BE0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6BF0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C00);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C10);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C18);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C20);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C28);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C2C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C30);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C38);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C40);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C44);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C48);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C50);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C58);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C60);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C64);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C68);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C70);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C80);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C88);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C90);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C98);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6C9C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6CA0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6CA8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6CB0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6CB8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6CC0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6CC8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6CD0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6CE0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6CF0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6CF8);
