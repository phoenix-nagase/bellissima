#include "common.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

int func_80068DC8(void) {
    return D_800B71B4;
}

/* Accepts a loader request by mode, only while D_800B71B0 is negative:
   mode 0 stores the two values, the second only if it is 1 to 0x1000; modes
   1 to 4 set flags in D_800B71B0, and 2 to 4 only when D_800B71B4 is 1;
   mode 3 records the entry func_8006804C returns in D_800B9498. Returns 1 if
   the request was taken, 0 otherwise. */
int func_80068DD4(int mode, int a, int b) {
    int *r;
    if (D_800B71B0 >= 0) {
        return 0;
    }
    switch (mode) {
    case 0:
        D_800B71B8 = a;
        if ((unsigned int)(b - 1) < 0x1000) {
            D_800B71C0 = b;
        }
        break;
    case 1:
        D_800B7A84 = b;
        D_800B71BC = 0x81;
        D_800B71B0 |= 1;
        D_800B7A7C = a;
        if (D_800B71B4 == 1) {
            D_800B71B0 |= 2;
            D_800B7A78 = 0;
            D_800B71B0 |= 4;
        }
        break;
    case 2:
        if (D_800B71B4 != 1) {
            return 0;
        }
        D_800B71BC = 0x80;
        D_800B7A78 = 0;
        D_800B71B0 |= 2;
        D_800B71B0 &= ~1;
        if (a == 0) {
            D_800B71B0 |= 4;
        }
        break;
    case 3:
        if (D_800B71B4 != 1) {
            return 0;
        }
        r = func_8006804C(1, a);
        ((int *)D_800B9498)[D_800B7A84 * 3] = (int) r;
        if (r == 0) {
            return 0;
        }
        D_800B71B0 |= 8;
        break;
    case 4:
        if (D_800B71B4 != 1) {
            return 0;
        }
        D_800B7A78 = a;
        D_800B71B0 |= 4;
        break;
    default:
        return 0;
    }
    return 1;
}

/* Looks up up to 60 entries by id with func_8006804C into D_800B9498,
   marking each record's second word 1. Returns 0 if busy, given more than
   60 ids or an id is not found, else 1. The boot module's func_801CF00C is
   the same. */
int func_80068F54(void *arg, int count)
{
    int *ids = arg;
    unsigned int n = count;
    unsigned int i;
    int *r;

    if (D_800B71B4 != 0 || n > 0x3C)
        return 0;
    for (i = 0; i < n; i++) {
        r = func_8006804C(1, *ids++);
        ((int *)D_800B9498)[i * 3] = (int)r;
        if (r == 0)
            return 0;
        D_800B9498[i].b = 1;
    }
    D_800B7A70 = n;
    D_800B71B0 &= 0x0FFFFFFF;
    D_800B71B0 |= 0x80000000;
    return 1;
}

/* Returns the entry D_800B7A84 while the loader is idle (D_800B71B0 negative)
   and D_800B71B4 is 1, else -1. */
int func_8006903C(void)
{
    if (D_800B71B0 < 0) {
        if (D_800B71B4 == 1)
            return D_800B7A84;
        return -1;
    }
    return -1;
}

void func_80069068(int x, int y, unsigned int w, unsigned int h) {
    D_800B7A88 = x;
    D_800B7A8C = y;
    D_800B7A90 = x + (w >> 2) * 4;
    D_800B7A94 = y - (h >> 2) * 4;
    D_800B71B0 &= 0x0FFFFFFF;
    D_800B71B0 |= 0x40000000;
}

int func_800690BC(int *a, int *b) { int x = CdPosToInt((unsigned char *)(*a + 4)); return x - CdPosToInt((unsigned char *)(*b + 4)); }

void func_80069100(int *a, int i, int j) { int t = a[i]; a[i] = a[j]; a[j] = t; }

