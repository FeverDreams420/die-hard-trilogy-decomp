#ifndef DH1_FUNCTIONS_H
#define DH1_FUNCTIONS_H

/* Prototypes of DH1's own functions, by the file that defines them and in
 * address order. A function that some file calls without a prototype, or
 * declares differently, stays declared in the files that use it: a prototype
 * changes how GCC passes narrow arguments. */

#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "task.h"
#include "dh1/cd.h"
#include "dh1/menu.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"

/* src/dh1/main.c */
extern void func_8001E80C(void);
extern s32 func_8001E9DC(s32 n);
extern void func_8001EA74(void);
extern void func_8001EBD4(void);
extern void func_8001EC50(void);
extern void func_8001ED6C(void);
extern void func_8001F0F8(void);
extern void func_8001F37C(void);
extern void func_8001F970(void);
extern void func_8001FC20(void);
extern void func_8001FCB0(void);
extern void func_8001FD58(void);
extern void func_8001FDE4(void);
extern long func_8001FE30();
extern void *func_8001FE84(s32 size);
extern void func_8001FEBC(void);
extern void func_8001FF14(void);
extern int func_8002014C(void);
extern int func_800201A0(void);
extern void func_80020300(void);
extern void func_80020340(void);
extern s32 func_80020380(s16 track);
extern void func_80020468(void);
extern void func_800204F0(void);
extern void func_800206CC(void);
extern void func_80020704(void);
extern void func_8002076C(void);
extern void func_800207DC(void);
extern void func_80020D60(void);
extern void func_80020E38(s16 ofsx, s16 ofsy, u8 isbg, s16 x, s16 y, s16 w, s16 h);
extern void func_80020F08(void);

/* src/dh1/dh1.c */
extern Unk8003BA6C_Task *func_80021264(void (*fn)(), s16, s16);
extern void func_80021698(s16);
extern void func_8002174C(void);
extern s32 func_8002186C(s16);
extern void func_80021BE4(void);
extern void func_80021D44();
extern void func_8002214C(void);
extern void func_800223C8(MATRIX *m, s16 arg1);
extern s32 func_80022424();
extern void *func_80022600(void *);
extern void func_80022610(void);
extern void func_80022D60(Unk80022D60_Face *f);
extern void func_80023270(unsigned short *src, s16 t, u8 r, u8 g, u8 b, s32 unused);
extern void func_80023400(unsigned short *src);
extern MATRIX *func_80023450(SVECTOR *r, MATRIX *m);
extern MATRIX *func_8002384C(SVECTOR *rot, MATRIX *m);
extern MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern void func_800241BC(s16 *a, s16 *b, s16 t, s16 *out);
extern void func_80024240(s16);
extern void func_800245B8(s16);
extern void func_800247D4(u8 *);
extern void func_800248D4(void);
extern void func_80024A2C(Obj80024D00 *src, Obj80024D00 *dst);
extern void func_80024B28(Obj80024D00 *obj, s16 idx);
extern void func_80024BA8(Obj80024D00 *obj);
extern void func_80024D00(Obj80024D00 *obj);
extern int func_80024D64(int);
extern void func_80024DA8();
extern s32 func_80028B04(Unk8002A35C *a, Unk8002A35C *b);
extern void func_80028E14(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out);
extern s16 func_800290D4(s16 a, s16 b);
extern s32 func_800292FC(void);
extern s32 func_80029334(void);
extern s32 func_800293A4(void);
extern void func_80029944();
extern void func_8002A194(void);
extern void func_8002A270(Unk8002A35C *pos, s16 color);
extern s32 func_8002A35C(Unk8002A35C *a, Unk8002A35C *b);
extern s32 func_8002A3C4(Unk8002A35C *a, Unk8002A35C *b);
extern void func_8002A40C(void);
extern void func_8002A7BC(void);
extern void func_8002B4C0(void);

/* src/dh1/draw.c */
extern void func_8002B674();
extern void func_8002CFBC(Unk8002DB90_Face *);
extern void func_8002EF40();
extern void func_80030154();
extern void func_800308F8(Unk8002DB90_Face *f);
extern void func_80030EA4(Unk8002DB90_Face *f);
extern void func_80031070(void);
extern void func_80031200(Unk80031200 *p);
extern void func_80031320(Unk80045164 *obj);
extern void func_8003146C(Unk8003146C *obj);
extern void func_80031500(Unk80031500 *obj);
extern s16 func_80031C58(Anim *anim);
extern void func_80031ED0(SVECTOR *pos, SVECTOR *rot, s16 color);
extern void *func_8003219C(void *, void *);
extern s32 func_80032344(Unk80032344 *obj, s16 mode);
extern void func_80032A68(Unk800584A4 *obj);
extern void func_80032FD8(void);
extern void func_80033820(void);

