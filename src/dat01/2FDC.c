#include "common.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

int func_80162FDC(void) {
    return D_80182A48;
}

/* Accepts a loader request by mode, only while D_80182A44 is negative:
   mode 0 stores the two values, the second only if it is 1 to 0x1000; modes
   1 to 4 set flags in D_80182A44, and 2 to 4 only when D_80182A48 is 1;
   mode 3 records the entry func_80161F48 returns in D_801E8D50. Returns 1 if
   the request was taken, 0 otherwise. */
int func_80162FE8(int mode, int a, int b) {
    int *r;
    if (D_80182A44 >= 0) {
        return 0;
    }
    switch (mode) {
    case 0:
        D_80182A4C = a;
        if ((unsigned int)(b - 1) < 0x1000) {
            D_80182A54 = b;
        }
        break;
    case 1:
        D_80182AB4 = b;
        D_80182A50 = 0x81;
        D_80182A44 |= 1;
        D_80182AAC = a;
        if (D_80182A48 == 1) {
            D_80182A44 |= 2;
            D_80182AA8 = 0;
            D_80182A44 |= 4;
        }
        break;
    case 2:
        if (D_80182A48 != 1) {
            return 0;
        }
        D_80182A50 = 0x80;
        D_80182AA8 = 0;
        D_80182A44 |= 2;
        D_80182A44 &= ~1;
        if (a == 0) {
            D_80182A44 |= 4;
        }
        break;
    case 3:
        if (D_80182A48 != 1) {
            return 0;
        }
        r = func_80161F48(1, a);
        ((int *)D_801E8D50)[D_80182AB4 * 3] = (int) r;
        if (r == 0) {
            return 0;
        }
        D_80182A44 |= 8;
        break;
    case 4:
        if (D_80182A48 != 1) {
            return 0;
        }
        D_80182AA8 = a;
        D_80182A44 |= 4;
        break;
    default:
        return 0;
    }
    return 1;
}

/* Looks up up to 60 entries by id with func_80161F48 into D_801E8D50,
   marking each record's second word 1. Returns 0 if busy, given more than
   60 ids or an id is not found, else 1. The boot module's func_801CF00C is
   the same. */
int func_80163168(int *ids, unsigned int n) {
    unsigned int i;
    int *r;

    if (D_80182A48 != 0 || n > 60) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        r = func_80161F48(1, *ids++);
        ((int *)D_801E8D50)[i * 3] = (int)r;
        if (r == 0) {
            return 0;
        }
        D_801E8D50[i].b = 1;
    }
    D_80182AA0 = n;
    D_80182A44 &= 0x0FFFFFFF;
    D_80182A44 |= 0x80000000;
    return 1;
}

/* Returns D_80182AB4 while D_80182A44 is negative and D_80182A48 is 1,
   otherwise -1. The boot module's func_801CF0F4 is the same. */
int func_80163250(void)
{
    if (D_80182A44 < 0) {
        if (D_80182A48 == 1)
            return D_80182AB4;
        return -1;
    }
    return -1;
}

void func_8016327C(int x, int y, unsigned int w, unsigned int h) {
    D_80182AB8 = x;
    D_80182ABC = y;
    D_80182AC0 = x + (w >> 2) * 4;
    D_80182AC4 = y - (h >> 2) * 4;
    D_80182A44 &= 0x0FFFFFFF;
    D_80182A44 |= 0x40000000;
}

static inline void swap_records(Triple **v, int i, int j) {
    Triple *t = v[i];
    v[i] = v[j];
    v[j] = t;
}

static inline int compare_records(Triple *a, Triple *b) {
    return CdPosToInt((unsigned char *)(a->a + 4)) - CdPosToInt((unsigned char *)(b->a + 4));
}

/* Sorts the record pointers v[left..right] by the disc position stored 4
   bytes into each record's entry (quicksort, middle element as pivot). */
void func_801632D0(Triple **v, int left, int right) {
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
    func_801632D0(v, left, last - 1);
    func_801632D0(v, last + 1, right);
}

/* Places up to 60 entries: for each id, looks up its entry with
   func_80161F48 and allocates its length, rounded up to 2048-byte units,
   upwards from D_80182AB8 (type 0) or downwards from D_80182ABC (type 1),
   stopping with "Not enough mem" when either crosses D_80182AC0. Each id is
   replaced by its position. The record pointers go to func_801632D0 with
   the range 0 to count - 1, and the records are then copied through them to
   D_801E8D50. Returns 0 if busy or given more than 60 ids, else 1. */
