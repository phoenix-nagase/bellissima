#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Declared per unit: 5BD60.c reaches D_800BD1FC and D_800BD200 as scalars with
   lui at each access (plain_externs.txt), this unit as arrays. */
extern int D_800BD1FC[];
extern int D_800BD200[];

/* Declared per unit: other units index D_800B83E8 with lui; this function
   reaches it as a scalar with $gp and its second byte with lui. */
extern unsigned char D_800B83E8;
extern unsigned char D_800B83E9[];

int func_8007A720(int port, int slot) {
    char path[32];
    DIRENTRY *dir;
    int count = 0;

    sprintf(path, D_80019F14, port, slot);
    dir = D_800BC2C8;
    if (firstfile(path, dir) == dir) {
        do {
            count++;
            dir++;
        } while (nextfile(dir) == dir);
    }
    return count;
}

/* Free blocks on a card: fifteen less the 8 KB blocks taken by the first
   count directory entries. */
int func_8007A7A0(int count) {
    int unused; /* FAKE(pad): unused local; purpose unknown */
    int i;
    int used = 0;

    for (i = 0; i < count; i++) {
        used += (D_800BC2C8 + i)->size;
    }
    used = used / 8192;
    return 15 - used;
}

/* Whether the directory's first count entries include the named file. Names
   are compared up to the end of the one given, at most 21 characters. */
int func_8007A7F4(int count, char *name) {
    int unused; /* FAKE(pad): unused local; purpose unknown */
    int i;
    int found = 0;
    int diff;
    int j;

    for (i = 0; i < count; i++) {
        diff = 0;
        for (j = 0; j < 21; j++) {
            if (name[j] == 0) {
                break;
            }
            if (name[j] != D_800BC2C8[i].name[j]) {
                diff++;
                break;
            }
        }
        if (diff == 0) {
            found = 1;
            break;
        }
    }
    return found;
}

int func_8007A880(int port, int slot, char *name, void *buf, int blocks) {
    char path[32];
    int fd;
    int ret;
    int size;

    sprintf(path, D_80019F20, port, slot, name);
    size = blocks * 8192;
    fd = open(path, 0x8001);
    if (fd != -1) {
        func_8007A61C();
        read(fd, buf, size);
        while ((ret = func_8007A5A8()) == 0) {
        }
        if (ret == 1) {
            ret = 0;
        } else {
            ret = -1;
        }
        close(fd);
    } else {
        ret = -1;
    }
    return ret;
}

int func_8007A94C(int port, int slot, char *name, void *buf, int blocks, int create) {
    char path[32];
    int fd;
    int ret;
    int size;

    sprintf(path, D_80019F20, port, slot, name);
    if (create == 1) {
        fd = open(path, (blocks << 16) | 0x200);
        if (fd == -1) {
            return -1;
        }
        close(fd);
    }
    size = blocks * 8192;
    fd = open(path, 0x8002);
    if (fd != -1) {
        func_8007A61C();
        write(fd, buf, size);
        while ((ret = func_8007A5A8()) == 0) {
        }
        if (ret == 1) {
            ret = 0;
        } else {
            ret = -1;
        }
        close(fd);
    } else {
        ret = -1;
    }
    return ret;
}

/* Check a card and, if it is usable, load its directory: 1 ready, 2 new card,
   -1 none, -2 unformatted, -3 error. A new card is cleared first. */
int func_8007AA54(int port, int slot) {
    int chan = port * 16 + slot;
    int ret;

    _card_info(chan);
    switch (func_8007A534()) {
    case 1:
        ret = 1;
        break;
    case 2:
        ret = -3;
        break;
    case 3:
        ret = -1;
        break;
    case 4:
        ret = 2;
        func_8007A6D8();
        _card_clear(chan);
        func_8007A664();
        break;
    default:
        ret = -3;
        break;
    }
    if (ret == -1 || ret == -3) {
        return ret;
    }
    func_8007A61C();
    _card_load(chan);
    switch (func_8007A534()) {
    case 1:
        break;
    case 2:
        ret = -3;
        break;
    case 3:
        ret = -1;
        break;
    case 4:
        ret = -2;
        break;
    default:
        ret = -3;
        break;
    }
    return ret;
}

int func_8007AB84(int port, int slot) {
    char path[8];
    int ret;

    sprintf(path, D_80019F2C, port, slot);
    func_8007A6D8();
    format(path);
    ret = func_8007A664();
    switch (ret) {
    case 1:
        break;
    case 3:
        ret = -1;
        break;
    default:
        ret = -3;
        break;
    }
    return ret;
}

/* Check a card: 1 present, 2 newly inserted, -1 timeout (none), -3 error. */
int func_8007ABEC(int port, int slot) {
    _card_info(port * 16 + slot);
    switch (func_8007A534()) {
    case 1:
        return 1;
    case 2:
        return -3;
    case 3:
        return -1;
    case 4:
        return 2;
    }
    return -3;
}

/* Calls func_8007A31C, then fills the block at D_800B71A8 + 0xE30: the "SC" header bytes, a 0x15-byte string, 28 cleared bytes and four tables copied from data. */
void func_8007AC68(int a)
{
    int i;
    char *p;
    char *q;
    char *r;

    func_8007A31C(a);

    i = 0x1B;
    p = D_800B71A8;
    q = p + 0xE30;

    p[0xE30] = 0x53;
    p[0xE31] = 0x43;
    p[0xE32] = 0x13;
    p[0xE33] = 0x01;

    memcpy(p + 0xE34, D_80019F38, 0x15);

    r = p + 0xE4B;
    for (; i >= 0; i--, r--)
        r[0x44] = 0;

    memcpy(q + 0x60, D_800AE97C, 0x20);
    memcpy(q + 0x80, D_800AE99C, 0x80);
    memcpy(q + 0x100, D_800AEA1C, 0x80);
    memcpy(q + 0x180, D_800AEA9C, 0x80);
}

int func_8007AF88(void) { return D_800B8320 = func_8007B2FC(); }

int func_8007AFAC(void)
{
    struct B360 { int w[0x360 / 4]; };
    struct B21C { int w[0x21C / 4]; };
    char *p;
    int i;

    p = func_8006452C(0);
    D_800B8320 = func_8007B4E4(p);
    if (D_800B8320 != 0)
        goto done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */

    memcpy(D_800B71A8 + 0xE30, p, 0x200);
    *(struct B360 *)(D_800B71A8 + 0x1030) = *(struct B360 *)(p + 0x200);

    for (i = 0; i < 8; i++)
        *(struct B21C *)(D_800B71A8 + 0x1390 + i * 0x21C) =
            *(struct B21C *)(p + 0x560 + i * 0x21C);

    *(struct B360 *)(D_800B71A8 + 0x2470) = *(struct B360 *)(p + 0x1640);
    *(struct B21C *)(D_800B71A8 + 0x27D0) = *(struct B21C *)(p + 0x19A0);

done:
    return D_800B8320;
}

int func_8007B1EC(void) { return D_800B8320 = func_8007B5F4(D_800B71A8 + 0xE30); }

int func_8007B218(void) { return D_800B8320 = func_8007B434(); }

int func_8007B23C(void) {
    Unk8007B23C buf;
    int a;
    int b;
    int c;

    buf = *(Unk8007B23C *)D_80019F50;

    a = func_8007A720(0, 0);
    b = func_8007A7A0(a);
    c = func_8007A7F4(a, (char *)(&buf));

    if (b <= 0 && c == 0)
        D_800B8320 = 4;

    return D_800B8320;
}

int func_8007B2FC(void) {
    int i;
    int r;
    for (i = 0; i < 3; i++) {
        r = func_8007ABEC(0, 0);
        if (r != -3) break;
    }
    switch (r) {
    case -1: return 1;
    case 2: return 9;
    case -3: return 3;
    }
    return 0;
}

/* Check the card in port 0, slot 0, retrying while it reports an error, and
   turn the answer into a status: 1 none, 2 unformatted, 3 error, 9 new card,
   0 ready. */
int func_8007B390(void) {
    int i;
    int ret;

    i = 0;
    do {
        ret = func_8007AA54(0, 0);
        if (ret != -3) {
            break;
        }
        i++;
    } while (i < 3);
    switch (ret) {
    case -1:
        return 1;
    case -2:
        return 2;
    case -3:
        return 3;
    case 2:
        return 9;
    }
    return 0;
}

/* Check the card, and when it reports unformatted, retry the format up to three
   times; returns 0 when the format succeeded, 1 or 3 on the two failures. */
int func_8007B434(void) {
    int i;
    int ret;

    ret = func_8007B390();
    if (ret != 2) {
        return ret;
    }
    i = 0;
    do {
        ret = func_8007AB84(0, 0);
        if (ret != -3) {
            break;
        }
        i++;
    } while (i < 3);
    switch (ret) {
    case 1:
        return 0;
    case -1:
        return 1;
    case -3:
        return 3;
    }
}

int func_8007B4E4(char *save) {
    char name[21];
    int status;
    int i;

    *(SaveTitle *)name = *(SaveTitle *)D_80019F50;
    status = func_8007B390();
    if (status != 0 && status != 9) {
        return status;
    }
    if (func_8007A7F4(func_8007A720(0, 0), name) == 0) {
        return 7;
    }
    for (i = 0; i < 3; i++) {
        if (func_8007A880(0, 0, name, save, 1) >= 0) {
            return 0;
        }
    }
    return 8;
}