/* src/dh1/draw_2.c */
extern void func_80033918(Unk800584A4 *obj, Unk800A7A28 *info);
extern void func_80034194(void);
extern void func_8003516C(Unk8003516C *obj);
extern void func_800354B0();
extern void func_800369FC(Unk800369FC *obj, s16 arg1, s16 spread, s16 flag, s16 arg4);
extern void func_80036F28(void);
extern void func_80036FAC(Unk8005B554 *obj, s16 i);
extern void func_800371CC();
extern void func_80037790();
extern void func_80037D64();
extern s32 func_800385F4(SVECTOR *pos, SVECTOR *d);
extern s32 func_80038B00(SVECTOR *pos, SVECTOR *d, s16 kind, s16 damage);
extern void func_800390B8(void);
extern void func_800391E0(s16 i);
extern s16 func_80039458(Unk80045164 *obj);
extern void func_80039518(Unk80045EF4 *obj);
extern void func_80039584(Unk80045164 *obj);
extern s16 func_800395C0(s16 a, s16 b);
extern void func_8003961C(void);

/* src/dh1/dh1_2.c */
extern void func_80039858(void);
extern void func_80039B80(void);
extern void func_80039F98(void);
extern s16 func_8003A430(void *);
extern void func_8003A8A4(void);
extern void func_8003B04C(void);
extern void func_8003B850(void);
extern void func_8003B9B0();
extern void func_8003BA6C(void);
extern void func_8003BAD8(void);
extern void func_8003BB20(void);
extern void func_8003BB9C(void);
extern void func_8003BC64(void);
extern void func_8003BE8C();
extern void func_8003BFA8(void);
extern void func_8003C1C4();
extern s16 func_8003CB90();
extern void func_8003D280(void);
extern void func_8003D8EC(Unk80045164 *obj, s16 arg1);
extern void func_8003DB38(void);

/* src/dh1/dh1_2b.c */
extern void func_8003E1D0(void);
extern void func_8003E3CC(void);
extern void *func_8003E414(void *, s16);
extern u32 func_8003E42C(void *, s16);
extern void func_8003E474(void);
extern void func_8003E47C();
extern void func_8003E490(void);
extern void func_8003E4E8(void);
extern void func_8003E77C(void *, s32);
extern void func_8003E85C(void);
extern void func_8003EAE0(void *file);
extern void func_8003F0E4(void);
extern void func_8003F9F8();
extern void func_8003FCC8(void);
extern void func_8003FD70(void);
extern void func_80040010(void *file);

/* src/dh1/dh1_2c.c */
extern void func_80040160(void);
extern void func_800403C8(void);
extern void func_80040620();

/* src/dh1/dh1_2d.c */
extern void func_80041104();
extern void func_800411E4(void);
extern void func_8004121C(void);
extern void func_8004161C(SVECTOR *a, SVECTOR *b, s16 c);
extern void func_800418DC(void *file);
extern void func_80041C48(Unk800436E4_Probe *probe);
extern void func_80042570(Unk800436E4_Probe *probe);
extern s16 func_80042DD0(Unk8002A35C *from, Unk8002A35C *to, s32 strict);
extern void func_800430AC(Obj *o, s16);
extern void func_80043308(Unk8002A35C *pos);
extern void func_800433F4(void);
extern void func_80043498(s16 n, s16 side);
extern int func_800436E4(SVECTOR *pos, s16 arg1);

