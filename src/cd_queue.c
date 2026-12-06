#include "common.h"
#include "structs.h"
#include "variables.h"

extern int CdSync(int a, int b);
extern int CdPosToInt(int a);
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
extern void puts(char *s);
extern int CdRead(int a, int b, int c);
extern int CdReadSync(int a, int b);
extern int CdIntToPos(int a, void *b);
extern int *filetab_entry(int a, int b);
extern void SystemError(int a, int b);
extern void ChangeTh(int a);
extern void exit(int a) __attribute__((noreturn));


/* The loader's table of up to 60 entry records. */
extern void cdq_sort(CdldRequest **v, int left, int right);


extern int cdld_start(CdldRequest *q);
extern int cdld_stop(void);
extern int cdld_poll(void);
extern int cdld_set_channel(CdldRequest *r);
extern int cdvol_fade(short a, short b);
extern void cdvol_set_start(short level);

/* cd_queue's .bss, 0x801DED18-0x801DF7E8: a sector buffer, which
   cdq_sector_buf points to, and the loader's table of up to 60 entry
   records. */
static char cdq_sector[0x800];
static CdldRequest cdq_list[60];

/* cd_queue's .sdata, 0x801DEBF8-0x801DEC14. */
volatile int cdq_flags = 0;
volatile int cdq_state = 0;
/* Written as words, and read as a signed halfword (the low half) by
   cdq_update, as are cdq_fade_step and cdq_fade_target. */
int cdq_start_level = 0x1000;
int cdq_end_action = 0;
int cdq_fade_step = 0x40;
unsigned cdq_exec_stage = 0;
int cdq_sector_buf = (int)cdq_sector;

/* cd_queue's .sbss, 0x801DEC58-0x801DEC88: its statics, in this order. The
   volatile ones are updated by the CD callbacks, as in cd_loader. */
static int cdq_count;
static int cdq_unused0; /* FAKE(pad): four cleared bytes no code reaches; purpose unknown */
static int cdq_fade_target;
static int cdq_next_end_action;
static int cdq_unused1; /* FAKE(pad): four cleared bytes no code reaches; purpose unknown */
static volatile int cdq_stream_index;
static int cdq_area_base;
static int cdq_area_top;
static int cdq_area_limit;
static int cdq_area_bottom;
static int cdq_load_callback;
static volatile int cdq_load_index;

int cdq_get_state(void) {
    return cdq_state;
}

/* Accepts a loader request by mode, only while cdq_flags is negative:
   mode 0 stores the two values, the second only if it is 1 to 0x1000; modes
   1 to 4 set flags in cdq_flags, and 2 to 4 only when cdq_state is 1;
   mode 3 records the entry filetab_entry returns in cdq_list. Returns 1 if
   the request was taken, 0 otherwise. */
int cdq_stream_ctl(int mode, int a, int b) {
    int *r;
    if (cdq_flags >= 0) {
        return 0;
    }
    switch (mode) {
    case 0:
        cdq_start_level = a;
        if ((unsigned int)(b - 1) < 0x1000) {
            cdq_fade_step = b;
        }
        break;
    case 1:
        cdq_stream_index = b;
        cdq_end_action = 0x81;
        cdq_flags |= 1;
        cdq_next_end_action = a;
        if (cdq_state == 1) {
            cdq_flags |= 2;
            cdq_fade_target = 0;
            cdq_flags |= 4;
        }
        break;
    case 2:
        if (cdq_state != 1) {
            return 0;
        }
        cdq_end_action = 0x80;
        cdq_fade_target = 0;
        cdq_flags |= 2;
        cdq_flags &= ~1;
        if (a == 0) {
            cdq_flags |= 4;
        }
        break;
    case 3:
        if (cdq_state != 1) {
            return 0;
        }
        r = filetab_entry(1, a);
        ((int *)cdq_list)[cdq_stream_index * 3] = (int) r; /* FAKE(expr): word-indexed; LIST[i].entry = r is three instructions longer */
        if (r == 0) {
            return 0;
        }
        cdq_flags |= 8;
        break;
    case 4:
        if (cdq_state != 1) {
            return 0;
        }
        cdq_fade_target = a;
        cdq_flags |= 4;
        break;
    default:
        return 0;
    }
    return 1;
}

/* Looks up up to 60 entries by id with filetab_entry into cdq_list,
   marking each record's second word 1. Returns 0 if busy, given more than
   60 ids or an id is not found, else 1, with the count in cdq_count and the
   top bits of cdq_flags set to 8. */
int cdq_set_stream_list(int *ids, unsigned int n) {
    unsigned int i;
    int *r;

    if (cdq_state != 0 || n > 60) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        r = filetab_entry(1, *ids++);
        ((int *)cdq_list)[i * 3] = (int) r; /* FAKE(expr): word-indexed; LIST[i].entry = r is three instructions longer */
        if (r == 0) {
            return 0;
        }
        cdq_list[i].mode = 1;
    }
    cdq_count = n;
    cdq_flags &= 0x0FFFFFFF;
    cdq_flags |= 0x80000000;
    return 1;
}