int func_8007B5F4(char *p) {
    char name[21];
    int id;
    int slot;
    int ret;
    int i;

    memcpy(name, D_80019F50, 21);

    ret = func_8007B390();
    if (ret != 0)
        return ret;

    id = func_8007A720(0, 0);
    slot = func_8007A7A0(id);
    ret = func_8007A7F4(id, name);

    if (slot <= 0) {
        i = 0;
        if (ret != 0)
            goto second; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        return 4;
    }

    i = 0;
    if (ret != 0)
        goto second;
    do {
        if (func_8007A94C(0, 0, name, p, 1, 1) >= 0)
            goto done;
        i++;
    } while (i < 3);
    return 6;

done:
    return 0;

second:
    do {
        if (func_8007A94C(0, 0, name, p, 1, 0) >= 0)
            goto done;
        i++;
    } while (i < 3);
    return 6;
}

void func_8007B75C(int i) { func_80080428(D_800AEB1C[i], 0x3C, 0xB4); }

/* LZSS decompression; returns the end of the output. The stream starts with
   the number of bits of each back-reference that are the distance — the rest
   are the length — and then runs of eight items, each run led by a flag byte
   read from bit 0 up, 1 for a literal byte and 0 for a two-byte big-endian
   back-reference. A set bit above the last item ends the run; a zero flag byte
   ends the stream. A distance or length of zero stands for the largest. */
u8 *func_8007B790(u8 *src, u8 *dst) {
    int shift;
    u8 flags;
    int mask;
    int maxlen;
    int bit;
    int word;
    int dist;
    int len;
    u8 *from;
    int i;
    int high;

    shift = *src++;
    flags = *src++;
    mask = (1 << shift) - 1;
    maxlen = 1 << (16 - shift);
    while (flags != 0) { bit = flags & 1; while ((flags >>= 1) != 0) { if (bit) {
                *dst++ = *src++;
            } else {
                high = *src++; word = *src++ | (high << 8);
                dist = word & mask;
                if (dist == 0) {
                    dist = mask + 1;
                }
                len = word >> shift;
                if (len == 0) {
                    len = maxlen;
                }
                from = dst - dist;
                for (i = 0; i < len; i++) {
                    *dst++ = *from++;
                }
            } bit = flags & 1; } flags = *src++; }
    return dst;
}

void func_8007B874(void) {
    int i;
    D_800B816C = (POLY_FT4 *)func_8006452C(0x50);
    for (i = 0; i < 2; i++) {
        POLY_FT4 *p = D_800B816C + i;
        *(unsigned *)p = 0x9000000;
        ((unsigned *)p)[1] = 0x2C505860;
        p->tpage = 5;
        p->clut = 0x7B90;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xFF;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0xF0;
        p->u3 = 0xFF;
        p->v3 = 0xF0;
        p->x0 = 0x20;
        p->y0 = 0;
        p->x1 = 0x11F;
        p->y1 = 0;
        p->x2 = 0x20;
        p->y2 = 0x1E0;
        p->x3 = 0x11F;
        p->y3 = 0x1E0;
    }
}

void func_8007B930(void) {
    D_800B8248 = func_8006452C(0x5A000);
    D_800B8438 = 0;
}

/* Read file D_800B74C8 + 0xB3 into the D_800B8248 buffer, wait for the read
   callback, load the image at the offset in word 1 and point D_800BBFE0 at the
   remaining entries (their count, word 0 less one, in D_800B8318). */
void func_8007B95C(int arg) {
    int *p;
    int i;

    func_80069068((int)D_800B8248, 0, 0x100000, 0);
    *(volatile int *)&D_800B8648 = 0; /* volatile: the callback below sets this flag */
    D_800B7CFC = D_800B74C8 + 0xB3;
    func_80069228(&D_800B7CFC, 1, (int)func_8007DFF0);
    /* The flag is set by the callback; read it on every pass. */
    while (*(volatile int *)&D_800B8648 == 0) {
    }
    func_80064F0C((int *)(D_800B8248 + ((int *)D_800B8248)[1]));
    p = (int *)D_800B8248;
    D_800B8318 = p[0] - 1;
    for (i = 0; i < D_800B8318; i++) {
        D_800BBFE0[i] = (int *)(D_800B8248 + p[i + 2]);
    }
    D_800B74CC = 0;
    func_8007BA34(0);
}

void func_8007BA34(int idx) {
    int h;
    int i;
    int *q;

    h = 0x80;
    D_800BD200[0] = -0xE10;
    D_800BD1F8[0] = 0;
    D_800BD1F8[1] = 0;
    D_800BD208[0] = 0;
    D_800BD20C[0] = 0;
    D_800BD210[0] = 0;
    D_800B8350[0] = h;
    D_800B8350[1] = 0x600;
    D_800B8350[2] = 0;

    D_800B7D40 = (int)D_800BBFE0[idx] + D_800BBFE0[idx][1];
    D_800B84E8 = h;
    D_800B7FCC = (int)D_800BBFE0[idx] + D_800BBFE0[idx][2];

    for (i = 2, q = D_800BBFE0[idx] + 3; i < D_800BBFE0[idx][0]; i++, q++)
        func_80064F0C((int *)(*q + (int)D_800BBFE0[idx]));
}

void func_8007BB48(void) { if (D_800B854C == 1) { D_800B854C = 0; func_8007B930(); } if (D_800B8750 == 0) func_8007BBA0(); else func_8007BF0C(); }

void func_8007BBA0(void)
{
    int t;

    D_800B8084 = 0x11;
    if (func_8006903C() != -1)
        func_80068DD4(2, 0, 0);
    while (func_8006903C() != -1)
        VSync(0);
    if (D_800B8304 == 0) {
        if (D_800B8438 != 0) goto L54; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        if (D_800B7D78 & 0x6000000) {
            func_80062984(1, 0x54, 0x54);
            D_800B8438 = 1;
        }
    }
    if (D_800B8438 != 0) {
L54:
        D_800B81E4 = 0;
        D_800B7D78 = 0;
    }
    if (D_800B7D78 & 0x8000000) {
        func_80062984(2, 0x54, 0x54);
        D_800B8304 = 2;
    }
    if (D_800B8304 == 3) {
        D_800B7C6C = 0;
        func_8006E70C();
        D_800B7F28 = D_800B7F28 + 0xFFFA6000;
    }
    if (D_800B81E4 & 0x1000000) {
        D_800B74C8 = D_800B74C8 + 0xC;
        if (D_800B74C8 >= 0x2F)
            D_800B74C8 = D_800B74C8 - 0x30;
        if (D_800B74C8 < 0)
            D_800B74C8 = D_800B74C8 + 0xC;
    } else if (D_800B81E4 & 0x800000) {
        D_800B74C8 = D_800B74C8 - 0xC;
        if (D_800B74C8 < 0)
            D_800B74C8 = D_800B74C8 + 0x30;
        if (D_800B74C8 >= 0x2F)
            D_800B74C8 = D_800B74C8 - 0xC;
    }
    if (D_800B81E4 & 0x400000) {
        int v;
        t = D_800B74C8;
        if (t == 0x2E)
            v = 0x24;
        else if (t % 12 == 0xB)
            v = t - 0xB;
        else
            v = t + 1;
        D_800B74C8 = v;
    } else if (D_800B81E4 & 0x200000) {
        int v;
        t = D_800B74C8;
        if (t == 0x24)
            v = 0x2E;
        else if (t != 12 * (t / 12))
            v = t - 1;
        else
            v = t + 0xB;
        D_800B74C8 = v;
    }
    if (D_800B81E4 & 0x1E00000)
        func_80062984(0, 0x54, 0x54);
    if (D_800B8438 == 3) {
        t = D_800B74C8;
        D_800B8438 = 0;
        D_800B8750 = 1;
        func_8007B95C(t);
    }
    if (D_800B8438 > 0)
        D_800B8438 = D_800B8438 + 1;
    {
        int i;
        for (i = 0; i < 0x2F; i++) {
            if (i == D_800B74C8)
                D_800B83AC = 0;
            else
                D_800B83AC = 7;
            func_80080428(((int *)D_800B8388)[D_800AEB48[i]],
                          (i / 12) * 0x42 + 0x20,
                          (i % 12) * 0x20 + 0x30);
        }
    }
}

void func_8007BF0C(void) {
    char buf[8];

    D_800B8084 = -1;

    if (D_800B7D78 & 0x8000000) {
        func_80062984(2, 0x54, 0x54);
        D_800B8750 = 0;
    }

    if (D_800B7FB0 & 0x1000000) {
        D_800B8350[1] = D_800B8350[1] - 0x20;
    } else if (D_800B7FB0 & 0x800000) {
        D_800B8350[1] = D_800B8350[1] + 0x20;
    }
    D_800B8350[1] = D_800B8350[1] & 0xFFF;

    if (D_800B7FB0 & 0x400000) {
        D_800B84E8 = D_800B84E8 - 0x20;
    } else if (D_800B7FB0 & 0x200000) {
        D_800B84E8 = D_800B84E8 + 0x20;
    }
    D_800B84E8 = D_800B84E8 & 0xFFF;
    D_800B8350[0] = D_800B84E8;

    D_800B8350[2] = 0;

    if (D_800B7D78 & 0x6000000) {
        func_80062984(1, 0x54, 0x54);
        D_800B74CC = D_800B74CC + 1;
        if (D_800B74CC >= D_800B8318)
            D_800B74CC = 0;
        func_8007BA34(D_800B74CC);
    }

    if (D_800B7FB0 & 0x10000000) {
        D_800BD200[0] = D_800BD200[0] - 0x40;
    } else if (D_800B7FB0 & 0x20000000) {
        D_800BD200[0] = D_800BD200[0] + 0x40;
    }
    if (D_800BD200[0] >= -0x4AF)
        D_800BD200[0] = -0x4B0;
    if (D_800BD200[0] < -0xE10)
        D_800BD200[0] = -0xE10;

    D_800B83A8 = 1;
    D_800B83AC = 0;
    func_80080428(D_800B7D40 + 8, 0x20, 0x50);
    func_80080428(D_800B7D40 + 0x10, 0x20, 0x70);
    func_80080428(D_800B7D40 + 0x18, 0x20, 0x90);

    func_80082FF4(D_800B74CC + 1, buf, 3);
    func_80080428((int)buf, 0x108, 0x1A0);
    func_80080428((int)D_800B74D0, 0x118, 0x1A0);
    func_80082FF4(D_800B8318, buf, 3);
    func_80080428((int)buf, 0x120, 0x1A0);

    func_8007C188();
}

