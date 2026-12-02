#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* As in src/10290.c. */
#define COPY8(dst, src)                             \
    {                                               \
        unsigned char *d = (dst);                   \
        unsigned char *s = (unsigned char *) (src); \
        int n;                                      \
        if (d) {                                    \
            n = 8;                                  \
            while (n--) {                           \
                *d++ = *s++;                        \
            }                                       \
        }                                           \
    }

#define CAT_(a, b) a##b
#define CTC2_3(r, g, b) CAT_(__as, m__) volatile ("ctc2 %0,$13\n\tctc2 %1,$14\n\tctc2 %2,$15" : : "r"(r), "r"(g), "r"(b))
#define _CAT(a, b) a##b
#define _EMIT(x) _CAT(__a,sm__) volatile (x)
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
/* Binary to BCD, as in src/A014.c. */
#define itob(v) ((v) / 10 * 16 + (v) % 10)

/* The CD-ROM interrupt handler's reader (the SDK's getintr): acknowledges the
   pending interrupt, reads up to eight result bytes, updates the drive status
   and the three status bytes in D_800B55B8, copies the result to the sync,
   ready or end-of-data buffers and returns which callbacks are due: 1 an
   acknowledge with more to come, 2 sync, 4 ready, 6 both; 0 when nothing
   was pending. */
int getintr(void) {
    volatile unsigned char intr;
    volatile unsigned char res[8];
    int i;
    int j;
    int err;

    *D_800B55A0 = 1;
    intr = *D_800B55AC & 7;
    err = 0;
    if (intr == 0) {
        return 0;
    }
    while (intr != (*D_800B55AC & 7)) {
        intr = *D_800B55AC & 7;
    }
    for (i = 0; i < 8; i++) {
        if ((*D_800B55A0 & 0x20) == 0) {
            break;
        }
        res[i] = *D_800B55A4;
    }
    for (j = i; j < 8; j++) {
        res[j] = 0;
    }
    *D_800B55A0 = 1;
    *D_800B55AC = 7;
    *D_800B55A8 = 7;
    if (intr != 3 || D_800B54A0[D_800B52FD] != 0) {
        if (!(D_800B52EC.word & 0x10) && (res[0] & 0x10)) {
            D_800B52F4++;
        }
        D_800B52EC.word = res[0];
        D_800B52F0 = res[1];
        err = D_800B52EC.word & 0x1D;
    }
    if (intr == 5) {
        if (D_800B52E8 > 0) {
            printf("DiskError: ");
        }
        if (D_800B52E8 > 0) {
            printf("com=%s,code=(%02x:%02x)\n", D_800B5300[D_800B52FD],
                          D_800B52EC.word, D_800B52F0);
        }
    }
    switch (intr) {
    case 3:
        if (err) {
            D_800B55B8[0] = 5;
            COPY8(D_800B9A98, res);
            return 2;
        }
        if (D_800B53A0[D_800B52FD]) {
            D_800B55B8[0] = 3;
            COPY8(D_800B9A98, res);
            return 1;
        }
        D_800B55B8[0] = 2;
        COPY8(D_800B9A98, res);
        return 2;
    case 2:
        D_800B55B8[0] = err ? 5 : 2;
        COPY8(D_800B9A98, res);
        return 2;
    case 1:
        if (err && i == 1) {
            err = 0;
        }
        D_800B55B8[1] = err ? 5 : 1;
        COPY8(D_800B9AA0, res);
        *D_800B55A0 = 0;
        *D_800B55AC = 0;
        return 4;
    case 4:
        D_800B55B8[1] = D_800B55B8[2] = 4;
        COPY8(D_800B9AA8, res);
        COPY8(D_800B9AA0, res);
        return 4;
    case 5:
        D_800B55B8[0] = D_800B55B8[1] = 5;
        COPY8(D_800B9A98, res);
        COPY8(D_800B9AA0, res);
        return 6;
    default:
        puts("CDROM: unknown intr");
        printf("(%d)\n", intr);
        return 0;
    }
}
