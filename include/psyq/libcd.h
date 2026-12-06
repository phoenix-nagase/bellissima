#ifndef PSYQ_LIBCD_H
#define PSYQ_LIBCD_H

/* libcd's types, as the CD library's objects use them. */

/* libcd's CdlLOC and CdlFILE (ISO9660.OBJ's directory cache). */
typedef struct CdlLOC {
    unsigned char minute;
    unsigned char second;
    unsigned char sector;
    unsigned char track;
} CdlLOC;

typedef struct CdlFILE {
    CdlLOC pos;
    unsigned long size;
    char name[16];
} CdlFILE;

/* libcd's CdlATV: the CD audio mixing volumes CdMix takes, left to left,
   left to right, right to right and right to left. */
typedef struct CdlATV {
    unsigned char val0;
    unsigned char val1;
    unsigned char val2;
    unsigned char val3;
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

#endif /* PSYQ_LIBCD_H */