/* Links this frame's D_800B816C quad at ordering-table entry 0x7FF, sets the
   projection (func_800A3DD4(0x180), offset 160,240), resets the D_800BD1D8
   matrix, applies the D_800B8350 rotation with a zero vector and draws the
   D_800B7FCC model. */
void func_8007C188(void) {
    int v[3];
    POLY_FT4 *p;
    char *ot;
    u32 a;
    int t;

    /* FAKE(var): one variable holds the frame index * 4, then the ordering
       table slot's base, then the table pointer; all three share a register */
    ot = (char *)(D_800B7E14 << 2);
    /* FAKE(var): t holds the quad's byte offset and then D_800B8008, which
       keeps that load below the quad's address */
    t = (int)ot + D_800B7E14;
    t <<= 3;
    p = (POLY_FT4 *)((char *)D_800B816C + t);
    t = D_800B8008;
    ot += t;
    setaddr(p, getaddr(*(u32 **)(ot + 0x178) + 0x7FF));
    ot = *(char **)(ot + 0x178);
    a = (u32)p & 0xFFFFFF;
    do { } while (0); /* FAKE(block): the tag word is read after the pointer and the masked address; purpose unknown */
    *(u32 *)(ot + 0x1FFC) = (*(u32 *)(ot + 0x1FFC) & 0xFF000000) | a;
    do { /* FAKE(block): keeps the store and the call's argument below the link; purpose unknown */
        v[1] = 0;
    } while (0);
    func_800A3DD4(0x180);
    SetGeomOffset(0xA0, 0xF0);
    func_80093F08((S32 *)&D_800BD1D8, (int)((char *)&D_800BD1D8 + 0x20));
    v[2] = 0;
    v[0] = 0;
    func_800940B8((int *)&D_800BD1D8, v, D_800B8350);
    func_800918C8(D_800B7FCC);
}

void func_8007C260(void)
{
    /* ALIAS: unsized here: this function indexes the pair of pointers. */
    extern char *D_800B7BA8[];
    int buf[28];
    int i, j, k, m, a;
    short *p;
    int *q;
    Chunk16 *s, *d, *e;

    q = buf;
    d = (Chunk16 *)q;
    s = (Chunk16 *)D_8001A178;
    e = s + 7;
    do {
        *d = *s;
        s++;
        d++;
    } while (s != e);

    D_800B7B90 = 0;
    D_800B7B94 = 1;
    D_800B7B98 = 0;
    D_800B7BBC = 0;
    D_800B7B9C = D_800B7F28;

    for (i = 0; i < 2; i++) {
        D_800B7BA8[i] = func_8006452C(8);
        for (j = 0; j < 2; j++)
            *(int *)(D_800B7BA8[i] + j * 4) = 0;
    }

    for (i = 0; i < 2; i++) {
        D_800B7BB0[i] = func_8006452C(0x2800);
        for (j = 0; j < 0x280; j++) {
            int *r = (int *)(D_800B7BB0[i] + j * 16);
            r[0] = 0x03000000;
            r[1] = 0x40000000;
        }
    }

    func_8007B930();

    if (!(*(unsigned char *)((char *)D_800B8670 + 0x201) & 8)) {
        k = 0;
        q = D_800AEB48;
        D_800B74C8 = 0;
        a = *(int *)((char *)D_800B71A8 + 0x34);
        do {
            if (a == *q)
                D_800B74C8 = k;
            k++;
            q++;
        } while (k < 0x2F);
        D_800B74CC = 0;
    }

    func_8007B95C(D_800B74C8);

    D_800BD1F8[0] = 0;
    D_800BD1FC[0] = 0;
    D_800BD200[0] = -0xE10;
    D_800BD208[0] = 0;
    D_800BD20C[0] = 0;
    D_800BD210[0] = 0;

    func_80068F54(buf, 0x1C);
    func_80068DD4(0, 0xB40, 0x100);

    D_800B7BA0 = (int)func_8006452C(0);
    m = 0;
    p = (short *)D_800B7BA0;
    for (; m < 0x200; m++) {
        p[0x200] = 0;
        p[0] = 0;
        p++;
    }
}

void func_8007C48C(void)
{
    int s0 = 0;
    int s1 = 1;
    int t;
    int bits;

    if (D_800B854C == s1) {
        D_800B854C = 0;
        func_8007C260();
    }

    if (D_800B8304 != 0) {
        D_800B7D78 = 0;
    }

    D_800B7BA4 = SpuReadDecodedData((u8 *)D_800B7BA0, 5);

    t = func_8006903C();
    if (t == -1) {
        D_800B7B98 = 0;
    } else {
        D_800B7B90 = t;
        D_800B7B98 = s1;
    }

    bits = D_800B7D78;
    if (bits & 0x200000) {
        if (D_800B7B94 == 4)
            D_800B7B94 = 1;
    } else if (bits & 0x1000000) {
        if (D_800B7B94 == 3)
            D_800B7B94 = 1;
        else if (D_800B7B94 == 1)
            D_800B7B94 = 2;
    } else if (bits & 0x800000) {
        if (D_800B7B94 == 2)
            D_800B7B94 = 1;
        else if (D_800B7B94 == 1)
            D_800B7B94 = 3;
    } else if (bits & 0x400000) {
        D_800B7B94 = 4;
    }

    bits = D_800B7D78;
    if (bits & 0x2000000) {
        D_800B7B94 = 1;
        s0 = 1;
    } else if (bits & 0x40000000) {
        D_800B7BBC = D_800B7BBC + 1;
        if (D_800B7BBC >= 3)
            D_800B7BBC = 0;
    }

    bits = D_800B7D78;
    if (bits & 0x10000000) {
        s0 = 1;
        D_800B7B94 = 3;
    }
    if (bits & 0x20000000) {
        s0 = 1;
        D_800B7B94 = 2;
    }
    if (bits & 0x4000000) {
        s0 = 1;
    }
    if (bits & 0x8000000) {
        s0 = 1;
        D_800B7B94 = 4;
    }

    if (s0) {
        s0 = 0;

        if (D_800B7B94 == 2) {
            D_800B7B90 = D_800B7B90 + 1;
            s0 = 1;
        }
        if (D_800B7B94 == 3) {
            D_800B7B90 = D_800B7B90 - 1;
            s0 = 1;
        }

        if (D_800B7B90 < 0)
            D_800B7B90 = 0x1B;
        if (D_800B7B90 == 0x1C)
            D_800B7B90 = 0;

        if (D_800B7B98 == 1) {
            if (D_800B7B94 == 1)
                func_80068DD4(2, 0, 0);
        } else {
            if (D_800B7B94 == 1)
                s0 = 1;
        }

        if (s0)
            func_80068DD4(1, 3, D_800B7B90);

        if (D_800B7B94 == 4) {
            D_800B8304 = 2;
            func_80062984(2, 0x54, 0x54);
            func_80068DD4(2, 0, 0);
        }
    }

    func_8007C7A4();

    if (D_800B8304 == 3) {
        s0 = -1;
        D_800B7C6C = 0;
        D_800B7F28 = D_800B7B9C;

        do {
            if (func_8006903C() == s0)
                break;
            VSync(0);
        } while (1);

        func_8006E70C();
    }
}

/* Draws the two-channel level display: labels and the track number, peak
   tiles per channel from the buffers' extremes, both waveforms as line strips,
   and (D_800B7BBC > 0) a line pair per sample rotated by func_80060B38; with
   D_800B7BBC == 0 it also advances D_800B8350[1] and the D_800B74CC selection,
   then calls func_8007C188. */