/* Returns cdq_stream_index while cdq_flags is negative and cdq_state is 1,
   otherwise -1. */
int cdq_get_stream_index(void)
{
    if (cdq_flags < 0) {
        if (cdq_state == 1)
            return cdq_stream_index;
        return -1;
    }
    return -1;
}

void cdq_set_load_area(int x, int y, unsigned int w, unsigned int h) {
    cdq_area_base = x;
    cdq_area_top = y;
    cdq_area_limit = x + (w >> 2) * 4;
    cdq_area_bottom = y - (h >> 2) * 4;
    cdq_flags &= 0x0FFFFFFF;
    cdq_flags |= 0x40000000;
}

/* cdq_sort's two helpers; Japan's Rev 1 has them as functions of their own,
   the other releases inline them. */
#ifdef REGION_JPN1
#define CDQ_HELPER
#define compare_records func_801D052C
#define swap_records func_801D0570
#else
#define CDQ_HELPER static inline
#endif

/* Compares two records by the disc position stored 4 bytes into each
   record's entry. */
CDQ_HELPER int compare_records(CdldRequest *a, CdldRequest *b) {
    return CdPosToInt((int)(a->entry + 1)) - CdPosToInt((int)(b->entry + 1));
}

/* Swaps the record pointers v[i] and v[j]. */
CDQ_HELPER void swap_records(CdldRequest **v, int i, int j) {
    CdldRequest *t = v[i];
    v[i] = v[j];
    v[j] = t;
}

/* Sorts the record pointers v[left..right] by the disc position stored 4
   bytes into each record's entry (quicksort, middle element as pivot). */
void cdq_sort(CdldRequest **v, int left, int right) {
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
    cdq_sort(v, left, last - 1);
    cdq_sort(v, last + 1, right);
}

/* Places up to 60 entries: for each id, looks up its entry with
   filetab_entry and allocates its length, rounded up to 2048-byte units,
   upwards from cdq_area_base (type 0) or downwards from cdq_area_top (type 1),
   stopping with "Not enough mem" when either crosses cdq_area_limit. Each id is
   replaced by its position. The record pointers go to cdq_sort with
   the range 0 to count - 1, and the records are then copied through them to
   cdq_list. Returns 0 if busy or given more than 60 ids, else 1. */
int cdq_load_list(int *ids, unsigned int n, int arg) {
    int *p;
    CdldRequest rec[60];
    CdldRequest *ptrs[60];
    unsigned int i;
    int *e;
    unsigned int v;
    unsigned int len;
    unsigned int pos;
    unsigned int x;
    unsigned int y;

    if (!(cdq_flags & 0x40000000) && cdq_state != 0) {
        return 0;
    }
    if (n >= 61) {
        return 0;
    }
    p = ids;
    x = cdq_area_base;
    y = cdq_area_top;
    for (i = 0; i < n; i++, p++) {
        ptrs[i] = &rec[i];
        e = filetab_entry(0, *p);
        rec[i].entry = (unsigned int *)e;
        v = *e;
        len = (((v & 0x0FFFFFFF) * 4 - 1) >> 11) + 1;
        switch (v >> 28) {
        case 0:
            pos = x;
            x = pos + (len << 11);
            if (x >= cdq_area_limit) {
                puts("Not enough mem");
                SystemError(0x43, 0xC);
                ChangeTh(0);
                exit(0);
            }
            break;
        case 1:
            pos = y - (len << 11);
            y = pos;
            if (pos < cdq_area_limit) {
                puts("Not enough mem");
                SystemError(0x43, 0xC);
                ChangeTh(0);
                exit(0);
            }
            break;
        }
        rec[i].mode = 0;
        rec[i].dest = pos;
        *p = pos;
    }
    cdq_sort(ptrs, 0, n - 1);
    for (i = 0; i < n; i++) {
        cdq_list[i] = *ptrs[i];
    }
    cdq_load_index = 0;
    cdq_count = n;
    cdq_load_callback = arg;
    cdq_flags |= 0x10000;
    return 1;
}

void cdq_stop(void) {
    if (cdq_flags < 0) {
        cdq_end_action = 0x80;
        cdq_fade_target = 0;
        cdq_flags &= ~1;
    }
    cdq_load_callback = 0;
    cdq_flags |= 2;
}

/* Starts a request when the loader is free: records a three-word descriptor
   (the entry from filetab_entry, zero, and the third word of the second
   argument) and flags the loader busy. Returns 1 if started, 0 if not. */