/* src/dh1/dh1_2e.c */
extern s16 func_80043770(s16 x, s16 z);
extern void func_8004379C(short id, SVECTOR *out);
extern s32 func_800437C8(s32 value, s32 target, s32 step);
extern s16 func_80043814(s32 from, s32 to, s32 step);
extern s32 func_80043930(Unk80043930 *a, Unk80043930 *b, Unk80043930 *c);
extern s16 func_800439A4(s16 exclude);
extern s32 func_80043A90(SVECTOR *a, SVECTOR *b);
extern s32 func_80043B0C(SVECTOR *v);
extern s32 func_80043B6C();
extern s16 func_80043C60(s16 exclude);
extern s16 func_80043CC4(s16 id);
extern void func_80043E14(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
extern void func_80043EA8(void);
extern void func_80044470(void);
extern void func_8004475C(void);
extern void func_80044B74(void);
extern void func_80044E9C(void);
extern void func_80045164(void);
extern void func_8004525C(void);
extern void func_80045478(void);
extern void func_8004566C(void);
extern s16 func_80045EF4();
extern void func_80046030(void);
extern void func_8004667C(void);
extern void func_80046ED4(void);
extern void func_800474AC(void);
extern void func_80047F7C(void);
extern void func_800483C8(void);
extern void func_800487B4(void);
extern s16 func_80048BD4(Unk80045164 *obj);
extern void func_80049064(Unk80045164 *obj, s16 flag);
extern void func_800492F8(SVECTOR *pos);
extern s32 func_800493D0();
extern void func_800495F8(void);
extern void func_80049744(Obj80047314 *obj);
extern void func_8004983C(void);
extern void func_800498B0(void);
extern void func_80049C9C();
extern void func_8004A7E8();
extern void func_8004AF54();
extern void func_8004B3C8(SVECTOR *pos);
extern void func_8004B63C();
extern void func_8004BBF8(SVECTOR *pos);
extern void func_8004BDD0(void);
extern void func_8004BE44();
extern s16 func_8004BE4C(void *item);
extern void func_8004BED8(s16 i);
extern void func_8004BFB8(void);
extern void func_8004C19C(s32 level);
extern void func_8004C38C();
extern void func_8004C97C(s16 *);
extern void func_8004CAB0(s16 i);
extern void func_8004CCE8(void);
extern void func_8004D1D8(SVECTOR *pos, SVECTOR *dir, s16 arg2);
extern void func_8004D650(void);
extern void func_8004DE24(Unk80032344 *obj, s16 arg1);
extern void func_8004DFD0(void);
extern void func_8004E04C();
extern void func_8004EDB0();
extern void func_8004F634();
extern u16 func_8004FB10(void);
extern void func_8004FB38(void);
extern s32 func_8004FB78(s32 *params);
extern void func_8004FFE0(int volume, int pan);
extern void func_80050044(void);
extern void func_80050080();
extern void func_8005010C(s32 a, s32 b);
extern int func_80050158(int id, int volume, int pan);
extern int func_80050288(int handle, short pitch);
extern int func_80050358(int handle);
extern s32 func_800504F0(s32, void *);
extern void func_80050738(s32 arg0);
extern void func_80050758(void);
extern void func_80050844(void);
extern s16 func_800508F0(SVECTOR *pos);
extern s16 func_80050974(SVECTOR *pos, s32 arg1);
extern void func_800509D0(void);
extern void func_80050A98(void);
extern void func_80051778(s16 id, s16 flag);
extern void func_80051960(void);
extern void func_80051AC0(void);
extern void func_80051DF8(Unk80022D60_Face *f, SVECTOR *rot, VECTOR *scale);
extern void func_8005217C();
extern void func_80052930(s16 id, s16 arg1);
extern void func_80052C14(void);
extern void func_80052DB8(void);
extern void func_80052E18(s32 arg0);
extern void func_80052E88(void);
extern void func_800534E0(void);
extern void func_80053538();

/* src/dh1/dh1_2f.c */
extern void func_80053770(void);
extern void func_800540F4(short x, short y, char *str, int d, int a, u8 *c0, u8 *c1);
extern void func_800544A8(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern void func_800544F8(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);
extern void func_800545BC(short x, short y, int value, int d, int a, u8 *b, u8 *c);
extern void func_800546EC(short x, short y, unsigned int value, int d, int a, int b, int c, short len);
extern void func_800547B0(short x, short y, int value, int d, int a, int b, int c);
extern void func_80054940(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern s32 func_80054990(void *data, Unk800692B4_Arg *arg);
extern void func_80054FEC(Unk80054FEC *obj);
extern void func_80055D9C(void);
extern void func_80055EEC(MenuObj *obj, s16 show, s16 y, s16 canBack);
extern void func_800562CC(void);
extern void func_80056918(void);
extern void func_800569DC(void);
extern void func_80056A64(void);
extern void func_80056ADC(SVECTOR *v, s16 arg1);
extern s16 func_80056B8C(Unk8002A35C *from, s16 range);
extern void func_800583AC();
extern void func_80058788(void);

/* src/dh1/dh1_3.c */
extern void func_80059DB8(void);
extern void func_8005A42C(SVECTOR *pos, s32 arg1, s16 arg2);
extern void func_8005A670();
extern u16 func_8005AB1C();
extern void func_8005B0F0(Unk8005B554 *obj);
extern void func_8005B144(Unk8005B554 *obj);
extern void func_8005B198(Unk8005B554 *obj);
extern void func_8005B1CC(Unk8005B554 *obj);
extern void func_8005B210(Unk8005B554 *obj);
extern void func_8005B428(Unk8005B554 *obj);
extern void func_8005B488(Unk8005B554 *obj);
extern void func_8005B6AC(Unk8005B554 *obj);
extern void func_8005BD54(Unk8005B554 *obj);
extern void func_8005BFCC(Unk8005B554 *obj);
extern void func_8005C244(Unk8005B554 *obj);
extern void func_8005C2E8(Unk8005B554 *obj);
extern void func_8005C38C(Unk8005B554 *obj);
extern void func_8005C658(Unk8005B554 *obj);
extern void func_8005C7C4(Unk8005B554 *obj);
extern void func_8005C8D0(Unk8005C8D0 *p);
extern void func_8005C978(Unk8005B554 *obj);
extern void func_8005CA3C(Unk8005B554 *obj);
extern void func_8005CA44(Unk8005B554 *obj);
extern void func_8005CA98(Unk8005CA98 *obj);
extern void func_8005CB00(Unk8005B554 *obj);

/* src/dh1/end.c */
extern void func_8005D1B4(void);
extern s16 func_8005D780();
extern void func_8005DB40();
extern void func_8005E260(s16 arg0, s16 seconds);
extern void func_8005E478(SVECTOR *pos);
extern void func_8005E55C();
extern void func_8005F92C(void);
extern void func_8005F98C(void);
extern void func_80060168(void);
extern void func_80060370();
extern void func_8006057C();
extern void func_80060A80(Unk8002A35C *, s16, s16);
extern s16 func_80060C3C(Unk80060C3C_Table *t, u32 score, char *name);
extern void func_80060DCC(Unk80060C3C_Table *t, s16 time);
extern void func_80061174(void);
extern void func_80061988();
extern void func_800619C8(void);
extern int func_80061A30(short i);
extern s16 func_80061A58(SVECTOR *pos);
extern void func_80061C90(s16 arg0, s16 arg1);
extern void func_80061E20();
extern void func_80061FF4(s32 arg0, s16 arg1, s16 arg2);
extern void func_800620A8(SVECTOR *pos, s32 size, s32 scale, u16 arg3, s16 arg4);
extern void func_800627B8(void);

/* src/dh1/end_2.c */
extern void func_80062A78(void);
extern void func_80062F8C(s16 a, s16 b);
extern void func_800630D0(void);
extern void func_80063D8C(void);
extern void func_80063DEC(void);
extern void func_80063E0C(void);

/* src/dh1/end_3.c */
extern void func_80064088(void);
extern void func_80065110(void);
extern void func_800666C4(void);
extern void func_80066B44(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
extern void func_80066D40();
extern void func_80067670();
extern void func_80067A28();
extern s32 func_80067A30();
extern void func_80067E20(void);
extern s32 func_80067EA0(void);
extern void func_800680A4(void);
extern void func_800683E4(void);
extern void func_800688DC(void);
extern void func_800689BC(void);
extern void func_80068DD0(void);
extern MATRIX *func_80068E80(SVECTOR *r, MATRIX *m);
extern void func_80069520(void);
extern void func_80069728();
extern void func_800697C0(void);
extern u8 func_8006994C(u8 *data, s32 len);
extern void func_8006A290(s32, s16);
extern void func_8006A468(void);
extern void func_8006A4C4(void);
extern void func_8006A6A8(void);
extern s32 func_8006A72C();
extern long func_8006A920(s16 chan);
extern void func_8006AB40(void);
extern void func_8006AB6C(void);
extern int func_8006ADB0(void);
extern void func_8006B03C(void);
extern void func_8006B188(s16);

#endif /* DH1_FUNCTIONS_H */