int func_8007C7A4(void)
{
    /* ALIAS: sized here: this function reaches the two pointers directly; the
       second one under its own name */
    extern char *D_800B7BA8[2];
    extern char *D_800B7BAC[1];
    char buf[8];
    short *s5, *s6, *r;
    u32 *ot;
    int i, j, k;
    short mxa, mxb, mna, mnb;
    short sa_, sb_;
    int c0, c1, cnt, x;
    int *w;
    int v;
    TILE *t;
    LINE_F2 *l;
    int off;

    D_800B83AC = 0;
    D_800B83A8 = 0;
    D_800B7BB8 = 0;
    off = (D_800B7BA4 == 0) << 9;
    {
        /* FAKE(var): the second buffer's offset as its own sum; written inline the
           add order differs */
        int o2 = off + 0x400;
        s6 = (short *)(D_800B7BA0 + o2);
    }
    s5 = (short *)(D_800B7BA0 + off);
    ot = ((Disp8008 *)D_800B8008)->ot[D_800B7E14];
    if (D_800B8554 == 1)
        s6 = s5;
    if (D_800B7BBC < 2) D_800B8084 = 0x13; else D_800B8084 = -1;
    if (D_800B7BBC < 2 || D_800B7B98 == 0) {
        func_80080428((int)D_800AEC04[D_800B7B90], 0x1F, 0x3C);
        if (D_800B7B94 == 1) D_800B83AC = 0; else D_800B83AC = 7;
        if (D_800B7B98 == 1)
            func_80080428((int)D_800B74F4, 0x21, 0x1A4);
        else
            func_80080428((int)D_800B74FC, 0x22, 0x1A4);
        if (D_800B7B94 == 3) D_800B83AC = 0; else D_800B83AC = 7;
        func_80080428((int)D_800B7504, 0x10, 0x1A4);
        if (D_800B7B94 == 2) D_800B83AC = 0; else D_800B83AC = 7;
        func_80080428((int)D_800B7508, 0x40, 0x1A4);
        if (D_800B7B94 == 4) D_800B83AC = 0; else D_800B83AC = 7;
        func_80080428((int)D_800B750C, 0x23, 0x1B8);
        D_800B83AC = 0;
        func_80082FF4(D_800B7B90 + 1, buf, 4);
        func_80080428((int)buf, 0x24, 0x190);
        if (D_800B7B98 == 1)
            func_80080428((int)D_800B7514, 0x98, 0x50);

        mxb = -0x8000;
        mxa = -0x8000;
        mnb = 0x7FFF;
        mna = 0x7FFF;
        for (i = 0; i < 256; i++) {
            sa_ = s5[i];
            if (mxa < sa_) mxa = sa_;
            sb_ = s6[i];
            if (mxb < sb_) mxb = sb_;
            if (sa_ < mna) mna = sa_;
            if (sb_ < mnb) mnb = sb_;
        }
        if (-mna > mxa) mxa = -mna;
        if (-mnb > mxb) mxb = -mnb;
        *(int *)D_800B7BA8[0] = *(int *)(D_800B7BA8[0] + 4);
        *(int *)D_800B7BAC[0] = *(int *)(D_800B7BAC[0] + 4);
        *(int *)(D_800B7BA8[0] + 4) = mxa >> 8;
        *(int *)(D_800B7BAC[0] + 4) = mxb >> 8;
        *(int *)(D_800B7BA8[0] + 4) = (*(int *)(D_800B7BA8[0] + 4) >> 3) + 1;
        *(int *)(D_800B7BAC[0] + 4) = (*(int *)(D_800B7BAC[0] + 4) >> 3) + 1;

        w = (int *)D_800B7BA8[0];
        k = w[1];
        v = w[0];
        if (k < v) {
            if (D_800B7FA8 & 1) {
                w[1] = v - 1;
                c0 = v - 1;
            } else {
                w[1] = v;
                c0 = v;
            }
        } else
            c0 = k;
        w = (int *)D_800B7BAC[0];
        k = w[1];
        v = w[0];
        if (k < v) {
            if (D_800B7FA8 & 1) {
                w[1] = v - 1;
                c1 = v - 1;
            } else {
                w[1] = v;
                c1 = v;
            }
        } else
            c1 = k;

        t = D_800B8680[D_800B7E14] + D_800B83EC;
        for (j = 0; j < 2; j++) {
            if (j == 0) {
                cnt = c0;
                x = 0x122;
            } else {
                cnt = c1;
                x = 0x12A;
            }
            for (i = 0; i < cnt; i++) {
                t->tag.code &= 0xFD;
                t->x0 = x;
                t->y0 = 0x190 - i * 8;
                t->w = 6;
                t->h = 4;
                if (i >= 9)
                    t->tag.r0 = 0xC0;
                else
                    t->tag.r0 = 0;
                t->tag.g0 = 0x80;
                t->tag.b0 = 0;
                addPrim(ot, t);
                D_800B83EC++;
                t++;
            }
        }

        l = (LINE_F2 *)D_800B7BB0[D_800B7E14] + D_800B7BB8;
        for (j = 0; j < 2; j++) {
            r = (j == 0) ? s5 : s6;
            c0 = r[0] / 512 + 0x190;
            for (i = 0; i < 252; i += 4) {
                c1 = r[i + 4] / 512 + 0x190;
                l->x0 = i / 2 + 0xA0;
                l->y0 = c0;
                l->x1 = i / 2 + 0xA2;
                l->y1 = c1;
                l->tag.r0 = 0;
                l->tag.g0 = 0xC0;
                l->tag.b0 = 0;
                addPrim(ot, l);
                D_800B7BB8++;
                l++;
                c0 = c1;
            }
        }
    }

    if (D_800B7BBC > 0) {
        l = (LINE_F2 *)D_800B7BB0[D_800B7E14] + D_800B7BB8;
        for (i = 0; i < 256; i++) {
            int a, b;
            int sa, sb;
            a = s5[i];
            b = s6[i];
            sa = func_80060B38(i << 4);
            sb = func_80060B38(0x400 - (i << 4));
            ot = ((Disp8008 *)D_800B8008)->ot[D_800B7E14];
            for (j = 0; j < 2; j++) {
                if (j == 1)
                    a = b;
                c0 = (a * sa) / 56 >> 16;
                l->tag.g0 = (a & 0x3E0) >> 2;
                l->tag.r0 = 0;
                c1 = (a * sb) / 56 >> 16;
                v = c0 + 0xA0;
                l->x0 = v;
                l->x1 = v;
                l->y0 = c1 + 0xF0;
                l->y1 = c1 + 0xF1;
                l->tag.b0 = (a & 0x7C00) >> 7;
                D_800B7BB8++;
                addPrim(ot, l);
                l++;
            }
        }
    }

    if (D_800B7BBC == 0) {
        if (D_800B7B98 == 1) {
            D_800B8350[1] = (D_800B8350[1] + 8) & 0xFFF;
            if (D_800B8350[1] == 0x600) {
                D_800B74CC++;
                if (D_800B74CC >= D_800B8318)
                    D_800B74CC = 0;
                func_8007BA34(D_800B74CC);
            }
        }
        D_800B8350[0] = 0x200;
        D_800B8350[2] = 0;
        func_8007C188();
    }
}

/* Runs the main loop until D_800B84BC is 1, then restores the display state. */
int func_8007D010(void) {
    R4 r;
    int one;
    func_8007DCF0();
    func_8005F508();
    one = 1;
    VSync(0);
top:
    if (D_800B84BC != one) {
        func_8005F508();
        func_8006E5C0();
        func_80062808();
        func_80067DA0();
        func_8007D0E4();
        goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    }
    VSync(0);
    SetDispMask(0);
    r.y = 0;
    r.x = 0;
    r.w = D_800B80D4;
    r.h = 0x1E0;
    ClearImage((RECT *)(&r), 0, 0, 0);
    DrawSync(0);
    VSync(2);
    func_80062E20();
    func_80062F54();
    return D_800B7F8C;
}

/* End of frame: flips the buffer index D_800B7E14, submits the primitive lists of the eight 0x6A8-byte slots, clears the per-frame counters and selects the next buffer's tables. */
void func_8007D0E4(void) {
    u8 *s1;
    int s0;
    int s2;
    int s3;
    int s4;
    int s5;
    int v0;
    int v1;
    int i;
    int j;
    u32 *p;
    u32 t;

    func_80063CA0();
    func_80064008();
    D_800B84D4 = 0;
    func_8007D594();
    D_800B84E0 = D_800B84E0 + 1;
    func_8007D59C();

    s1 = (u8 *)(func_80064000());
    func_80064570((Unk80064570 *)D_800B8224);
    func_80064570((Unk80064570 *)(D_800B8224 + 0x41C));

    if (*(int *)(D_800B7EC0 + 0x1AA4) & 2) {
        func_800672A4();
    }

    DrawSync(0);

    if (s1) {
        func_80065CFC(s1);
    }

    D_800B8770 = D_800B8770 + 1;
    D_800B8774 = GetRCnt(0xF2000001);
    D_800B7C8C = D_800B8420;
    VSync(D_800B7D38);
    D_800B8420 = 0;
    ResetRCnt(0xF2000001);
    ResetGraph(1);

    if (D_800B7E7C == 1) {
        s0 = (int)D_800BC6F0;
        SetDefDispEnv((DISPENV *)s0, D_800B833C >> 8, D_800B8348 >> 8, 0x140, 0xF0);
        PutDispEnv((DISPENV *)s0);
    } else {
        PutDispEnv((DISPENV *)D_800B7FF8);
    }

    if (*(int *)(D_800B7EC0 + 0x6AC) & 2) {
        func_800659DC(D_800B7EC0 + 0x6A8);
    }
    if (*(int *)(D_800B7EC0 + 0x13FC) & 2) {
        func_800659DC(D_800B7EC0 + 0x13F8);
    }
    if (*(int *)(D_800B7EC0 + 0xD54) & 2) {
        func_800659DC(D_800B7EC0 + 0xD50);
    }

    for (s0 = D_800B852C - 1; s0 >= 0; s0--) {
        if (*(int *)((u8 *)D_800B7ECC[s0] + 4) & 2) {
            func_800659DC((void *)D_800B7ECC[s0]);
        }
    }

    if (*(int *)(D_800B7EC0 + 4) & 2) {
        func_800659DC(D_800B7EC0);
    }

    s4 = 0;
    s5 = 1;
    v0 = *(volatile int *)&D_800B7E14 ^ 1; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
    v1 = *(volatile int *)&D_800B82D4;
    s3 = 0;
    D_800B82D4 = 0;
    D_800B7E14 = v0;
    D_800B8360 = v1;

    do {
        s1 = D_800B7EC0 + s3;

        if (*(int *)(s1 + 4) & 0x102) {
            ClearOTagR((void *)*(u32 *)(s1 + D_800B7E14 * 4 + 0x178),
                          *(int *)(s1 + 0xC));

            if (*(int *)(s1 + 4) & 4) {
                s2 = 0;
                s0 = 0;
                do {
                    p = (u32 *)(s0 + *(int *)(s1 + D_800B7E14 * 4 + 0x180));
                    if (*p == s5) {
                        ClearOTagR((void *)(p + 4), 2);
                        *(int *)(s0 + *(int *)(s1 + D_800B7E14 * 4 + 0x180)) = 0;
                    }
                    s2++;
                    s0 += 0x1C;
                } while (s2 <= 0);
            }

            if (*(int *)(s1 + 4) & 8) {
                ClearOTagR((void *)(s1 + (D_800B7E14 * 4 + 0x568)), 1);
            }

            v1 = *(int *)(s1 + 0x3C);
            *(int *)v1 = *(int *)(v1 + 8);
            v1 = *(int *)(s1 + 0x3C);
            *(int *)(v1 + 4) = *(int *)(v1 + 0xC);

            v1 = *(int *)(s1 + 4);
            if (v1 & 0x100) {
                *(int *)(s1 + 4) = v1 & ~0x100;
            }
        }

        v1 = *(int *)(s1 + 4);
        if (v1 & 0x200) {
            i = D_800B852C;
            *(int *)(s1 + 4) = (v1 & ~0x200) | 3;
            if (i > 0) {
                p = (u32 *)((i << 2) + (int)D_800B7ECC);
                do {
                    t = p[-1];
                    i--;
                    *p = t;
                    *(int *)(t + 8) += 1;
                    p--;
                } while (i > 0);
            }
            D_800B7ECC[0] = (u32)s1;
            v1 = D_800B7ECC[0];
            D_800B852C = D_800B852C + 1;
            *(int *)(v1 + 8) = 0;
        }

        s4++;
        s3 += 0x6A8;
    } while (s4 < 8);

    D_800B85A8 = 0;
    D_800B7D3C = 0;
    D_800B874C = 0;
    D_800B8624 = 0;
    D_800B7C70 = 0;
    D_800B8694 = 0;
    D_800B8674 = 0;
    D_800B85B0 = 0;

    j = D_800B7E14;

    D_800B7FF8 = (int)(D_800BC250 + j * 24);
    *(char **)D_800B869C = D_800B7CB0[j];
    D_800B86B0 = D_800B7CC0[j];
    D_800B86AC = D_800B7CB8[j];
    D_800B86B8 = D_800B7CD0[j];

    ((void (*)(void *, void *))DrawSyncCallback)((void *)func_800644F4,
                                              (void *)D_800BC250);
}