int cdq_load_entry(int idx, int *src, int arg) {
    CdldRequest t;
    if (cdq_state != 0) {
        return 0;
    }
    t.entry = (unsigned int *)filetab_entry(0, idx);
    t.mode = 0;
    t.dest = src[2];
    cdq_count = 1;
    cdq_load_index = 0;
    cdq_load_callback = arg;
    cdq_flags &= 0x0FFFFFFF;
    cdq_list[0] = t;
    cdq_flags |= 0x40000000;
    cdq_flags |= 0x10000;
    return 1;
}

/* Steps the loader through the states of cdq_exec_stage once the hardware status
   is 2, one state per call, advancing 0 to 1 to 2 to 3: state 3 copies 60
   bytes from cdq_sector_buf + 0x10 to the destination, rewrites the entry's
   length field and returns 1, back at state 0. Returns 0 in every other
   case. */
int cdq_read_exec_header(int idx, Blob *dest) {
    int st = CdSync(1, 0);
    unsigned int *p;
    int r;
    if (st != 2) {
        return 0;
    }
    switch (cdq_exec_stage) {
    case 0:
        p = filetab_entry(0, idx);
        while (CdControl(2, (unsigned char *)(p + 1), 0) == 0) {
            puts("CdlSetloc Falut");
        }
        cdq_exec_stage = 1;
        return 0;
    case 1:
        while (CdRead(1, cdq_sector_buf, 0x80) == 0) {
            puts("CdRead Falut");
        }
        cdq_exec_stage = 2;
        return 0;
    case 2:
        r = CdReadSync(1, 0);
        if (r < 0) {
            puts("Read Error .. retry");
            cdq_exec_stage = 0;
            return 0;
        }
        if (r == 0) {
            cdq_exec_stage = 3;
        }
        return 0;
    case 3:
        *dest = *(Blob *)(cdq_sector_buf + 0x10);
        p = filetab_entry(0, idx);
        p[0] = (p[0] & 0xF0000000) | ((p[0] & 0xFFFFFFF) - 0x200 & 0xFFFFFFF);
        CdIntToPos(CdPosToInt((int) (p + 1)) + 1, p + 1);
        cdq_exec_stage = 0;
        return 1;
    }
    return 0;
}

void cdq_update(void)
{
    if (cdld_poll() == 2) {
        if (cdq_flags < 0) {
            cdq_state = 1;
        } else if (cdq_flags & 0x40000000) {
            cdq_state = 2;
        }
    } else {
        if (cdq_flags < 0 && (cdq_flags & 0x0FFFFFFF) == 0 &&
            cdq_state == 1) {
            switch ((unsigned)cdq_end_action) {
            case 2:
                if ((unsigned)(cdq_stream_index + 1) >= (unsigned)cdq_count) {
                    cdq_state = 0;
                    break;
                }
                ++cdq_stream_index;
                cdq_flags |= 1;
                break;
            case 3:
                ++cdq_stream_index;
                cdq_stream_index = (unsigned)cdq_stream_index % (unsigned)cdq_count;
            case 1:
            case 0x81:
                cdq_flags |= 1;
                break;
            case 0:
            case 0x80:
            default:
                cdq_state = 0;
                break;
            }
        } else if ((cdq_flags & 0x40000000) != 0 &&
                   (cdq_flags & 0x0FFFFFFF) == 0 &&
                   cdq_state == 2) {
            if (cdq_load_index + 1 >= cdq_count) {
                cdq_state = 0;
                if (cdq_load_callback)
                    ((void (*)(void))cdq_load_callback)();
            } else {
                ++cdq_load_index;
                cdq_flags |= 0x10000;
                cdq_state = 2;
            }
        }
    }

    if ((cdq_flags & 0x0FFFFFFF) != 0) {
        if (cdq_flags < 0) {
            if (cdq_flags & 4) {
                if (cdvol_fade(*(short *)&cdq_fade_target,
                                  *(short *)&cdq_fade_step))
                    cdq_flags &= ~4;
            } else if (cdq_flags & 8) {
                if (cdld_set_channel(&cdq_list[cdq_stream_index]))
                    cdq_flags &= ~8;
            } else if (cdq_flags & 2) {
                if (cdld_stop())
                    cdq_flags &= ~2;
            } else if (cdq_flags & 1) {
                cdvol_set_start(*(short *)&cdq_start_level);
                if (cdld_start(&cdq_list[cdq_stream_index])) {
                    cdq_end_action = cdq_next_end_action;
                    cdq_flags &= ~1;
                }
            }
        } else {
            if (cdq_flags & 0x40000000) {
                if (cdq_flags & 2) {
                    if (cdld_stop()) {
                        cdq_load_index = cdq_count - 1;
                        cdq_flags &= ~2;
                    }
                } else if (cdq_flags & 0x10000) {
                    if (cdld_start(&cdq_list[cdq_load_index]))
                        cdq_flags &= ~0x10000;
                }
            }
        }
    }
}
