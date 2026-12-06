#ifndef PSYQ_LIBETC_H
#define PSYQ_LIBETC_H

/* libetc's types. */

/* libetc's interrupt state (INTR.OBJ). */
typedef struct {
    unsigned short started;
    unsigned short inInterrupt;
    void (*handlers[11])(void);
    unsigned short enMask;
    unsigned short saveMask;
    int savePcr;
    int jmpbuf[12];
    int stack[1024];
} IntrEnv;

#endif /* PSYQ_LIBETC_H */
