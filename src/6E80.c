#include "common.h"
#include "variables.h"

extern int CdSync(int a, int b);
extern int CdPosToInt(int a);
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
extern void puts(char *s);
extern int CdRead(int a, int b, int c);
extern int CdReadSync(int a, int b);
extern int CdIntToPos(int a, void *b);
extern char D_801CA8A8[];
extern char D_801CA8B8[];
extern char D_801CA8C8[];
extern int *func_801CDD98(int a, int b);
extern void SystemError(int a, int b);
extern void ChangeTh(int a);
extern void exit(int a) __attribute__((noreturn));
extern char D_801CA898[];

typedef struct {
    int a;
    int b;
    int c;
} Triple;

/* The loader's table of up to 60 entry records. */
extern Triple D_801DF518[];
extern void func_801CF174(Triple **v, int left, int right);

typedef struct {
    int w[15];
} Blob;

typedef struct {
    u32 *p;
    int b;
    int c;
} Request;

extern int func_801CE304(void *p);
extern int func_801CE578(void);
extern int func_801CE65C(void);
extern int func_801CE6C8(Request *r);
extern int func_801CE8DC(short a, short b);
extern void func_801CED3C(short level);

int func_801CEE80(void) {
    return D_801DEBFC;
}

/* Accepts a loader request by mode, only while D_801DEBF8 is negative:
   mode 0 stores the two values, the second only if it is 1 to 0x1000; modes
   1 to 4 set flags in D_801DEBF8, and 2 to 4 only when D_801DEBFC is 1;
   mode 3 records the entry func_801CDD98 returns in D_801DF518. Returns 1 if
   the request was taken, 0 otherwise. */
int func_801CEE8C(int mode, int a, int b) {
    int *r;
    if (D_801DEBF8 >= 0) {
        return 0;
    }
    switch (mode) {
    case 0:
        D_801DEC00 = a;
        if ((unsigned int)(b - 1) < 0x1000) {
            D_801DEC08 = b;
        }
        break;
    case 1:
        D_801DEC6C = b;
        D_801DEC04 = 0x81;
        D_801DEBF8 |= 1;
        D_801DEC64 = a;
        if (D_801DEBFC == 1) {
            D_801DEBF8 |= 2;
            D_801DEC60 = 0;
            D_801DEBF8 |= 4;
        }
        break;
    case 2:
        if (D_801DEBFC != 1) {
            return 0;
        }
        D_801DEC04 = 0x80;
        D_801DEC60 = 0;
        D_801DEBF8 |= 2;
        D_801DEBF8 &= ~1;
        if (a == 0) {
            D_801DEBF8 |= 4;
        }
        break;
    case 3:
        if (D_801DEBFC != 1) {
            return 0;
        }
        r = func_801CDD98(1, a);
        ((int *)D_801DF518)[D_801DEC6C * 3] = (int) r;
        if (r == 0) {
            return 0;
        }
        D_801DEBF8 |= 8;
        break;
    case 4:
        if (D_801DEBFC != 1) {
            return 0;
        }
        D_801DEC60 = a;
        D_801DEBF8 |= 4;
        break;
    default:
        return 0;
    }
    return 1;
}

/* Looks up up to 60 entries by id with func_801CDD98 into D_801DF518,
   marking each record's second word 1. Returns 0 if busy, given more than
   60 ids or an id is not found, else 1, with the count in D_801DEC58 and the
   top bits of D_801DEBF8 set to 8. */
int func_801CF00C(int *ids, unsigned int n) {
    unsigned int i;
    int *r;

    if (D_801DEBFC != 0 || n > 60) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        r = func_801CDD98(1, *ids++);
        ((int *)D_801DF518)[i * 3] = (int)r;
        if (r == 0) {
            return 0;
        }
        D_801DF518[i].b = 1;
    }
    D_801DEC58 = n;
    D_801DEBF8 &= 0x0FFFFFFF;
    D_801DEBF8 |= 0x80000000;
    return 1;
}

/* Returns D_801DEC6C while D_801DEBF8 is negative and D_801DEBFC is 1,
   otherwise -1. */
int func_801CF0F4(void)
{
    if (D_801DEBF8 < 0) {
        if (D_801DEBFC == 1)
            return D_801DEC6C;
        return -1;
    }
    return -1;
}

void func_801CF120(int x, int y, unsigned int w, unsigned int h) {
    D_801DEC70 = x;
    D_801DEC74 = y;
    D_801DEC78 = x + (w >> 2) * 4;
    D_801DEC7C = y - (h >> 2) * 4;
    D_801DEBF8 &= 0x0FFFFFFF;
    D_801DEBF8 |= 0x40000000;
}