int func_80163430(int *ids, unsigned int n, int arg) {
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

    if (!(D_80182A44 & 0x40000000) && D_80182A48 != 0) {
        return 0;
    }
    if (n >= 61) {
        return 0;
    }
    p = ids;
    x = D_80182AB8;
    y = D_80182ABC;
    for (i = 0; i < n; i++, p++) {
        ptrs[i] = &rec[i];
        e = func_80161F48(0, *p);
        rec[i].a = (int) e;
        v = *e;
        len = (((v & 0x0FFFFFFF) * 4 - 1) >> 11) + 1;
        switch (v >> 28) {
        case 0:
            pos = x;
            x = pos + (len << 11);
            if (x >= D_80182AC0) {
                puts(D_801600AC);
                SystemError(0x43, 0xC);
                ChangeTh(0);
                exit(0);
            }
            break;
        case 1:
            pos = y - (len << 11);
            y = pos;
            if (pos < D_80182AC0) {
                puts(D_801600AC);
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
    func_801632D0(ptrs, 0, n - 1);
    for (i = 0; i < n; i++) {
        ((Triple *) D_801E8D50)[i] = *ptrs[i];
    }
    D_80182ACC = 0;
    D_80182AA0 = n;
    D_80182AC8 = arg;
    D_80182A44 |= 0x10000;
    return 1;
}

void func_80163658(void) {
    if (D_80182A44 < 0) {
        D_80182A50 = 0x80;
        D_80182AA8 = 0;
        D_80182A44 &= ~1;
    }
    D_80182AC8 = 0;
    D_80182A44 |= 2;
}

/* Starts a request when the loader is free: records a three-word descriptor
   (the entry from func_80161F48, zero, and the third word of the second
   argument) and flags the loader busy. Returns 1 if started, 0 if not. */
int func_80163698(int idx, int *src, int arg) {
    Triple t;
    if (D_80182A48 != 0) {
        return 0;
    }
    t.a = (int) func_80161F48(0, idx);
    t.b = 0;
    t.c = src[2];
    D_80182AA0 = 1;
    D_80182ACC = 0;
    D_80182AC8 = arg;
    D_80182A44 &= 0x0FFFFFFF;
    *(Triple *) D_801E8D50 = t;
    D_80182A44 |= 0x40000000;
    D_80182A44 |= 0x10000;
    return 1;
}

/* Steps the loader through the states of D_80182A58 once the hardware status
   is 2, one state per call, advancing 0 to 1 to 2 to 3: state 3 copies 60
   bytes from D_80182A5C + 0x10 to the destination, rewrites the entry's
   length field and returns 1, back at state 0. Returns 0 in every other
   case. */
int func_80163760(int idx, Blob *dest) {
    int st = CdSync(1, 0);
    unsigned int *p;
    int r;
    if (st != 2) {
        return 0;
    }
    switch (D_80182A58) {
    case 0:
        p = func_80161F48(0, idx);
        while (CdControl(2, (unsigned char *)(p + 1), 0) == 0) {
            puts(D_801600BC);
        }
        D_80182A58 = 1;
        return 0;
    case 1:
        while (CdRead(1, D_80182A5C, 0x80) == 0) {
            puts(D_801600CC);
        }
        D_80182A58 = 2;
        return 0;
    case 2:
        r = CdReadSync(1, 0);
        if (r < 0) {
            puts(D_801600DC);
            D_80182A58 = 0;
            return 0;
        }
        if (r == 0) {
            D_80182A58 = 3;
        }
        return 0;
    case 3:
        *dest = *(Blob *)(D_80182A5C + 0x10);
        p = func_80161F48(0, idx);
        p[0] = (p[0] & 0xF0000000) | ((p[0] & 0xFFFFFFF) - 0x200 & 0xFFFFFFF);
        CdIntToPos(CdPosToInt((unsigned char *) (p + 1)) + 1, (unsigned char *)(p + 1));
        D_80182A58 = 0;
        return 1;
    }
    return 0;
}

void func_80163958(void)
{
    if (func_801627B8() == 2) {
        if (D_80182A44 < 0) {
            D_80182A48 = 1;
        } else if (D_80182A44 & 0x40000000) {
            D_80182A48 = 2;
        }
    } else {
        if (D_80182A44 < 0 && (D_80182A44 & 0x0FFFFFFF) == 0 &&
            D_80182A48 == 1) {
            switch ((unsigned)D_80182A50) {
            case 2:
                if ((unsigned)(D_80182AB4 + 1) >= (unsigned)D_80182AA0) {
                    D_80182A48 = 0;
                    break;
                }
                ++D_80182AB4;
                D_80182A44 |= 1;
                break;
            case 3:
                ++D_80182AB4;
                D_80182AB4 = (unsigned)D_80182AB4 % (unsigned)D_80182AA0;
            case 1:
            case 0x81:
                D_80182A44 |= 1;
                break;
            case 0:
            case 0x80:
            default:
                D_80182A48 = 0;
                break;
            }
        } else if ((D_80182A44 & 0x40000000) != 0 &&
                   (D_80182A44 & 0x0FFFFFFF) == 0 &&
                   D_80182A48 == 2) {
            if (D_80182ACC + 1 >= D_80182AA0) {
                D_80182A48 = 0;
                if (D_80182AC8)
                    ((void (*)(void))D_80182AC8)();
            } else {
                ++D_80182ACC;
                D_80182A44 |= 0x10000;
                D_80182A48 = 2;
            }
        }
    }

    if ((D_80182A44 & 0x0FFFFFFF) != 0) {
        if (D_80182A44 < 0) {
            if (D_80182A44 & 4) {
                if (func_80162A38(*(short *)&D_80182AA8,
                                  *(short *)&D_80182A54))
                    D_80182A44 &= ~4;
            } else if (D_80182A44 & 8) {
                if (func_80162824((Request *)&((int *)D_801E8D50)[D_80182AB4 * 3]))
                    D_80182A44 &= ~8;
            } else if (D_80182A44 & 2) {
                if (func_801626D4())
                    D_80182A44 &= ~2;
            } else if (D_80182A44 & 1) {
                func_80162E98(*(short *)&D_80182A4C);
                if (func_801624B4(&((int *)D_801E8D50)[D_80182AB4 * 3])) {
                    D_80182A50 = D_80182AAC;
                    D_80182A44 &= ~1;
                }
            }
        } else {
            if (D_80182A44 & 0x40000000) {
                if (D_80182A44 & 2) {
                    if (func_801626D4()) {
                        D_80182ACC = D_80182AA0 - 1;
                        D_80182A44 &= ~2;
                    }
                } else if (D_80182A44 & 0x10000) {
                    if (func_801624B4(&((int *)D_801E8D50)[D_80182ACC * 3]))
                        D_80182A44 &= ~0x10000;
                }
            }
        }
    }
}
