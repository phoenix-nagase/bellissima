#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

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

/* The CD-ROM interrupt handler's reader (the SDK's getintr): acknowledges the
   pending interrupt, reads up to eight result bytes, updates the drive status
   and the three status bytes in D_80181024, copies the result to the sync,
   ready or end-of-data buffers and returns which callbacks are due: 1 an
   acknowledge with more to come, 2 sync, 4 ready, 6 both; 0 when nothing
   was pending. */
int getintr(void) {
    volatile unsigned char intr;
    volatile unsigned char res[8];
    int i;
    int j;
    int err;

    *D_8018100C = 1;
    intr = *D_80181018 & 7;
    err = 0;
    if (intr == 0) {
        return 0;
    }
    while (intr != (*D_80181018 & 7)) {
        intr = *D_80181018 & 7;
    }
    for (i = 0; i < 8; i++) {
        if ((*D_8018100C & 0x20) == 0) {
            break;
        }
        res[i] = *D_80181010;
    }
    for (j = i; j < 8; j++) {
        res[j] = 0;
    }
    *D_8018100C = 1;
    *D_80181018 = 7;
    *D_80181014 = 7;
    if (intr != 3 || D_80180F0C[D_80180D69] != 0) {
        if (!(D_80180D58.word & 0x10) && (res[0] & 0x10)) {
            D_80180D60++;
        }
        D_80180D58.word = res[0];
        D_80180D5C = res[1];
        err = D_80180D58.word & 0x1D;
    }
    if (intr == 5) {
        if (D_80180D54 > 0) {
            printf("DiskError: ");
        }
        if (D_80180D54 > 0) {
            printf("com=%s,code=(%02x:%02x)\n", D_80180D6C[D_80180D69],
                          D_80180D58.word, D_80180D5C);
        }
    }
    switch (intr) {
    case 3:
        if (err) {
            D_80181024[0] = 5;
            COPY8((unsigned char *)&D_801E9208, res);
            return 2;
        }
        if (D_80180E0C[D_80180D69]) {
            D_80181024[0] = 3;
            COPY8((unsigned char *)&D_801E9208, res);
            return 1;
        }
        D_80181024[0] = 2;
        COPY8((unsigned char *)&D_801E9208, res);
        return 2;
    case 2:
        D_80181024[0] = err ? 5 : 2;
        COPY8((unsigned char *)&D_801E9208, res);
        return 2;
    case 1:
        if (err && i == 1) {
            err = 0;
        }
        D_80181024[1] = err ? 5 : 1;
        COPY8((unsigned char *)&D_801E9210, res);
        *D_8018100C = 0;
        *D_80181018 = 0;
        return 4;
    case 4:
        D_80181024[1] = D_80181024[2] = 4;
        COPY8(D_801E9218, res);
        COPY8((unsigned char *)&D_801E9210, res);
        return 4;
    case 5:
        D_80181024[0] = D_80181024[1] = 5;
        COPY8((unsigned char *)&D_801E9208, res);
        COPY8((unsigned char *)&D_801E9210, res);
        return 6;
    default:
        puts("CDROM: unknown intr");
        printf("(%d)\n", intr);
        return 0;
    }
}
