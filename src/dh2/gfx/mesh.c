#include "common.h"
#include "psyq/libgte.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/unk_801F7548.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/system.h"
#include "dh2/game_3DE84.h"
#include "dh2/gfx/mesh.h"
#include "dh2/gfx/transform.h"
#include "dh2/ui/menu.h"
#include "dh2/ui/text.h"

s32 *func_80031FBC();
void func_80031FB4();
void func_80031F90();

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

s32 *func_800321A8(s32 *src, ModelFace *f, s32 tex) {
    Model *dst;
    ModelSrcFace *sf;
    s32 n;
    s32 nv;
    s32 i;
    SVECTOR *base;
    SVECTOR *verts;
    SVECTOR *sv;
    s16 minx, minz, maxx, maxz;

    dst = (Model *)f;
    f = dst->faces;
    n = src[3];
    nv = src[4];
    base = D_800B7398;
    src += 5;
    sf = (ModelSrcFace *)src;
    dst->verts = verts = (SVECTOR *)(&f[n] + 1);
    dst->nvert = nv;
    dst->nface = n;
    while (n-- != 0) {
        f->v[0] = &base[sf->v[0]];
        f->v[1] = &base[sf->v[1]];
        f->v[2] = &base[sf->v[2]];
        if (sf->v[3] != -1) {
            f->v[3] = &base[sf->v[3]];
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
    verts = (SVECTOR *)func_80024F60((s32)verts);
    return (s32 *)verts;
}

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

typedef struct {
    SVECTOR *v[4];
    u16 shade;
    u16 flags;
} MapFace;

typedef struct {
    MapFace *faces;
    u8 unk4;
    u8 pad5[7];
} MapFaceCell;

typedef struct {
    s16 unk0;
    u16 x;
    u16 z;
    u16 w;
    u16 h;
    u16 width;
    u16 depth;
    u8 padE[2];
    s32 nfaces;
    s32 nverts;
    MapFaceCell *cells;
    MapFace *faces;
    u8 pad20[4];
    SVECTOR *verts;
} FaceGrid;

typedef struct {
    u8 pad0[4];
    u16 w;
    u8 pad6[2];
    u16 h;
    u8 padA[2];
    s32 nfaces;
    s32 nverts;
    MapFace faces[1];
} MapHdr;

extern FaceGrid D_800BD62C;
extern s16 D_800B6EE0;
extern s16 D_800B6EE8;
extern s16 D_800B6EF0;

void func_800326FC(MapHdr *hdr) {
    MapFace *f;
    MapFace *p;
    MapFaceCell *c;
    SVECTOR *v;
    MapFaceCell *vc;
    s32 i;
    s32 j;
    s16 k;
    s32 minX;
    s32 maxX;
    s32 minZ;
    s32 maxZ;
    s16 minY;
    u16 t;
    s32 nv;
    u16 w;
    u16 h;

    w = hdr->w;
    D_800BD62C.w = w;
    h = hdr->h;
    D_800BD62C.h = h;
    D_800BD62C.nfaces = hdr->nfaces;
    nv = hdr->nverts;
    D_800BD62C.unk0 = 1;
    p = hdr->faces;
    D_800BD62C.cells = (MapFaceCell *)&p[D_800BD62C.nfaces];
    D_800BD62C.faces = p;
    f = p;
    vc = &D_800BD62C.cells[D_800BD62C.w * D_800BD62C.h];
    D_800BD62C.z = D_800BD62C.h >> 1;
    D_800BD62C.width = w << 9;
    D_800BD62C.depth = h << 9;
    D_800BD62C.x = D_800BD62C.w >> 1;
    D_800BD62C.nverts = nv;
    D_800BD62C.verts = (SVECTOR *)vc;
    c = D_800BD62C.cells;
    minX = 0x7FFF;
    maxX = -0x7FFF;
    minZ = 0x7FFF;
    maxZ = -0x7FFF;
    minY = 0x4000;
    i = D_800BD62C.nverts;
    v = D_800BD62C.verts;
    while (i--) {
        if (v->vy < minY) {
            minY = v->vy;
        }
        if (v->vx < minX) {
            minX = v->vx;
        }
        if (v->vx > maxX) {
            maxX = v->vx;
        }
        if (v->vz < minZ) {
            minZ = v->vz;
        }
        if (v->vz > maxZ) {
            maxZ = v->vz;
        }
        v++;
    }
    D_800B6EE0 = (minX + maxX) / 2;
    D_800B6EF0 = (minZ + maxZ) / 2;
    D_800B6EE8 = 0;
    minX = 0;
    minZ = 0;
    i = D_800BD62C.nverts;
    v = D_800BD62C.verts;
    while (i--) {
        v->vx -= minX;
        v->vz -= minZ;
        v->pad = v->vy -= minY;
        v++;
    }
    i = D_800BD62C.w * D_800BD62C.h;
    v = D_800BD62C.verts;
    while (i--) {
        c->unk4 = 0;
        if ((s32)c->faces == -1) {
            c->faces = NULL;
        } else {
            c->faces = &f[(s32)c->faces];
        }
        c++;
    }
    for (i = 0; i < D_800BD62C.nfaces; i++, f++) {
        j = (s32)f->v[0];
        f->v[0] = &v[j];
        j = (s32)f->v[1];
        f->v[1] = &v[j];
        j = (s32)f->v[2];
        f->v[2] = &v[j];
        if ((s32)f->v[3] == -1) {
            f->v[3] = f->v[2];
        } else {
            f->v[3] = &v[(s32)f->v[3]];
        }
        if (f->shade == 0) {
            if (D_800B7430 >= 3) {
                func_800754C8(0x20);
            }
            f->shade = 0x40;
        }
        f->shade *= 60;
        t = f->flags;
        k = t >> 8;
        if (k == 0) {
            k = 8;
        }
        k /= 2;
        if (k > 7) {
            k = 7;
        }
        f->flags = ((7 - k) << 8) | (t & 0xFF);
        if ((f->flags & 0x7F) == 30) {
            func_800325FC(f->v);
            f->v[0]->vx = (f->v[0]->vx + f->v[1]->vx) >> 1;
            f->v[0]->vy = (f->v[0]->vy + f->v[1]->vy) >> 1;
            f->v[0]->vz = (f->v[0]->vz + f->v[1]->vz) >> 1;
            f->v[3]->vx = (f->v[2]->vx + f->v[3]->vx) >> 1;
            f->v[3]->vy = (f->v[2]->vy + f->v[3]->vy) >> 1;
            f->v[3]->vz = (f->v[2]->vz + f->v[3]->vz) >> 1;
        }
    }
}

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