static inline void swap_records(Triple **v, int i, int j) {
    Triple *t = v[i];
    v[i] = v[j];
    v[j] = t;
}

static inline int compare_records(Triple *a, Triple *b) {
    return CdPosToInt(a->a + 4) - CdPosToInt(b->a + 4);
}

/* Sorts the record pointers v[left..right] by the disc position stored 4
   bytes into each record's entry (quicksort, middle element as pivot). */
void func_801CF174(Triple **v, int left, int right) {
    int i, last;

    if (left >= right) {
        return;
    }
    swap_records(v, left, (left + right) / 2);
    last = left;
    for (i = left + 1; i <= right; i++) {
        if (compare_records(v[i], v[left]) < 0) {
            swap_records(v, ++last, i);
        }
    }
    swap_records(v, left, last);
    func_801CF174(v, left, last - 1);
    func_801CF174(v, last + 1, right);
}

/* Places up to 60 entries: for each id, looks up its entry with
   func_801CDD98 and allocates its length, rounded up to 2048-byte units,
   upwards from D_801DEC70 (type 0) or downwards from D_801DEC74 (type 1),
   stopping with "Not enough mem" when either crosses D_801DEC78. Each id is
   replaced by its position. The record pointers go to func_801CF174 with
   the range 0 to count - 1, and the records are then copied through them to
   D_801DF518. Returns 0 if busy or given more than 60 ids, else 1. */
int func_801CF2D4(int *ids, unsigned int n, int arg) {
    int *p;
    Triple rec[60];
    Triple *ptrs[60];
    unsigned int i;
    int *e;
    unsigned int v;
    unsigned int len;
    unsigned int pos;
    unsigned int x;
    unsigned int y;

    if (!(D_801DEBF8 & 0x40000000) && D_801DEBFC != 0) {
        return 0;
    }
    if (n >= 61) {
        return 0;
    }
    p = ids;
    x = D_801DEC70;
    y = D_801DEC74;
    for (i = 0; i < n; i++, p++) {
        ptrs[i] = &rec[i];
        e = func_801CDD98(0, *p);
        rec[i].a = (int) e;
        v = *e;
        len = (((v & 0x0FFFFFFF) * 4 - 1) >> 11) + 1;
        switch (v >> 28) {
        case 0:
            pos = x;
            x = pos + (len << 11);
            if (x >= D_801DEC78) {
                puts(D_801CA898);
                SystemError(0x43, 0xC);
                ChangeTh(0);
                exit(0);
            }
            break;
        case 1:
            pos = y - (len << 11);
            y = pos;
            if (pos < D_801DEC78) {
                puts(D_801CA898);
                SystemError(0x43, 0xC);
                ChangeTh(0);
                exit(0);
            }
            break;
        }
        rec[i].b = 0;
        rec[i].c = pos;
        *p = pos;
    }
    func_801CF174(ptrs, 0, n - 1);
    for (i = 0; i < n; i++) {
        ((Triple *) D_801DF518)[i] = *ptrs[i];
    }
    D_801DEC84 = 0;
    D_801DEC58 = n;
    D_801DEC80 = arg;
    D_801DEBF8 |= 0x10000;
    return 1;
}

void func_801CF4FC(void) {
    if (D_801DEBF8 < 0) {
        D_801DEC04 = 0x80;
        D_801DEC60 = 0;
        D_801DEBF8 &= ~1;
    }
    D_801DEC80 = 0;
    D_801DEBF8 |= 2;
}

/* Starts a request when the loader is free: records a three-word descriptor
   (the entry from func_801CDD98, zero, and the third word of the second
   argument) and flags the loader busy. Returns 1 if started, 0 if not. */
int func_801CF53C(int idx, int *src, int arg) {
    Triple t;
    if (D_801DEBFC != 0) {
        return 0;
    }
    t.a = (int) func_801CDD98(0, idx);
    t.b = 0;
    t.c = src[2];
    D_801DEC58 = 1;
    D_801DEC84 = 0;
    D_801DEC80 = arg;
    D_801DEBF8 &= 0x0FFFFFFF;
    *(Triple *) D_801DF518 = t;
    D_801DEBF8 |= 0x40000000;
    D_801DEBF8 |= 0x10000;
    return 1;
}

/* Steps the loader through the states of D_801DEC0C once the hardware status
   is 2, one state per call, advancing 0 to 1 to 2 to 3: state 3 copies 60
   bytes from D_801DEC10 + 0x10 to the destination, rewrites the entry's
   length field and returns 1, back at state 0. Returns 0 in every other
   case. */