void func_80069124(int *a, int lo, int hi) {
    int last, i;
    if (lo < hi) {
        func_80069100(a, lo, (lo + hi) / 2);
        last = lo;
        for (i = lo + 1; i <= hi; i++) {
            if (func_800690BC((int *)a[i], (int *)a[lo]) < 0) {
                last++;
                func_80069100(a, last, i);
            }
        }
        func_80069100(a, lo, last);
        func_80069124(a, lo, last - 1);
        func_80069124(a, last + 1, hi);
    }
}

/* Places up to 60 entries: for each id, looks up its entry with
   func_8006804C and allocates its length, rounded up to 2048-byte units,
   upwards from D_800B7A88 (type 0) or downwards from D_800B7A8C (type 1),
   stopping with "Not enough mem" when either crosses D_800B7A90. Each id is
   replaced by its position. The record pointers go to func_80069124 with
   the range 0 to count - 1, and the records are then copied through them to
   D_800B9498. Returns 0 if busy or given more than 60 ids, else 1. */
int func_80069228(int *ids, unsigned int n, int arg) {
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

    if (!(D_800B71B0 & 0x40000000) && D_800B71B4 != 0) {
        return 0;
    }
    if (n >= 61) {
        return 0;
    }
    p = ids;
    x = D_800B7A88;
    y = D_800B7A8C;
    for (i = 0; i < n; i++, p++) {
        ptrs[i] = &rec[i];
        e = func_8006804C(0, *p);
        rec[i].a = (int) e;
        v = *e;
        len = (((v & 0x0FFFFFFF) * 4 - 1) >> 11) + 1;
        switch (v >> 28) {
        case 0:
            pos = x;
            x = pos + (len << 11);
            if (x >= D_800B7A90) {
                puts(D_80018EC0);
                SystemError(0x43, 0xC);
                ChangeTh(0);
                exit(0);
            }
            break;
        case 1:
            pos = y - (len << 11);
            y = pos;
            if (pos < D_800B7A90) {
                puts(D_80018EC0);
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
    func_80069124((int *)ptrs, 0, n - 1);
    for (i = 0; i < n; i++) {
        ((Triple *) D_800B9498)[i] = *ptrs[i];
    }
    D_800B7A9C = 0;
    D_800B7A70 = n;
    D_800B7A98 = arg;
    D_800B71B0 |= 0x10000;
    return 1;
}

void func_80069450(void) {
    if (D_800B71B0 < 0) {
        D_800B71BC = 0x80;
        D_800B7A78 = 0;
        D_800B71B0 &= ~1;
    }
    D_800B7A98 = 0;
    D_800B71B0 |= 2;
}

/* Starts a request when the loader is free: records a three-word descriptor
   (the entry from func_8006804C, zero, and the third word of the second
   argument) and flags the loader busy. Returns 1 if started, 0 if not. */
int func_80069490(int idx, int *src, int arg) {
    Triple t;
    if (D_800B71B4 != 0) {
        return 0;
    }
    t.a = (int) func_8006804C(0, idx);
    t.b = 0;
    t.c = src[2];
    D_800B7A70 = 1;
    D_800B7A9C = 0;
    D_800B7A98 = arg;
    D_800B71B0 &= 0x0FFFFFFF;
    *(Triple *) D_800B9498 = t;
    D_800B71B0 |= 0x40000000;
    D_800B71B0 |= 0x10000;
    return 1;
}

/* Steps the loader through the states of D_800B71C4 once the hardware status
   is 2, one state per call, advancing 0 to 1 to 2 to 3: state 3 copies 60
   bytes from D_800B71C8 + 0x10 to the destination, rewrites the entry's
   length field and returns 1, back at state 0. Returns 0 in every other
   case. */
int func_80069558(int idx, Blob *dest) {
    int st = CdSync(1, 0);
    unsigned int *p;
    int r;
    if (st != 2) {
        return 0;
    }
    switch (D_800B71C4) {
    case 0:
        p = func_8006804C(0, idx);
        while (CdControl(2, (unsigned char *)(p + 1), 0) == 0) {
            puts(D_80018ED0);
        }
        D_800B71C4 = 1;
        return 0;
    case 1:
        while (CdRead(1, D_800B71C8, 0x80) == 0) {
            puts(D_80018EE0);
        }
        D_800B71C4 = 2;
        return 0;
    case 2:
        r = CdReadSync(1, 0);
        if (r < 0) {
            puts(D_80018EF0);
            D_800B71C4 = 0;
            return 0;
        }
        if (r == 0) {
            D_800B71C4 = 3;
        }
        return 0;
    case 3:
        *dest = *(Blob *)(D_800B71C8 + 0x10);
        p = func_8006804C(0, idx);
        p[0] = (p[0] & 0xF0000000) | ((p[0] & 0xFFFFFFF) - 0x200 & 0xFFFFFFF);
        CdIntToPos(CdPosToInt((unsigned char *)((int) (p + 1))) + 1, (unsigned char *)(p + 1));
        D_800B71C4 = 0;
        return 1;
    }
    return 0;
}

void func_80069750(void)
{
    if (func_80068A28() == 2) {
        if (D_800B71B0 < 0) {
            D_800B71B4 = 1;
        } else if (D_800B71B0 & 0x40000000) {
            D_800B71B4 = 2;
        }
    } else {
        if (D_800B71B0 < 0 && (D_800B71B0 & 0x0FFFFFFF) == 0 &&
            D_800B71B4 == 1) {
            switch ((unsigned)D_800B71BC) {
            case 2:
                if ((unsigned)(D_800B7A84 + 1) >= (unsigned)D_800B7A70) {
                    D_800B71B4 = 0;
                    break;
                }
                ++D_800B7A84;
                D_800B71B0 |= 1;
                break;
            case 3:
                ++D_800B7A84;
                D_800B7A84 = (unsigned)D_800B7A84 % (unsigned)D_800B7A70;
            case 1:
            case 0x81:
                D_800B71B0 |= 1;
                break;
            case 0:
            case 0x80:
            default:
                D_800B71B4 = 0;
                break;
            }
        } else if ((D_800B71B0 & 0x40000000) != 0 &&
                   (D_800B71B0 & 0x0FFFFFFF) == 0 &&
                   D_800B71B4 == 2) {
            if (D_800B7A9C + 1 >= D_800B7A70) {
                D_800B71B4 = 0;
                if (D_800B7A98)
                    ((void (*)(void))D_800B7A98)();
            } else {
                ++D_800B7A9C;
                D_800B71B0 |= 0x10000;
                D_800B71B4 = 2;
            }
        }
    }

    if ((D_800B71B0 & 0x0FFFFFFF) != 0) {
        if (D_800B71B0 < 0) {
            if (D_800B71B0 & 4) {
                if (func_80068CA8(*(short *)&D_800B7A78,
                                  *(short *)&D_800B71C0))
                    D_800B71B0 &= ~4;
            } else if (D_800B71B0 & 8) {
                if (func_80068A94((Request *)&((int *)D_800B9498)[D_800B7A84 * 3]))
                    D_800B71B0 &= ~8;
            } else if (D_800B71B0 & 2) {
                if (func_80068944())
                    D_800B71B0 &= ~2;
            } else if (D_800B71B0 & 1) {
                func_80068D90(*(short *)&D_800B71B8);
                if (func_80068724(&((int *)D_800B9498)[D_800B7A84 * 3])) {
                    D_800B71BC = D_800B7A7C;
                    D_800B71B0 &= ~1;
                }
            }
        } else {
            if (D_800B71B0 & 0x40000000) {
                if (D_800B71B0 & 2) {
                    if (func_80068944()) {
                        D_800B7A9C = D_800B7A70 - 1;
                        D_800B71B0 &= ~2;
                    }
                } else if (D_800B71B0 & 0x10000) {
                    if (func_80068724(&((int *)D_800B9498)[D_800B7A9C * 3]))
                        D_800B71B0 &= ~0x10000;
                }
            }
        }
    }
}