void func_8007D594(void) {
}

/* Scratchpad word i (0x1F800000 + i * 4). */
#define SPW(i) (*(int *)(0x1F800000 + (i) * 4))

/* Copies scratchpad words 0-6 and 8-18 to the buffer D_800B8228 points to. */
#define SP_SAVE() \
    { \
        ScratchSave *save = (ScratchSave *)D_800B8228; \
        save->w[0] = SPW(0); \
        save->w[1] = SPW(1); \
        save->w[2] = SPW(2); \
        save->w[3] = SPW(3); \
        save->w[4] = SPW(4); \
        save->w[5] = SPW(5); \
        save->w[6] = SPW(6); \
        save->w[8] = SPW(8); \
        save->w[9] = SPW(9); \
        save->w[10] = SPW(10); \
        save->w[11] = SPW(11); \
        save->w[12] = SPW(12); \
        save->w[13] = SPW(13); \
        save->w[14] = SPW(14); \
        save->w[15] = SPW(15); \
        save->w[16] = SPW(16); \
        save->w[17] = SPW(17); \
        save->w[18] = SPW(18); \
    }

/* Swaps the scratchpad words through the buffers of slots 1, 3 and 2 (each
   slot's pointer at +0x3C), running func_8007FAC4 with slot 3's and
   func_800666A4 with slot 2's; before each load the current words go to
   D_800B8228, and each load sets D_800B8008 to the slot. */
void func_8007D59C(void) {
    SP_SAVE();
    {
        int *src = *(int **)(D_800B7EC0 + 0x6A8 + 0x3C);

        SPW(0) = src[0];
        SPW(1) = src[1];
        SPW(2) = src[2];
        SPW(3) = src[3];
        SPW(4) = src[4];
        SPW(5) = src[5];
        SPW(6) = src[6];
        SPW(7) = src[7];
        SPW(8) = src[8];
        SPW(9) = src[9];
        SPW(10) = src[10];
        SPW(11) = src[11];
        SPW(12) = src[12];
        D_800B8008 = (int)(D_800B7EC0 + 0x6A8);
        D_800B8228 = (int)src;
        SPW(13) = src[13];
        SPW(14) = src[14];
        SPW(15) = src[15];
        SPW(16) = src[16];
        SPW(17) = src[17];
        SPW(18) = src[18];
    }
    SP_SAVE();
    {
        int *src = *(int **)(D_800B7EC0 + 0x13F8 + 0x3C);

        SPW(0) = src[0];
        D_800B8008 = (int)(D_800B7EC0 + 0x13F8);
        D_800B8228 = (int)src;
        SPW(1) = src[1];
        SPW(2) = src[2];
        SPW(3) = src[3];
        SPW(4) = src[4];
        SPW(5) = src[5];
        SPW(6) = src[6];
        SPW(7) = src[7];
        SPW(8) = src[8];
        SPW(9) = src[9];
        SPW(10) = src[10];
        SPW(11) = src[11];
        SPW(12) = src[12];
        SPW(13) = src[13];
        SPW(14) = src[14];
        SPW(15) = src[15];
        SPW(16) = src[16];
        SPW(17) = src[17];
        SPW(18) = src[18];
    }
    func_8007FAC4();
    SP_SAVE();
    {
        int *src = *(int **)(D_800B7EC0 + 0xD50 + 0x3C);

        SPW(0) = src[0];
        SPW(1) = src[1];
        SPW(2) = src[2];
        SPW(3) = src[3];
        SPW(4) = src[4];
        SPW(5) = src[5];
        SPW(6) = src[6];
        SPW(7) = src[7];
        SPW(8) = src[8];
        SPW(9) = src[9];
        SPW(10) = src[10];
        SPW(11) = src[11];
        SPW(12) = src[12];
        D_800B8008 = (int)(D_800B7EC0 + 0xD50);
        D_800B8228 = (int)src;
        SPW(13) = src[13];
        SPW(14) = src[14];
        SPW(15) = src[15];
        SPW(16) = src[16];
        SPW(17) = src[17];
        SPW(18) = src[18];
    }
    func_800666A4();
}

void func_8007DCF0(void)
{
    int off;

    func_8007E290();
    func_8007E398();
    D_800B83D0 = (u8 *)func_8006452C(0x9000);

    if (D_800B83B0 != 4)
        goto L_df84; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */

    if (*(int *)(D_800B71A8 + 0x5C) != 0)
        goto L_nonzero;

    if (*(int *)(D_800B71A8 + 0x28) == 0x13 && (*(int *)(D_800B71A8 + 0x58) & 2)) {
        func_8009B408();
        *(int *)(D_800B71A8 + 0x8A4) = 1;
        func_80063A70();
        goto L_common;
    }

    if (*(int *)(D_800B71A8 + 0x4C) & 0x400) {
        D_800B84BC = 1;
        D_800B7F8C = 2;
        return;
    }
    if (*(int *)(D_800B71A8 + 0x54) < 0)
        goto L_e000;
    goto L_df84;

L_nonzero:
    if (*(int *)(D_800B71A8 + 0x28) == 0x12 && !(*(int *)(D_800B71A8 + 0x58) & 1)) {
        func_80099B2C();
        *(int *)(D_800B71A8 + 0x8A4) = 2;
        func_80063A70();
        goto L_common;
    }

    if (*(int *)(D_800B71A8 + 0x28) != 0x14)
        goto L_e000;

    func_80099B2C();
    *(int *)(D_800B71A8 + 0x8A4) = 3;
    func_80063A70();
    goto L_common;

L_e000:
    func_8007E000();
    goto L_common;

L_df84:
    func_8007DF84();

L_common:
    off = D_800B7E14 * 0x5C + 0x40;
    PutDrawEnv(D_800B8008 + off);
    PutDispEnv((DISPENV *)D_800B7FF8);
    SetDispMask(1);
}

/* Builds the five-word argument block for func_80068F54 from a table and the two selector bytes, then calls it and func_80068DD4. */
typedef struct { int x[33]; } T8007DEAC;
void func_8007DEAC(void)
{
    T8007DEAC t;
    int a[5];

    t = *(T8007DEAC *)D_8001A1E8;
    a[0] = 0x15;
    if (D_800B83E8 > 0x1C)
        a[1] = 0x21;
    else
        a[1] = 0x20;
    a[2] = 0x11;
    a[3] = t.x[D_800B83E8];
    a[4] = t.x[D_800B83E9[0]];
    func_80068F54(a, 5);
    func_80068DD4(0, 0xB40, 0x100);
}

void func_8007DF84(void) {
    func_8007E468();
    func_8006C8C8();
    func_800637BC();
    func_8007E6AC();
    func_80065034(D_800B80D4, D_800B8058, 8, 0);
    func_8007E6B4();
    func_80065834();
    func_8007EE9C();
    func_8007DEAC();
}

void func_8007DFF0(void) { D_800B8648 = 1; }

