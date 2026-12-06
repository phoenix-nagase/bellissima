#ifndef PSYQ_LIBCD_H
#define PSYQ_LIBCD_H

#include "types.h"

/* libcd's types, as the CD library's objects use them. */

/* A callback on a command's completion: the interrupt's status and the
   result bytes. */
typedef void (*CdlCB)(u_char, u_char *);

/* libcd's CdlLOC and CdlFILE (ISO9660.OBJ's directory cache). */
typedef struct {
    u_char minute;
    u_char second;
    u_char sector;
    u_char track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u_long size;
    char name[16];
} CdlFILE;

/* libcd's CdlATV: the CD audio mixing volumes CdMix takes, left to left,
   left to right, right to right and right to left. */
typedef struct {
    u_char val0;
    u_char val1;
    u_char val2;
    u_char val3;
} CdlATV;

/* libcd's timeout alarm (BIOS.OBJ): the VSync count to give up at, a
   polling count, and the name of the waiting function. */
typedef struct CdAlarm {
    int time;
    int count;
    char *name;
} CdAlarm;

/* libcd's CdRead state (CDREAD.OBJ): sectors requested, destination,
   current address, mode, sector size in words, sectors left, last and
   first VSync, current sector, and the callbacks CdRead replaced. */
typedef struct CdReadState {
    volatile int nsector;
    volatile int addr;
    volatile int buf;
    volatile int mode;
    volatile int sectsize;
    volatile int remain;
    volatile int ltime;
    int start;
    volatile int pos;
    volatile int oldsync;
    volatile int oldready;
} CdReadState;

/* Prototypes, as the SDK declares them. */
extern char *CdComstr(u_char com);
extern int CdControl(u_char com, u_char *param, u_char *result);
extern int CdControlB(u_char com, u_char *param, u_char *result);
extern int CdControlF(u_char com, u_char *param);
extern int CdDataSync(int mode);
extern void CdFlush(void);
extern int CdGetSector(void *madr, int size);
extern int CdInit(void);
extern CdlLOC *CdIntToPos(int i, CdlLOC *p);
extern char *CdIntstr(u_char intr);
extern int CdLastCom(void);
extern CdlLOC *CdLastPos(void);
extern int CdMix(CdlATV *vol);
extern int CdMode(void);
extern int CdPosToInt(CdlLOC *p);
extern int CdRead(int sectors, u_long *buf, int mode);
extern int CdRead2(int mode);
extern void CdReadBreak(void);
extern CdlCB CdReadCallback(CdlCB func);
extern int CdReadSync(int mode, u_char *result);
extern int CdReady(int mode, u_char *result);
extern CdlCB CdReadyCallback(CdlCB func);
extern int CdReset(int mode);
extern CdlFILE *CdSearchFile(CdlFILE *fp, char *name);
extern int CdSetDebug(int level);
extern int CdStatus(void);
extern int CdSync(int mode, u_char *result);
extern CdlCB CdSyncCallback(CdlCB func);
extern void StCdInterrupt(void);
extern void StClearRing(void);
extern u_int StFreeRing(u_int *base);
extern int StGetBackloc(CdlLOC *loc);
extern u_int StGetNext(u_int **addr, u_int **header);
extern void StSetMask(u_int mask, u_int start, u_int end);
extern void StSetRing(u_int *ring_addr, u_int ring_size);
extern void StSetStream(u_int mode, u_int start_frame, u_int end_frame, void (*func1)(), void (*func2)());
extern void StUnSetRing(void);

#endif /* PSYQ_LIBCD_H */
