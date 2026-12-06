#ifndef PSYQ_LIBETC_H
#define PSYQ_LIBETC_H

#include "types.h"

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

/* Prototypes, as the SDK declares them. */
extern int CheckCallback(void);
extern int GetVideoMode(void);
extern void PadInit(int mode);
extern u_int PadRead(int id);
extern void PadStop(void);
extern int ResetCallback(void);
extern int RestartCallback(void);
extern int SetVideoMode(int mode);
extern int StopCallback(void);
extern int VSync(int mode);
extern int VSyncCallback(void (*f)(void));

#endif /* PSYQ_LIBETC_H */