/* Initialises the display and buffers, then registers the callback and sets up the packet buffers. */
void func_8007E000(void) {
    int o1, o2;
    func_8007FA24();
    func_800637BC();
    func_8007E6AC();
    func_80065034(D_800B80D4, D_800B8058, 8, 0);
    func_8007E6B4();
    func_80065834();
    D_800B8648 = 0;
    D_800B81B8 = D_800B7F28;
    func_80069068(D_800B7F28 + (int)D_800BF6A0, 0, 0x100000, 0);
    if (((Work71A8 *)D_800B71A8)->w[0x5C / 4] == 0) {
        func_8007EDAC(&o1, &o2, 0);
    } else {
        func_8007EDAC(&o1, &o2, 1);
    }
    D_800B84A0 = o2;
    D_800B84A4[0] = o1;
    func_80069228(&D_800B84A0, 2, (int)func_8007DFF0);
    func_8006452C(0x100000);
    func_8007E5BC();
    func_8007EF68();
}

void func_8007E0FC(void) { D_800B7F28 = D_800B81B8; func_8007E200(); func_8007E2D0(); func_8007E468(); func_8007EF1C(); func_8007DEAC(); }

/* func_8007E200 for the two buffers func_8007EDAC returns: resolves the
   offset tables of both into D_800BC0F0[0..8] and moves D_800B7F28 by the
   part of the first buffer before D_800BC10C[0]. */
void func_8007E144(void)
{
    int o1, o2;
    int i;
    int b;

    func_8007EDAC(&o1, &o2, 0);
    {
        int a[2];

        a[0] = o2;
        a[1] = o1;
        b = a[0];
        for (i = 0; i < 2; i++) {
            D_800BC0F0[i] = (char *)(b + ((int *)b)[2 + i]);
        }
        for (i = 2, b = a[1]; i < 9; i++) {
            D_800BC0F0[i] = (char *)(b + ((int *)b)[i]);
        }
        D_800B7F28 += (int)D_800BC10C[0] - a[0];
    }
}

void func_8007E200(void) {
    int i;
    int b = D_800B84A0;
    for (i = 0; i < 2; i++) {
        D_800BC0F0[i] = (char *)(b + ((int *)b)[2 + i]);
    }
    b = D_800B84A4[0];
    for (i = 2; i < 9; i++) {
        D_800BC0F0[i] = (char *)(b + ((int *)b)[i]);
    }
    D_800B7F28 += (int)D_800BC10C[0] - D_800B84A0;
}

void func_8007E290(void) { D_800B7E60 = 1; D_800B80D4 = 0x140; D_800B82F4 = 0; D_800B82F0 = 0; D_800B82E4 = 0; D_800B82DC = 0; D_800B82D0 = 0; D_800B82C4 = 0; D_800B8058 = 0x1E0; D_800B7F28 = D_800B8188; }

void func_8007E2D0(void) {
    int i, n;
    u32 *p;
    n = *D_800BC10C[0];
    for (i = 0, p = D_800BC10C[0] + 1; i < n; i++, p++) {
        func_80064F0C((int *)(*p + (u32)D_800BC10C[0]));
    }
    i = 0;
    n = *D_800BC110[0];
    for (p = D_800BC110[0] + 1; i < n; i++, p++) {
        func_80064F0C((int *)(*p + (u32)D_800BC110[0]));
    }
}

void func_8007E398(void) {
    SetDefDispEnv((DISPENV *)(D_800BC250 + 0x18), 0, 0, D_800B80D4, D_800B8058);
    if (D_800B7E60 == 0) {
        SetDefDispEnv((DISPENV *)D_800BC250, D_800B8058, 0, D_800B80D4, D_800B8058);
    } else {
        SetDefDispEnv((DISPENV *)D_800BC250, 0, 0, D_800B80D4, D_800B8058);
        D_800BC250[0x28] = 1;
        D_800BC250[0x10] = 1;
    }
    func_8007A2DC();
    SetGeomOffset(D_800B80D4 / 2, D_800B8058 / 2);
    func_800A3DD4(0x180);
}

void func_8007E468(void)
{
    int i;
    int k;
    int j;
    int off;
    int c1;
    int c2;
    int c3;
    int c4;
    char *p;
    char **pp;
    char **qq;
    char **rr;

    i = 0;
    p = D_800BC250;
    D_800B85A8 = 0;
    do {
        *(char **)(p + 0x14) = func_8006452C(0x6000);
        i++;
        p += 0x18;
    } while (i < 2);

    c1 = 9;
    c2 = 0x34;
    qq = D_800B7CD0;
    k = 0;
    pp = D_800B7CB8;

L:
    *pp = func_8006452C(0x5000);
    *qq = func_8006452C(0x6800);

    for (j = 0, off = 0; j < 0x200; j++, off += 0x28) {
        *(char *)(off + (int)*pp + 3) = c1;
        *(char *)(off + (int)*pp + 7) = c2;
    }

    j = 0;
    rr = qq;
    c3 = 0xC;
    c4 = 0x3C;
    for (off = 0; j < 0x200; j++, off += 0x34) {
        *(char *)(off + (int)*rr + 3) = c3;
        *(char *)(off + (int)*rr + 7) = c4;
    }

    qq++;
    k += 4;
    pp++;
    if (k < 8) goto L; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */

    D_800B86AC = D_800B7CB8[D_800B7E14];
    D_800B86B8 = D_800B7CD0[D_800B7E14];
}

/* Allocates the two 4 KiB buffers and the two sets of packet buffers, and selects the current ones. */
void func_8007E5BC(void) {
    int i;
    char *p;
    D_800B85A8 = 0;
    for (i = 0, p = D_800BC250; i < 2; i++, p += 0x18) {
        *(char **)(p + 0x14) = func_8006452C(0x1000);
    }
    for (i = 0; i < 2; i++) {
        D_800B7CB8[i] = func_8006452C(0x28);
        D_800B7CD0[i] = func_8006452C(0x34);
        D_800B7CB8[i][3] = 9;
        D_800B7CB8[i][7] = 0x34;
        D_800B7CD0[i][3] = 0xC;
        D_800B7CD0[i][7] = 0x3C;
    }
    D_800B86AC = D_800B7CB8[D_800B7E14];
    D_800B86B8 = D_800B7CD0[D_800B7E14];
}

void func_8007E6AC(void) {
}

/* Fill a 0x4C-byte record from its source entry, then copy it to the
   scratchpad at 0x14. */
#define FILLREC(r) \
        r->f1C = ((int *)r->src->d)[6]; \
        r->f20 = r->src->c; \
        r->f24 = ((int *)r->src->d)[5]; \
        r->f38 = ((int *)r->src->e)[5]; \
        r->f28 = ((int *)r->src->d)[2]; \
        r->f3C = ((int *)r->src->e)[2]; \
        r->f2C = ((int *)r->src->d)[3]; \
        r->f30 = ((int *)r->src->d)[4]; \
        r->f34 = r->src->a; \
        r->f40 = ((int *)r->src->e)[3]; \
        r->f44 = ((int *)r->src->e)[4]; \
        r->f48 = r->src->b;
#define TOSCR(r) \
        *(Ent24 **)0x1F800014 = r->src; \
        *(int *)0x1F800018 = r->f18; \
        *(int *)0x1F80001C = r->f1C; \
        *(int *)0x1F800024 = r->f24; \
        *(int *)0x1F800028 = r->f28; \
        *(int *)0x1F800020 = r->f20; \
        *(int *)0x1F80002C = r->f2C; \
        *(int *)0x1F800030 = r->f30; \
        *(int *)0x1F800034 = r->f34; \
        *(int *)0x1F800038 = r->f38; \
        *(int *)0x1F80003C = r->f3C; \
        *(int *)0x1F800040 = r->f40; \
        *(int *)0x1F800044 = r->f44; \
        *(int *)0x1F800048 = r->f48;

/* Sets up the positions, sizes and flags of slots 0 to 5 at D_800B7EC0,
   fills the records of slots 3, 2 and 5 and copies each to the scratchpad,
   and clears the colour of the tile packets of slots 4 and 5. */