int func_801CF604(int idx, Blob *dest) {
    int st = CdSync(1, 0);
    unsigned int *p;
    int r;
    if (st != 2) {
        return 0;
    }
    switch (D_801DEC0C) {
    case 0:
        p = func_801CDD98(0, idx);
        while (CdControl(2, (unsigned char *)(p + 1), 0) == 0) {
            puts(D_801CA8A8);
        }
        D_801DEC0C = 1;
        return 0;
    case 1:
        while (CdRead(1, D_801DEC10, 0x80) == 0) {
            puts(D_801CA8B8);
        }
        D_801DEC0C = 2;
        return 0;
    case 2:
        r = CdReadSync(1, 0);
        if (r < 0) {
            puts(D_801CA8C8);
            D_801DEC0C = 0;
            return 0;
        }
        if (r == 0) {
            D_801DEC0C = 3;
        }
        return 0;
    case 3:
        *dest = *(Blob *)(D_801DEC10 + 0x10);
        p = func_801CDD98(0, idx);
        p[0] = (p[0] & 0xF0000000) | ((p[0] & 0xFFFFFFF) - 0x200 & 0xFFFFFFF);
        CdIntToPos(CdPosToInt((int) (p + 1)) + 1, p + 1);
        D_801DEC0C = 0;
        return 1;
    }
    return 0;
}

void func_801CF7FC(void)
{
    if (func_801CE65C() == 2) {
        if (D_801DEBF8 < 0) {
            D_801DEBFC = 1;
        } else if (D_801DEBF8 & 0x40000000) {
            D_801DEBFC = 2;
        }
    } else {
        if (D_801DEBF8 < 0 && (D_801DEBF8 & 0x0FFFFFFF) == 0 &&
            D_801DEBFC == 1) {
            switch ((unsigned)D_801DEC04) {
            case 2:
                if ((unsigned)(D_801DEC6C + 1) >= (unsigned)D_801DEC58) {
                    D_801DEBFC = 0;
                    break;
                }
                ++D_801DEC6C;
                D_801DEBF8 |= 1;
                break;
            case 3:
                ++D_801DEC6C;
                D_801DEC6C = (unsigned)D_801DEC6C % (unsigned)D_801DEC58;
            case 1:
            case 0x81:
                D_801DEBF8 |= 1;
                break;
            case 0:
            case 0x80:
            default:
                D_801DEBFC = 0;
                break;
            }
        } else if ((D_801DEBF8 & 0x40000000) != 0 &&
                   (D_801DEBF8 & 0x0FFFFFFF) == 0 &&
                   D_801DEBFC == 2) {
            if (D_801DEC84 + 1 >= D_801DEC58) {
                D_801DEBFC = 0;
                if (D_801DEC80)
                    ((void (*)(void))D_801DEC80)();
            } else {
                ++D_801DEC84;
                D_801DEBF8 |= 0x10000;
                D_801DEBFC = 2;
            }
        }
    }

    if ((D_801DEBF8 & 0x0FFFFFFF) != 0) {
        if (D_801DEBF8 < 0) {
            if (D_801DEBF8 & 4) {
                if (func_801CE8DC(*(short *)&D_801DEC60,
                                  *(short *)&D_801DEC08))
                    D_801DEBF8 &= ~4;
            } else if (D_801DEBF8 & 8) {
                if (func_801CE6C8((Request *)&((int *)D_801DF518)[D_801DEC6C * 3]))
                    D_801DEBF8 &= ~8;
            } else if (D_801DEBF8 & 2) {
                if (func_801CE578())
                    D_801DEBF8 &= ~2;
            } else if (D_801DEBF8 & 1) {
                func_801CED3C(*(short *)&D_801DEC00);
                if (func_801CE304(&((int *)D_801DF518)[D_801DEC6C * 3])) {
                    D_801DEC04 = D_801DEC64;
                    D_801DEBF8 &= ~1;
                }
            }
        } else {
            if (D_801DEBF8 & 0x40000000) {
                if (D_801DEBF8 & 2) {
                    if (func_801CE578()) {
                        D_801DEC84 = D_801DEC58 - 1;
                        D_801DEBF8 &= ~2;
                    }
                } else if (D_801DEBF8 & 0x10000) {
                    if (func_801CE304(&((int *)D_801DF518)[D_801DEC84 * 3]))
                        D_801DEBF8 &= ~0x10000;
                }
            }
        }
    }
}