void func_8007E6B4(void)
{
    Slot6A8 *s;
    Rec4C *r;
    int i;

    s = (Slot6A8 *)D_800B7EC0;
    D_800B8008 = (int)s;
    s->flags = 7;
    s->x = 0;
    s->y = 0;
    s->w = D_800B80D4;
    s->h = D_800B8058;
    r = s->rec;
    D_800B8228 = (int)r;

    s = (Slot6A8 *)D_800B7EC0 + 1;
    D_800B8008 = (int)s;
    s->flags = 3;
    s->x = 0;
    s->y = 0;
    s->w = D_800B80D4;
    s->h = D_800B8058;
    r = s->rec;
    D_800B8228 = (int)r;
    *(int *)0x1F80001C = 0x7A88;

    s = (Slot6A8 *)D_800B7EC0 + 3;
    D_800B8008 = (int)s;
    s->flags = 7;
    s->x = 0;
    s->y = 0;
    s->w = D_800B80D4;
    s->h = D_800B8058;
    r = s->rec;
    D_800B8228 = (int)r;
    r->src = D_800B8110 + 3;
    r->f18 = 3;
    FILLREC(r)
    TOSCR(r)
    *(int *)0x1F800010 = 0;
    *(int *)0x1F80001C = 0x7A88;

    s = (Slot6A8 *)D_800B7EC0 + 2;
    D_800B8008 = (int)s;
    s->flags = 7;
    s->x = 0;
    s->y = 0;
    s->w = D_800B80D4;
    s->h = D_800B8058;
    r = s->rec;
    D_800B8228 = (int)r;
    r->src = D_800B8110 + 3;
    r->f18 = 3;
    FILLREC(r)
    TOSCR(r)
    s = (Slot6A8 *)D_800B7EC0 + 4;
    D_800B8008 = (int)s;
    *(int *)0x1F80001C = 0x7A88;
    *(int *)0x1F800010 = 1;

    r = s->rec;
    D_800B8228 = (int)r;
    s->flags = 0xC;
    s->w = 0x50;
    s->h = 0x60;
    s->x = 2;
    s->y = 4;
    s->f34 = (int)func_8006728C;
    s->flags |= 0x40;
    for (i = 0; i < 2; i++) {
        ((u8 *)s->tile[i])[4] = 0;
        ((u8 *)s->tile[i])[5] = 0;
        ((u8 *)s->tile[i])[6] = 0;
        SetSemiTrans(s->tile[i], 1);
    }

    s = (Slot6A8 *)D_800B7EC0 + 5;
    D_800B8008 = (int)s;
    s->flags = 0xC;
    s->x = 0xA0;
    s->y = 0x78;
    s->w = 0x48;
    s->h = D_800B7F38 * 12;
    r = s->rec;
    D_800B8228 = (int)r;
    r->src = D_800B8110 + 1;
    r->f18 = 1;
    FILLREC(r)
    TOSCR(r)
    *(int *)0x1F80001C = 0x7A88;
    s->flags |= 0x40;
    for (i = 0; i < 2; i++) {
        ((u8 *)s->tile[i])[4] = 0;
        ((u8 *)s->tile[i])[5] = 0;
        ((u8 *)s->tile[i])[6] = 0;
    }
}

void func_8007EDAC(int *o1, int *o2, int n, int unused) {
    int m = ((unsigned char *)D_800B863C)[2];
    int t = m + n;
    *o1 = t + 6;
    if (*(int *)((char *)D_800B863C + 4) == 1 && (unsigned)(t - 0xE) < 3) {
        *o1 = t + 0xD;
    }
    *o2 = ((unsigned char *)D_800B863C)[1] + 4;
}

void func_8007EE0C(void) {
}

void func_8007EE14(void) { char *p = D_800B71A8; D_800B7DEC = 1; *(int*)(p+0x5C) = 1; }

/* Typed int with no return value: retail keeps $v0 live to the end. */
/* PROTO: typed int although it returns no value; retail keeps $v0 live to the end */
int func_8007EE2C(void) {
    char *p;
    int v;
    func_80098A6C(); func_800910F0(); func_80091BF0(); func_8007F014(); func_8007FA54();
    p = D_800B71A8;
    v = *(int *)(p + 0x4C);
    if (v & 0x800) *(int *)(p + 0x4C) = (v & ~3) | 4;
}

void func_8007EE9C(void) {
    char *p;
    int v;
    D_800B8488 = 3;
    D_800B8620 = 1;
    D_800B802C = 0;
    D_800B7DEC = 1;
    D_800B864C = 1;
    D_800B806C = 0;
    D_800B7EBC = 0;
    D_800B86A4 = 0;
    func_8007FA24();
    func_8007EE2C();
    func_8007FD14();
    p = D_800B71A8;
    v = *(int *)(p + 0x28);
    D_800B84CC = D_800B7F28;
    if (v > 0x14) {
        *(int *)(p + 0x28) = 0;
    }
}

void func_8007EF1C(void) { D_800B7DEC = 1; D_800B864C = 1; D_800B806C = 0; D_800B7EBC = 0; D_800B86A4 = 0; func_8007EE2C(); func_8009B4C8(); D_800B84CC = D_800B7F28; }

void func_8007EF68(void) {
    if (!(*(int *)(D_800B71A8 + 0x4C) & 0x400)) {
        if (*(int *)(D_800B71A8 + 0x54) < 0) {
            D_800B8488 = 0;
        } else if (*(int *)(D_800B71A8 + 0x5C) == 0) {
            if (*(int *)(D_800B71A8 + 0x54) != 0x1000) {
                D_800B8488 = 0;
            }
        } else {
            D_800B8488 = 1;
        }
    } else {
        D_800B8488 = 1;
    }
    func_80098A6C();
    D_800B8620 = 1;
    D_800B802C = 0;
    D_800B864C = 1;
    D_800B806C = 0;
    D_800B7EBC = 0;
    D_800B86A4 = 0;
    func_80098B7C();
    func_8007FD14();
}

/* Copy the three words at D_800BC0F8 and fields of the record at D_800B863C
   into the game state, look up the record's entries with func_8009D0A8 and set bit 0
   of each listed byte of D_800B8670. */
void func_8007F014(void) {
    /* ALIAS: sized as one word here: the first of the pair is reached through $gp,
       the second is not. */
    extern int D_800B8040;
    int v[3];
    unsigned char *p;
    int i;

    D_800B8478 = D_800BC0F8[0];
    D_800B8040 = (int)D_800BC0F8[1];
    (&D_800B8040)[1] = (int)D_800BC0F8[2];
    p = (unsigned char *)D_800B863C;
    ((Work71A8 *)D_800B71A8)->w[0x28 / 4] = p[2];
    ((Work71A8 *)D_800B71A8)->w[0x2C / 4] = ((int *)p)[1];
    D_800B84A8 = p[3];
    func_8009D0A8(p[2], v);
    D_800B7CCC = v[0];
    D_800B83E8 = v[1];
    D_800B83E9[0] = v[2];
    for (i = 0; i < D_800B7CCC; i++) {
        unsigned char *b = (unsigned char *)D_800B8670;

        b[(&D_800B83E8)[i]] |= 1;
    }
}

/* Writes the checksum of a 0x21C-byte record: the sum of its first 0x218
   bytes into the word that follows them. The first value of n is never
   read. */
void func_8007F0F4(char *data) {
    int n = 0;
    u8 *p = (u8 *)data;
    int i;

    *(int *)(data + 0x218) = 0;
    i = 0;
    n = 0x218;
    while (i < n) {
        i++;
        *(int *)(data + 0x218) += *p++;
    }
}

int func_8007F12C(unsigned char *p) { int s = 0; unsigned char *q = p; int i = 0; int n = 0x218; while (i < n) { i++; s += *q++; } return s == *(int*)(p + 0x218); }

void func_8007F16C(void) {
    int i;
    char *p = D_800B71A8 + 0x1390;
    for (i = 0; i < 8; i++) {
        func_8007F1CC(p);
        p += 0x21C;
    }
    func_8007F1CC(D_800B71A8 + 0x27D0);
}

void func_8007F1CC(char *p)
{
    int i;
    int j;
    char *q;
    char *q1;
    char *q2;
    char *r;
    unsigned char c5;

    i = 0xF;
    q = p + 0xF;

    p[0] = 1;
    p[1] = 0;
    p[2] = 0;
    *(int *)(p + 4) = 0;
    p[3] = 0;
    *(int *)(p + 8) = 0;
    *(int *)(p + 0xC) = 0;

    for (; i >= 0; i--) {
        q[0x10] = 0;
        q--;
    }

    i = 2;
    p[0x21] = 1;
    p[0x20] = 1;
    for (; i < 0x10; i++)
        *(p + i + 0x20) = 0;

    i = 2;
    p[0x31] = 1;
    p[0x30] = 1;
    for (; i < 0x10; i++)
        *(p + i + 0x30) = 0;

    i = 2;
    p[0x41] = 0;
    p[0x40] = 0;
    for (; i < 0x10; i++)
        *(p + i + 0x40) = 0xFF;

    q1 = p + 0x15;
    c5 = 0xFF;
    i = 0x15;
    *(short *)(p + 0x50) = 0;
    *(short *)(p + 0x52) = 0;
    *(int *)(p + 0x54) = 0;
    *(short *)(p + 0x58) = 0;
    p[0x5A] = 0;
    p[0x5B] = 0;
    for (; i >= 0; i--) {
        q1[0x5C] = c5;
        q1--;
    }

    i = 0;
    r = p;
    for (; i < 0x16; i++, r += 0xC) {
        j = 0xB;
        q2 = r + 0xBF;
        *(p + i + 0x72) = 0;
        *(p + i + 0x88) = 0;
        *(p + i + 0x9E) = 0;
        for (; j >= 0; j--) {
            *q2 = 0;
            q2--;
        }
    }

    *(int *)(p + 0x1BC) = 0;
    i = 0x15;
    q1 = p + 0x54;
    for (; i >= 0; i--) {
        *(int *)(q1 + 0x1C0) = 0;
        q1 -= 4;
    }
    *(int *)(p + 0x218) = 0;
    func_8007F0F4(p);
}

/* Copies the first two settings of D_800B71A8 (words 8 and 9) to
   D_800B863C, sets its word 0x6F, passes word 9 to func_80098B38 and
   zeroes whichever of the two halfwords at D_800B8670 + 0x1D0, indexed by
   D_800B837C[0], is negative. */
void func_8007F328(void)
{
    short *q;

    ((u8 *)D_800B863C)[0] = ((int *)D_800B71A8)[8];
    ((u8 *)D_800B863C)[1] = ((int *)D_800B71A8)[9];
    D_800B863C[0x6F] = 1;
    func_80098B38(((int *)D_800B71A8)[9]);

    q = &((short *)D_800B8670)[((u8 *)D_800B837C)[0] + 0xE8];
    if (q[0] < 0)
        q[0] = 0;
    q++;
    if (q[0] < 0)
        q[0] = 0;
}

void func_8007F3D8(void)
{
    int i;
    int v;
    int t;
    u8 *p;
    int *src;

    ((u8 *)D_800B863C)[0] = ((int *)D_800B71A8)[8];
    ((u8 *)D_800B863C)[1] = ((int *)D_800B71A8)[9];
    ((u8 *)D_800B863C)[2] = ((int *)D_800B71A8)[10];

    v = ((int *)D_800B71A8)[11];
    p = (u8 *)D_800B863C;
    p[3] = 1;
    src = (int *)D_800B71A8;
    *(int *)(p + 4) = v;
    t = src[12];

    if (t == 8) {
        *(int *)((u8 *)D_800B863C + 0x54) = 0;
    } else if (t == 0xE) {
        *(int *)((u8 *)D_800B863C + 0x54) = 1;
    } else if (t == 0x10) {
        *(int *)((u8 *)D_800B863C + 0x54) = 2;
    } else if (t == 0x1E) {
        *(int *)((u8 *)D_800B863C + 0x54) = 3;
    } else if (t == 0x20) {
        *(int *)((u8 *)D_800B863C + 0x54) = 4;
    }

    func_80098B38(((int *)D_800B71A8)[9]);

    for (i = 0; i < 0x10; i++) {
        if (*(short *)((((u8 *)D_800B837C)[i] << 1) + (int)D_800B8670 + 0x1D0) >= -1) {
            *(u8 *)((char *)D_800B863C + i + 0x20) = 1;
            *(u8 *)((char *)D_800B863C + i + 0x30) = 1;
        }
    }
}

/* Merges the record at arg with the one at D_800B71A8 + 0x8B4 (flag bytes
   or-ed, nonzero minima, maxima or sums, halfwords clamped to 0x7FFF),
   copies the result to both and sets the word at D_800B71A8 + 0x8AC. */
int func_8007F548(char *arg)
{
    Rec7F548 *a = (Rec7F548 *)arg;
    Rec7F548 *b;
    int i, j, x, y, v, lim;
    short r;

    b = (Rec7F548 *)(D_800B71A8 + 0x8B4);

    for (i = 0; i < 0x21; i++) {
        if (a->f0[i] & 3)
            b->f0[i] |= a->f0[i];
        a->f0[i] = b->f0[i];
    }

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 0x21; j++) {
            x = a->rows[i][j];
            if (x != 0) {
                y = b->rows[i][j];
                if (x < y || y == 0)
                    b->rows[i][j] = x;
            }
        }
        for (j = 0; j < 0x21; j++)
            a->rows[i][j] = b->rows[i][j];
    }

    x = b->w1B0;
    y = a->w1B0;
    if (x < y) {
        if (*(int *)(D_800B71A8 + 0x8AC) == 0)
            y = b->w1B0 + a->w1B0;
    } else {
        y = x;
    }
    a->w1B0 = y;
    b->w1B0 = y;
    x = b->w1B4;
    y = a->w1B4;
    if (x < y)
        b->w1B4 = y;
    else
        a->w1B4 = x;

    for (i = 0; i < 0x10; i++) {
        b->b1B8[i] |= a->b1B8[i];
        a->b1B8[i] = b->b1B8[i];
    }

    x = b->w1C8;
    y = a->w1C8;
    if (x < y) {
        if (*(int *)(D_800B71A8 + 0x8AC) == 0)
            y = b->w1C8 + a->w1C8;
    } else {
        y = x;
    }
    a->w1C8 = y;
    b->w1C8 = y;
    x = b->w1CC;
    y = a->w1CC;
    if (x < y) {
        if (*(int *)(D_800B71A8 + 0x8AC) == 0)
            y = b->w1CC + a->w1CC;
    } else {
        y = x;
    }
    a->w1CC = y;
    b->w1CC = y;

    lim = 0x7FFF;
    for (i = 0; i < 0x18; i++) {
        if (*(int *)(D_800B71A8 + 0x8AC) == 0 && b->h1D0[i] > 0 && a->h1D0[i] > 0) {
            v = b->h1D0[i] + a->h1D0[i];
        } else {
            x = b->h1D0[i];
            v = a->h1D0[i];
            if (v < x)
                v = x;
        }
        if (lim < v)
            v = 0x7FFF;
        r = v;
        b->h1D0[i] = a->h1D0[i] = r;
    }

    b->b201 |= a->b201;
    a->b201 = b->b201;
    if (a->b202 != 0)
        b->b202 = 1;
    a->b202 = b->b202;
    if (a->b203 != 0)
        b->b203 = 1;
    a->b203 = b->b203;

    *(int *)(D_800B71A8 + 0x8AC) = 1;
    return 1;
}

/* Writes a save block's checksum: the sum of its first 0x35C bytes into the
   word that follows them (the check is func_8007F898). The first value of n
   is never read. */
void func_8007F860(u8 *data) {
    int n = 0; /* FAKE(dead): the first value of n is never read */
    u8 *p = data;
    int i;

    *(int *)(data + 0x35C) = 0;
    i = 0;
    n = 0x35C;
    while (i < n) {
        i++;
        *(int *)(data + 0x35C) += *p++;
    }
}

/* Whether a save block's checksum holds: the sum of its first 0x35C bytes
   against the word that follows them. Returns 1 if so. */
int func_8007F898(u8 *data) {
    int sum = 0;
    u8 *p = data;
    int i = 0;
    int n = 0x35C;

    while (i < n) {
        i++;
        sum += *p++;
    }
    return sum == *(int *)(data + 0x35C);
}

void func_8007F8D8(void) { func_8007F910(D_800B71A8 + 0x1030); func_8007F910(D_800B71A8 + 0x2470); }

void func_8007F910(char *a)
{
    int i;
    char *p;
    int j;
    int v;

    i = 0x23;
    p = a + 0x23;
    a[0x201] = 0;
    a[0x202] = 0;
    a[0x203] = 0;
    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);

    for (i = 0; i < 3; i++) {
        for (j = 0x20, p = a + i * 0x84 + 0xA4; j >= 0; j--) {
            *(int *)p = 0;
            p -= 4;
        }
    }

    i = 0xF;
    p = a + 0xF;
    *(int *)(a + 0x1B0) = 0;
    *(int *)(a + 0x1B4) = 0;
    do {
        *(char *)(p + 0x1B8) = 0;
        i--;
        p--;
    } while (i >= 0);

    v = -2;
    i = 0x17;
    p = a + 0x2E;
    *(int *)(a + 0x1C8) = 0;
    *(int *)(a + 0x1CC) = 0;
    do {
        *(short *)(p + 0x1D0) = v;
        i--;
        p -= 2;
    } while (i >= 0);

    *(int *)(a + 0x20C) = 0xB0C;
    *(short *)(a + 0x208) = 0x27FF;
    *(short *)(a + 0x20A) = 0x4FFF;

    a[0x200] = 0;
    a[0x216] = 0;
    *(short *)(a + 0x204) = 0;
    *(short *)(a + 0x206) = 0;
    a[0x210] = 0;
    a[0x211] = 1;
    a[0x212] = 1;
    a[0x213] = 1;
    a[0x214] = 1;
    a[0x215] = 0;

    func_80076E90(a);
    *(int *)(a + 0x35C) = 0;
    func_8007F860(a);
}

void func_8007FA24(void) {
    func_80098164();
    func_8007FEE4();
    func_80080AB0();
}

void func_8007FA54(void) {
    func_800833D4();
    func_80089FA4();
    func_80094570();
    func_8008CB10();
    func_80098334();
    func_80098790();
    func_8009BE7C();
    func_80090374();
    func_80085A6C();
    func_80085968();
    func_80080904();
}

void func_8007FAC4(void)
{
    int pad[2]; /* FAKE(pad): frame size */

    if (D_800B7EBC != 0)
        D_800B806C = 1;

    if (D_800B806C == 1) {
        D_800B7D78 = 0;
        D_800B7FB0 = 0;
        D_800B8620 = 0;
    }

    if (D_800B8488 < 3)
        func_80080124(1);
    else
        func_80080124(0);

    if (D_800B8488 < 0)
        D_800B8488 = 3;
    if (D_800B8488 >= 7)
        D_800B8488 = 6;

    D_800B8170 = 0;
    D_800B81FC = 0;
    D_800B83EC = 0;

    switch (D_800B8488) {
    case 0:
        func_8009D22C();
        break;
    case 1:
        func_80099114();
        break;
    case 2:
        func_8009B970();
        break;
    case 3:
        func_80083530();
        break;
    case 4:
        func_8008B6F0();
        break;
    case 5:
        func_8008D618();
        break;
    case 6:
        func_8008F080();
        break;
    }

    func_800817BC();

    if (D_800B8100 > 0) {
        int i = 0;
        int n = D_800B8100;
        int a = D_800B86A4;
        int b = D_800B806C;
        int p = D_800B8594;

    top:
        if (a != 0 || b != 0) {
            if (*(short *)(p + 0xC) > 0)
                (*(short *)(p + 0xC))--;
        }
        p += 0x2C;
        i++;
        if (i < n)
            goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    }

    func_8007FCF0();

    if (D_800B806C == 0)
        D_800B802C = D_800B802C + 1;

    func_8007FD48();
    func_80080318();

    if (D_800B806C == 1) {
        if (D_800B827C == 1) {
            if (D_800B7EBC == 9) {
                D_800B80E4 = 0;
            } else {
                D_800B8620 = 1;
                D_800B8488 = D_800B8488 + D_800B7EBC;
            }
            D_800B7EBC = 0;
            D_800B806C = 0;
            D_800B827C = 0;
        } else {
            D_800B827C = 1;
        }
    }
}
